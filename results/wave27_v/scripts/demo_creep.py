# -*- coding: utf-8 -*-
"""Демонстрация Thermogar JMatPro-creep: контрольные числа волны 27-В.

Запуск из корня рабочего дерева:
    python -B -X utf8 results/wave27_v/scripts/demo_creep.py

Пишет results/wave27_v/examples.json и examples.txt.  SFE=0.05 Дж/м² и
sigma_p=0 — ЯВНО ЗАДАННЫЕ ТЕСТОВЫЕ ВХОДЫ, не свойства 316L из JMatPro и не
рекомендация: SFE в 27-Б не считается, предел текучести выделений не задан.
Числа 316L используют равновесие 27-Б (FCC_A1, 900/1100 °C) и 27-Б E, nu.
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent.parent
ROOT = HERE.parent.parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

import thermogar_jmatpro_creep as cr  # noqa: E402

SFE_TEST = 0.05
EQ = ROOT / "results" / "wave27_b" / "equilibrium_316l_properties.json"


def _round(value):
    if isinstance(value, float):
        return float(f"{value:.15g}")
    if isinstance(value, dict):
        return {k: _round(v) for k, v in value.items()}
    if isinstance(value, (list, tuple)):
        return [_round(v) for v in value]
    return value


def _rate_dict(r: cr.CreepRateResult) -> dict:
    return {
        "structure": r.structure,
        "T_K": r.temperature_k,
        "sigma_MPa": r.sigma_mpa,
        "sigma_back_MPa": r.sigma_back_mpa,
        "sigma_p_MPa": r.sigma_p_mpa,
        "n": r.n,
        "A": r.prefactor_a,
        "c_el": r.composition_coefficient,
        "matrix_fraction": r.matrix_fraction,
        "total_precip_fraction": r.total_precip_fraction,
        "Vf_prec_group": r.vf_precip_group,
        "sfe_J_m2_input": r.sfe_J_m2,
        "E_GPa": r.E_GPa,
        "G_GPa": r.G_GPa,
        "b_m": r.b_m,
        "diffusion_structure": r.diffusion_structure,
        "D0_avg_m2_s": r.diffusion.d0_avg_m2_s,
        "Q_avg_J_mol": r.diffusion.q_avg_j_mol,
        "D_m2_s": r.diffusion.d_m2_s,
        "D_ratio_term_m2_s": r.diffusion.d_ratio_term_m2_s,
        "D_eff_m2_s": r.diffusion.d_effective_m2_s,
        "covered_fraction": r.diffusion.covered_fraction,
        "shape_factor": r.shape_factor,
        "rate_uncorrected_per_s": r.rate_uncorrected_per_s,
        "rate_correction_applied": r.rate_correction_applied,
        "rate_per_s": r.rate_per_s,
        "rate_10_7_per_s": r.rate_10_7_per_s,
    }


def _rup_dict(r: cr.RuptureResult) -> dict:
    return {
        "a": r.a, "b": r.b, "parameter_keys": list(r.parameter_keys),
        "has_precipitates": r.has_precipitates,
        "rupture_seconds": r.rupture_seconds,
        "rupture_hours": r.rupture_hours,
    }


def main() -> int:
    out: dict = {
        "schema": "thermogar-wave27v-examples-1",
        "notes": [
            "SFE=0.05 J/m2 — тестовый вход, не значение из JMatPro/литературы для 316L.",
            "sigma_p=0 — нижняя оценка: предел текучести выделений в 27-Б не считается.",
            "Числа — расчёт ThermoGar по модели, восстановленной из creep.exe; не выгрузка JMatPro.",
            "elementary inputs: E,G — 27-Б/изотропная связь; D — diffusion.def; b, n, A, поправки — creep.def+creep.exe.",
        ],
        "constants": {
            "R_J_mol_K": cr.R_GAS,
            "b_steel_m": cr.burgers_vector_m(None, "Austenitic Stainless Steel"),
            "b_titanium_m": cr.burgers_vector_m(None, "Titanium Alloy"),
            "b_default_m": cr.burgers_vector_m(None, "Nickel Based Superalloy"),
            "FCC-FE": dict(cr.load_configs().creep_parameters("FCC-FE")),
        },
    }

    # 1. Простой контрольный расчёт FCC-FE: чистое Fe, E=150 GPa, G=60 GPa, SFE=.05.
    pure = []
    for sigma in (80.0, 100.0, 120.0, 150.0):
        r = cr.creep_rate("FCC-FE", 1000.0, sigma, {"Fe": 1.0},
                          sfe_J_m2=SFE_TEST, E_GPa=150.0, G_GPa=60.0)
        rup = cr.rupture_time_hours("FCC-FE", r.rate_per_s)
        pure.append({"sigma_MPa": sigma, "rate": _rate_dict(r), "rupture": _rup_dict(rup)})
    out["pure_fe_FCC_FE_1000K"] = pure

    # 2. Форма по температуре при тех же E,G (T-влияние только D(T) и T в BCC-shape).
    temp = []
    for t in (900.0, 1000.0, 1100.0):
        r = cr.creep_rate("FCC-FE", t, 100.0, {"Fe": 1.0}, sfe_J_m2=SFE_TEST,
                          E_GPa=150.0, G_GPa=60.0)
        temp.append({"T_K": t, "rate_per_s": r.rate_per_s,
                     "D_eff_m2_s": r.diffusion.d_effective_m2_s})
    out["temperature_series_pure_fe"] = temp

    # 3. 316L: равновесие 27-Б. Состав матрицы — первая подрешётка FCC_A1.
    eq = json.loads(EQ.read_text("utf-8"))
    alloy_cases = []
    for T in (1173.15, 1373.15):
        point = next(p for p in eq["points"] if abs(float(p["temperature_k"]) - T) < 1e-6)
        matrix = next(p for p in point["phases"] if p["phase"] == "FCC_A1")
        total_precip = sum(float(p["phase_fraction"]) for p in point["phases"]
                           if p["phase"] != "FCC_A1")
        comp = {str(k).upper(): float(v) for k, v in matrix["site_fractions"][0].items()}
        mod = cr.elastic_moduli_from_27b("FCC_A1", matrix["site_fractions"], T)
        case = {
            "temperature_K": T,
            "temperature_C": float(point["temperature_c"]),
            "phases": [{"phase": p["phase"], "fraction": float(p["phase_fraction"])}
                       for p in point["phases"]],
            "matrix_phase": "FCC_A1",
            "matrix_composition_substitutional": comp,
            "matrix_fraction": float(matrix["phase_fraction"]),
            "total_precip_fraction": total_precip,
            "elastic_from_27b": {"E_GPa": mod.E_GPa, "nu": mod.nu, "G_GPa": mod.G_GPa,
                                 "coverage_E": mod.coverage_E,
                                 "coverage_nu": mod.coverage_nu},
            "inputs": {"sfe_J_m2": SFE_TEST, "sigma_p_MPa": 0.0,
                       "material_type": "Austenitic Stainless Steel"},
            "stress_series": [],
        }
        for sigma in (80.0, 100.0, 120.0, 150.0):
            r, rup = cr.creep_assessment_from_properties(
                "FCC-FE", T, sigma, comp, phase="FCC_A1",
                site_fractions=matrix["site_fractions"], sfe_J_m2=SFE_TEST,
                matrix_fraction=float(matrix["phase_fraction"]),
                total_precip_fraction=total_precip,
                material_type="Austenitic Stainless Steel")
            case["stress_series"].append(
                {"sigma_MPa": sigma, "rate": _rate_dict(r), "rupture": _rup_dict(rup)})
        alloy_cases.append(case)

    # явный back-stress-пример для 316L @900 °C, sigma=100 МПа, sigma_p=50 МПа
    p900 = alloy_cases[0]
    r_pin = cr.creep_rate("FCC-FE", 1173.15, 100.0,
                          p900["matrix_composition_substitutional"],
                          sfe_J_m2=SFE_TEST, E_GPa=p900["elastic_from_27b"]["E_GPa"],
                          G_GPa=p900["elastic_from_27b"]["G_GPa"], sigma_p_mpa=50.0,
                          matrix_fraction=p900["matrix_fraction"],
                          total_precip_fraction=p900["total_precip_fraction"])
    alloy_cases[0]["example_sigma_p_50MPa"] = _rate_dict(r_pin)
    out["316L_wave27b_equilibrium"] = alloy_cases

    # 4. rupture parameter selection demonstration
    out["rupture_selection"] = {
        "FCC-FE": _rup_dict(cr.rupture_time_hours("FCC-FE", 1e-9)),
        "FCC-NI_no_precip_T1100": _rup_dict(cr.rupture_time_hours(
            "FCC-NI", 1e-8, temperature_k=1100.0, has_precipitates=False)),
        "FCC-NI_precip_T1100_ge1034": _rup_dict(cr.rupture_time_hours(
            "FCC-NI", 1e-8, temperature_k=1100.0, has_precipitates=True)),
        "FCC-NI_precip_T1000_lt1034": _rup_dict(cr.rupture_time_hours(
            "FCC-NI", 1e-8, temperature_k=1000.0, has_precipitates=True)),
        "SingleCrystal": _rup_dict(cr.rupture_time_hours(
            "FCC-NI", 1e-8, temperature_k=1100.0, material_name="Single Crystal")),
    }

    out_round = _round(out)
    (HERE / "examples.json").write_text(
        json.dumps(out_round, ensure_ascii=False, indent=1) + "\n", encoding="utf-8", newline="\n")

    lines: list[str] = []
    lines.append("ThermoGar wave 27-V — контрольные числа модели ползучести JMatPro 7")
    lines.append("SFE=0.05 J/m2 и sigma_p=0 — тестовые входы, не свойства 316L из JMatPro.")
    lines.append("Числа — расчёт ThermoGar по модели из creep.exe, не выгрузка JMatPro.")
    lines.append("")
    lines.append("FCC-FE, чистое Fe, T=1000 K, E=150 GPa, G=60 GPa, b=2.48e-10 m:")
    for item in out["pure_fe_FCC_FE_1000K"]:
        rr = item["rate"]
        lines.append(
            f"  sigma={item['sigma_MPa']:>5.1f} MPa: D_eff={rr['D_eff_m2_s']:.6e} m2/s, "
            f"A={rr['A']:.6e}, rate_unc={rr['rate_uncorrected_per_s']:.9e} 1/s, "
            f"rate={rr['rate_per_s']:.9e} 1/s, t_r={item['rupture']['rupture_hours']:.6g} h")
    lines.append("")
    for case in out["316L_wave27b_equilibrium"]:
        lines.append(
            f"316L @ {case['temperature_C']:g} C ({case['temperature_K']:g} K): "
            f"matrix {case['matrix_phase']} f={case['matrix_fraction']:.9f}, "
            f"total_precip={case['total_precip_fraction']:.9f}")
        el = case["elastic_from_27b"]
        lines.append(f"  E={el['E_GPa']:.6f} GPa, nu={el['nu']:.6f}, G={el['G_GPa']:.6f} GPa (27-Б)")
        for item in case["stress_series"]:
            rr = item["rate"]
            lines.append(
                f"  sigma={item['sigma_MPa']:>5.1f} MPa: A={rr['A']:.6e}, "
                f"D_eff={rr['D_eff_m2_s']:.6e} m2/s, rate_unc={rr['rate_uncorrected_per_s']:.9e}, "
                f"rate={rr['rate_per_s']:.9e} 1/s, t_r={item['rupture']['rupture_hours']:.6g} h")
        if "example_sigma_p_50MPa" in case:
            rr = case["example_sigma_p_50MPa"]
            lines.append(
                f"  sigma_p=50 MPa, sigma=100 MPa: sigma0={rr['sigma_back_MPa']:.3f} MPa, "
                f"rate={rr['rate_per_s']:.9e} 1/s")
        lines.append("")
    lines.append("Выбор a,b для t_r (rate в 1/с):")
    for k, v in out["rupture_selection"].items():
        lines.append(f"  {k}: a={v['a']}, b={v['b']}, keys={v['parameter_keys']}, "
                     f"t_r={v['rupture_hours']:.6g} h при rate={1e-9 if k=='FCC-FE' else 1e-8:g} 1/s")
    (HERE / "examples.txt").write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
    print("\n".join(lines))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
