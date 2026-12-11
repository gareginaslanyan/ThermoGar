#!/usr/bin/env python3
"""Волна 26-А (BL-82). Числа «до/после»: что дают поправки по шести членам HCP_A3.

Считает 316L при 400-600 C полным набором фаз mc_fe 2.062, pdens 50, и печатает
покрытие, плотность сплава, плотность HCP_A3 и вклад фазы. Дополнительно —
чувствительность плотности сплава к плотности HCP_A3 (ошибка ±30 % и замена
D0_MO2C = 9180 на D0_CR2N = 6510).

Запуск (из корня дерева):
    .venv-windows\\Scripts\\python.exe -B -X utf8 results/wave26_a/scripts/probe_posle.py
"""

from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

import numpy as np  # noqa: E402
from pycalphad import Database, equilibrium, variables as v  # noqa: E402
from pycalphad.core.utils import filter_phases, unpack_species  # noqa: E402

import thermogar_database_repair as repair  # noqa: E402
from thermogar_physical import (  # noqa: E402
    PhysicalDensityDatabase,
    _average_molar_mass_kg_mol,
    _normalized_phase_composition,
    _site_fractions_from_equilibrium,
    calculate_physical_properties,
)

PDB_PATH = ROOT / "databases/physical/original/physical_data_v103.pdb"
FE_TDB = ROOT / "databases/converted/fe/mc_fe_v2062_with_mobility.thermogar.tdb"
OUT = ROOT / "results/wave26_a"

