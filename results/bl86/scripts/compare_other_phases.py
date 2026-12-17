#!/usr/bin/env python3
"""BL-86. Сверка «до/после» для остальных фаз: 2 сплава × 5 температур.

До = файл поправок main без записи BL-86 (`results/bl86/overrides_before_bl86.json`,
wave26), после = штатный файл с ней (wave27). Полный набор фаз mc_fe 2.062,
pdens=50, как в 25-В (`results/wave25_v/scripts/inventar_density.py`).

Сравниваются плотности фаз, у которых они есть и до, и после. HCP_A3 — целевая
фаза BL-86, её изменение ожидается и в сверку «остальных» не входит; строка по
ней печатается отдельно. В 25-В получилось 40 сравнений в десяти точках;
здесь столько же, потому что добавились только строки HCP_A3 (до них у HCP_A3
плотности не было, а после обеих волн есть).

Запуск:
    .venv-windows\\Scripts\\python.exe -B -X utf8 results/bl86/scripts/compare_other_phases.py
"""

from __future__ import annotations

import json
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "results" / "bl86"
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

from pycalphad import Database, equilibrium, variables as v  # noqa: E402
from pycalphad.core.utils import filter_phases, unpack_species  # noqa: E402

import thermogar_database_repair as repair  # noqa: E402
from thermogar_physical import PhysicalDensityDatabase, calculate_physical_properties  # noqa: E402

PDB_PATH = ROOT / "databases/physical/original/physical_data_v103.pdb"
FE_TDB = ROOT / "databases/converted/fe/mc_fe_v2062_with_mobility.thermogar.tdb"
BEFORE = OUT / "overrides_before_bl86.json"
PDENS = 50
TEMPERATURES_K = [298.15, 473.15, 673.15, 873.15, 1073.15]
ALLOYS = {
    "316L": {
        "elements": ["C", "CR", "FE", "MO", "N", "NI"],
        "X": {"C": 0.0006991009416078069, "CR": 0.19378955480386265,
              "FE": 0.6546711207381514, "MO": 0.015314828000927457,
              "N": 0.001998263108838764, "NI": 0.13352713240661201},
        "balance": "FE",
    },
    "18Ni300": {
        "elements": ["AL", "C", "CO", "FE", "MN", "MO", "NI", "SI", "TI"],
        "X": {"AL": 0.0021365435823375097, "C": 0.0007199427891761388,
              "CO": 0.08803793637650825, "FE": 0.6882791651415885,
              "MN": 0.0005246661594764159, "MO": 0.02974035265724042,
              "NI": 0.1817068560756253, "SI": 0.0010263168762440925,
              "TI": 0.007828220341803319},
        "balance": "FE",
    },
}


