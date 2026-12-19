# -*- coding: utf-8 -*-
"""28-Б: свойства JMatPro 7 по равновесию на jm_*-базах — демонстрация.

Считает равновесие pycalphad на тех же демонстрационных составах, что и 28-А,
извлекает фазы и подрешёточные доли Y, затем строит отчёт блока «Свойства»
модулем ``app/thermogar_jmatpro_report.build_jmatpro_report``.  Это те же числа,
что блок покажет на экране (теплопроводность — PAR-база, вязкость/σ/K — только
жидкая фаза, прочерки с причинами, покрытие).

Составы (ат.%), как в 28-А:
    jm_al — Al–4Cu при 500 °C (773.15 K)
    jm_ni — Ni–15Al–10Cr при 700 °C (973.15 K)

Запуск (из корня рабочего дерева, PYTHONHASHSEED=0):

    python -B -X utf8 results/wave28_b/scripts/run_jmatpro_properties_demo.py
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
sys.path.insert(0, str(ROOT / "app"))
import thermogar_jmatpro_properties as jp  # noqa: E402
import thermogar_jmatpro_report as report  # noqa: E402

CASES = {
    "jm_al": {
        "balance": "AL",
        "composition_at": {"CU": 4.0},
        "temperature_k": 773.15,
    },
    "jm_ni": {
        "balance": "NI",
        "composition_at": {"AL": 15.0, "CR": 10.0},
        "temperature_k": 973.15,
    },
}
GRAIN_SIZE_UM = 10.0
P_DENS = 500


def log(message: str) -> None:
    print(f"[{time.strftime('%H:%M:%S')}] {message}", flush=True)


def run_case(key: str, spec: dict) -> dict:
    system = key.split("_", 1)[1].capitalize()
    tdb = ROOT / "databases" / "jmatpro" / f"{system}.tdb"
    t0 = time.perf_counter()
    dbf = Database(str(tdb))
    balance = spec["balance"]
    components = sorted(set(spec["composition_at"]) | {balance}) + ["VA"]
    mole = {element: value / 100.0 for element, value in spec["composition_at"].items()}
    mole[balance] = 1.0 - sum(mole.values())
    active = sorted(filter_phases(dbf, unpack_species(dbf, components)))
    temp_k = spec["temperature_k"]
    conditions = {v.N: 1.0, v.P: 101325.0, v.T: temp_k}
    for element, x in mole.items():
        if element != balance:
            conditions[v.X(element)] = x
    result = equilibrium(dbf, components, active, conditions, calc_opts={"pdens": P_DENS})
    gm = float(np.asarray(result.GM.values).ravel()[0])
    phases = jp.phases_from_pycalphad(dbf, result, components)
    block = report.build_jmatpro_report(phases, temp_k, grain_size_um=GRAIN_SIZE_UM)
    log(f"{key}: loaded {len(dbf.phases)} phases ({time.perf_counter()-t0:.2f}s) "
        f"T={temp_k} K GM={gm:.6f} J/mol phases={[p.phase for p in phases]}")
    return {
        "database_key": key,
        "tdb": f"databases/jmatpro/{system}.tdb",
        "balance": balance,
        "composition_at": dict(sorted(mole.items())),
        "temperature_k": temp_k,
        "temperature_c": temp_k - 273.15,
        "GM_J_per_mol": gm,
        "grain_size_um": GRAIN_SIZE_UM,
        "phases": [
            {
                "phase": p.phase,
                "phase_fraction": p.phase_fraction,
                "site_fractions": [dict(sorted(row.items())) for row in p.site_fractions],
            }
            for p in phases
        ],
        "report": block,
    }


def main() -> int:
    out_dir = ROOT / "results" / "wave28_b"
    out_dir.mkdir(parents=True, exist_ok=True)
    payload = {
        "cases": {key: run_case(key, spec) for key, spec in CASES.items()},
        "no_data_gate": {
            "ni": report.is_jmatpro_database("ni"),
            "al": report.is_jmatpro_database("al"),
            "fe": report.is_jmatpro_database("fe"),
            "jm_ni": report.is_jmatpro_database("jm_ni"),
            "jm_al": report.is_jmatpro_database("jm_al"),
        },
    }
    (out_dir / "jmatpro_properties_demo.json").write_text(
        json.dumps(payload, ensure_ascii=False, indent=2) + "\n", encoding="utf-8", newline="\n"
    )
    log(f"written {out_dir / 'jmatpro_properties_demo.json'}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
