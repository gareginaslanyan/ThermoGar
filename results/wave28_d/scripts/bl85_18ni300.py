#!/usr/bin/env python3
"""BL-85, волна 28-Д: 18Ni300 до/после перевода остальных LAVES-эндмемберов.

Равновесие 18Ni300 (тот же состав 25-В, что в test_density_bl50.py),
mc_fe_v2062_with_mobility.thermogar.tdb (repair_database), полный набор фаз,
pdens=50. Одно равновесие на T; свойства считаются для состояний:

  before — снимок поправок волны 27 (12 записей);
  after  — штатный файл волны 28-Д (21 запись);
  +одна  — before плюс ровно одна из девяти новых записей (вклад эндмембера).

Запуск:
    PYTHONHASHSEED=0 python -B -X utf8 results/wave28_d/scripts/bl85_18ni300.py
"""

from __future__ import annotations

import json
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "results/wave28_d"
for entry in (ROOT / "app", ROOT / "tools"):
    if str(entry) not in sys.path:
        sys.path.insert(0, str(entry))

from pycalphad import Database, equilibrium, variables as v  # noqa: E402
from pycalphad.core.utils import filter_phases, unpack_species  # noqa: E402

import thermogar_database_repair as repair  # noqa: E402
import thermogar_physical as physical  # noqa: E402

PDB = ROOT / "databases/physical/original/physical_data_v103.pdb"
FE_TDB = ROOT / "databases/converted/fe/mc_fe_v2062_with_mobility.thermogar.tdb"
DEFAULT_OVERRIDES = ROOT / "databases/physical/overrides/physical_data_v103.overrides.json"
BEFORE_SNAPSHOT = OUT / "overrides_before_wave28d.json"
MARKA = "18Ni300"
ELEMENTS = ["AL", "C", "CO", "FE", "MN", "MO", "NI", "SI", "TI"]
X = {"AL": 0.0021365435823375097, "C": 0.0007199427891761388,
     "CO": 0.08803793637650825, "FE": 0.6882791651415885,
     "MN": 0.0005246661594764159, "MO": 0.02974035265724042,
     "NI": 0.1817068560756253, "SI": 0.0010263168762440925,
     "TI": 0.007828220341803319}
TEMPERATURES_C = [25, 200, 400, 600]
NEW_IDS = [
    "laves-crmo-jmatpro-molar-volume",
    "laves-crnb-jmatpro-molar-volume",
    "laves-crti-jmatpro-molar-volume",
    "laves-crw-jmatpro-molar-volume",
    "laves-fenb-jmatpro-molar-volume",
    "laves-feti-jmatpro-molar-volume",
    "laves-few-jmatpro-molar-volume",
    "laves-nimo-jmatpro-molar-volume",
    "laves-simo-jmatpro-molar-volume",
]


def _phase_rows(result) -> dict[str, dict[str, float]]:
    table = result.phase_table
    rows: dict[str, dict[str, float]] = {}
    for _, row in table.iterrows():
        rows[str(row["Фаза"])] = {
            "density": float(row["Плотность фазы, кг/м³"]),
            "mass_pct": float(row["Массовая доля, %"]),
            "mole_pct": float(row["Мольная доля, %"]),
        }
    return rows


