#!/usr/bin/env python3
"""BL-86. 316L, 400–600 °C: подтверждение дефекта и числа после замены CR:N.

Три состояния физической базы (равновесие считается один раз на точку):
  * base   — overrides=None, строго байты physical_data_v103.pdb;
  * wave26 — файл поправок main без записи `hcp-crn-jmatpro-molar-volume`
             (десять поправок: хром, азот, два члена Лавеса, шесть членов HCP_A3);
  * wave27 — штатный файл поправок этого дерева (одиннадцать записей).

Сетка равновесия — параметр --pdens (по умолчанию 50, как в волне 26-А;
для закрепления в тестах — 500, как в штатном пути приложения).

Запуск (из корня дерева):
    .venv-windows\\Scripts\\python.exe -B -X utf8 \
        results/bl86/scripts/defect_and_fix.py --pdens 50 --out defect_and_fix
"""

from __future__ import annotations

import argparse
import json
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "results" / "bl86"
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
    default_overrides_path,
    load_physical_overrides,
)

PDB_PATH = ROOT / "databases/physical/original/physical_data_v103.pdb"
FE_TDB = ROOT / "databases/converted/fe/mc_fe_v2062_with_mobility.thermogar.tdb"
NEW_ID = "hcp-crn-jmatpro-molar-volume"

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