ALLOY = {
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
PDENS = 50

_MASTER: dict[str, object] = {}


def database():
    if "fe" not in _MASTER:
        db = Database(str(FE_TDB))
        repair.repair_database(db, database_label=FE_TDB.name)
        _MASTER["fe"] = db
    return _MASTER["fe"]


def equilibrium_at(temperature_k: float):
    db = database()
    components = list(ALLOY["elements"]) + ["VA"]
    phases = sorted(filter_phases(db, unpack_species(db, components)))
    phases, _removed = repair.drop_broken_order_disorder(db, components, phases)
    conditions = {v.N: 1.0, v.P: 101325.0, v.T: float(temperature_k)}
    conditions.update(
        {v.X(el): val for el, val in ALLOY["X"].items() if el != "FE"}
    )
    return equilibrium(
        db, components, phases, conditions, calc_opts={"pdens": PDENS}
    )


def hcp_details(result, components, temperature_k, pdb):
    phases = [str(x).upper() for x in result.Phase.values.ravel()]
    amounts = [float(x) for x in result.NP.values.ravel()]
    y = result.Y.values.reshape((-1, result.Y.values.shape[-1]))
    index = phases.index("HCP_A3")
    site_fractions = _site_fractions_from_equilibrium(
        database(), components, "HCP_A3", y[index]
    )
    density, coverage, warnings = pdb.density_from_site_fractions(
        "HCP_A3", site_fractions, temperature_k
    )
    phase_x = {
        str(c).upper(): np.asarray(
            result.X.sel(component=c).values, dtype=float
        ).ravel()
        for c in ALLOY["elements"]
    }
    total_mass = 0.0
    for i, (p, a) in enumerate(zip(phases, amounts)):
        if not p or a <= 1e-10:
            continue
        total_mass += a * _average_molar_mass_kg_mol(
            database(), _normalized_phase_composition(phase_x, i)
        )
    phase_mass = amounts[index] * _average_molar_mass_kg_mol(
        database(), _normalized_phase_composition(phase_x, index)
    )
    return {
        "mol_fraction": amounts[index],
        "mass_fraction": phase_mass / total_mass,
        "density": density,
        "coverage": coverage,
        "warnings": warnings,
        "site_fractions": site_fractions,
        "total_mass_per_mol": total_mass,
        "phase_mass_kg_per_mol": phase_mass,
    }


def main() -> int:
    pdb_before = PhysicalDensityDatabase(PDB_PATH, overrides=None)
    pdb_after = PhysicalDensityDatabase(PDB_PATH)
    elements = list(ALLOY["elements"])
    report = {"points": []}
    lines = []
    lines.append("Волна 26-А (BL-82). 316L при 400-600 C: числа до/после")
    lines.append("=" * 108)
    lines.append(
        "Физическая база: physical_data_v103.pdb, sha256 " + pdb_after.sha256
    )
    lines.append(
        "Термодинамическая база: mc_fe_v2062_with_mobility.thermogar.tdb, "
        f"полный набор фаз, pdens={PDENS}"
    )
    lines.append(
        "Состав 316L — вариант ASTM F138 (tasks/lilith_16A/marki_16A.csv, W-4)."
    )
    lines.append("")
    lines.append(
        f"{'T, C':>5} | {'до: покрытие':>13} {'до: rho':>9} | "
        f"{'после: покрытие':>15} {'после: rho':>10} | "
        f"{'HCP_A3 мол.%':>12} {'HCP_A3 масс.%':>13} {'HCP_A3 rho':>10} "
        f"{'покрытие HCP_A3':>15}"
    )
    for temperature_c in TEMPERATURES_C:
        temperature_k = temperature_c + 273.15
        result = equilibrium_at(temperature_k)
        before = calculate_physical_properties(
            database(), result, elements, temperature_k, pdb_before
        )
        after = calculate_physical_properties(
            database(), result, elements, temperature_k, pdb_after
        )
        details = hcp_details(result, elements, temperature_k, pdb_after)
        row = after.phase_table.set_index("Фаза").loc["HCP_A3"]
        point = {
            "temperature_c": temperature_c,
            "temperature_k": temperature_k,
            "before": {
                "mole_coverage_pct": before.mole_coverage_pct,
                "mass_coverage_pct": before.mass_coverage_pct,
                "alloy_density_kg_m3": before.alloy_density_kg_m3,
                "missing": list(before.missing_table["Фаза"])
                if not before.missing_table.empty
                else [],
            },
            "after": {
                "mole_coverage_pct": after.mole_coverage_pct,
                "mass_coverage_pct": after.mass_coverage_pct,
                "alloy_density_kg_m3": after.alloy_density_kg_m3,
                "missing": list(after.missing_table["Фаза"])
                if not after.missing_table.empty
                else [],
                "quality_label": after.quality_label,
                "warnings": after.warnings,
            },
            "hcp_a3": {
                "mol_fraction": details["mol_fraction"],
                "mass_fraction": details["mass_fraction"],
                "density_kg_m3": details["density"],
                "endmember_coverage": details["coverage"],
                "status": row["Статус данных"],
                "note": row["Примечание"],
                "diagnostics": row["Диагностика"],
                "site_fractions": details["site_fractions"],
            },
            "_mass": details["phase_mass_kg_per_mol"],
            "_total": details["total_mass_per_mol"],
        }
        report["points"].append(point)
        lines.append(
            f"{temperature_c:>5} | {before.mole_coverage_pct:>13.3f} "
            f"{(before.alloy_density_kg_m3 or 0):>9.1f} | "
            f"{after.mole_coverage_pct:>15.3f} "
            f"{(after.alloy_density_kg_m3 or 0):>10.1f} | "
            f"{100.0 * details['mol_fraction']:>12.4f} "
            f"{100.0 * details['mass_fraction']:>13.4f} "
            f"{(details['density'] or 0):>10.1f} "
            f"{100.0 * details['coverage']:>15.4f}"
        )
        print(lines[-1], flush=True)

    lines.append("")
    lines.append("Чувствительность плотности сплава к плотности фазы HCP_A3")
    lines.append(
        "  (фаза — хромовый нитрид; в базе DP(HCP_A3,CR:N) = D0_MO2C, "
        "то есть 9180 кг/м3; плотность реального Cr2N — 6510 кг/м3)"
    )
    for point in report["points"]:
        temperature_k = point["temperature_k"]
        base_density = point["hcp_a3"]["density_kg_m3"]
        alloy = point["after"]["alloy_density_kg_m3"]
        if alloy is None or base_density is None:
            continue
        mass = point.pop("_mass")
        total = point.pop("_total")
        volume_other = total / alloy - mass / base_density
        variants = {
            "как есть": base_density,
            "-30 %": base_density * 0.7,
            "+30 %": base_density * 1.3,
            "D0_CR2N (6510)": 6510.0
            + pdb_after.function_value("DTFEBCC", temperature_k),
        }
        values = {
            name: total / (volume_other + mass / value)
            for name, value in variants.items()
        }
        point["sensitivity"] = {
            "base_density_kg_m3": base_density,
            "variants": values,
        }
        lines.append(
            f"  T={point['temperature_c']}C: "
            + "; ".join(f"{name}: ρ_сплава {rho:.1f} кг/м3"
                        for name, rho in values.items())
        )

    (OUT / "posle.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8"
    )
    (OUT / "posle.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("\n".join(lines))
    for point in report["points"]:
        print(f"T={point['temperature_c']}C:", point["after"]["warnings"])
        print(
            "   HCP_A3 статус:", point["hcp_a3"]["status"],
            "| примечание:", point["hcp_a3"]["note"],
            "| диагностика:", point["hcp_a3"]["diagnostics"],
        )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
