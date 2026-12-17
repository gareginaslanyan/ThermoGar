# -*- coding: utf-8 -*-
"""316L: равновесие на databases/jmatpro/Fe.tdb + свойства волны 27-Б.

Состав (масс.%), как в волне 27-А:
    Fe баланс, Cr 17.3, Ni 13.1, Mo 2.66, Mn 1.74, Si 0.73, C 0.023

Считает равновесие pycalphad (pdens=500, 19 фаз без FE4N — ограничение
pycalphad 0.11.2, см. отчёт 27-А §5.2), извлекает подрешёточные доли Y
и считает свойства модулем app/thermogar_jmatpro_properties.py.

Запуск (из корня рабочего дерева, PYTHONHASHSEED=0):
    python -B -X utf8 results/wave27_b/scripts/run_equilibrium_properties_316l.py
"""
from __future__ import annotations

import argparse
import json
import os
import sys
import threading
import time
from pathlib import Path

import numpy as np
import psutil
from pycalphad import Database, equilibrium, variables as v
from pycalphad.core.utils import filter_phases, unpack_species

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "app"))
import thermogar_jmatpro_properties as jp  # noqa: E402

TDB = ROOT / "databases" / "jmatpro" / "Fe.tdb"
MANIFEST = ROOT / "databases" / "jmatpro" / "_manifest.json"
WT_PERCENT = {
    "CR": 17.3, "NI": 13.1, "MO": 2.66, "MN": 1.74, "SI": 0.73, "C": 0.023,
    "FE": 100.0 - (17.3 + 13.1 + 2.66 + 1.74 + 0.73 + 0.023),
}
EXCLUDED_PHASES = {"FE4N"}


def log(message: str) -> None:
    print(f"[{time.strftime('%H:%M:%S')}] {message}", flush=True)


def mass_to_mole(wt: dict[str, float], db: Database) -> dict[str, float]:
    moles = {}
    for el, w in wt.items():
        mass = float(db.refstates[el]["mass"])
        moles[el] = w / mass
    total = sum(moles.values())
    return {el: n / total for el, n in sorted(moles.items())}


class MemoryMonitor(threading.Thread):
    def __init__(self, interval: float = 0.5):
        super().__init__(daemon=True)
        self.interval = interval
        self.stop_event = threading.Event()
        self.peak_rss = 0

    def run(self) -> None:
        proc = psutil.Process()
        while not self.stop_event.is_set():
            try:
                self.peak_rss = max(self.peak_rss, proc.memory_info().rss)
            except Exception:
                pass
            self.stop_event.wait(self.interval)

    def stop(self) -> None:
        self.stop_event.set()
        self.join(timeout=5)


