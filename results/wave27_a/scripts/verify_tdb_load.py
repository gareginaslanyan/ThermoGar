"""Load every wave27-A HSER->TDB file in pycalphad and compare with HSER JSON.

Run from the worktree root:
    python -B -X utf8 results/wave27_a/scripts/verify_tdb_load.py
Writes results/wave27_a/tdb_load.json and prints one line per system.
"""
from __future__ import annotations

import json
import os
import sys
import time
import warnings
from pathlib import Path

import psutil
from pycalphad import Database

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools"))
from hser_to_tdb import SYSTEMS  # noqa: E402

HSER_DIR = Path(os.environ.get(
    "THERMOGAR_JMAPPRO_HSER_DIR", r"D:\Pets\JMatPro Reverse\extract\json\hser"
))
OUT_DIR = ROOT / "databases" / "jmatpro"
RESULT = ROOT / "results" / "wave27_a" / "tdb_load.json"


def species_names(species_set):
    return {sp.name for sp in species_set}


def check_system(system: str, manifest: dict) -> dict:
    hser = json.loads((HSER_DIR / f"{system}.json").read_text("utf-8"))
    # Build the same de-duplicated mapping from the manifest.
    mapping = {p["hser"]: p["tdb"] for p in manifest["systems"][system]["phase_names"]}
    proc = psutil.Process()
    rss_before = proc.memory_info().rss
    t0 = time.perf_counter()
    c0 = time.process_time()
    with warnings.catch_warnings(record=True) as caught:
        warnings.simplefilter("always")
        dbf = Database(str(OUT_DIR / f"{system}.tdb"))
    wall = time.perf_counter() - t0
    cpu = time.process_time() - c0
    rss_after = proc.memory_info().rss
    rec = {
        "system": system,
        "loaded": True,
        "wall_s": round(wall, 3),
        "cpu_s": round(cpu, 3),
        "rss_before_mb": round(rss_before / 2**20, 1),
        "rss_after_mb": round(rss_after / 2**20, 1),
        "warnings": [str(w.message) for w in caught],
        "elements_tdb": sorted(dbf.elements),
        "phases_tdb": len(dbf.phases),
        "parameters_tdb": len(dbf._parameters),
        "species_tdb": len(dbf.species),
        "elements_hser": hser["header"]["elements"],
        "phases_hser": len(hser["phases"]),
        "checks": {},
    }
    checks = rec["checks"]
    checks["elements_match_excl_VA"] = (
        set(dbf.elements) - {"VA"} == {e.upper() for e in hser["header"]["elements"]}
    )
    checks["phase_count_match"] = len(dbf.phases) == len(hser["phases"])
    checks["parameter_count_match_manifest"] = (
        len(dbf._parameters) == manifest["systems"][system]["stats"]["emitted_total"]
    )
    missing = []
    mismatched = []
    for ph in hser["phases"]:
        tname = mapping[ph["name"]]
        if tname not in dbf.phases:
            missing.append(tname)
            continue
        p = dbf.phases[tname]
        exp_ratios = tuple(float(sl["stoich"]) for sl in ph["sublattices"])
        got_ratios = tuple(float(x) for x in p.sublattices)
        exp_cons = tuple(
            frozenset(c["name"].rstrip("%").upper() for c in sl["constituents"])
            for sl in ph["sublattices"]
        )
        got_cons = tuple(frozenset(species_names(x)) for x in p.constituents)
        if exp_ratios != got_ratios or exp_cons != got_cons:
            mismatched.append((tname, exp_ratios, got_ratios,
                               [sorted(x) for x in exp_cons],
                               [sorted(x) for x in got_cons]))
        # Magnetic model hints must agree with the HSER c/d pair.
        c, d = ph["header"].get("c", 0), ph["header"].get("d", 0)
        hints = p.model_hints
        if c or d:
            if (hints.get("ihj_magnetic_afm_factor") != float(d) or
                    abs(hints.get("ihj_magnetic_structure_factor", -1) - c / 1000.0) > 1e-12):
                mismatched.append((tname, "magnetic_hints", hints, c, d))
        else:
            if "ihj_magnetic_structure_factor" in hints or "ihj_magnetic_afm_factor" in hints:
                mismatched.append((tname, "unexpected_magnetic_hints", hints))
    checks["missing_phases"] = missing
    checks["phase_structure_or_hints_mismatches"] = mismatched
    checks["all_constituents_ratios_hints_match"] = not missing and not mismatched
    rec["ok"] = bool(
        checks["elements_match_excl_VA"]
        and checks["phase_count_match"]
        and checks["parameter_count_match_manifest"]
        and checks["all_constituents_ratios_hints_match"]
    )
    return rec


def main() -> int:
    manifest = json.loads((OUT_DIR / "_manifest.json").read_text("utf-8"))
    results = []
    all_ok = True
    for system in SYSTEMS:
        try:
            rec = check_system(system, manifest)
        except Exception as exc:  # report, do not hide
            rec = {"system": system, "loaded": False, "ok": False,
                   "error": f"{type(exc).__name__}: {exc}"}
        results.append(rec)
        all_ok = all_ok and rec.get("ok", False)
        if rec.get("loaded"):
            print(f"{system:6s} ok={rec['ok']} phases={rec['phases_tdb']:2d} "
                  f"elements={len(rec['elements_tdb']):2d} (incl VA) params={rec['parameters_tdb']:5d} "
                  f"wall={rec['wall_s']:.2f}s cpu={rec['cpu_s']:.2f}s "
                  f"rss={rec['rss_after_mb']:.0f}MB warnings={len(rec['warnings'])}")
        else:
            print(f"{system:6s} FAILED {rec['error']}")
        sys.stdout.flush()
    payload = {
        "pycalphad_version": __import__("pycalphad").__version__,
        "pythonhashseed": os.environ.get("PYTHONHASHSEED"),
        "all_ok": all_ok,
        "results": results,
    }
    RESULT.write_text(json.dumps(payload, ensure_ascii=False, indent=2) + "\n", "utf-8")
    print("all_ok=", all_ok, "->", RESULT)
    return 0 if all_ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