def write_before_file() -> Path:
    document = json.loads(default_overrides_path().read_text(encoding="utf-8"))
    filtered = [item for item in document["overrides"] if item.get("id") != NEW_ID]
    assert len(document["overrides"]) - len(filtered) == 1
    document["overrides"] = filtered
    path = OUT / "overrides_before_bl86.json"
    path.write_text(json.dumps(document, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    return path


def database() -> Database:
    db = Database(str(FE_TDB))
    repair.repair_database(db, database_label=FE_TDB.name)
    return db


def equilibrium_at(db: Database, temperature_k: float, pdens: int):
    components = list(ALLOY["elements"]) + ["VA"]
    phases = sorted(filter_phases(db, unpack_species(db, components)))
    phases, removed = repair.drop_broken_order_disorder(db, components, phases)
    conditions = {v.N: 1.0, v.P: 101325.0, v.T: float(temperature_k)}
    conditions.update(
        {v.X(el): val for el, val in ALLOY["X"].items() if el != "FE"}
    )
    result = equilibrium(db, components, phases, conditions, calc_opts={"pdens": pdens})
    return result, components, removed, len(phases)


def hcp_details(result, components, temperature_k, pdb: PhysicalDensityDatabase, db: Database):
    phases = [str(x).upper() for x in result.Phase.values.ravel()]
    amounts = [float(x) for x in result.NP.values.ravel()]
    y = result.Y.values.reshape((-1, result.Y.values.shape[-1]))
    if "HCP_A3" not in phases:
        return None
    index = phases.index("HCP_A3")
    site_fractions = _site_fractions_from_equilibrium(db, components, "HCP_A3", y[index])
    density, coverage, warnings = pdb.density_from_site_fractions(
        "HCP_A3", site_fractions, temperature_k
    )
    phase_x = {
        str(c).upper(): np.asarray(result.X.sel(component=c).values, dtype=float).ravel()
        for c in ALLOY["elements"]
    }
    total_mass = 0.0
    for i, (p, a) in enumerate(zip(phases, amounts)):
        if not p or a <= 1e-10:
            continue
        total_mass += a * _average_molar_mass_kg_mol(
            db, _normalized_phase_composition(phase_x, i)
        )
    phase_mass = amounts[index] * _average_molar_mass_kg_mol(
        db, _normalized_phase_composition(phase_x, index)
    )
    cr_n = [
        p for p in pdb.parameters_by_phase["HCP_A3"]
        if p.constituent_array == (("CR",), ("N",))
    ]
    return {
        "mol_fraction": amounts[index],
        "mass_fraction": phase_mass / total_mass,
        "density": density,
        "endmember_coverage": coverage,
        "warnings": warnings,
        "site_fractions": site_fractions,
        "phase_mass_kg_per_mol": phase_mass,
        "total_mass_kg_per_mol": total_mass,
        "dp_cr_n_kg_m3": pdb.parameter_value(cr_n[-1], temperature_k),
        "dp_cr_n_record": cr_n[-1].raw_command.split("\n")[0][:90],
    }


def state_summary(result) -> dict:
    return {
        "mole_coverage_pct": result.mole_coverage_pct,
        "mass_coverage_pct": result.mass_coverage_pct,
        "alloy_density_kg_m3": result.alloy_density_kg_m3,
        "alloy_density_g_cm3": result.alloy_density_g_cm3,
        "quality_label": result.quality_label,
        "missing": list(result.missing_table["Фаза"]) if not result.missing_table.empty else [],
        "warnings": result.warnings,
        "phases": [
            {
                "phase": row["Фаза"],
                "mole_pct": row["Мольная доля, %"],
                "mass_pct": row["Массовая доля, %"],
                "density_kg_m3": row["Плотность фазы, кг/м³"],
                "model": row["Модель плотности"],
                "status": row["Статус данных"],
                "diagnostics": row["Диагностика"],
                "note": row.get("Примечание", ""),
            }
            for row in result.phase_table.to_dict(orient="records")
        ],
    }


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--pdens", type=int, default=50)
    parser.add_argument("--out", default="defect_and_fix")
    args = parser.parse_args()

    before_path = write_before_file()
    pdb_base = PhysicalDensityDatabase(PDB_PATH, overrides=None)
    pdb_w26 = PhysicalDensityDatabase(PDB_PATH, overrides=before_path)
    pdb_w27 = PhysicalDensityDatabase(PDB_PATH)
    assert len(pdb_w26.applied_overrides) == 10
    assert len(pdb_w27.applied_overrides) == 11
    assert pdb_base.sha256 == pdb_w27.sha256 == "4cf81c992b57263c50b370ea47eb0d5bb4f622cf23c18479bab54267762f20bd"

    db = database()
    report = {
        "pdens": args.pdens,
        "physical_db_sha256": pdb_w27.sha256,
        "overrides_sha256": pdb_w27.overrides.sha256,
        "before_applied": [e.name for e in pdb_w26.applied_overrides],
        "after_applied": [e.name for e in pdb_w27.applied_overrides],
        "alloy": "316L, вариант ASTM F138 (tasks/lilith_16A/marki_16A.csv, W-4)",
        "composition_mole_fractions": ALLOY["X"],
        "thermodynamic_db": str(FE_TDB.relative_to(ROOT)),
        "points": [],
    }
    lines = []
    lines.append("BL-86. 316L, 400–600 °C: дефект DP(HCP_A3,CR:N) и его исправление")
    lines.append("=" * 112)
    lines.append("Физическая база: physical_data_v103.pdb, sha256 " + pdb_w27.sha256)
    lines.append(f"Термодинамическая база: mc_fe_v2062_with_mobility.thermogar.tdb, полный набор фаз, pdens={args.pdens}")
    lines.append("Состав 316L — вариант ASTM F138 (мольные доли): " + json.dumps(ALLOY["X"], ensure_ascii=False))
    lines.append("Состояния: base = overrides=None; wave26 = файл поправок без BL-86; wave27 = штатный файл (11 записей).")
    lines.append("")
    lines.append("A. Эндмембер DP(HCP_A3,CR:N): что стоит в базе и что внесено")
    lines.append(f"{'T, C':>5} {'DP базы (Mo2C), кг/м³':>23} {'DP после (JMatPro), кг/м³':>26} {'разница, кг/м³':>16} {'разница, %':>10}")
    for tc in TEMPERATURES_C:
        tk = tc + 273.15
        old = pdb_base.expression("D0_MO2C+DTFEBCC").evaluate(tk, pdb_base.function_value)
        new = pdb_w27.parameter_value(
            [p for p in pdb_w27.parameters_by_phase["HCP_A3"] if p.constituent_array == (("CR",), ("N",))][-1], tk
        )
        lines.append(f"{tc:>5} {old:>23.2f} {new:>26.2f} {new-old:>16.2f} {100*(new/old-1):>10.2f}")
    lines.append("")
    lines.append("B. Равновесие 316L: до (wave26) и после (wave27)")
    lines.append(
        f"{'T, C':>5} | {'база: покрытие':>14} {'база: ρ':>8} | "
        f"{'wave26: покрытие':>16} {'wave26: ρ сплава':>16} {'wave26: ρ HCP_A3':>16} | "
        f"{'wave27: покрытие':>16} {'wave27: ρ сплава':>16} {'wave27: ρ HCP_A3':>16} | "
        f"{'Δ сплава':>9}"
    )
    for tc in TEMPERATURES_C:
        tk = tc + 273.15
        t0 = time.perf_counter()
        result, components, removed, n_phases = equilibrium_at(db, tk, args.pdens)
        secs = time.perf_counter() - t0
        states = {}
        details = {}
        for name, pdb in (("base", pdb_base), ("wave26", pdb_w26), ("wave27", pdb_w27)):
            calc = calculate_physical_properties(db, result, ALLOY["elements"], tk, pdb)
            states[name] = state_summary(calc)
            details[name] = hcp_details(result, components, tk, pdb, db)
        old_alloy = states["wave26"]["alloy_density_kg_m3"]
        new_alloy = states["wave27"]["alloy_density_kg_m3"]
        old_phase = details["wave26"]["density"]
        new_phase = details["wave27"]["density"]
        point = {
            "temperature_c": tc,
            "temperature_k": tk,
            "seconds_equilibrium": secs,
            "removed_by_detector": removed,
            "phases_in_calc": n_phases,
            "states": states,
            "hcp_a3": {"wave26": details["wave26"], "wave27": details["wave27"]},
            "delta_alloy_kg_m3": None if old_alloy is None or new_alloy is None else new_alloy - old_alloy,
            "delta_alloy_pct": None if old_alloy is None or new_alloy is None else 100 * (new_alloy / old_alloy - 1),
            "delta_phase_kg_m3": None if old_phase is None or new_phase is None else new_phase - old_phase,
            "delta_phase_pct": None if old_phase is None or new_phase is None else 100 * (new_phase / old_phase - 1),
        }
        # Чувствительность: если бы взяли D0_CR2N=6510 константой (без DTFEBCC).
        if old_alloy and details["wave27"]:
            mass = details["wave27"]["phase_mass_kg_per_mol"]
            total = details["wave27"]["total_mass_kg_per_mol"]
            volume_other = total / new_alloy - mass / new_phase
            point["sensitivity_D0_CR2N_6510_alloy_kg_m3"] = total / (volume_other + mass / 6510.0)
        report["points"].append(point)
        lines.append(
            f"{tc:>5} | {states['base']['mole_coverage_pct']:>14.3f} {str(states['base']['alloy_density_kg_m3']):>8} | "
            f"{states['wave26']['mole_coverage_pct']:>16.3f} {old_alloy:>16.2f} {old_phase:>16.2f} | "
            f"{states['wave27']['mole_coverage_pct']:>16.3f} {new_alloy:>16.2f} {new_phase:>16.2f} | "
            f"{new_alloy-old_alloy:>9.2f}"
        )
        lines.append(
            f"       T={tc}C: HCP_A3 мол.% {100*details['wave27']['mol_fraction']:.4f}, "
            f"масс.% {100*details['wave27']['mass_fraction']:.4f}; "
            f"покрытие эндмемберов HCP_A3: wave26 {100*details['wave26']['endmember_coverage']:.4f}% → "
            f"wave27 {100*details['wave27']['endmember_coverage']:.4f}%; "
            f"Δρ сплава {new_alloy-old_alloy:+.2f} кг/м³ ({100*(new_alloy/old_alloy-1):+.3f}%); "
            f"Δρ HCP_A3 {new_phase-old_phase:+.2f} кг/м³ ({100*(new_phase/old_phase-1):+.2f}%); "
            f"равновесие {secs:.1f} с"
        )
        print(lines[-1], flush=True)

    lines.append("")
    lines.append("C. Состав HCP_A3 (доли подрешёток, равновесие pdens=%d):" % args.pdens)
    for point in report["points"]:
        sf = point["hcp_a3"]["wave27"]["site_fractions"]
        print("  T=%dC: %s | %s" % (
            point["temperature_c"],
            ", ".join(f"{k}={v:.6f}" for k, v in sorted(sf[0].items())),
            ", ".join(f"{k}={v:.6f}" for k, v in sorted(sf[1].items())),
        ))
        lines.append("  T=%dC: %s | %s" % (
            point["temperature_c"],
            ", ".join(f"{k}={v:.6f}" for k, v in sorted(sf[0].items())),
            ", ".join(f"{k}={v:.6f}" for k, v in sorted(sf[1].items())),
        ))
    lines.append("")
    lines.append("D. Предупреждения результата после поправки (T=400C):")
    for w in report["points"][0]["states"]["wave27"]["warnings"]:
        lines.append("  - " + w)
    lines.append("")
    row400 = next(
        p for p in report["points"][0]["states"]["wave27"]["phases"] if p["phase"] == "HCP_A3"
    )
    lines.append("E. Статус HCP_A3 после поправки (T=400C): " + row400["status"] + " | " + row400["note"])
    lines.append("")
    deltas = [p["delta_alloy_kg_m3"] for p in report["points"]]
    rel = [p["delta_alloy_pct"] for p in report["points"]]
    lines.append(
        "Примечание: плотность сплава меняется на %.2f…%.2f кг/м³ (%.3f…%.3f %%); "
        "знак и величина следуют из объёмного вклада фазы (%.2f–%.2f масс.%%)."
        % (min(deltas), max(deltas), min(rel), max(rel),
           100 * min(p["hcp_a3"]["wave27"]["mass_fraction"] for p in report["points"]),
           100 * max(p["hcp_a3"]["wave27"]["mass_fraction"] for p in report["points"]))
    )

    (OUT / f"{args.out}.json").write_text(json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8")
    (OUT / f"{args.out}.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    if args.out == "defect_and_fix":
        summary = {
            "pdens": args.pdens,
            "before": "wave26 (файл поправок без hcp-crn-jmatpro-molar-volume)",
            "after": "wave27 (штатный файл, 11 записей)",
            "points": [
                {
                    "T_C": p["temperature_c"],
                    "alloy_before_kg_m3": p["states"]["wave26"]["alloy_density_kg_m3"],
                    "alloy_after_kg_m3": p["states"]["wave27"]["alloy_density_kg_m3"],
                    "alloy_delta_kg_m3": p["delta_alloy_kg_m3"],
                    "alloy_delta_pct": p["delta_alloy_pct"],
                    "HCP_A3_before_kg_m3": p["hcp_a3"]["wave26"]["density"],
                    "HCP_A3_after_kg_m3": p["hcp_a3"]["wave27"]["density"],
                    "HCP_A3_delta_kg_m3": p["delta_phase_kg_m3"],
                    "HCP_A3_delta_pct": p["delta_phase_pct"],
                    "DP_HCP_A3_CR_N_after_kg_m3": p["hcp_a3"]["wave27"]["dp_cr_n_kg_m3"],
                    "mol_pct": 100 * p["hcp_a3"]["wave27"]["mol_fraction"],
                    "mass_pct": 100 * p["hcp_a3"]["wave27"]["mass_fraction"],
                    "mole_coverage_pct": p["states"]["wave27"]["mole_coverage_pct"],
                }
                for p in report["points"]
            ],
        }
        (OUT / "posle.json").write_text(json.dumps(summary, ensure_ascii=False, indent=2), encoding="utf-8")
        pl = [
            "BL-86. 316L при 400–600 °C: после замены DP(HCP_A3,CR:N) на JMatPro M_V(CR:N) (pdens=%d)" % args.pdens,
            "Физическая база не менялась: sha256 " + pdb_w27.sha256,
            "До = wave26 (10 записей файла поправок), после = wave27 (11 записей).",
            "",
            f"{'T, C':>5} | {'ρ сплава до':>11} {'ρ сплава после':>14} {'Δ, кг/м³':>9} {'Δ, %':>7} | "
            f"{'ρ HCP_A3 до':>11} {'ρ HCP_A3 после':>14} {'Δ, %':>7} | {'HCP_A3 масс.%':>13} {'покрытие':>8}",
        ]
        for q in summary["points"]:
            pl.append(
                f"{q['T_C']:>5} | {q['alloy_before_kg_m3']:>11.2f} {q['alloy_after_kg_m3']:>14.2f} "
                f"{q['alloy_delta_kg_m3']:>9.2f} {q['alloy_delta_pct']:>7.3f} | "
                f"{q['HCP_A3_before_kg_m3']:>11.2f} {q['HCP_A3_after_kg_m3']:>14.2f} {q['HCP_A3_delta_pct']:>7.2f} | "
                f"{q['mass_pct']:>13.4f} {q['mole_coverage_pct']:>8.3f}"
            )
        pl += [
            "",
            "DP(HCP_A3,CR:N) после (кг/м³): " + ", ".join(
                f"{q['T_C']}C: {q['DP_HCP_A3_CR_N_after_kg_m3']:.2f}" for q in summary["points"]
            ),
            "Старая запись базы D0_MO2C+DTFEBCC давала 9060.29 / 9042.82 / 9025.05 / 9007.00 / 8988.66 кг/м³ при 400–600 °C.",
        ]
        (OUT / "posle.txt").write_text("\n".join(pl) + "\n", encoding="utf-8")
    print("\n".join(lines[:14]))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
