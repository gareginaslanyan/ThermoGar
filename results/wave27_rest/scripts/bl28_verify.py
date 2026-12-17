#!/usr/bin/env python3
"""BL-28: перепроверка ячейки KWN Ni на текущем main (волна 27, wave27-rest).

Повторяет вызов tools/test_backend_calculations.py::test_kwn_module для текущего
дерева (свой CASES/database_path), пишет ряд кинетики, сводку и β/Z/τ/D из
захваченной модели kawin. Скрипт — адаптация results/wave22_v/scripts/bl28_run.py
и bl28_beta.py из ветки origin/wave22-v (там исследование BL-28 и было сделано;
в main эта ветка не влита), без Unix-модуля resource.

Запуск:
    PYTHONHASHSEED=0 python -B -X utf8 results/wave27_rest/scripts/bl28_verify.py --db ni --tag current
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
OUT = ROOT / "results/wave27_rest/bl28"


def load_test_module(tree: Path):
    path = tree / "tools" / "test_backend_calculations.py"
    sys.path.insert(0, str(tree / "app"))
    sys.path.insert(0, str(tree / "tools"))
    spec = importlib.util.spec_from_file_location("tbc_wave27_rest", path)
    module = importlib.util.module_from_spec(spec)
    sys.modules[spec.name] = module
    assert spec.loader is not None
    spec.loader.exec_module(module)
    return module


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--db", default="ni")
    parser.add_argument("--tag", default="current")
    args = parser.parse_args()
    OUT.mkdir(parents=True, exist_ok=True)
    os.chdir(ROOT)
    warnings.filterwarnings("ignore")
    tbc = load_test_module(ROOT)
    case = tbc.CASES[args.db]
    import numpy as np
    import psutil
    import thermogar_precipitation as tp
    from thermogar_release_policy import RELEASE_DATABASE_LABELS
    from kawin.GenericModel import GenericModel
    from kawin.Constants import BOLTZMANN_CONSTANT
    from kawin.precipitation import NucleationRate as nucfuncs

    assert Path(tp.__file__).resolve().is_relative_to(ROOT), tp.__file__
    captured: list = []
    original_solve = GenericModel.solve

    def solve(self, *a, **k):
        captured.append(self)
        return original_solve(self, *a, **k)

    GenericModel.solve = solve
    composition_text = ", ".join(
        f"{element}={value:g}" for element, value in case.kwn_composition_pct.items()
    )
    started = time.perf_counter()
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
            temperature_c=case.kwn_temperature_c,
            duration_h=1.0 / 3600.0,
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
    finally:
        GenericModel.solve = original_solve
    wall = time.perf_counter() - started
    k = result.kinetics
    t = np.asarray(k["Время, с"], float)
    dt = np.diff(t)
    summary = {
        "tag": args.tag,
        "db": args.db,
        "seed": os.environ.get("PYTHONHASHSEED"),
        "tree": str(ROOT),
        "module": str(Path(tp.__file__).resolve()),
        "composition": composition_text,
        "pair": f"{case.kwn_matrix} / {case.kwn_precipitate}",
        "T_c": case.kwn_temperature_c,
        "gamma": case.kwn_gamma,
        "size_nm": list(case.kwn_size_nm),
        "bins": 30,
        "rows": int(len(k)),
        "t_end_s": float(t[-1]),
        "fraction_pct": float(k["Объёмная доля, %"].iloc[-1]),
        "radius_nm": float(k["Средний радиус, нм"].iloc[-1]),
        "density_m3": float(k["Плотность частиц, 1/м³"].iloc[-1]),
        "psd_bins_end": int(len(getattr(result, "psd", []))),
        "dt_first_s": float(dt[0]) if len(dt) else None,
        "dt_min_s": float(dt.min()) if len(dt) else None,
        "dt_max_s": float(dt.max()) if len(dt) else None,
        "quality_ok": bool((result.quality["Статус"] == "пройдена").all()),
        "wall_s": wall,
        "rss_gib": psutil.Process().memory_info().rss / 2**30,
        "kinetics_columns": list(k.columns),
        "first_time_s": float(t[0]),
        "last_time_s": float(t[-1]),
    }
    stem = f"{args.db}_{args.tag}"
    k.to_csv(OUT / f"{stem}_kinetics.csv", index=False, encoding="utf-8")
    (OUT / f"{stem}_summary.json").write_text(
        json.dumps(summary, ensure_ascii=False, indent=1), encoding="utf-8")

    beta_summary = None
    if captured:
        model = captured[-1]
        d = model.data
        p = 0
        T = float(d.temperature[0])
        x0 = np.asarray(d.composition[0], float)
        prec = model.precipitates[p]
        rows = []
        for i in range(1, 4):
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
        try:
            diff = model.therm.getTracerDiffusivity(x0, T)
            tracer = [float(v) for v in np.atleast_1d(diff)]
        except Exception as error:  # noqa: BLE001
            tracer = f"{type(error).__name__}: {error}"
        dilute = {}
        for label, xd in (("dilute_1e-6", [1e-6] * len(x0)),
                          ("half_composition", list(0.5 * x0))):
            try:
                dd = np.atleast_1d(model.therm.getTracerDiffusivity(np.asarray(xd), T))
                dilute[label] = [float(v) for v in dd]
            except Exception as error:  # noqa: BLE001
                dilute[label] = f"{type(error).__name__}: {error}"
        try:
            imp = float(model.therm.impingementFactor(x0, T, precPhase=prec.phase))
        except Exception as error:  # noqa: BLE001
            imp = f"{type(error).__name__}: {error}"
        db = model.therm.db
        mq = []
        for record in db._parameters.all():
            if record.get("phase_name") == case.kwn_matrix and record.get("parameter_type") in ("MQ", "MF"):
                mq.append((record.get("parameter_type"), str(record.get("diffusing_species")),
                           str(record.get("constituent_array")), int(record.get("parameter_order", 0))))
        beta_summary = {
            "tag": args.tag, "tree": str(ROOT), "T_K": T, "x0": x0.tolist(),
            "elements": list(model.therm.elements),
            "tracer_D_m2_s": tracer,
            "tracer_D_other_compositions": dilute,
            "impingementFactor_x0": imp,
            "theta_matrix": float(model.matrix.theta),
            "a_matrix_m": float(model.matrix.volume.a),
            "first_steps": rows,
            "mq_mf_rows_count": len(mq),
            "mq_mf_rows": sorted(mq),
        }
        (OUT / f"{stem}_beta.json").write_text(
            json.dumps(beta_summary, ensure_ascii=False, indent=1), encoding="utf-8")
    print(json.dumps({k: v for k, v in summary.items() if k != "kinetics_columns"},
                     ensure_ascii=False, indent=1))
    if beta_summary:
        print("tracer D:", beta_summary["tracer_D_m2_s"])
        print("first step:", json.dumps(beta_summary["first_steps"][0], ensure_ascii=False))
        print("MQ/MF rows:", beta_summary["mq_mf_rows_count"])
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