def phases_to_json(phases):
    out = []
    for phase in phases:
        out.append({
            "phase": phase.phase,
            "phase_fraction": phase.phase_fraction,
            "site_fractions": [dict(sorted(row.items())) for row in phase.site_fractions],
        })
    return out


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--temperatures-k", nargs="+", type=float, default=[1373.15, 1173.15])
    ap.add_argument("--pdens", type=int, default=500)
    ap.add_argument("--out", type=Path, default=ROOT / "results" / "wave27_b" / "equilibrium_316l_properties.json")
    args = ap.parse_args()
    log(f"start T={args.temperatures_k} pdens={args.pdens} PYTHONHASHSEED={os.environ.get('PYTHONHASHSEED')}")
    monitor = MemoryMonitor()
    monitor.start()
    t0 = time.perf_counter()
    c0 = time.process_time()
    dbf = Database(str(TDB))
    t_load = time.perf_counter()
    log(f"Database loaded wall={t_load - t0:.2f}s cpu={time.process_time() - c0:.2f}s "
        f"phases={len(dbf.phases)} params={len(dbf._parameters)}")
    components = sorted(WT_PERCENT) + ["VA"]
    mole = mass_to_mole(WT_PERCENT, dbf)
    log("mole fractions " + json.dumps(mole))
    manifest = json.loads(MANIFEST.read_text("utf-8"))
    collision_names = {r["tdb"] for r in manifest["systems"]["Fe"]["phase_names"] if r["collision"]}
    all_active = sorted(filter_phases(dbf, unpack_species(dbf, components)))
    calc_phases = [p for p in all_active if p not in collision_names and p not in EXCLUDED_PHASES]
    log(f"all active {len(all_active)}, calculation phases {len(calc_phases)}: {', '.join(calc_phases)}")
    payload = {
        "composition_wt_percent": WT_PERCENT,
        "composition_mole_fractions": mole,
        "tdb": str(TDB.relative_to(ROOT)).replace("\\", "/"),
        "pdens": args.pdens,
        "pycalphad_version": __import__("pycalphad").__version__,
        "pythonhashseed": os.environ.get("PYTHONHASHSEED"),
        "calculation_phases": calc_phases,
        "points": [],
    }
    error = None
    for temp_k in args.temperatures_k:
        conditions = {v.N: 1.0, v.P: 101325.0, v.T: temp_k}
        for el, x in mole.items():
            if el != "FE":
                conditions[v.X(el)] = x
        te0 = time.perf_counter()
        ce0 = time.process_time()
        try:
            result = equilibrium(dbf, components, calc_phases, conditions,
                                 calc_opts={"pdens": args.pdens})
            wall = time.perf_counter() - te0
            cpu = time.process_time() - ce0
            gm = float(np.asarray(result.GM.values).ravel()[0])
            phases = jp.phases_from_pycalphad(dbf, result, components)
            props = jp.calculate_equilibrium_properties(phases, temp_k)
            props_excess = jp.calculate_equilibrium_properties(
                phases, temp_k, properties=["thermal_conductivity"], thermal_excess=True)
            phase_rows = []
            excess_by_phase = {row.phase: row.properties["thermal_conductivity"]
                               for row in props_excess.phases}
            for row in props.phases:
                phase_rows.append({
                    "phase": row.phase,
                    "phase_fraction": row.phase_fraction,
                    "properties": {
                        name: {
                            "value": value.value, "unit": value.unit,
                            "coverage": value.coverage, "note": value.note,
                            "components": dict(value.components),
                        }
                        for name, value in row.properties.items()
                    },
                    "thermal_conductivity_with_excess": excess_by_phase[row.phase].value,
                })
            alloy_rows = {
                name: {
                    "value": value.value, "unit": value.unit,
                    "covered_fraction": value.covered_fraction,
                    "missing_phases": list(value.missing_phases), "note": value.note,
                }
                for name, value in props.alloy.items()
            }
            point = {
                "temperature_k": temp_k, "temperature_c": temp_k - 273.15,
                "GM_J_per_mol": gm, "wall_s": wall, "cpu_s": cpu,
                "phases": phases_to_json(phases),
                "phase_properties": phase_rows,
                "alloy_properties": alloy_rows,
                "alloy_thermal_conductivity_with_excess": props_excess.alloy[
                    "thermal_conductivity"].value,
                "ok": True,
            }
            log(f"T={temp_k} K wall={wall:.2f}s cpu={cpu:.2f}s GM={gm:.6f}")
            for row in phase_rows:
                log("  phase " + json.dumps({"phase": row["phase"], "NP": row["phase_fraction"],
                                             "props": {k: round(val["value"], 6) if val["value"] is not None else None
                                                       for k, val in row["properties"].items()}},
                                            ensure_ascii=False))
            log("  alloy " + json.dumps({k: (round(val["value"], 6) if val["value"] is not None else None,
                                               round(val["covered_fraction"], 4))
                                         for k, val in alloy_rows.items()}, ensure_ascii=False))
        except Exception as exc:  # noqa: BLE001
            import traceback
            traceback.print_exc()
            error = f"T={temp_k}: {type(exc).__name__}: {exc}"
            point = {"temperature_k": temp_k, "ok": False, "error": str(exc)}
        payload["points"].append(point)
    monitor.stop()
    payload["timing"] = {
        "total_wall_s": time.perf_counter() - t0,
        "total_cpu_s": time.process_time() - c0,
        "peak_rss_mb": monitor.peak_rss / 2 ** 20,
        "load_wall_s": t_load - t0,
    }
    payload["error"] = error
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(json.dumps(payload, ensure_ascii=False, indent=2) + "\n", encoding="utf-8", newline="\n")
    log(f"written {args.out} wall={payload['timing']['total_wall_s']:.2f}s "
        f"cpu={payload['timing']['total_cpu_s']:.2f}s peak_rss={payload['timing']['peak_rss_mb']:.1f}MB error={error}")
    return 0 if error is None else 1


if __name__ == "__main__":
    raise SystemExit(main())
