#!/usr/bin/env python3
"""Волна 28-Е: прогон одной ячейки KWN тем же вызовом, что test_kwn_module.

Позволяет переопределить T и длительность (для подбора ячеек Al) и пишет
сводку: строки, долю, радиус, плотность частиц, шаги, качество, wall/RSS.
Код приложения не меняется.

Запуск:
    PYTHONHASHSEED=0 python -B -X utf8 results/wave28_e/scripts/run_kwn_cell.py \
        --db al --temp 175 --duration-s 3600 --tag al_T175_1h
"""

from __future__ import annotations

import argparse
import importlib.util
import json
import os
import sys
import time
import warnings
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "results/wave28_e/cells"


def load_test_module(tree: Path):
    path = tree / "tools" / "test_backend_calculations.py"
    if str(tree / "app") not in sys.path:
        sys.path.insert(0, str(tree / "app"))
    if str(tree / "tools") not in sys.path:
        sys.path.insert(0, str(tree / "tools"))
    spec = importlib.util.spec_from_file_location("tbc_wave28_e", path)
    module = importlib.util.module_from_spec(spec)
    sys.modules[spec.name] = module
    assert spec.loader is not None
    spec.loader.exec_module(module)
    return module


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--db", default="al")
    parser.add_argument("--temp", type=float, default=None)
    parser.add_argument("--duration-s", type=float, default=1.0)
    parser.add_argument("--tag", required=True)
    parser.add_argument("--kinetics", action="store_true")
    args = parser.parse_args()

    OUT.mkdir(parents=True, exist_ok=True)
    os.chdir(ROOT)
    warnings.filterwarnings("ignore")
    tbc = load_test_module(ROOT)
    case = tbc.CASES[args.db]
    temperature_c = case.kwn_temperature_c if args.temp is None else args.temp
    duration_s = args.duration_s

    import numpy as np
    import psutil
    import thermogar_precipitation as tp
    from thermogar_release_policy import RELEASE_DATABASE_LABELS
    from kawin.GenericModel import GenericModel
    from kawin.Constants import BOLTZMANN_CONSTANT
    from kawin.precipitation import NucleationRate as nucfuncs

    captured: list = []
    original_solve = GenericModel.solve

    def solve(self, *a, **k):
        captured.append(self)
        return original_solve(self, *a, **k)

    composition_text = ", ".join(
        f"{element}={value:g}" for element, value in case.kwn_composition_pct.items()
    )
    GenericModel.solve = solve
    started = time.perf_counter()
    error = ""
    result = None
    try:
        result = tp.run_precipitation(
            db=object(),
            database_path=tbc.database_path(case),
            database_label=RELEASE_DATABASE_LABELS.get(case.key, case.label),
            database_key=case.key,
            balance=case.balance,
            composition_text=composition_text,
            units=case.kwn_units,
            matrix_phase=case.kwn_matrix,
            precipitate_phase=case.kwn_precipitate,
            schedule_mode="isothermal",
            temperature_c=temperature_c,
            duration_h=duration_s / 3600.0,
            profile_text="",
            gamma=case.kwn_gamma,
            matrix_vm=case.kwn_molar_volume_cm3,
            precip_vm=case.kwn_molar_volume_cm3,
            nucleation_type="BULK",
            bulk_n0=1e30,
            grain_size_um=100.0,
            dislocation_density=5e12,
            gb_energy=0.3,
            cmin_nm=case.kwn_size_nm[0],
            cmax_nm=case.kwn_size_nm[1],
            bins=30,
            input_provenance="SYNTHETIC_BACKEND_REGRESSION_NOT_MATERIAL_INPUT",
            input_confirmation=True,
        )
    except Exception as caught:  # noqa: BLE001
        error = f"{type(caught).__name__}: {caught}"
    finally:
        GenericModel.solve = original_solve
    wall = time.perf_counter() - started
    rss = psutil.Process().memory_info().rss / 2**30

    stem = args.tag
    if result is None:
        summary = {
            "tag": stem, "db": args.db, "T_c": temperature_c,
            "duration_s": duration_s, "error": error, "wall_s": wall, "rss_gib": rss,
        }
        (OUT / f"{stem}_summary.json").write_text(
            json.dumps(summary, ensure_ascii=False, indent=1), encoding="utf-8")
        print(json.dumps(summary, ensure_ascii=False))
        return 2

    k = result.kinetics
    t = np.asarray(k["Время, с"], float)
    fraction = np.asarray(k["Объёмная доля, %"], float)
    radius = np.asarray(k["Средний радиус, нм"], float)
    density = np.asarray(k["Плотность частиц, 1/м³"], float)
    nuc_rate = np.asarray(k["Скорость зарождения, 1/(м³·с)"], float)
    dt = np.diff(t)
    positive = np.flatnonzero(fraction > 0.0)
    positive_density = np.flatnonzero(density > 0.0)
    summary = {
        "tag": stem,
        "db": args.db,
        "seed": os.environ.get("PYTHONHASHSEED"),
        "tree": str(ROOT),
        "module": str(Path(tp.__file__).resolve()),
        "composition": composition_text,
        "pair": f"{case.kwn_matrix} / {case.kwn_precipitate}",
        "T_c": temperature_c,
        "duration_s": duration_s,
        "gamma": case.kwn_gamma,
        "matrix_vm_cm3_mol": case.kwn_molar_volume_cm3,
        "size_nm": list(case.kwn_size_nm),
        "bins": 30,
        "bulk_n0": 1e30,
        "rows": int(len(k)),
        "t_end_s": float(t[-1]),
        "fraction_pct": float(fraction[-1]),
        "fraction_max_pct": float(fraction.max()),
        "radius_nm": float(radius[-1]),
        "density_m3": float(density[-1]),
        "density_max_m3": float(density.max()),
        "nuc_rate_max": float(nuc_rate.max()),
        "first_positive_fraction_i": int(positive[0]) if positive.size else None,
        "first_positive_fraction_t_s": float(t[positive[0]]) if positive.size else None,
        "first_positive_density_i": int(positive_density[0]) if positive_density.size else None,
        "first_positive_density_t_s": float(t[positive_density[0]]) if positive_density.size else None,
        "dt_first_s": float(dt[0]) if len(dt) else None,
        "dt_min_s": float(dt.min()) if len(dt) else None,
        "dt_max_s": float(dt.max()) if len(dt) else None,
        "quality_ok": bool((result.quality["Статус"] == "пройдена").all()),
        "quality_failed": result.quality[result.quality["Статус"] != "пройдена"].to_dict("records"),
        "stop_note": result.stop_note,
        "stop_diagnostics": {str(kk): vv for kk, vv in result.stop_diagnostics.items()},
        "wall_s": wall,
        "rss_gib": rss,
        "first_driving_force_J_m3": float(k["Движущая сила, Дж/м³"].iloc[0]),
        "first_Rcrit_nm": float(k["Критический радиус, нм"].iloc[0]),
        "first_Rnuc_nm": float(k["Радиус зародыша, нм"].iloc[0]),
    }
    if captured:
        model = captured[-1]
        d = model.data
        p = 0
        T = float(d.temperature[0])
        prec = model.precipitates[p]
        rows = []
        for i in range(1, min(4, int(d.n) + 1)):
            Rcrit = float(d.Rcrit[i, p])
            beta = float(d.impingement[i, p])
            Z = float(nucfuncs.zeldovich(T, Rcrit, prec)) if Rcrit > 0 else 0.0
            tau = 1.0 / (model.matrix.theta * beta * Z ** 2) if beta > 0 and Z > 0 else None
            rows.append({
                "step": i, "t_s": float(d.time[i]), "Rcrit_nm": Rcrit * 1e9,
                "beta_1_s": beta, "Z": Z, "tau_s": tau,
                "Gcrit_over_kT": float(d.Gcrit[i, p]) / (BOLTZMANN_CONSTANT * T),
                "nucRate_1_m3_s": float(d.nucRate[i, p]),
            })
        summary["first_steps"] = rows
        summary["theta_matrix"] = float(model.matrix.theta)
        try:
            diff = model.therm.getTracerDiffusivity(np.asarray(d.composition[0], float), T)
            summary["tracer_D_m2_s"] = [float(v) for v in np.atleast_1d(diff)]
        except Exception as caught:  # noqa: BLE001
            summary["tracer_D_m2_s"] = f"{type(caught).__name__}: {caught}"
        summary["last_Gcrit_over_kT"] = float(d.Gcrit[int(d.n), p]) / (BOLTZMANN_CONSTANT * T) if int(d.n) > 0 else None

    (OUT / f"{stem}_summary.json").write_text(
        json.dumps(summary, ensure_ascii=False, indent=1), encoding="utf-8")
    if args.kinetics:
        k.to_csv(OUT / f"{stem}_kinetics.csv", index=False, encoding="utf-8")
    print(json.dumps(summary, ensure_ascii=False, indent=1))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