def main() -> int:
    log: list[str] = []

    def say(text: str) -> None:
        print(text, flush=True)
        log.append(text)

    before_doc = json.loads(BEFORE_SNAPSHOT.read_text(encoding="utf-8"))
    after_doc = json.loads(DEFAULT_OVERRIDES.read_text(encoding="utf-8"))
    assert len(before_doc["overrides"]) == 12
    assert len(after_doc["overrides"]) == 21
    by_id = {entry["id"]: entry for entry in after_doc["overrides"]}
    assert all(identifier in by_id for identifier in NEW_IDS)
    tmp = Path(tempfile.mkdtemp(prefix="bl85_wave28d_"))
    single_paths: dict[str, Path] = {}
    single_dbs: dict[str, physical.PhysicalDensityDatabase] = {}
    for identifier in NEW_IDS:
        doc = {**before_doc, "overrides": before_doc["overrides"] + [by_id[identifier]]}
        path = tmp / f"{identifier}.json"
        path.write_text(json.dumps(doc, ensure_ascii=False, indent=2), encoding="utf-8")
        single_paths[identifier] = path

    pdb_before = physical.PhysicalDensityDatabase(PDB, overrides=BEFORE_SNAPSHOT)
    pdb_after = physical.PhysicalDensityDatabase(PDB)
    for identifier in NEW_IDS:
        single_dbs[identifier] = physical.PhysicalDensityDatabase(
            PDB, overrides=single_paths[identifier])
        assert identifier in [e.identifier for e in single_dbs[identifier].applied_overrides]
    assert len(pdb_before.applied_overrides) == 12
    assert len(pdb_after.applied_overrides) == 21
    assert all(identifier not in [e.identifier for e in pdb_before.applied_overrides]
               for identifier in NEW_IDS)

    database = Database(str(FE_TDB))
    repair.repair_database(database, database_label=FE_TDB.name)
    components = list(ELEMENTS) + ["VA"]
    phases = sorted(filter_phases(database, unpack_species(database, components)))
    phases, _removed = repair.drop_broken_order_disorder(database, components, phases)

    points = []
    for tc in TEMPERATURES_C:
        tk = tc + 273.15
        started = time.perf_counter()
        conditions = {v.N: 1.0, v.P: 101325.0, v.T: tk}
        conditions.update({v.X(e): value for e, value in X.items() if e != "FE"})
        eq = equilibrium(database, components, phases, conditions, calc_opts={"pdens": 50})
        eq_s = time.perf_counter() - started
        before = physical.calculate_physical_properties(database, eq, list(ELEMENTS), tk, pdb_before)
        after = physical.calculate_physical_properties(database, eq, list(ELEMENTS), tk, pdb_after)
        before_rows = _phase_rows(before)
        after_rows = _phase_rows(after)
        laves_before = before_rows["LAVES_PHASE"]["density"]
        laves_after = after_rows["LAVES_PHASE"]["density"]
        phase_changes = []
        for phase in sorted(set(before_rows) | set(after_rows)):
            old = before_rows.get(phase, {}).get("density")
            new = after_rows.get(phase, {}).get("density")
            if old is None or new is None:
                if phase == "LAVES_PHASE":
                    phase_changes.append({"phase": phase, "before": old, "after": new})
                continue
            if abs(new - old) > 1e-9:
                phase_changes.append({"phase": phase, "before": old, "after": new,
                                      "delta": new - old})
        singles = {}
        for identifier in NEW_IDS:
            result = physical.calculate_physical_properties(
                database, eq, list(ELEMENTS), tk, single_dbs[identifier])
            rows = _phase_rows(result)
            singles[identifier] = {
                "alloy_density_kg_m3": result.alloy_density_kg_m3,
                "laves_density_kg_m3": rows["LAVES_PHASE"]["density"],
                "delta_alloy_vs_before_kg_m3": (
                    None if result.alloy_density_kg_m3 is None
                    else result.alloy_density_kg_m3 - before.alloy_density_kg_m3
                ),
                "delta_pct_vs_before": (
                    None if result.alloy_density_kg_m3 is None
                    else 100.0 * (result.alloy_density_kg_m3 / before.alloy_density_kg_m3 - 1.0)
                ),
            }
        point = {
            "T_C": tc, "T_K": tk, "seconds_equilibrium": eq_s,
            "density_before_kg_m3": before.alloy_density_kg_m3,
            "density_after_kg_m3": after.alloy_density_kg_m3,
            "delta_kg_m3": after.alloy_density_kg_m3 - before.alloy_density_kg_m3,
            "delta_pct": 100.0 * (after.alloy_density_kg_m3 / before.alloy_density_kg_m3 - 1.0),
            "coverage_mole_before": before.mole_coverage_pct,
            "coverage_mole_after": after.mole_coverage_pct,
            "coverage_mass_before": before.mass_coverage_pct,
            "coverage_mass_after": after.mass_coverage_pct,
            "laves_mass_pct": after_rows["LAVES_PHASE"]["mass_pct"],
            "laves_mole_pct": after_rows["LAVES_PHASE"]["mole_pct"],
            "laves_density_before_kg_m3": laves_before,
            "laves_density_after_kg_m3": laves_after,
            "laves_delta_kg_m3": laves_after - laves_before,
            "laves_delta_pct": 100.0 * (laves_after / laves_before - 1.0),
            "laves_status_after": str(after.phase_table.set_index("Фаза").loc["LAVES_PHASE", "Статус данных"]),
            "quality_label_after": after.quality_label,
            "phase_density_changes": phase_changes,
            "single_override_on_before": singles,
        }
        points.append(point)
        say(f"T={tc:>4} C: до {point['density_before_kg_m3']:.2f}, после {point['density_after_kg_m3']:.2f} "
            f"(Δ {point['delta_kg_m3']:+.2f} кг/м³, {point['delta_pct']:+.3f} %); "
            f"LAVES {laves_before:.2f} → {laves_after:.2f} (Δ {point['laves_delta_kg_m3']:+.2f}, "
            f"{point['laves_delta_pct']:+.2f} %), доля {point['laves_mass_pct']:.3f} масс.%; "
            f"покрытие {point['coverage_mole_after']:.3f} %; фаз изменено {len(phase_changes)}; "
            f"равновесие {eq_s:.1f} c")

    report = {
        "marka": MARKA, "alloy_X": X, "elements": ELEMENTS,
        "tdb": str(FE_TDB.relative_to(ROOT)).replace("\\", "/"),
        "pdens": 50, "temperatures_C": TEMPERATURES_C,
        "before_snapshot": str(BEFORE_SNAPSHOT.relative_to(ROOT)).replace("\\", "/"),
        "before_overrides": [e.identifier for e in pdb_before.applied_overrides],
        "after_overrides": [e.identifier for e in pdb_after.applied_overrides],
        "new_overrides": NEW_IDS,
        "points": points,
    }
    (OUT / "bl85_18ni300.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    lines = [
        "BL-85, волна 28-Д. 18Ni300 (состав 25-В), mc_fe_v2062_with_mobility, полный набор фаз, pdens=50",
        "«До» — снимок поправок волны 27 (12 записей); «после» — штатный файл волны 28-Д (21 запись).",
        "",
        f"{'T, °C':>6} {'ρ сплава до':>12} {'ρ сплава после':>14} {'Δ, кг/м³':>10} {'Δ, %':>7} "
        f"{'ρ LAVES до':>11} {'ρ LAVES после':>13} {'Δ LAVES':>9} {'LAVES масс.%':>12} {'покрытие, %':>11}",
    ]
    for p in points:
        lines.append(
            f"{p['T_C']:>6} {p['density_before_kg_m3']:>12.2f} {p['density_after_kg_m3']:>14.2f} "
            f"{p['delta_kg_m3']:>+10.2f} {p['delta_pct']:>+7.3f} "
            f"{p['laves_density_before_kg_m3']:>11.2f} {p['laves_density_after_kg_m3']:>13.2f} "
            f"{p['laves_delta_kg_m3']:>+9.2f} {p['laves_mass_pct']:>12.3f} "
            f"{p['coverage_mole_after']:>11.3f}")
    lines += ["", "Вклад одной новой записи поверх состояния волны 27 (плотность сплава/LAVES, кг/м³):"]
    for p in points:
        lines.append(f"  T={p['T_C']} °C (до {p['density_before_kg_m3']:.2f} / "
                     f"{p['laves_density_before_kg_m3']:.2f}):")
        for identifier in NEW_IDS:
            single = p["single_override_on_before"][identifier]
            lines.append(
                f"    {identifier:38} {single['alloy_density_kg_m3']:10.2f} / "
                f"{single['laves_density_kg_m3']:10.2f}  "
                f"Δ сплава {single['delta_alloy_vs_before_kg_m3']:+.2f} "
                f"({single['delta_pct_vs_before']:+.3f} %)")
    lines += ["", "Изменения плотностей фаз (до -> после):"]
    for p in points:
        lines.append(f"  T={p['T_C']} °C: {p['phase_density_changes']}")
    (OUT / "bl85_18ni300.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
