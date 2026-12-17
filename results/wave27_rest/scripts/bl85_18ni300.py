#!/usr/bin/env python3
"""BL-85: 18Ni300 до/после поправки DP(LAVES_PHASE,FE:MO) по M_V JMatPro.

Равновесие 18Ni300 (тот же состав, что в 25-В и test_density_bl50.py),
mc_fe_v2062_with_mobility.thermogar.tdb (repair_database), полный набор фаз,
pdens=50. «До» — файл поправок без laves-femo-jmatpro-molar-volume, «после» —
штатный файл волны 27. Одно равновесие на T, свойства считаются дважды.

Запуск:
    PYTHONHASHSEED=0 python -B -X utf8 results/wave27_rest/scripts/bl85_18ni300.py
"""

from __future__ import annotations

import json
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "results/wave27_rest"
for entry in (ROOT / "app", ROOT / "tools"):
    if str(entry) not in sys.path:
        sys.path.insert(0, str(entry))

from pycalphad import Database, equilibrium, variables as v
from pycalphad.core.utils import filter_phases, unpack_species

import thermogar_database_repair as repair
import thermogar_physical as physical

PDB = ROOT / "databases/physical/original/physical_data_v103.pdb"
FE_TDB = ROOT / "databases/converted/fe/mc_fe_v2062_with_mobility.thermogar.tdb"
DEFAULT_OVERRIDES = ROOT / "databases/physical/overrides/physical_data_v103.overrides.json"
ENTRY_ID = "laves-femo-jmatpro-molar-volume"
MARKA = "18Ni300"
ELEMENTS = ["AL", "C", "CO", "FE", "MN", "MO", "NI", "SI", "TI"]
X = {"AL": 0.0021365435823375097, "C": 0.0007199427891761388,
     "CO": 0.08803793637650825, "FE": 0.6882791651415885,
     "MN": 0.0005246661594764159, "MO": 0.02974035265724042,
     "NI": 0.1817068560756253, "SI": 0.0010263168762440925,
     "TI": 0.007828220341803319}
TEMPERATURES_C = [25, 200, 400, 600]


def main() -> int:
    log = []

    def say(text: str) -> None:
        print(text, flush=True)
        log.append(text)

    # «До»: копия штатного файла без новой записи (временный файл вне репозитория).
    document = json.loads(DEFAULT_OVERRIDES.read_text(encoding="utf-8"))
    before_doc = {**document, "overrides": [
        e for e in document["overrides"] if e.get("id") != ENTRY_ID]}
    assert len(before_doc["overrides"]) == len(document["overrides"]) - 1
    tmp = Path(tempfile.mkdtemp(prefix="bl85_before_"))
    before_path = tmp / "physical_data_v103.overrides.before_bl85.json"
    before_path.write_text(json.dumps(before_doc, ensure_ascii=False, indent=2), encoding="utf-8")
    pdb_before = physical.PhysicalDensityDatabase(PDB, overrides=before_path)
    pdb_after = physical.PhysicalDensityDatabase(PDB)
    assert "laves-femo-jmatpro-molar-volume" not in [
        e.identifier for e in pdb_before.applied_overrides]
    assert "laves-femo-jmatpro-molar-volume" in [
        e.identifier for e in pdb_after.applied_overrides]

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
        row_before = before.phase_table.set_index("Фаза")
        row_after = after.phase_table.set_index("Фаза")
        laves_before = float(row_before.loc["LAVES_PHASE", "Плотность фазы, кг/м³"])
        laves_after = float(row_after.loc["LAVES_PHASE", "Плотность фазы, кг/м³"])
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
            "laves_mass_pct": float(row_after.loc["LAVES_PHASE", "Массовая доля, %"]),
            "laves_mole_pct": float(row_after.loc["LAVES_PHASE", "Мольная доля, %"]),
            "laves_density_before_kg_m3": laves_before,
            "laves_density_after_kg_m3": laves_after,
            "laves_delta_kg_m3": laves_after - laves_before,
            "laves_delta_pct": 100.0 * (laves_after / laves_before - 1.0),
            "laves_status_after": str(row_after.loc["LAVES_PHASE", "Статус данных"]),
            "quality_label_after": after.quality_label,
        }
        points.append(point)
        say(f"T={tc:>4} C: до {point['density_before_kg_m3']:.2f}, после {point['density_after_kg_m3']:.2f} "
            f"(Δ {point['delta_kg_m3']:+.2f} кг/м³, {point['delta_pct']:+.3f} %); "
            f"LAVES {laves_before:.2f} → {laves_after:.2f} (Δ {point['laves_delta_pct']:+.2f} %), "
            f"доля {point['laves_mass_pct']:.3f} масс.%; покрытие {point['coverage_mole_after']:.3f} %; "
            f"равновесие {eq_s:.1f} c")

    report = {
        "marka": MARKA, "alloy_X": X, "elements": ELEMENTS,
        "tdb": str(FE_TDB.relative_to(ROOT)),
        "pdens": 50, "temperatures_C": TEMPERATURES_C,
        "before_overrides": [e.identifier for e in pdb_before.applied_overrides],
        "after_overrides": [e.identifier for e in pdb_after.applied_overrides],
        "points": points,
    }
    (OUT / "bl85_18ni300.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8")
    lines = [
        "BL-85. 18Ni300 (состав 25-В/26-А), mc_fe_v2062_with_mobility, полный набор фаз, pdens=50",
        "«До» — файл поправок без laves-femo-jmatpro-molar-volume; «после» — штатный файл волны 27.",
        "",
        f"{'T, °C':>6} {'ρ сплава до':>12} {'ρ сплава после':>14} {'Δ, кг/м³':>10} {'Δ, %':>7} "
        f"{'ρ LAVES до':>11} {'ρ LAVES после':>13} {'LAVES масс.%':>12} {'покрытие, %':>11}",
    ]
    for p in points:
        lines.append(
            f"{p['T_C']:>6} {p['density_before_kg_m3']:>12.2f} {p['density_after_kg_m3']:>14.2f} "
            f"{p['delta_kg_m3']:>+10.2f} {p['delta_pct']:>+7.3f} {p['laves_density_before_kg_m3']:>11.2f} "
            f"{p['laves_density_after_kg_m3']:>13.2f} {p['laves_mass_pct']:>12.3f} "
            f"{p['coverage_mole_after']:>11.3f}")
    (OUT / "bl85_18ni300.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