def main() -> int:
    db = Database(str(FE_TDB))
    repair.repair_database(db, database_label=FE_TDB.name)
    before_db = PhysicalDensityDatabase(PDB_PATH, overrides=BEFORE)
    after_db = PhysicalDensityDatabase(PDB_PATH)
    assert len(before_db.applied_overrides) == 10
    assert len(after_db.applied_overrides) == 11
    report = {
        "pdens": PDENS,
        "before": str(BEFORE.relative_to(ROOT)),
        "before_applied": [e.name for e in before_db.applied_overrides],
        "after_applied": [e.name for e in after_db.applied_overrides],
        "temperatures_k": TEMPERATURES_K,
        "alloys": {},
    }
    wave25_path = ROOT / "results/wave25_v/densities.json"
    wave25_40 = set()
    if wave25_path.is_file():
        w25 = json.loads(wave25_path.read_text(encoding="utf-8"))
        for alloy, item in w25["alloys"].items():
            for point in item["points"]:
                for row in point["unchanged_phase_models"]:
                    if row["identical"]:
                        wave25_40.add((alloy, point["T_K"], row["phase"]))
    report["wave25_finite_comparison_keys"] = len(wave25_40)
    in_wave25_total = in_wave25_changed = 0
    lines = []
    lines.append("BL-86. Остальные фазы: плотности до и после замены DP(HCP_A3,CR:N)")
    lines.append("=" * 100)
    lines.append("До: wave26 (10 записей файла поправок); после: wave27 (11 записей).")
    lines.append("Физическая база не менялась: sha256 " + after_db.sha256)
    lines.append(f"Термодинамическая база mc_fe 2.062, полный набор фаз, pdens={PDENS}.")
    lines.append("HCP_A3 — целевая фаза, в счёт «остальных» не входит и показана отдельно.")
    lines.append("")
    total = changed = 0
    hcp_rows = []
    for alloy, spec in ALLOYS.items():
        elements = list(spec["elements"])
        components = elements + ["VA"]
        phases = sorted(filter_phases(db, unpack_species(db, components)))
        phases, removed = repair.drop_broken_order_disorder(db, components, phases)
        alloy_points = []
        for tk in TEMPERATURES_K:
            t0 = time.perf_counter()
            conditions = {v.N: 1.0, v.P: 101325.0, v.T: float(tk)}
            conditions.update({
                v.X(el): val for el, val in spec["X"].items() if el != spec["balance"]
            })
            eq = equilibrium(db, components, phases, conditions, calc_opts={"pdens": PDENS})
            secs = time.perf_counter() - t0
            states = {}
            for state, pdb in (("before", before_db), ("after", after_db)):
                res = calculate_physical_properties(db, eq, elements, tk, pdb)
                states[state] = res.phase_table
            old = {row["Фаза"]: row for row in states["before"].to_dict(orient="records")}
            rows = []
            for row in states["after"].to_dict(orient="records"):
                name = row["Фаза"]
                if name == "HCP_A3":
                    continue
                prev = old.get(name)
                if prev is None:
                    continue
                a, b = prev["Плотность фазы, кг/м³"], row["Плотность фазы, кг/м³"]
                try:
                    a, b = float(a), float(b)
                except (TypeError, ValueError):
                    continue
                if not (a == a and b == b and a > 0 and b > 0):
                    continue
                delta = b - a
                rows.append({
                    "phase": name, "before_kg_m3": a, "after_kg_m3": b,
                    "delta_kg_m3": delta, "identical": delta == 0.0,
                })
            total += len(rows)
            changed += sum(not r["identical"] for r in rows)
            for r in rows:
                r["in_wave25_40"] = (alloy, tk, r["phase"]) in wave25_40
                if r["in_wave25_40"]:
                    in_wave25_total += 1
                    in_wave25_changed += (not r["identical"])
            # HCP_A3 отдельно
            for state in ("before", "after"):
                h = states[state]
                hit = h[h["Фаза"] == "HCP_A3"]
                if not hit.empty:
                    rec = hit.iloc[0]
                    hcp_rows.append({
                        "alloy": alloy, "T_K": tk, "state": state,
                        "density_kg_m3": float(rec["Плотность фазы, кг/м³"]),
                    })
            alloy_points.append({
                "T_K": tk, "T_C": tk - 273.15, "seconds_equilibrium": secs,
                "removed_by_detector": removed, "phases_in_calc": len(phases),
                "compared": len(rows), "changed": sum(not r["identical"] for r in rows),
                "rows": rows,
            })
            lines.append(
                f"{alloy:>8} T={tk-273.15:6.0f} C: сравнено {len(rows):2d}, "
                f"расхождений {sum(not r['identical'] for r in rows)}, "
                f"равновесие {secs:.1f} c"
            )
            print(lines[-1], flush=True)
        report["alloys"][alloy] = {"points": alloy_points, "composition_mole_fractions": spec["X"]}
    report["total_comparisons"] = total
    report["total_changed"] = changed
    report["in_wave25_40_comparisons"] = in_wave25_total
    report["in_wave25_40_changed"] = in_wave25_changed
    report["hcp_a3_rows"] = hcp_rows
    lines.append("")
    lines.append(
        f"ИТОГО: сравнений {total}, расхождений {changed}. "
        f"Из них те же, что в 25-В (finite identical rows): {in_wave25_total}, "
        f"расхождений {in_wave25_changed}."
    )
    lines.append("")
    lines.append("HCP_A3 (целевая фаза; до → после, кг/м³):")
    for alloy in ALLOYS:
        for tk in TEMPERATURES_K:
            b = next((x for x in hcp_rows if x["alloy"] == alloy and x["T_K"] == tk and x["state"] == "before"), None)
            a = next((x for x in hcp_rows if x["alloy"] == alloy and x["T_K"] == tk and x["state"] == "after"), None)
            if b is None or a is None:
                lines.append(
                    f"  {alloy:>8} T={tk-273.15:6.0f} C: HCP_A3 "
                    + ("есть только до — в сверку не входит" if b is not None else
                       "есть только после — в сверку не входит" if a is not None else
                       "в равновесии отсутствует — в сверку не входит")
                )
                continue
            lines.append(
                f"  {alloy:>8} T={tk-273.15:6.0f} C: {b['density_kg_m3']:.2f} → {a['density_kg_m3']:.2f} "
                f"(Δ {a['density_kg_m3']-b['density_kg_m3']:+.2f})"
            )
    (OUT / "phase_density_comparison.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8"
    )
    (OUT / "phase_density_comparison.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("\n".join(lines[-14:]))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
