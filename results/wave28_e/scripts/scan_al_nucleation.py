#!/usr/bin/env python3
"""Волна 28-Е: барьер, Z, beta, tau и стационарная J зарождения theta-Al2Cu
в Al-4Cu-1Mg (масс. %) при разных T — той же моделью kawin, что в
run_precipitation (BULK, N0=1e30, gamma=0.15, Vm=10 см3/моль).

Скрипт только читает базы и считает; ничего в приложении не меняет.
Запуск:
    PYTHONHASHSEED=0 python -B -X utf8 results/wave28_e/scripts/scan_al_nucleation.py
"""

from __future__ import annotations

import json
import math
import os
import sys
import time
import warnings
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "app"))
sys.path.insert(0, str(ROOT / "tools"))

warnings.filterwarnings("ignore")

import numpy as np

import thermogar_precipitation as tp
from thermogar_release_policy import (
    RELEASE_DATABASE_FILENAMES,
    RELEASE_DATABASE_LABELS,
    RELEASE_DATABASE_RELATIVE_PATHS,
)

OUT = ROOT / "results/wave28_e/tables"
KB = 1.380649e-23
N0 = 1e30


def build_model(db, elements, solutes, x_at, temperature_c):
    from kawin.precipitation import (
        MatrixParameters,
        PrecipitateModel,
        PrecipitateParameters,
        TemperatureParameters,
    )

    therm, _cls = tp._build_precipitation_thermodynamics(
        db, elements, ["FCC_A1", "THETA_AL2CU"]
    )
    matrix = MatrixParameters(solutes)
    matrix.initComposition = np.asarray(x_at[1:], float)
    matrix.volume.setVolume(10.0 * 1e-6, "VM", 1)
    matrix.GBenergy = 0.3
    matrix.nucleationSites.setNucleationDensity(
        grainSize=100.0, aspectRatio=1, dislocationDensity=5e12, bulkN0=N0
    )
    precip = PrecipitateParameters("THETA_AL2CU")
    precip.gamma = 0.15
    precip.volume.setVolume(10.0 * 1e-6, "VM", 1)
    precip.nucleation.setNucleationType("BULK")
    built = tp._StepLimitedPrecipitateModel(
        matrix, [precip], therm, TemperatureParameters(float(temperature_c) + 273.15)
    )
    built.setConstraints(minComposition=tp.KWN_MIN_COMPOSITION)
    built.setPBMParameters(
        cMin=0.2e-9, cMax=5e-9, bins=30, minBins=20, maxBins=80, adaptive=True
    )
    return built


def main() -> int:
    os.chdir(ROOT)
    os.environ["PYTHONHASHSEED"] = "0"
    key = "al"
    path = ROOT / RELEASE_DATABASE_RELATIVE_PATHS[key]
    _k, _p, _sha, label, db = tp._bind_release_database(
        key, path, RELEASE_DATABASE_LABELS[key]
    )
    elements, x_at, _x_wt = tp._composition_vectors(
        db, "AL", "CU=4, MG=1", "wt"
    )
    solutes = elements[1:]
    from kawin.precipitation.NucleationRate import computeSteadyStateNucleation

    model = build_model(db, elements, solutes, x_at, 200.0)
    model.setup()
    p = model.phaseIndex("THETA_AL2CU")
    prec = model.precipitates[p]
    composition = np.squeeze(model.data.composition[0])

    rows = []
    temperatures_c = [25.0, 50.0, 75.0, 100.0, 125.0, 140.0, 150.0, 160.0, 175.0, 190.0, 200.0, 210.0, 225.0, 250.0, 275.0, 300.0, 325.0, 350.0, 375.0, 400.0, 425.0, 450.0, 475.0, 500.0]
    for tc in temperatures_c:
        tk = tc + 273.15
        started = time.perf_counter()
        try:
            nd = computeSteadyStateNucleation(
                model.therm, composition, tk, prec, model.matrix,
                removeCache=True,
            )
            dg = float(np.squeeze(nd.volumetric_driving_force))
            gcrit = float(np.squeeze(nd.Gcrit))
            rcrit = float(np.squeeze(nd.Rcrit))
            z = float(np.squeeze(nd.Z))
            beta = float(np.squeeze(nd.beta))
            tau = float(np.squeeze(nd.tau))
            j_per_site = float(np.squeeze(nd.nucleation_rate))
            j_ss_m3_s = N0 * j_per_site
            try:
                d = [float(v) for v in np.atleast_1d(model.therm.getTracerDiffusivity(composition, tk, removeCache=True))]
            except Exception as error:  # noqa: BLE001
                d = f"{type(error).__name__}: {error}"
            rows.append({
                "T_c": tc,
                "T_K": tk,
                "x0_CU_MG": [float(v) for v in composition],
                "D_CU_MG_AL_m2_s": d,
                "dg_chem_J_mol": float(np.squeeze(nd.chemical_driving_force)),
                "dg_vol_J_m3": dg,
                "Rcrit_nm": rcrit * 1e9,
                "Gcrit_J": gcrit,
                "Gcrit_over_kT": gcrit / (KB * tk) if gcrit else 0.0,
                "Z": z,
                "beta_1_s": beta,
                "tau_s": tau,
                "J_ss_per_site_1_s": j_per_site,
                "J_ss_1_m3_s": j_ss_m3_s,
                "J_ss_times_tau_1_m3": j_ss_m3_s * tau if math.isfinite(tau) else None,
                "seconds": time.perf_counter() - started,
                "error": "",
            })
        except Exception as error:  # noqa: BLE001
            rows.append({"T_c": tc, "T_K": tk, "error": f"{type(error).__name__}: {error}"})
        print(json.dumps({k: v for k, v in rows[-1].items() if k != "x0_CU_MG"}, ensure_ascii=False))

    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "al_nucleation_vs_T.json").write_text(
        json.dumps({"elements": elements, "x_at": np.asarray(x_at).tolist(),
                    "solutes": solutes, "N0": N0, "rows": rows},
                   ensure_ascii=False, indent=1),
        encoding="utf-8",
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
