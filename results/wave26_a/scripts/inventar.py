#!/usr/bin/env python3
"""Волна 26-А (BL-82). Шаг 1: инвентарь дыры `HCP_A3` у 316L при 400-600 C.

Считает то же равновесие, что вкладка «Плотность» (полный набор фаз базы
mc_fe 2.062, pdens 50/500), и раскладывает модель `HCP_A3` на конечные члены:
какие покрыты физической базой, какие нет, какой вес каждый держит в сплаве.

Запуск (из корня дерева):
    .venv-windows\\Scripts\\python.exe -B -X utf8 results/wave26_a/scripts/inventar.py
"""

from __future__ import annotations

import json
import sys
from itertools import product
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[3]
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

from pycalphad import Database, equilibrium, variables as v  # noqa: E402
from pycalphad.core.utils import filter_phases, unpack_species  # noqa: E402

import thermogar_database_repair as repair  # noqa: E402
from thermogar_physical import (  # noqa: E402
    MATRIX_PHASES,
    PhysicalDensityDatabase,
    _ATOMIC_MASSES,
    _phase_sublattice_count,
    calculate_physical_properties,
)

PDB_PATH = ROOT / "databases/physical/original/physical_data_v103.pdb"
FE_TDB = ROOT / "databases/converted/fe/mc_fe_v2062_with_mobility.thermogar.tdb"
OUT = ROOT / "results/wave26_a"

# 316L, вариант ASTM F138 — ровно тот состав, что у марок «Лилит»
# (tasks/lilith_16A/marki_16A.csv, строка W-4), мольные доли.
ALLOY = {
    "name": "316L",
    "elements": ["C", "CR", "FE", "MO", "N", "NI"],
    "X": {
        "C": 0.0006991009416078069,
        "CR": 0.19378955480386265,
        "FE": 0.6546711207381514,
        "MO": 0.015314828000927457,
        "N": 0.001998263108838764,
        "NI": 0.13352713240661201,
    },
}

TEMPERATURES_C = [400, 450, 500, 550, 600]
PDENS = [50, 500]

_MASTER: dict[str, object] = {}


def database():
    if "fe" not in _MASTER:
        db = Database(str(FE_TDB))
        repair.repair_database(db, database_label=FE_TDB.name)
        _MASTER["fe"] = db
    return _MASTER["fe"]


def equilibrium_at(temperature_k: float, pdens: int):
    db = database()
    components = list(ALLOY["elements"]) + ["VA"]
    phases = sorted(filter_phases(db, unpack_species(db, components)))
    phases, removed = repair.drop_broken_order_disorder(db, components, phases)
    conditions = {v.N: 1.0, v.P: 101325.0, v.T: float(temperature_k)}
    conditions.update(
        {v.X(el): val for el, val in ALLOY["X"].items() if el != "FE"}
    )
    result = equilibrium(
        db, components, phases, conditions, calc_opts={"pdens": pdens}
    )
    return result, components, removed


def endmember_weights(pdb, physical_phase, site_fractions, temperature_k):
    """Разложить модель по конечным членам: покрыт/нет, вес в фазе и в сплаве."""

    parameters = pdb.parameters_by_phase.get(physical_phase, [])
    n_sub = _phase_sublattice_count(physical_phase, parameters)
    raw = pdb.density_from_site_fractions(
        physical_phase, site_fractions, temperature_k
    )
    density, coverage, warnings = raw

    # Какие конечные члены покрыты: та же логика, что в density_from_site_fractions.
    from thermogar_physical import _normalized_pattern

    pure = [p for p in parameters if not p.is_interaction]
    names1 = list(site_fractions[0])
    names2 = list(site_fractions[1])
    rows = []
    for endmember in product(names1, names2):
        weight = site_fractions[0][endmember[0]] * site_fractions[1][endmember[1]]
        candidates = []
        for parameter in pure:
            pattern, global_default = _normalized_pattern(
                physical_phase, parameter.constituent_array, n_sub
            )
            if global_default:
                candidates.append(parameter)
                continue
            if pattern is None:
                continue
            if all(
                pattern[i][0] in {"*", endmember[i]} for i in range(n_sub)
            ):
                candidates.append(parameter)
        covered = bool(candidates)
        label = ""
        if covered:
            label = str(candidates[-1].expression)
        formula_mass = 0.0
        for index, species in enumerate(endmember):
            if species == "VA":
                continue
            share = 1.0
            if physical_phase in MATRIX_PHASES and n_sub == 2:
                share = 1.0 if index == 0 else 0.5
            formula_mass += share * _ATOMIC_MASSES.get(species, 0.0)
        rows.append(
            {
                "endmember": ":".join(endmember),
                "weight_in_phase": weight,
                "covered": covered,
                "parameter": label,
                "formula_mass_g_mol": formula_mass,
            }
        )
    return density, coverage, warnings, rows


