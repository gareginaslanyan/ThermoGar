"""Волна 25-В (BL-50), шаги 1 и 4: инвентарь дыр и числа до/после.

Что делает:

1. По трём отгружаемым базам (ni, al, fe) считает, у скольких фаз есть модель
   плотности в ``physical_data_v103.pdb``: прямая, по связанной/структурно
   родственной фазе, никакой. Пишет ``results/wave25_v/inventar.json`` и
   ``inventar.txt``.
2. Для 316L и 18Ni300 при 25, 200, 400, 600 и 800 °C считает равновесие один
   раз и оценивает его двумя состояниями файла поправок: «до» (файл из
   коммита d4fd945, только хром) и «после» (штатный файл волны 25-В, хром +
   азот). Пишет ``results/wave25_v/densities.json`` и ``densities.txt``.

Равновесие от поправок не зависит, поэтому считается один раз на точку.

Запуск:
    PYTHONHASHSEED=0 python -B -X utf8 results/wave25_v/scripts/inventar_density.py
"""

from __future__ import annotations

import json
import sys
import time
from pathlib import Path

import numpy as np
from pycalphad import Database, equilibrium, variables as v
from pycalphad.core.utils import filter_phases, unpack_species

ROOT = Path(__file__).resolve().parents[3]
for entry in (ROOT / "app", ROOT / "tools"):
    if str(entry) not in sys.path:
        sys.path.insert(0, str(entry))

import thermogar_database_repair as repair  # noqa: E402
import thermogar_physical as physical  # noqa: E402

OUT = ROOT / "results" / "wave25_v"
PDB = ROOT / "databases/physical/original/physical_data_v103.pdb"
BEFORE = OUT / "overrides_before.json"

DATABASES = {
    "ni": ROOT / "databases/converted/mc_ni_v2036_with_mobility.garcalc.tdb",
    "al": ROOT / "databases/converted/al/mc_al_v2037_with_mobility.thermogar.tdb",
    "fe": ROOT / "databases/converted/fe/mc_fe_v2062_with_mobility.thermogar.tdb",
}

ALLOYS = {
    "316L": {
        "balance": "FE",
        "elements": ["C", "CR", "FE", "MO", "N", "NI"],
        "X": {"C": 0.0006991009416078069, "CR": 0.19378955480386265,
              "FE": 0.6546711207381514, "MO": 0.015314828000927457,
              "N": 0.001998263108838764, "NI": 0.13352713240661201},
    },
    "18Ni300": {
        "balance": "FE",
        "elements": ["AL", "C", "CO", "FE", "MN", "MO", "NI", "SI", "TI"],
        "X": {"AL": 0.0021365435823375097, "C": 0.0007199427891761388,
              "CO": 0.08803793637650825, "FE": 0.6882791651415885,
              "MN": 0.0005246661594764159, "MO": 0.02974035265724042,
              "NI": 0.1817068560756253, "SI": 0.0010263168762440925,
              "TI": 0.007828220341803319},
    },
}

TEMPERATURES_K = (298.15, 473.15, 673.15, 873.15, 1073.15)
PDENS = 50


def log(message: str) -> None:
    print(f"[{time.strftime('%H:%M:%S')}] {message}", flush=True)


def database(path: Path) -> Database:
    db = Database(str(path))
    repair.repair_database(db, database_label=path.name)
    return db


def inventar() -> dict:
    physical_db = physical.PhysicalDensityDatabase(PDB)
    report: dict = {"pdb": str(PDB), "overrides": {
        "before": str(BEFORE), "after": str(
            ROOT / physical.PHYSICAL_OVERRIDES_RELATIVE_PATH)},
        "databases": {}}
    for key, path in DATABASES.items():
        db = database(path)
        rows = []
        for name in sorted(db.phases):
            resolution = physical_db.resolve_phase(db, name)
            rows.append({
                "phase": name,
                "quality": resolution.quality,
                "physical_phase": resolution.physical_phase,
            })
        direct = [r["phase"] for r in rows if r["quality"] == "direct"]
        inherited = [r["phase"] for r in rows
                     if r["quality"] in {"inherited", "structural"}]
        missing = [r["phase"] for r in rows if r["quality"] == "missing"]
        report["databases"][key] = {
            "tdb": str(path.relative_to(ROOT)),
            "phases_total": len(rows),
            "direct": len(direct),
            "inherited_or_structural": len(inherited),
            "missing": len(missing),
            "missing_share_pct": 100.0 * len(missing) / len(rows),
            "direct_names": direct,
            "inherited_names": inherited,
            "missing_names": missing,
            "rows": rows,
        }
        log(f"{key}: фаз {len(rows)}, прямая {len(direct)}, "
            f"связанная {len(inherited)}, без модели {len(missing)}")
    return report


