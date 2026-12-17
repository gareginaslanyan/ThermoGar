#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""Контрольный расчёт отпуска (волна 27-Ж) → examples.json / examples.txt.

Матричные свойства G/B/E/nu — тестовый вход, не выгрузка JMatPro и не
свойства конкретной стали (в exe они приходят из temp/coldfire.out через
getYS).  C=0.42 масс.% — состав 5140 из TTT_CCT_Steels.pdf (Fig.1).
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent.parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

import thermogar_jmatpro_temper as temper  # noqa: E402

OUT = HERE.parent

MATRIX = temper.MatrixProperties(
    shear_modulus_pa=80e9,
    bulk_modulus_pa=170e9,
    youngs_modulus_pa=210e9,
    poisson_ratio=0.3,
)
CARBON_WT = 0.42
TEMPS = [723.15, 773.15, 823.15, 873.15]   # 450, 500, 550, 600 °C
TIMES = [1.0, 10.0, 100.0, 1000.0, 3600.0]


def main() -> int:
    f = temper.equilibrium_m3c_from_wt_percent(CARBON_WT)
    r0 = temper.initial_radius_m(f)
    per_temp = []
    for temp in TEMPS:
        per_temp.append({
            "temperature_k": temp,
            "temperature_c": temp - 273.15,
            "diffusivity_m2_s": temper.carbon_diffusivity(temp),
            "growth_factor_s_per_m": temper.growth_temperature_factor(temp),
            "ferrite_strength_pa": temper.ferrite_strength_pa(temp),
            "ferrite_strength_mpa": temper.ferrite_strength_pa(temp) / 1e6,
        })
    grid = temper.calculate_tempering(TEMPS, TIMES, CARBON_WT, MATRIX)
    control = temper.tempering_point(773.15, 3600.0, CARBON_WT, MATRIX)
    point_500_1 = temper.tempering_point(773.15, 1.0, CARBON_WT, MATRIX)
    d_orowan = temper.d_orowan(
        2.0 * control["radius_m"], f, 2.51e-10, 80e9, 3.1)
    document = {
        "description_ru": (
            "Контрольный расчёт ThermoGar по восстановленной модели "
            "temper.exe (не выгрузка JMatPro). Сталь 5140: C=0.42 масс.%."),
        "inputs": {
            "carbon_wt_percent": CARBON_WT,
            "temperatures_k": TEMPS,
            "times_s": TIMES,
            "matrix_properties_pa": {
                "shear_modulus_G": MATRIX.shear_modulus_pa,
                "bulk_modulus_B": MATRIX.bulk_modulus_pa,
                "youngs_modulus_E": MATRIX.youngs_modulus_pa,
                "poisson_ratio_nu": MATRIX.poisson_ratio,
            },
            "matrix_properties_note_ru": (
                "ТЕСТОВЫЙ ВХОД (круглые значения), не измерение и не "
                "выгрузка JMatPro. В exe __dMatSM/__dMatBM/__dMatYM/__dMatPR "
                "берутся getYS (0x4280ee) из temp/coldfire.out (FERRITE, RT): "
                "SM/BM/YM в ГПа умножаются на 1e9, PR как есть."),
        },
        "derived": {
            "mole_fraction_m3c": f,
            "initial_radius_m": r0,
            "initial_radius_nm": r0 * 1e9,
            "per_temperature": per_temp,
        },
        "control_point_500C_3600s": control,
        "control_point_500C_3600s_components": {
            "dOrowan_pa": d_orowan,
            "dCemStrength_pa": control["cementite_strength_mpa"] * 1e6,
            "ferrite_strength_pa": control["ferrite_strength_mpa"] * 1e6,
        },
        "control_point_500C_1s": point_500_1,
        "conversion_examples": {
            "ys_to_ts_500MPa": temper.ys_to_ts(500.0, 298.15, "General Steel"),
            "ys_to_h_500MPa_GeneralSteel": temper.ys_to_h(
                500.0, 298.15, "General Steel"),
            "coefficients_GeneralSteel": temper.sh_coefficients("General Steel"),
        },
        "grid": grid,
    }
    (OUT / "examples.json").write_text(
        json.dumps(document, ensure_ascii=False, indent=2) + "\n",
        encoding="utf-8", newline="\n")

    lines = []
    lines.append("Отпуск JMatPro 7 (temper.exe) — расчёт ThermoGar, не выгрузка JMatPro")
    lines.append("Сталь 5140: C=0.42 масс.% (0.0042 масс.доли); матрица — ТЕСТОВЫЕ входы:")
    lines.append("G=80 ГПа, B=170 ГПа, E=210 ГПа, nu=0.3 (тест; в exe — coldfire.out/FERRITE).")
    lines.append("")
    lines.append("f_M3C = %.17g;  r0 = %.10e м = %.6f нм" % (f, r0, r0 * 1e9))
    lines.append("")
    lines.append("T(K)    T(C)   D (м2/с)        g(T)            FerStr(МПа)")
    for item in per_temp:
        lines.append("%7.2f %6.2f  %.8e  %.10e  %8.3f" % (
            item["temperature_k"], item["temperature_c"],
            item["diffusivity_m2_s"], item["growth_factor_s_per_m"],
            item["ferrite_strength_mpa"]))
    lines.append("")
    lines.append("T(K)    t(s)     R(nm)      FerStr    CohStr    TotYS    TS(MPa)   Hv      HRc")
    for row in grid:
        lines.append("%7.2f %8.1f %9.4f %9.3f %9.3f %9.3f %9.3f %8.3f %7.3f" % (
            row["temperature_k"], row["time_s"], row["radius_nm"],
            row["ferrite_strength_mpa"], row["cementite_strength_mpa"],
            row["yield_strength_mpa"], row["tensile_strength_mpa"],
            row["hardness_hv"], row["hardness_hrc"]))
    lines.append("")
    lines.append("Контрольная точка 500 °C, 3600 с:")
    for key in ("radius_nm", "ferrite_strength_mpa", "cementite_strength_mpa",
                "yield_strength_mpa", "tensile_strength_mpa",
                "hardness_hv", "hardness_hrc"):
        lines.append("  %-24s %.12g" % (key, control[key]))
    lines.append("")
    lines.append("dOrowan = %.12g Па; FerStr = %.12g Па" % (
        d_orowan, control["ferrite_strength_mpa"] * 1e6))
    lines.append("")
    lines.append("Пересчёты sh.cfg (General Steel): ys_to_ts(500 МПа)=%.12g МПа; "
                 "ys_to_h(500 МПа)=%.12g Hv" % (
                     temper.ys_to_ts(500.0, 298.15, "General Steel"),
                     temper.ys_to_h(500.0, 298.15, "General Steel")))
    lines.append("")
    lines.append("Отрицательные/неопределённые места: sigma складывается с 5*(r0/r)^3; "
                 "g(T) и DeltaCementite/CoherencyCementite без подписей в exe; "
                 "t<1 с — local_9c не инициализирован (модуль отказывает).")
    (OUT / "examples.txt").write_text("\n".join(lines) + "\n",
                                      encoding="utf-8", newline="\n")
    print("written", OUT / "examples.json")
    print("written", OUT / "examples.txt")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