def main() -> int:
    pdb = PhysicalDensityDatabase(PDB_PATH)
    db = database()
    report = {
        "alloy": ALLOY["name"],
        "composition_atomic": ALLOY["X"],
        "physical_database": str(PDB_PATH.relative_to(ROOT)),
        "physical_database_sha256": pdb.sha256,
        "thermodynamic_database": str(FE_TDB.relative_to(ROOT)),
        "points": [],
    }
    for pdens in PDENS:
        for temperature_c in TEMPERATURES_C:
            temperature_k = temperature_c + 273.15
            result, components, removed = equilibrium_at(temperature_k, pdens)
            phases = [str(x).upper() for x in result.Phase.values.ravel()]
            amounts = [float(x) for x in result.NP.values.ravel()]
            y = result.Y.values
            y = y.reshape((-1, y.shape[-1]))
            x_grid = result.X
            point = {
                "pdens": pdens,
                "temperature_c": temperature_c,
                "temperature_k": temperature_k,
                "phases_removed": sorted(removed),
                "phases": [
                    {"phase": p, "mol_fraction": a}
                    for p, a in zip(phases, amounts)
                    if a > 1e-10 and p
                ],
                "hcp_a3": None,
                "alloy": None,
            }
            index = next(
                (i for i, p in enumerate(phases) if p == "HCP_A3"), None
            )
            if index is not None:
                from thermogar_physical import _site_fractions_from_equilibrium

                site_fractions = _site_fractions_from_equilibrium(
                    db, components, "HCP_A3", y[index]
                )
                density, coverage, warnings, rows = endmember_weights(
                    pdb, "HCP_A3", site_fractions, temperature_k
                )
                np_hcp = amounts[index]
                # Масса 1 моль атомов сплава — как её считает само приложение.
                total_mass = 0.0
                from thermogar_physical import (
                    _average_molar_mass_kg_mol,
                    _normalized_phase_composition,
                )

                phase_x = {
                    str(c).upper(): np.asarray(
                        x_grid.sel(component=c).values, dtype=float
                    ).ravel()
                    for c in ALLOY["elements"]
                }
                for i, (p, a) in enumerate(zip(phases, amounts)):
                    if not p or a <= 1e-10:
                        continue
                    composition = _normalized_phase_composition(phase_x, i)
                    total_mass += a * _average_molar_mass_kg_mol(db, composition)
                for row in rows:
                    row["mol_fraction_of_alloy"] = np_hcp * row["weight_in_phase"]
                    row["mass_fraction_of_alloy"] = (
                        np_hcp * row["weight_in_phase"]
                        * row["formula_mass_g_mol"] / 1000.0
                        / total_mass
                        if total_mass > 0 and row["formula_mass_g_mol"] > 0
                        else 0.0
                    )
                missing = [r for r in rows if not r["covered"]]
                point["hcp_a3"] = {
                    "mol_fraction": np_hcp,
                    "site_fractions": site_fractions,
                    "density_kg_m3": density,
                    "endmember_coverage": coverage,
                    "warnings": warnings,
                    "endmembers": rows,
                    "missing_endmembers": [r["endmember"] for r in missing],
                    "missing_weight_in_phase": sum(
                        r["weight_in_phase"] for r in missing
                    ),
                    "missing_mol_fraction_of_alloy": sum(
                        r["mol_fraction_of_alloy"] for r in missing
                    ),
                    "missing_mass_fraction_of_alloy": sum(
                        r["mass_fraction_of_alloy"] for r in missing
                    ),
                }
            properties = calculate_physical_properties(
                db, result, list(ALLOY["elements"]), temperature_k, pdb
            )
            point["alloy"] = {
                "alloy_density_kg_m3": properties.alloy_density_kg_m3,
                "mole_coverage_pct": properties.mole_coverage_pct,
                "mass_coverage_pct": properties.mass_coverage_pct,
                "missing_phases": (
                    list(properties.missing_table["Фаза"])
                    if not properties.missing_table.empty
                    else []
                ),
                "warnings": properties.warnings,
            }
            report["points"].append(point)
            print(
                f"pdens={pdens} T={temperature_c}C: phases={len(point['phases'])}"
                f" HCP_A3={np_hcp:.6f}"
                f" cov={coverage:.4f}% alloy_cov={properties.mole_coverage_pct:.3f}%"
                f" missing={point['alloy']['missing_phases']}",
                flush=True,
            )

    (OUT / "inventar.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8"
    )

    lines = []
    lines.append("Волна 26-А (BL-82). Инвентарь: HCP_A3 у 316L при 400-600 C")
    lines.append("=" * 78)
    lines.append(
        "Физическая база: databases/physical/original/physical_data_v103.pdb"
    )
    lines.append(f"  sha256: {pdb.sha256}")
    lines.append(
        "Термодинамическая база: databases/converted/fe/"
        "mc_fe_v2062_with_mobility.thermogar.tdb"
    )
    lines.append("Состав 316L (мольные доли, вариант ASTM F138):")
    for el in ALLOY["elements"]:
        lines.append(f"  {el:3s} {ALLOY['X'][el]:.8f}")
    lines.append("")
    lines.append("Модель HCP_A3 в физической базе (physical_data_v103.pdb):")
    lines.append(
        "  PARAMETER DP(HCP_A3,AL:VA|CO:VA|MG:VA|SI:VA|TI:VA|ZN:VA|ZR:VA)"
    )
    lines.append("  PARAMETER DP(HCP_A3,CR:N) = D0_MO2C+DTFEBCC")
    lines.append("  PARAMETER DP(HCP_A3,MO:C) = D0_MO2C+DTFEBCC")
    lines.append("  PARAMETER DP(HCP_A3,Nb:N) = D0_NB2C+DTFEBCC")
    lines.append("  PARAMETER DP(HCP_A3,W:C)  = D0_W2C+DTFEBCC")
    lines.append("  PARAMETER DP(HCP_A3,*)    = D0HCP_TI+DTFEBCC (сужено до (*,VA), BL-41)")
    lines.append("")
    for pdens in PDENS:
        lines.append("-" * 78)
        lines.append(f"ПОЛНЫЙ НАБОР ФАЗ БАЗЫ, pdens={pdens}")
        lines.append(
            f"{'T, C':>5} {'фаз':>4} {'HCP_A3 мол.%':>12} "
            f"{'покрытие HCP_A3, %':>18} {'покрытие сплава, мол.%':>22} "
            f"{'масса, %':>9} {'ρ сплава':>10}"
        )
        for point in report["points"]:
            if point["pdens"] != pdens:
                continue
            hcp = point["hcp_a3"] or {}
            lines.append(
                f"{point['temperature_c']:>5} {len(point['phases']):>4} "
                f"{100.0 * hcp.get('mol_fraction', 0.0):>12.4f} "
                f"{100.0 * hcp.get('endmember_coverage', 0.0):>18.4f} "
                f"{point['alloy']['mole_coverage_pct']:>22.4f} "
                f"{point['alloy']['mass_coverage_pct']:>9.4f} "
                f"{(point['alloy']['alloy_density_kg_m3'] or 0.0):>10.1f}"
            )
        lines.append("")
        lines.append("Конечные члены модели HCP_A3, которых нет в базе, и их вес:")
        lines.append(
            f"{'T, C':>5} {'конечный член':>14} {'в фазе':>9} {'мол.% сплава':>13} "
            f"{'масс.% сплава':>14}"
        )
        for point in report["points"]:
            if point["pdens"] != pdens:
                continue
            hcp = point["hcp_a3"]
            if not hcp:
                continue
            for row in hcp["endmembers"]:
                if row["covered"]:
                    continue
                lines.append(
                    f"{point['temperature_c']:>5} {row['endmember']:>14} "
                    f"{row['weight_in_phase']:>9.5f} "
                    f"{100.0 * row['mol_fraction_of_alloy']:>13.6f} "
                    f"{100.0 * row['mass_fraction_of_alloy']:>14.8f}"
                )
        lines.append("")
        lines.append("Покрытые конечные члены (для сравнения весов):")
        for point in report["points"]:
            if point["pdens"] != pdens:
                continue
            hcp = point["hcp_a3"]
            if not hcp:
                continue
            covered = [
                f"{r['endmember']}={r['weight_in_phase']:.4f}"
                for r in hcp["endmembers"]
                if r["covered"]
            ]
            lines.append(
                f"  T={point['temperature_c']}C: " + ", ".join(covered)
            )
        lines.append("")
    (OUT / "inventar.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("\n".join(lines))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