def alloy_points() -> dict:
    before_db = physical.PhysicalDensityDatabase(PDB, overrides=BEFORE)
    after_db = physical.PhysicalDensityDatabase(PDB)
    if [e.name for e in before_db.applied_overrides] != ["DTCRBCC"]:
        raise RuntimeError("файл «до» содержит не только хромовую поправку")
    after_names = [e.name for e in after_db.applied_overrides]
    if after_names[:2] != ["DTCRBCC", "D0BCC_N"] or len(after_names) != 4:
        raise RuntimeError(f"штатный файл содержит не те поправки: {after_names}")

    out: dict = {"overrides_before_applied":
                 [e.name for e in before_db.applied_overrides],
                 "overrides_after_applied":
                 [e.name for e in after_db.applied_overrides],
                 "pdens": PDENS, "alloys": {}}
    fe_db = database(DATABASES["fe"])
    for marka, spec in ALLOYS.items():
        components = list(spec["elements"]) + ["VA"]
        phases = sorted(filter_phases(fe_db, unpack_species(fe_db, components)))
        phases, removed = repair.drop_broken_order_disorder(
            fe_db, components, phases)
        points = []
        for temperature_k in TEMPERATURES_K:
            conditions = {v.N: 1.0, v.P: 101325.0, v.T: temperature_k}
            conditions.update({
                v.X(element): value
                for element, value in spec["X"].items()
                if element != spec["balance"]
            })
            t0 = time.perf_counter()
            eq = equilibrium(fe_db, components, phases, conditions,
                             calc_opts={"pdens": PDENS})
            results = {}
            for state, pdb in (("before", before_db), ("after", after_db)):
                result = physical.calculate_physical_properties(
                    fe_db, eq, list(spec["elements"]), temperature_k, pdb)
                table = result.phase_table
                results[state] = {
                    "mole_coverage_pct": result.mole_coverage_pct,
                    "mass_coverage_pct": result.mass_coverage_pct,
                    "alloy_density_kg_m3": result.alloy_density_kg_m3,
                    "alloy_density_g_cm3": result.alloy_density_g_cm3,
                    "quality_label": result.quality_label,
                    "estimated_mole_pct": result.estimated_mole_pct,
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
                        }
                        for row in table.to_dict(orient="records")
                    ],
                    "missing": result.missing_table.to_dict(orient="records")
                    if not result.missing_table.empty else [],
                }
            # Побитовая сверка фаз, у которых модель была и до, и после.
            before_phases = {row["phase"]: row for row in results["before"]["phases"]}
            diffs = []
            for row in results["after"]["phases"]:
                old = before_phases.get(row["phase"])
                if old is None or old["density_kg_m3"] is None \
                        or row["density_kg_m3"] is None:
                    continue
                delta = float(row["density_kg_m3"]) - float(old["density_kg_m3"])
                diffs.append({"phase": row["phase"], "delta_kg_m3": delta,
                              "identical": delta == 0.0})
            points.append({
                "T_K": temperature_k,
                "T_C": temperature_k - 273.15,
                "s": time.perf_counter() - t0,
                "removed_by_detector": removed,
                "phases_in_calc": len(phases),
                "before": results["before"],
                "after": results["after"],
                "unchanged_phase_models": diffs,
            })
            log(f"{marka} {temperature_k:.2f} K: покрытие "
                f"{results['before']['mole_coverage_pct']:.3f} → "
                f"{results['after']['mole_coverage_pct']:.3f} %, "
                f"плотность {results['before']['alloy_density_kg_m3']} → "
                f"{results['after']['alloy_density_kg_m3']}, "
                f"{points[-1]['s']:.1f} c")
        out["alloys"][marka] = {
            "composition_mole_fractions": spec["X"],
            "balance": spec["balance"],
            "points": points,
        }
    return out


