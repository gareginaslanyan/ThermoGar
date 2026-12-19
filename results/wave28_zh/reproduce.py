"""Minimal reproduction of the FE4N / pycalphad pdens>=100 failure.

Loads databases/jmatpro/Fe.tdb once and, for the 316L composition used in
wave 27-A, runs equilibrium:

  * all 27 active phases at pdens = 60 / 100 / 200 / 500;
  * the 19 canonical phases without FE4N at pdens = 500;
  * the minimal pair [FCC_A1, FE4N] and the single phase [FCC_A1] at pdens = 500;
  * calculate() on FE4N at pdens = 500 to show the GM grid itself is finite.

Prints one compact line per run and exits 0 so the caller can grep for
``GM=nan``.  Run with PYTHONHASHSEED=0.
"""
from __future__ import annotations
import json
import sys
import time
import warnings
from pathlib import Path

import numpy as np
from pycalphad import Database, calculate, equilibrium, variables as v
from pycalphad.core.utils import filter_phases, unpack_species

ROOT = Path(__file__).resolve().parents[2]
TDB = ROOT / "databases" / "jmatpro" / "Fe.tdb"
MANIFEST = ROOT / "databases" / "jmatpro" / "_manifest.json"

WT_PERCENT = {
    "CR": 17.3, "NI": 13.1, "MO": 2.66, "MN": 1.74, "SI": 0.73, "C": 0.023,
    "FE": 100.0 - (17.3 + 13.1 + 2.66 + 1.74 + 0.73 + 0.023),
}


def log(msg: str) -> None:
    print(f"[{time.strftime('%H:%M:%S')}] {msg}", flush=True)


def main() -> int:
    log("loading TDB")
    t0 = time.time()
    dbf = Database(str(TDB))
    log(f"loaded {time.time()-t0:.1f}s phases={len(dbf.phases)} "
        f"params={len(dbf._parameters)} pycalphad={__import__('pycalphad').__version__}")

    moles = {el: w / float(dbf.refstates[el]["mass"]) for el, w in WT_PERCENT.items()}
    tot = sum(moles.values())
    mole = {e: n / tot for e, n in sorted(moles.items())}
    components = sorted(WT_PERCENT) + ["VA"]
    all_active = sorted(filter_phases(dbf, unpack_species(dbf, components)))

    manifest = json.loads((MANIFEST).read_text("utf-8")) if MANIFEST.exists() else None
    collision_names = {r["tdb"] for r in manifest["systems"]["Fe"]["phase_names"]
                       if r["collision"]} if manifest else set()
    canonical = [p for p in all_active if p not in collision_names]
    no_fe4n = [p for p in canonical if p != "FE4N"]

    T = 1373.15
    conds = {v.N: 1.0, v.P: 101325.0, v.T: T}
    for el, x in mole.items():
        if el != "FE":
            conds[v.X(el)] = x

    def run(tag: str, phases: list[str], pdens: int) -> None:
        st = time.time()
        with warnings.catch_warnings(record=True) as w:
            warnings.simplefilter("always")
            res = equilibrium(dbf, components, phases, conds,
                              calc_opts={"pdens": pdens})
        gm = float(np.asarray(res.GM.values, dtype=float).ravel()[0])
        names = np.asarray(res.Phase.values, dtype=str).ravel()
        amounts = np.asarray(res.NP.values, dtype=float).ravel()
        present = [(str(n), float(a)) for n, a in zip(names, amounts)
                   if n and np.isfinite(a) and a > 1e-12]
        log(f"{tag:28s} pdens={pdens:4d} nph={len(phases):2d} t={time.time()-st:5.1f}s "
            f"GM={gm!r} present={present} warn={len(w)}")

    log(f"all_active({len(all_active)}): {', '.join(all_active)}")
    log(f"canonical({len(canonical)}): {', '.join(canonical)}")
    log(f"canonical_without_FE4N({len(no_fe4n)}): {', '.join(no_fe4n)}")

    for pdens in (60, 100, 200, 500):
        run("all_27_phases", all_active, pdens)
    run("canonical_no_FE4N", no_fe4n, 500)
    run("pair_FCC_A1_FE4N", ["FCC_A1", "FE4N"], 500)
    run("single_FCC_A1", ["FCC_A1"], 500)
    run("single_FE4N", ["FE4N"], 500)

    # calculate() grid finiteness for FE4N at pdens=500.
    with warnings.catch_warnings(record=True) as w:
        warnings.simplefilter("always")
        c = calculate(dbf, components, "FE4N", T=T, P=101325.0, N=1.0,
                      pdens=500, output="GM")
    vals = np.asarray(c.GM.values, dtype=float).ravel()
    fin = np.isfinite(vals).sum()
    log(f"calculate FE4N pdens=500 n={vals.size} finite={fin} "
        f"nan={vals.size - fin} warn={len(w)}")

    log("done")
    return 0


if __name__ == "__main__":
    sys.exit(main())
