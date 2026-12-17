"""316L equilibria on the converted JMatPro HSER Fe TDB (pycalphad).

Composition from the wave task, mass %:
    Fe balance, Cr 17.3, Ni 13.1, Mo 2.66, Mn 1.74, Si 0.73, C 0.023

Uses the application's standard grid pdens=500 and PYTHONHASHSEED=0 (set by the
caller).  Logs stage timings, CPU and peak RSS.  Writes one JSON per T plus a
combined summary.

Phase set: the 19 active phases that are the first (canonical) occurrence of
each mapped CALPHAD phase, without FE4N.  Including FE4N (or the seven
duplicate-name phases) makes pycalphad 0.11.2's hyperplane iteration return NaN
at pdens >= 100 (the database itself loads and all its phase grids are
finite); this is a pycalphad minimiser limitation, recorded in the report.
"""
from __future__ import annotations

import argparse
import json
import os
import threading
import time
from pathlib import Path

import numpy as np
import psutil
from pycalphad import Database, equilibrium, variables as v
from pycalphad.core.utils import filter_phases, unpack_species

ROOT = Path(__file__).resolve().parents[3]
TDB = ROOT / "databases" / "jmatpro" / "Fe.tdb"
MANIFEST = ROOT / "databases" / "jmatpro" / "_manifest.json"
WT_PERCENT = {
    "CR": 17.3,
    "NI": 13.1,
    "MO": 2.66,
    "MN": 1.74,
    "SI": 0.73,
    "C": 0.023,
    "FE": 100.0 - (17.3 + 13.1 + 2.66 + 1.74 + 0.73 + 0.023),
}
EXCLUDED_PHASES = {
    "FE4N": "pycalphad 0.11.2 hyperplane returns NaN at pdens>=100 when FE4N is included",
}


def log(message: str) -> None:
    print(f"[{time.strftime('%H:%M:%S')}] {message}", flush=True)


def mass_to_mole(wt: dict[str, float], db: Database) -> dict[str, float]:
    moles = {}
    for el, w in wt.items():
        mass = float(db.refstates[el]["mass"])
        if mass <= 0:
            raise ValueError(f"no atomic mass for {el}")
        moles[el] = w / mass
    total = sum(moles.values())
    return {el: n / total for el, n in sorted(moles.items())}


