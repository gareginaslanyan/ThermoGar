#!/usr/bin/env python3
"""Черновой зонд: трассерная D kawin при чистом хосте (не итоговый расчёт)."""
from __future__ import annotations

import json
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "app"))
sys.path.insert(0, str(ROOT / "tools"))

import numpy as np
from pycalphad import Database

import thermogar_database_repair as repair

DBS = {
    "fe": "databases/converted/fe/mc_fe_v2062_with_mobility.thermogar.tdb",
    "ni": "databases/converted/mc_ni_v2036_with_mobility.garcalc.tdb",
    "al": "databases/converted/al/mc_al_v2037_with_mobility.thermogar.tdb",
}


def main() -> int:
    which = sys.argv[1] if len(sys.argv) > 1 else "fe"
    phase = sys.argv[2] if len(sys.argv) > 2 else "BCC_A2"
    host = sys.argv[3] if len(sys.argv) > 3 else "FE"
    others = sys.argv[4].split(",") if len(sys.argv) > 4 else ["CR", "MO", "NI"]
    T = float(sys.argv[5]) if len(sys.argv) > 5 else 1073.15
    t0 = time.time()
    db = Database(str(ROOT / DBS[which]))
    rep = repair.repair_database(db, database_label=which)
    print("repair", rep, "time", time.time() - t0)
    from kawin.thermo import GeneralThermodynamics

    elements = [host] + [e for e in others if e != host]
    therm = GeneralThermodynamics(db, elements, [phase])
    x = [1.0e-6] * (len(elements) - 1)
    values = np.atleast_1d(therm.getTracerDiffusivity(x, T, phase=phase))
    print("elements", elements, "T", T, "x", x)
    for e, v in zip(elements, values):
        print(f"  {e}: {float(v):.4e} m2/s")
    print("time", time.time() - t0)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
