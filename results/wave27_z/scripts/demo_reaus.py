# -*- coding: utf-8 -*-
"""Демонстрация модели реаустенитизации JMatPro 7 (волна 27-З).

Входные равновесные величины здесь — СИНТЕТИЧЕСКИЙ ТЕСТОВЫЙ НАБОР, а не
выгрузка JMatPro: в exe их даёт createIN (термодинамическая библиотека).
Он выбран так, чтобы Ae1=1000 K, полный аустенит=1100 K, исходная структура
25% перлита + 75% феррита, движущие силы и Aeq(T) монотонны.  Числа модели —
точный перенос формул reaus.exe при этих входах.
"""
from __future__ import annotations

import json
import math
import sys
from dataclasses import replace
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

import thermogar_jmatpro_reaus as reaus  # noqa: E402

OUT = ROOT / "results" / "wave27_z"


def example_inputs() -> reaus.ReaustenitisationInputs:
    return reaus.ReaustenitisationInputs(
        ae1_K=1000.0,
        full_austenite_K=1100.0,
        pearlite_fraction=0.25,
        ferrite_fraction=0.75,
        initial_austenite_fraction=0.0,
        b_no_cm=False,
        b_no_f=False,
        driving_force_temperature_K=(1000.0, 1100.0),
        dG_pearlite_to_austenite_J_per_mol=(30.0, 300.0),
        dG_ferrite_plus_austenite_to_austenite_J_per_mol=(10.0, 100.0),
        equilibrium_austenite_temperature_K=(1000.0, 1050.0, 1100.0),
        equilibrium_austenite_fraction=(0.0, 0.4, 1.0),
        heating_rates_K_per_s=(1.0, 10.0, 100.0),
        final_temperature_K=1150.0,
        isothermal_stop_time_s=3600,
        calc_type=0,
        microstructure_type=0,
    )