class MemoryMonitor(threading.Thread):
    def __init__(self, interval: float = 1.0):
        super().__init__(daemon=True)
        self.interval = interval
        self.stop_event = threading.Event()
        self.peak_rss = 0
        self.peak_vms = 0

    def run(self) -> None:
        proc = psutil.Process()
        while not self.stop_event.is_set():
            try:
                info = proc.memory_info()
                self.peak_rss = max(self.peak_rss, info.rss)
                self.peak_vms = max(self.peak_vms, info.vms)
            except Exception:
                pass
            self.stop_event.wait(self.interval)

    def stop(self) -> None:
        self.stop_event.set()
        self.join(timeout=5)


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--temperatures-k", nargs="+", type=float,
                    default=[1373.15, 1173.15, 1073.15])
    ap.add_argument("--pdens", type=int, default=500)
    ap.add_argument("--out-dir", type=Path, default=ROOT / "results" / "wave27_a")
    args = ap.parse_args()
    out_dir = args.out_dir
    out_dir.mkdir(parents=True, exist_ok=True)
    manifest = json.loads(MANIFEST.read_text("utf-8"))
    log(f"start T={args.temperatures_k} K pdens={args.pdens} "
        f"PYTHONHASHSEED={os.environ.get('PYTHONHASHSEED')} pycalphad={__import__('pycalphad').__version__}")
    monitor = MemoryMonitor()
    monitor.start()
    t0 = time.perf_counter()
    c0 = time.process_time()
    dbf = Database(str(TDB))
    t_load = time.perf_counter()
    log(f"Database loaded: wall={t_load-t0:.2f}s cpu={time.process_time()-c0:.2f}s "
        f"phases={len(dbf.phases)} params={len(dbf._parameters)}")
    components = sorted(WT_PERCENT) + ["VA"]
    mole = mass_to_mole(WT_PERCENT, dbf)
    log("mole fractions: " + json.dumps(mole, ensure_ascii=False))
    all_active = sorted(filter_phases(dbf, unpack_species(dbf, components)))
    collision_names = {r["tdb"] for r in manifest["systems"]["Fe"]["phase_names"]
                       if r["collision"]}
    not_canonical = sorted(set(all_active) & collision_names)
    phases = [p for p in all_active if p not in collision_names and p not in EXCLUDED_PHASES]
    log(f"all active phases ({len(all_active)}): {', '.join(all_active)}")
    log(f"excluded duplicate-name phases ({len(not_canonical)}): {', '.join(not_canonical)}")
    log(f"excluded for pycalphad minimizer: {EXCLUDED_PHASES}")
    log(f"calculation phases ({len(phases)}): {', '.join(phases)}")
    summary = []
    overall_error = None
    for temp_k in args.temperatures_k:
        conditions = {v.N: 1.0, v.P: 101325.0, v.T: temp_k}
        for el, x in mole.items():
            if el != "FE":
                conditions[v.X(el)] = x
        te0 = time.perf_counter()
        ce0 = time.process_time()
        result = None
        error = None
        try:
            result = equilibrium(dbf, components, phases, conditions,
                                 calc_opts={"pdens": args.pdens})
        except Exception as exc:
            error = f"{type(exc).__name__}: {exc}"
            import traceback
            traceback.print_exc()
        wall = time.perf_counter() - te0
        cpu = time.process_time() - ce0
        payload = {
            "system": "Fe",
            "tdb": str(TDB.relative_to(ROOT)).replace("\\", "/"),
            "temperature_k": temp_k,
            "temperature_c": temp_k - 273.15,
            "pressure_pa": 101325.0,
            "pdens": args.pdens,
            "pythonhashseed": os.environ.get("PYTHONHASHSEED"),
            "pycalphad_version": __import__("pycalphad").__version__,
            "input_mass_percent": WT_PERCENT,
            "mole_fractions": mole,
            "components": components,
            "all_active_phases": all_active,
            "excluded_duplicate_name_phases": not_canonical,
            "excluded_for_minimizer": EXCLUDED_PHASES,
            "calculation_phases": phases,
            "database_phases": len(dbf.phases),
            "database_parameters": len(dbf._parameters),
            "timing": {
                "load_wall_s": t_load - t0,
                "equilibrium_wall_s": wall,
                "equilibrium_cpu_s": cpu,
                "peak_rss_mb_so_far": monitor.peak_rss / 2**20,
                "peak_vms_mb_so_far": monitor.peak_vms / 2**20,
            },
            "error": error,
        }
        if result is not None:
            names = np.asarray(result.Phase.values, dtype=str).ravel()
            amounts = np.asarray(result.NP.values, dtype=float).ravel()
            rows = [{"phase": str(name), "NP": float(amount)}
                    for name, amount in zip(names, amounts)
                    if name and np.isfinite(amount) and amount > 1e-12]
            rows.sort(key=lambda r: -r["NP"])
            gm = float(np.asarray(result.GM.values).ravel()[0])
            payload["GM_J_per_mol"] = gm
            payload["phases"] = rows
            payload["phase_fractions_sum"] = sum(r["NP"] for r in rows)
            log(f"T={temp_k} K ({temp_k-273.15:g} C) wall={wall:.2f}s cpu={cpu:.2f}s "
                f"GM={gm:.6f} J/mol phases={json.dumps(rows, ensure_ascii=False)}")
            summary.append({"temperature_k": temp_k, "temperature_c": temp_k - 273.15,
                            "GM_J_per_mol": gm, "phases": rows, "ok": bool(rows)})
            if not rows:
                overall_error = overall_error or f"T={temp_k}: empty equilibrium"
        else:
            overall_error = overall_error or f"T={temp_k}: {error}"
            summary.append({"temperature_k": temp_k, "temperature_c": temp_k - 273.15,
                            "ok": False, "error": error})
        out_path = out_dir / f"equilibrium_316L_{temp_k:g}K.json"
        out_path.write_text(json.dumps(payload, ensure_ascii=False, indent=2) + "\n", "utf-8")
        log(f"written {out_path}")
    monitor.stop()
    log(f"all done total_wall={time.perf_counter()-t0:.2f}s total_cpu={time.process_time()-c0:.2f}s "
        f"peak_rss={monitor.peak_rss/2**20:.1f}MB error={overall_error}")
    (out_dir / "equilibrium_316L_summary.json").write_text(
        json.dumps({"summary": summary, "error": overall_error,
                    "peak_rss_mb": monitor.peak_rss / 2**20}, ensure_ascii=False, indent=2) + "\n",
        "utf-8")
    return 0 if overall_error is None else 1


if __name__ == "__main__":
    raise SystemExit(main())
