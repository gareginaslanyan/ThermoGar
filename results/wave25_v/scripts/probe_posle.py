"""Быстрая проба после внесения поправок: 316L и 18Ni300 при 25 °C.

Печатает покрытие, плотность сплава, статусы фаз и предупреждения.
"""

from __future__ import annotations

import json
import sys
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

PDB = ROOT / "databases/physical/original/physical_data_v103.pdb"
FE_TDB = ROOT / "databases/converted/fe/mc_fe_v2062_with_mobility.thermogar.tdb"
BEFORE = ROOT / "results/wave25_v/overrides_before.json"

ALLOYS = {
    "316L": (["C", "CR", "FE", "MO", "N", "NI"],
             {"C": 0.0006991009416078069, "CR": 0.19378955480386265,
              "FE": 0.6546711207381514, "MO": 0.015314828000927457,
              "N": 0.001998263108838764, "NI": 0.13352713240661201}),
    "18Ni300": (["AL", "C", "CO", "FE", "MN", "MO", "NI", "SI", "TI"],
                {"AL": 0.0021365435823375097, "C": 0.0007199427891761388,
                 "CO": 0.08803793637650825, "FE": 0.6882791651415885,
                 "MN": 0.0005246661594764159, "MO": 0.02974035265724042,
                 "NI": 0.1817068560756253, "SI": 0.0010263168762440925,
                 "TI": 0.007828220341803319}),
}


def main() -> int:
    database = Database(str(FE_TDB))
    repair.repair_database(database, database_label=FE_TDB.name)
    before = physical.PhysicalDensityDatabase(PDB, overrides=BEFORE)
    after = physical.PhysicalDensityDatabase(PDB)
    out = {}
    for marka, (elements, x) in ALLOYS.items():
        components = list(elements) + ["VA"]
        phases = sorted(filter_phases(database, unpack_species(database, components)))
        phases, _ = repair.drop_broken_order_disorder(database, components, phases)
        conditions = {v.N: 1.0, v.P: 101325.0, v.T: 298.15}
        conditions.update({v.X(el): val for el, val in x.items() if el != "FE"})
        eq = equilibrium(database, components, phases, conditions,
                         calc_opts={"pdens": 50})
        block = {}
        for state, pdb in (("before", before), ("after", after)):
            result = physical.calculate_physical_properties(
                database, eq, list(elements), 298.15, pdb)
            block[state] = {
                "coverage_mole_pct": result.mole_coverage_pct,
                "coverage_mass_pct": result.mass_coverage_pct,
                "density_kg_m3": result.alloy_density_kg_m3,
                "quality": result.quality_label,
                "missing": result.missing_table["Фаза"].tolist()
                if not result.missing_table.empty else [],
                "statuses": dict(zip(result.phase_table["Фаза"],
                                     result.phase_table["Статус данных"])),
                "warnings": result.warnings,
            }
        print("=" * 90)
        print(marka)
        for state in ("before", "after"):
            b = block[state]
            print(f"  {state}: покрытие {b['coverage_mole_pct']:.3f} мол.% / "
                  f"{b['coverage_mass_pct']:.3f} масс.%, ρ = {b['density_kg_m3']}, "
                  f"качество: {b['quality']}")
            print("    статусы:", b["statuses"])
            if b["missing"]:
                print("    без модели:", b["missing"])
        for note in block["after"]["warnings"]:
            print("    предупреждение:", note[:200])
        out[marka] = block
    (ROOT / "results/wave25_v/probe_posle.json").write_text(
        json.dumps(out, ensure_ascii=False, indent=1, default=str), "utf-8")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