def main() -> int:
    inputs = example_inputs()
    curves = reaus.calculate_reaustenitisation(inputs)
    tta = reaus.calculate_reaustenitisation(replace(inputs, calc_type=1))

    out = {
        "schema": "thermogar-jmatpro-reaus-examples-1",
        "note_ru": "Равновесные входы — синтетический тестовый набор (не выгрузка JMatPro); "
                   "формулы и параметры — reaus.exe / configs/reaconfig.def.",
        "inputs": {
            "ae1_K": inputs.ae1_K,
            "full_austenite_K": inputs.full_austenite_K,
            "pearlite_fraction": inputs.pearlite_fraction,
            "ferrite_fraction": inputs.ferrite_fraction,
            "initial_austenite_fraction": inputs.initial_austenite_fraction,
            "driving_force_temperature_K": list(inputs.driving_force_temperature_K),
            "dG_pearlite_to_austenite_J_per_mol": list(inputs.dG_pearlite_to_austenite_J_per_mol),
            "dG_ferrite_plus_austenite_to_austenite_J_per_mol": list(
                inputs.dG_ferrite_plus_austenite_to_austenite_J_per_mol),
            "equilibrium_austenite_temperature_K": list(inputs.equilibrium_austenite_temperature_K),
            "equilibrium_austenite_fraction": list(inputs.equilibrium_austenite_fraction),
            "heating_rates_K_per_s": list(inputs.heating_rates_K_per_s),
            "final_temperature_K": inputs.final_temperature_K,
            "isothermal_stop_time_s": inputs.isothermal_stop_time_s,
            "calc_type": inputs.calc_type,
            "microstructure_type": inputs.microstructure_type,
        },
        "parameters_N": {
            "PTOA": reaus.growth_parameters("N", "PTOA").__dict__,
            "FATOA": reaus.growth_parameters("N", "FATOA").__dict__,
        },
        "parameters_Q": {
            "PTOA": reaus.growth_parameters("Q", "PTOA").__dict__,
            "FATOA": reaus.growth_parameters("Q", "FATOA").__dict__,
        },
        "fundamental": {
            "D_1000K_m2_per_s": reaus.carbon_diffusivity(1000.0),
            "D_1200K_m2_per_s": reaus.carbon_diffusivity(1200.0),
            "dGrowthCalc_k3e7_D1000_dG1000_T1000": reaus.d_growth_calc(
                3e7, reaus.carbon_diffusivity(1000.0), 1000.0, 1000.0),
            "GetNG_Nv1e18_g1e-6_L0_2p5e-9_p3": reaus.get_ng(1e18, 1e-6, 2.5e-9, 3.0),
            "GetX_NG1_x1_p3": reaus.get_x(1.0, 1.0, 3.0),
            "grain_size_1100K_1s": reaus.grain_size_from_exposure(1100.0, 1.0),
            "homogenisation_increment_1100K_1s": reaus.homogenisation_increment(1100.0, 1.0),
        },
        "cht": [],
        "tta": [],
        "isothermal_T1060_rate100": {},
    }
    sample_T = (1000.0, 1020.0, 1040.0, 1060.0, 1080.0, 1100.0, 1140.0, 1150.0)
    for curve in curves.continuous:
        rows = []
        for T in sample_T:
            i = curve.index_at_temperature(T)
            rows.append({
                "T_K": curve.temperature_K[i], "T_C": curve.temperature_K[i] - 273.15,
                "t_s": curve.time_s[i], "austenite": curve.austenite[i],
                "pearlite": curve.pearlite[i], "ferrite": curve.ferrite[i],
                "homogenised": curve.homogenised[i], "grain_size": curve.grain_size[i],
            })
        out["cht"].append({"heating_rate_K_per_s": curve.heating_rate_K_per_s, "rows": rows})
    for t in tta.tta or ():
        out["tta"].append(t.__dict__)

    # Изотермическая выдержка после нагрева со скоростью 100 K/s до 1060 K
    # (последняя скорость в списке — именно её продолжает exe).
    inputs_iso = replace(inputs, final_temperature_K=1060.0)
    result_iso = reaus.calculate_reaustenitisation(inputs_iso)
    iso = result_iso.isothermal
    cht_last = result_iso.active_curve
    iso_rows = []
    for idx in (0, 1, 10, 60, 600, 3600):
        iso_rows.append({
            "step": idx, "t_s": iso.time_s[idx], "austenite": iso.austenite[idx],
            "pearlite": iso.pearlite[idx], "ferrite": iso.ferrite[idx],
            "homogenised": iso.homogenised[idx], "grain_size": iso.grain_size[idx],
        })
    out["isothermal_T1060_rate100"] = {
        "initial_state_from_CHT_at_1060K": {
            "austenite": cht_last.austenite[-1],
            "pearlite": cht_last.pearlite[-1],
            "ferrite": cht_last.ferrite[-1],
            "t_heat_end_s": cht_last.time_s[-1],
        },
        "rows": iso_rows,
    }

    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "examples.json").write_text(
        json.dumps(out, ensure_ascii=False, indent=2) + "\n", encoding="utf-8", newline="\n")

    lines: list[str] = []
    lines.append("Реаустенитизация JMatPro 7 — примеры (волна 27-З)")
    lines.append("Равновесные входы: синтетический тестовый набор, НЕ выгрузка JMatPro.")
    lines.append("Ae1=1000 K, полный аустенит=1100 K; исходно 25% перлита + 75% феррита.")
    lines.append("")
    lines.append("CHT: доли (аустенит / перлит / феррит) при выбранных T")
    for block in out["cht"]:
        lines.append("  скорость нагрева %g K/s:" % block["heating_rate_K_per_s"])
        for row in block["rows"]:
            lines.append(
                "    T=%7.2f K (%7.2f C)  t=%8.2f s  aus=%.9g  pea=%.9g  fer=%.9g  hom=%s  grain=%.9g"
                % (row["T_K"], row["T_C"], row["t_s"], row["austenite"], row["pearlite"],
                   row["ferrite"], row["homogenised"], row["grain_size"]))
    lines.append("")
    lines.append("TTA (режим _nCalType=1):")
    for t in out["tta"]:
        lines.append(
            "  rate=%g K/s  start=%s K  end=%s K  homog=%s K"
            % (t["heating_rate_K_per_s"], t["start_temperature_K"],
               t["end_temperature_K"], t["homogenisation_temperature_K"]))
    lines.append("")
    lines.append("Изотермическая выдержка при 1060 K после нагрева 100 K/s до 1060 K:")
    st = out["isothermal_T1060_rate100"]["initial_state_from_CHT_at_1060K"]
    lines.append("  после нагрева: t=%.2f s, aus=%r, pea=%r, fer=%r"
                 % (st["t_heat_end_s"], st["austenite"], st["pearlite"], st["ferrite"]))
    for row in out["isothermal_T1060_rate100"]["rows"]:
        lines.append("    шаг %5d t=%9.2f s aus=%.9g pea=%.9g fer=%.9g"
                     % (row["step"], row["t_s"], row["austenite"], row["pearlite"], row["ferrite"]))
    lines.append("")
    lines.append("Фундаментальные числа:")
    for k, v in out["fundamental"].items():
        lines.append("  %s = %.17g" % (k, v))
    (OUT / "examples.txt").write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
    print("written: results/wave27_z/examples.json, examples.txt")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
