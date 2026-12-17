"""Check finite GM samples for every active Fe phase at pdens=500."""
from __future__ import annotations
import time, warnings, traceback
from pathlib import Path
import numpy as np
from pycalphad import Database, calculate, variables as v
from pycalphad.core.utils import filter_phases, unpack_species

ROOT = Path(__file__).resolve().parents[3]
dbf = Database(str(ROOT / "databases/jmatpro/Fe.tdb"))
comps = ["C", "CR", "FE", "MN", "MO", "NI", "SI", "VA"]
phases = sorted(filter_phases(dbf, unpack_species(dbf, comps)))
T = 1373.15
for phase in phases:
    try:
        st = time.time()
        with warnings.catch_warnings(record=True) as w:
            warnings.simplefilter("always")
            c = calculate(dbf, comps, phase, T=T, P=101325.0, N=1.0, pdens=500, output="GM")
        vals = np.asarray(c.GM.values, dtype=float).ravel()
        fin = vals[np.isfinite(vals)]
        print(f"{phase:26s} n={vals.size:5d} finite={fin.size:5d} "
              f"min={fin.min() if fin.size else None} max={fin.max() if fin.size else None} "
              f"t={time.time()-st:.1f}s warn={[str(x.message)[:120] for x in w[:2]]}", flush=True)
    except Exception as exc:
        print(f"{phase:26s} ERROR {type(exc).__name__}: {exc}", flush=True)
        traceback.print_exc()