def write_text(report: dict, densities: dict) -> None:
    lines: list[str] = []
    lines.append("Волна 25-В (BL-50). Инвентарь фаз без модели плотности")
    lines.append("Физическая база: physical_data_v103.pdb (байты не менялись)")
    lines.append("")
    lines.append("Фазы по трём отгружаемым термодинамическим базам:")
    lines.append(f"{'база':6} {'фаз':>5} {'прямая':>7} {'связанная':>10} "
                 f"{'без модели':>11} {'доля без модели, %':>18}")
    for key, item in report["databases"].items():
        lines.append(
            f"{key:6} {item['phases_total']:5d} {item['direct']:7d} "
            f"{item['inherited_or_structural']:10d} {item['missing']:11d} "
            f"{item['missing_share_pct']:18.1f}")
    for key, item in report["databases"].items():
        lines.append("")
        lines.append(f"Без модели плотности, база {key} ({item['missing']}):")
        lines.append("  " + ", ".join(item["missing_names"]))
    lines.append("")
    lines.append("Покрытие составов BL-50 по температурам (полный набор фаз базы):")
    for marka, item in densities["alloys"].items():
        lines.append("")
        lines.append(f"{marka}:")
        lines.append(f"  {'T, C':>6} {'покрытие до, %':>15} {'покрытие после, %':>18} "
                     f"{'ρ до, кг/м³':>13} {'ρ после, кг/м³':>15}  без модели до")
        for point in item["points"]:
            before = point["before"]
            after = point["after"]
            lines.append(
                f"  {point['T_C']:6.0f} {before['mole_coverage_pct']:15.3f} "
                f"{after['mole_coverage_pct']:18.3f} "
                f"{str(before['alloy_density_kg_m3']):>13} "
                f"{str(after['alloy_density_kg_m3']):>15}  "
                + ", ".join(row["Фаза"] if "Фаза" in row else row.get("phase", "")
                            for row in before["missing"]))
    (OUT / "inventar.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")

    lines = []
    lines.append("Волна 25-В (BL-50). Плотность 316L и 18Ni300 до и после правки")
    lines.append("")
    for marka, item in densities["alloys"].items():
        for point in item["points"]:
            lines.append("=" * 100)
            lines.append(f"{marka}, T = {point['T_K']:.2f} K "
                         f"({point['T_C']:.0f} °C), фаз в расчёте "
                         f"{point['phases_in_calc']}")
            for state, label in (("before", "ДО"), ("after", "ПОСЛЕ")):
                block = point[state]
                lines.append(
                    f"  {label}: покрытие моль {block['mole_coverage_pct']:.3f} %, "
                    f"масс {block['mass_coverage_pct']:.3f} %, "
                    f"ρ = {block['alloy_density_kg_m3']} кг/м³, "
                    f"оценка {block['estimated_mole_pct']:.2f} мол.%")
                lines.append(f"    качество: {block['quality_label']}")
                for row in block["phases"]:
                    lines.append(
                        f"    {row['phase']:<14} x={row['mole_pct']:7.3f} % "
                        f"ρ={row['density_kg_m3']} "
                        f"[{row['status']}] {row['diagnostics']}")
                for row in block["missing"]:
                    lines.append(
                        f"    НЕ ПОКРЫТА {row['Фаза']} x={row['Мольная доля, %']:.3f} % "
                        f"({row['Причина']})")
            dup = [d for d in point["unchanged_phase_models"] if not d["identical"]]
            lines.append(f"  фазы с моделью до и после: расхождений "
                         f"{len(dup)}; всего сверено "
                         f"{len(point['unchanged_phase_models'])}")
            for row in dup:
                lines.append(f"    РАСХОЖДЕНИЕ {row['phase']}: {row['delta_kg_m3']}")
    (OUT / "densities.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")


def main() -> int:
    OUT.mkdir(parents=True, exist_ok=True)
    report = inventar()
    (OUT / "inventar.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=1), encoding="utf-8")
    densities = alloy_points()
    (OUT / "densities.json").write_text(
        json.dumps(densities, ensure_ascii=False, indent=1, default=str),
        encoding="utf-8")
    write_text(report, densities)
    log("готово")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
