"""Шаг 1 (проба): что именно не покрыто у 316L и 18Ni300 — по фазам.

Печатает для контрольной точки таблицу фаз: мольная доля, состав,
статус модели плотности и, для LAVES_PHASE и BCC_DISL, подрешёточные доли,
чтобы видеть, какие эндмемберы и с каким весом просит равновесие.

Запуск:
    python -B -X utf8 results/wave25_v/scripts/probe_laves.py
"""

from __future__ import annotations

import copy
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

FE_TDB = ROOT / "databases/converted/fe/mc_fe_v2062_with_mobility.thermogar.tdb"
PDB = ROOT / "databases/physical/original/physical_data_v103.pdb"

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


def main() -> int:
    database = Database(str(FE_TDB))
    repair.repair_database(database, database_label=FE_TDB.name)
    physical_db = physical.PhysicalDensityDatabase(PDB)
    temperature_k = 298.15
    out = {}
    for marka, spec in ALLOYS.items():
        components = list(spec["elements"]) + ["VA"]
        phases = sorted(filter_phases(database, unpack_species(database, components)))
        phases, removed = repair.drop_broken_order_disorder(database, components, phases)
        conditions = {v.N: 1.0, v.P: 101325.0, v.T: temperature_k}
        conditions.update({
            v.X(element): value
            for element, value in spec["X"].items() if element != spec["balance"]
        })
        eq = equilibrium(database, components, phases, conditions,
                         calc_opts={"pdens": 50})
        result = physical.calculate_physical_properties(
            database, eq, list(spec["elements"]), temperature_k, physical_db
        )
        print("=" * 100)
        print(marka, "T =", temperature_k, "покрытие моль =",
              round(result.mole_coverage_pct, 3), "масс =",
              round(result.mass_coverage_pct, 3))
        print("качества:", result.quality_label)
        print("снято детектором:", removed)
        print("предупреждения:")
        for note in result.warnings:
            print("   -", note)
        print(result.phase_table[[
            "Фаза", "Мольная доля, %", "Массовая доля, %",
            "Плотность фазы, кг/м³", "Модель плотности", "Статус данных",
            "Диагностика"]].to_string(max_colwidth=70))

        # Подрешёточные доли интересующих фаз.
        phase_names = np.asarray(eq.Phase.values, dtype=str).ravel()
        amounts = np.asarray(eq.NP.values, dtype=float).ravel()
        y_values = np.asarray(eq.Y.values, dtype=float)
        y_rows = y_values.reshape((-1, y_values.shape[-1]))
        rows = []
        for index, (name, amount) in enumerate(zip(phase_names, amounts)):
            if name not in ("LAVES_PHASE", "BCC_DISL", "SIGMA") or amount <= 1e-10:
                continue
            sites = physical._site_fractions_from_equilibrium(
                database, list(spec["elements"]) + ["VA"], name, y_rows[index]
            )
            rows.append({
                "phase": name,
                "mole_pct": 100.0 * float(amount),
                "site_fractions": [
                    {key: round(value, 6) for key, value in sorted(site.items())
                     if value > 1e-8}
                    for site in sites
                ],
            })
        for row in rows:
            print(row["phase"], "мол.% =", round(row["mole_pct"], 3))
            for i, site in enumerate(row["site_fractions"]):
                print("   подрешётка", i, site)
        out[marka] = {
            "mole_coverage_pct": result.mole_coverage_pct,
            "mass_coverage_pct": result.mass_coverage_pct,
            "quality": result.quality_label,
            "alloy_density_kg_m3": result.alloy_density_kg_m3,
            "phases": result.phase_table.to_dict(orient="records"),
            "missing": result.missing_table.to_dict(orient="records")
            if not result.missing_table.empty else [],
            "warnings": result.warnings,
            "special": rows,
            "phases_in_calc": list(phases),
        }
    (ROOT / "results/wave25_v/probe_laves.json").write_text(
        json.dumps(out, ensure_ascii=False, indent=1, default=str), "utf-8"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
