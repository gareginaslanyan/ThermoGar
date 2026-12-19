#!/usr/bin/env python3
"""Волна 28-Е: оценка числа зародышей N(T,t) по стационарной Jss и tau
(транзиентный множитель exp(-tau/t)), чтобы выбрать T/время для ячейки Al.
Это приближение для подбора; итоговые числа — из run_kwn_cell.py.
"""
from __future__ import annotations

import json
import math
import os
import sys
import warnings
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "app"))
sys.path.insert(0, str(ROOT / "tools"))
warnings.filterwarnings("ignore")

import numpy as np
import thermogar_precipitation as tp
from thermogar_release_policy import (
    RELEASE_DATABASE_LABELS,
    RELEASE_DATABASE_RELATIVE_PATHS,
)
from kawin.precipitation.NucleationRate import computeSteadyStateNucleation

sys.path.insert(0, str(Path(__file__).resolve().parent))
from scan_al_nucleation import build_model

N0 = 1e30


def integral(t, tau):
    """∫0^t exp(-tau/u) du численно (сетка по u/t логарифмическая+равномерная)."""
    if not math.isfinite(tau) or tau <= 0:
        return float(t)
    x = np.concatenate([np.linspace(0.0, 1.0, 4001)])
    u = t * x
    y = np.zeros_like(u)
    nz = u > 0
    e = -tau / u[nz]
    y[nz] = np.exp(np.maximum(e, -745.0))
    return float(np.trapezoid(y, u))


def main() -> int:
    os.chdir(ROOT)
    key = "al"
    _k, _p, _sha, label, db = tp._bind_release_database(
        key, ROOT / RELEASE_DATABASE_RELATIVE_PATHS[key], RELEASE_DATABASE_LABELS[key]
    )
    elements, x_at, _ = tp._composition_vectors(db, "AL", "CU=4, MG=1", "wt")
    solutes = elements[1:]
    model = build_model(db, elements, solutes, x_at, 200.0)
    model.setup()
    p = model.phaseIndex("THETA_AL2CU")
    prec = model.precipitates[p]
    composition = np.squeeze(model.data.composition[0])
    durations = [1.0, 10.0, 100.0, 1000.0, 3600.0, 36000.0, 360000.0]
    rows = []
    for tc in np.arange(125.0, 320.0 + 0.1, 2.5):
        tk = float(tc) + 273.15
        nd = computeSteadyStateNucleation(
            model.therm, composition, tk, prec, model.matrix, removeCache=True
        )
        jss = N0 * float(np.squeeze(nd.nucleation_rate))
        tau = float(np.squeeze(nd.tau))
        row = {"T_c": float(tc), "Jss_1_m3_s": jss, "tau_s": tau, "N": {}}
        for t in durations:
            row["N"][f"{t:g}"] = jss * integral(t, tau)
        rows.append(row)
    out = ROOT / "results/wave28_e/tables/al_predicted_nuclei.json"
    out.write_text(json.dumps(rows, ensure_ascii=False, indent=1), encoding="utf-8")
    print("T   Jss         tau      N(1s)     N(100s)    N(1e3s)    N(1h)     N(1e5s)")
    for r in rows:
        print(f"{r['T_c']:5.1f} {r['Jss_1_m3_s']:10.3g} {r['tau_s']:9.3g} "
              + " ".join(f"{r['N'][k]:10.3g}" for k in ("1", "100", "1000", "3600", "360000")))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
