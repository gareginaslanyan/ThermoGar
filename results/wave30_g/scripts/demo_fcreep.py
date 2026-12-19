# -*- coding: utf-8 -*-
"""Контрольные числа полной кривой ползучести ε(t) (fcreep.exe, волна 30-Г).

Запуск из корня рабочего дерева::

    $env:PYTHONHASHSEED = '0'
    & 'D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe' -B -X utf8 results/wave30_g/scripts/demo_fcreep.py

Числа — расчёт ThermoGar по статически восстановленной модели fcreep.exe
(strain_calc @ 0x404b06), НЕ выгрузка JMatPro.  exe не запускался.
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent.parent
sys.path.insert(0, str(ROOT / "app"))

import thermogar_jmatpro_creep as cr  # noqa: E402

EQ_316L = ROOT / "results" / "wave27_b" / "equilibrium_316l_properties.json"


def load_316l_point(temperature_k: float):
    eq = json.loads(EQ_316L.read_text("utf-8"))
    point = next(p for p in eq["points"]
                 if abs(float(p["temperature_k"]) - temperature_k) < 1e-6)
    matrix = next(p for p in point["phases"] if p["phase"] == "FCC_A1")
    total_precip = sum(float(p["phase_fraction"]) for p in point["phases"]
                       if p["phase"] != "FCC_A1")
    composition = {str(k).upper(): float(v)
                   for k, v in matrix["site_fractions"][0].items()}
    return matrix, total_precip, composition


def main() -> None:
    out = {}

    # --- чистый Fe, FCC-FE, T=1000 K, σ=100 МПа (контроль 27-В) ---
    curve = cr.creep_curve("FCC-FE", 1000.0, 100.0, {"Fe": 1.0},
                           sfe_J_m2=0.05, E_GPa=150.0, G_GPa=60.0)
    tr = curve.rupture.rupture_seconds
    e0 = curve.initial_strain
    print("=== чистый Fe, FCC-FE, T=1000 K, σ=100 МПа ===")
    print(f"α (вторичная скорость) = {curve.rate.rate_per_s:.6e} 1/с")
    print(f"t_r = {tr:.6e} с = {curve.rupture.rupture_hours:.6g} ч")
    print(f"ε0 = σ/(1000·E) = {e0:.6e}")
    print(f"Creep-ISRatio = {curve.is_ratio}")
    print()
    print("t, ч | ε_первичная | ε_вторичная | ε_третичная | ε_полная | ε̇, 1/с")
    for t in (0.0, 1.0, 10.0, 100.0, 1000.0, 5000.0, 20000.0, tr / 3600.0):
        p = cr.creep_strain_point(curve.rate.rate_per_s, t * 3600.0, tr,
                                  initial_strain=e0, is_ratio=curve.is_ratio)
        print(f"{t:>10.4g} | {p.strain_primary:.5e} | {p.strain_secondary:.5e} | "
              f"{p.strain_tertiary:.5e} | {p.strain_total:.5e} | {p.strain_rate_per_s:.5e}")
    print(f"ε(t_r) = {curve.strain_at_rupture:.6e}")
    print(f"ε̇(t_r) = {curve.rate_at_rupture_per_s:.6e} 1/с")
    print()

    # время до деформации
    print("--- время до заданной деформации (чистый Fe) ---")
    for target in (0.01, 0.05, 0.09):
        t = cr.time_to_strain(target, curve.rate.rate_per_s, tr,
                              initial_strain=e0, is_ratio=curve.is_ratio)
        print(f"ε = {target:.3f} → t = {t:.6e} с = {t / 3600.0:.6g} ч")
    print()

    # --- 316L на равновесии 27-Б, 900 °C ---
    T = 1173.15
    matrix, total_precip, comp = load_316l_point(T)
    m = cr.elastic_moduli_from_27b("FCC_A1", matrix["site_fractions"], T)
    curve316 = cr.creep_curve(
        "FCC-FE", T, 100.0, comp, sfe_J_m2=0.05, E_GPa=m.E_GPa, G_GPa=m.G_GPa,
        matrix_fraction=float(matrix["phase_fraction"]),
        total_precip_fraction=total_precip,
        material_type="Austenitic Stainless Steel")
    tr316 = curve316.rupture.rupture_seconds
    print("=== 316L (равновесие 27-Б), 900 °C, σ=100 МПа ===")
    print(f"α = {curve316.rate.rate_per_s:.6e} 1/с")
    print(f"t_r = {curve316.rupture.rupture_hours:.6g} ч")
    print(f"ε0 = {curve316.initial_strain:.6e}")
    print()
    print("t, ч | ε_первичная | ε_вторичная | ε_третичная | ε_полная")
    for t in (0.0, 1.0, 50.0, 200.0, 400.0, 556.4502):
        p = cr.creep_strain_point(curve316.rate.rate_per_s, t * 3600.0, tr316,
                                  initial_strain=curve316.initial_strain,
                                  is_ratio=curve316.is_ratio)
        print(f"{t:>10.4g} | {p.strain_primary:.5e} | {p.strain_secondary:.5e} | "
              f"{p.strain_tertiary:.5e} | {p.strain_total:.5e}")
    print(f"ε(t_r) = {curve316.strain_at_rupture:.6e}")
    print()

    out["pure_fe"] = {
        "rate_per_s": curve.rate.rate_per_s,
        "rupture_seconds": tr,
        "rupture_hours": curve.rupture.rupture_hours,
        "initial_strain": e0,
        "is_ratio": curve.is_ratio,
        "strain_at_rupture": curve.strain_at_rupture,
        "rate_at_rupture_per_s": curve.rate_at_rupture_per_s,
    }
    out["316l_900c"] = {
        "rate_per_s": curve316.rate.rate_per_s,
        "rupture_hours": curve316.rupture.rupture_hours,
        "initial_strain": curve316.initial_strain,
        "is_ratio": curve316.is_ratio,
        "strain_at_rupture": curve316.strain_at_rupture,
    }
    (Path(__file__).resolve().parent.parent / "examples.json").write_text(
        json.dumps(out, indent=2, ensure_ascii=False) + "\n", "utf-8")


if __name__ == "__main__":
    main()
