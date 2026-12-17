# -*- coding: utf-8 -*-
"""Контрольные числа волны 27-Е: SFE/APB, LSW, Coffin–Manson.

Запуск из корня рабочего дерева::

    $env:PYTHONHASHSEED = '0'
    & 'D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe' -B -X utf8 results/wave27_e/scripts/demo_wave27e.py

Пишет ``results/wave27_e/examples.json`` и ``examples.txt``.
Никаких pycalphad/exe/приложения: числа берутся из thermo_examples.json
(он получен отдельно, scripts/thermo_examples.py) и модулей app/.
"""
from __future__ import annotations

import json
import math
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "app"))

import thermogar_jmatpro_coarsen as co  # noqa: E402
import thermogar_jmatpro_fatigue as fa  # noqa: E402
import thermogar_jmatpro_sfe as sfe  # noqa: E402

OUT_DIR = Path(__file__).resolve().parent.parent
THERMO = json.loads((OUT_DIR / "thermo_examples.json").read_text("utf-8"))
EQ_316L = json.loads((ROOT / "results" / "wave27_a" / "equilibrium_316L_1173.15K.json").read_text("utf-8"))
PROPS_316L = json.loads((ROOT / "results" / "wave27_b" / "equilibrium_316l_properties.json").read_text("utf-8"))


def thermo_row(temperature_k: float) -> dict:
    return next(row for row in THERMO["rows"]
                if abs(row["temperature_k"] - temperature_k) < 1e-9)


def apb_section() -> dict:
    row = thermo_row(1000.0)
    args = ["NI", "AL"], [0.75, 0.25], row["energy_gamma_fcc_formation_j_mol"], row[
        "energy_gamma_prime_formation_j_mol"]
    w = sfe.apb_weights(*args)
    apb = sfe.apb_energy_111(*args)
    eq3 = sfe.apb_l12_111_j_m2(*w, 0.36)
    eq4 = sfe.apb_l12_001_j_m2(w[1], w[2], 0.36)
    return {
        "system": "Ni-25 at.% Al (stoichiometric Ni3Al, ordered L1₂), T=1000 K",
        "energy_inputs_status": "[В] p3=E_form(FCC), p4=E_form(L1₂) from TDB Ni.tdb (pycalphad); "
                                "the exe takes two unlabelled doubles from temp/strength.in",
        "p3_energy_gamma_j_mol": args[2],
        "p4_energy_gamma_prime_j_mol": args[3],
        "w1_j_mol": w[0], "w2_j_mol": w[1], "w3_j_mol": w[2],
        "dCalcAPBE_result_j_m2": apb,
        "eq3_from_code_W_j_m2": eq3,
        "eq4_from_code_W_j_m2": eq4,
        "ratio_code_to_eq3": apb / eq3,
        "all_temperatures": [
            {"temperature_k": r["temperature_k"], "apb_111_j_m2": r["apb_111_j_m2"],
             "energy_gamma_fcc_formation_j_mol": r["energy_gamma_fcc_formation_j_mol"],
             "energy_gamma_prime_formation_j_mol": r["energy_gamma_prime_formation_j_mol"]}
            for r in THERMO["rows"]],
    }


def sfe_section() -> dict:
    row = thermo_row(1000.0)
    cfg = sfe.load_sfe_config()["example_pure_ni_1000K"]
    got = sfe.sfe_from_gibbs(row["g_fcc_ni_pure_j_mol"], row["g_hcp_ni_pure_j_mol"],
                             row["molar_volume_fcc_ni_m3_mol"])
    return {
        "system": "pure Ni, T=1000 K",
        "status": "[В] gamma = coefficient*rho_111*(G_HCP-G_FCC); coefficient=1; PDF only names "
                  "the Gibbs energy difference, gives no formula/coefficient",
        "g_fcc_j_mol": row["g_fcc_ni_pure_j_mol"],
        "g_hcp_j_mol": row["g_hcp_ni_pure_j_mol"],
        "delta_g_hcp_minus_fcc_j_mol": row["delta_g_hcp_minus_fcc_ni_j_mol"],
        "molar_volume_fcc_m3_mol": row["molar_volume_fcc_ni_m3_mol"],
        "lattice_parameter_m": sfe.fcc_lattice_parameter_m(row["molar_volume_fcc_ni_m3_mol"]),
        "molar_area_111_m2_per_mol": sfe.molar_area_111_m2_per_mol(row["molar_volume_fcc_ni_m3_mol"]),
        "sfe_j_m2": got,
        "sfe_mJ_per_m2": got * 1000.0,
        "config_example_j_m2": cfg["sfe_j_m2_coefficient_1"],
        "all_temperatures": [
            {"temperature_k": r["temperature_k"],
             "delta_g_hcp_minus_fcc_j_mol": r["delta_g_hcp_minus_fcc_ni_j_mol"],
             "molar_volume_fcc_m3_mol": r["molar_volume_fcc_ni_m3_mol"],
             "sfe_j_m2": r["sfe_pure_ni_j_m2_coefficient_1"]}
            for r in THERMO["rows"]],
        "warning": "SFE in this toy model rises with T (127.8->147.6 mJ/m², 800->1400 K); "
                   "common experiment sees the opposite trend. No magnetic/interface term. "
                   "Not calibrated to JMatPro FaultBox.",
    }


def coarsening_section() -> dict:
    sigma, d, vm, na, nb, temp = 0.2, 1.0e-17, 7.0e-6, 0.05, 0.18, 1173.15
    k = co.coarsen_rate_k(sigma, d, vm, na, nb, temp)
    rate = co.d_coarsen_rate_cal(sigma, d, na, vm, 2.0, nb, temp)
    r0 = 10e-9
    synthetic = {
        "label": "synthetic tutorial inputs (not a JMatPro output)",
        "sigma_j_m2": sigma, "d_eff_m2_s": d, "vm_m3_mol": vm,
        "n_alpha": na, "n_beta": nb, "temperature_k": temp, "phi": 2.0,
        "k_m3_s": k, "dCoarsenRateCal_nm_h_minus_one_third": rate,
        "radius_from_10nm_after_100h_m": co.radius_from_k(r0, k, 360000.0),
        "radius_from_10nm_after_100h_nm": co.radius_from_k(r0, k, 360000.0) * 1e9,
        "k_roundtrip_from_code_rate": co.k_from_code_rate(rate),
    }
    # Иллюстрация на данных 27-А/27-Б/27-В для 316L@900°C, M23C6.
    # Состав M23C6 по подрешёткам 20:3:6 из 27-Б (site_fractions):
    p900 = next(p for p in PROPS_316L["points"] if abs(p["temperature_c"] - 900.0) < 1e-6)
    fcc = next(ph for ph in p900["phases"] if ph["phase"] == "FCC_A1")
    m23c6 = next(ph for ph in p900["phases"] if ph["phase"] == "M23C6")
    mat = fcc["site_fractions"][0]
    sub = m23c6["site_fractions"]          # 3 подрешётки: 20:3:6 (Fe.tdb PHASE M23C6)
    n_alpha = sum(mat.get(el, 0.0) for el in ("FE", "CR", "MO", "NI"))
    n_beta = (20.0 * sum(sub[0].get(el, 0.0) for el in ("FE", "CR", "MO", "NI"))
              + 3.0 * sum(sub[1].get(el, 0.0) for el in ("FE", "CR", "MO", "NI"))) / 29.0
    props = next(pp for pp in p900["phase_properties"] if pp["phase"] == "M23C6")
    vm_m23c6 = props["properties"]["molar_volume"]["value"]
    d_coarse = co.coarse_effective_diffusivity("Austenitic Stainless Steel",
                                               EQ_316L["mole_fractions"], 1173.15)
    sigma_316l, sigma_how = co.interfacial_energy_for_alloy("Austenitic Stainless Steel", "M23C6")
    k2 = co.coarsen_rate_k(sigma_316l, d_coarse, vm_m23c6, n_alpha, n_beta, 1173.15)
    rate2 = co.d_coarsen_rate_cal(sigma_316l, d_coarse, n_alpha, vm_m23c6, 2.0, n_beta, 1173.15)
    illustrative = {
        "label": "[В]-иллюстрация: 316L@900°C, M23C6; входы 27-А/27-Б/27-В; НЕ выгрузка JMatPro "
                 "и НЕ проверенный прогноз",
        "alloy": "Austenitic Stainless Steel", "phase": "M23C6",
        "temperature_k": 1173.15,
        "sigma_j_m2": sigma_316l, "sigma_origin": sigma_how,
        "d_eff_coarse_diffcalc0_m2_s": d_coarse,
        "vm_m23c6_m3_mol": vm_m23c6,
        "n_alpha_FeCrMoNi_matrix": n_alpha,
        "n_beta_FeCrMoNi_M23C6_20_3_6": n_beta,
        "k_m3_s": k2, "dCoarsenRateCal_nm_h_minus_one_third": rate2,
        "radius_from_10nm_after_100h_nm": co.radius_from_k(10e-9, k2, 360000.0) * 1e9,
        "comment": "Vm(M23C6)=1.9e-4 м³/моль — молярный объём FORMULA UNIT (20+3+6 атомов); "
                   "Nβ — сумма Fe,Cr,Mo,Ni по подрешёткам 20:3:6 из site_fractions 27-Б; "
                   "такой вход в coarsening.in не проверен. sigma=0.3 — заглушка самого exe "
                   "для Austenitic (IFE отсутствует).",
    }
    return {"synthetic": synthetic, "illustrative_316l": illustrative}


def fatigue_section() -> dict:
    hx = fa.preset("Hastelloy X", 816.0)
    s304 = fa.preset("Stainless Steel 304", 430.0, row=0)
    return {
        "status": "only the formula and Tables 1-3 of the PDF; no native exe code; "
                  "b,c are user-defined in the JMatPro GUI",
        "hastelloy_x_816c_N100_amplitude": fa.strain_amplitude(hx, 200.0),
        "hastelloy_x_816c_N100_range": fa.strain_range(hx, 200.0),
        "ss304_430c_10cpm_row0_N100_amplitude": fa.strain_amplitude(s304, 200.0),
        "ss304_430c_10cpm_row0_N100_range": fa.strain_range(s304, 200.0),
        "ss304_430c_10cpm_row0_amplitude_table": [
            {"reversals_2N": rev, "cycles_N": rev / 2.0,
             "amplitude": fa.strain_amplitude(s304, rev)}
            for rev in (2.0, 200.0, 2000.0, 2e4, 2e5, 2e6)
        ],
        "inverse_example": {
            "parameters": "SS304 430C row0",
            "amplitude": 0.01,
            "cycles_to_failure": fa.cycles_to_failure(s304, 0.01),
            "back_check_amplitude": fa.strain_amplitude(s304, 2.0 * fa.cycles_to_failure(s304, 0.01)),
        },
        "fit_exponents": fa.load_config()["fit_exponents"],
    }


def _fmt(value):
    if isinstance(value, float):
        return f"{value:.12g}"
    return str(value)


def _write_text(document: dict) -> None:
    lines = ["Волна 27-Е — контрольные числа (расчёт ThermoGar, не выгрузка JMatPro GUI)", ""]
    a = document["apb"]
    lines += ["APB (dCalcAPBE, heist.exe; статья CALPHAD-Ni-super eq.1-4)", f"  {a['system']}",
              f"  p3={_fmt(a['p3_energy_gamma_j_mol'])} Дж/моль, p4={_fmt(a['p4_energy_gamma_prime_j_mol'])} Дж/моль",
              f"  W1={_fmt(a['w1_j_mol'])}, W2={_fmt(a['w2_j_mol'])}, W3={_fmt(a['w3_j_mol'])} Дж/моль",
              f"  dCalcAPBE APB[111] = {_fmt(a['dCalcAPBE_result_j_m2'])} Дж/м²",
              f"  eq.3 с W из кода (a=0.36 нм) = {_fmt(a['eq3_from_code_W_j_m2'])} Дж/м² "
              f"(отношение code/eq3 = {_fmt(a['ratio_code_to_eq3'])})",
              "  по T: " + "; ".join(f"{r['temperature_k']:.0f}K -> {_fmt(r['apb_111_j_m2'])}" for r in a["all_temperatures"]),
              "  (при 1400 K наша подстановка даёт отрицательное число — [В]-назначение p3/p4 не подтверждено)", ""]
    s = document["sfe"]
    lines += ["SFE (из ΔG FCC−HCP; в PDF только фраза, без формулы)", f"  {s['system']}",
              f"  G_FCC={_fmt(s['g_fcc_j_mol'])}, G_HCP={_fmt(s['g_hcp_j_mol'])}, ΔG={_fmt(s['delta_g_hcp_minus_fcc_j_mol'])} Дж/моль",
              f"  Vm={_fmt(s['molar_volume_fcc_m3_mol'])} м³/моль, a={_fmt(s['lattice_parameter_m'])} м, "
              f"A_111={_fmt(s['molar_area_111_m2_per_mol'])} м²/моль",
              f"  γ_SFE (coefficient=1) = {_fmt(s['sfe_j_m2'])} Дж/м² = {_fmt(s['sfe_mJ_per_m2'])} мДж/м²",
              "  по T: " + "; ".join(f"{r['temperature_k']:.0f}K -> {_fmt(r['sfe_j_m2']*1000)} мДж/м²" for r in s["all_temperatures"]),
              "  ВНИМАНИЕ: тренд с T в этой игрушечной модели положительный; не калибровано.", ""]
    c = document["coarsening"]["synthetic"]
    lines += ["LSW-укрупнение — синтетический пример (tutorial inputs, не JMatPro output)",
              f"  σ={c['sigma_j_m2']} Дж/м², D={c['d_eff_m2_s']} м²/с, Vm={c['vm_m3_mol']} м³/моль, "
              f"Nα={c['n_alpha']}, Nβ={c['n_beta']}, T={c['temperature_k']} K, φ={c['phi']}",
              f"  k = {_fmt(c['k_m3_s'])} м³/с",
              f"  dCoarsenRateCal = {_fmt(c['dCoarsenRateCal_nm_h_minus_one_third'])} нм·ч^(−1/3)",
              f"  r(t=100 ч) из r0=10 нм = {_fmt(c['radius_from_10nm_after_100h_nm'])} нм", ""]
    il = document["coarsening"]["illustrative_316l"]
    lines += ["316L@900°C M23C6 — иллюстрация [В], входы 27-А/27-Б/27-В (НЕ прогноз)",
              f"  σ={_fmt(il['sigma_j_m2'])} ({il['sigma_origin']}), D={_fmt(il['d_eff_coarse_diffcalc0_m2_s'])} м²/с, "
              f"Vm={_fmt(il['vm_m23c6_m3_mol'])} м³/моль",
              f"  Nα={_fmt(il['n_alpha_FeCrMoNi_matrix'])}, Nβ={_fmt(il['n_beta_FeCrMoNi_M23C6_20_3_6'])}",
              f"  k={_fmt(il['k_m3_s'])} м³/с, rate={_fmt(il['dCoarsenRateCal_nm_h_minus_one_third'])} нм·ч^(−1/3), "
              f"r(100ч из 10нм)={_fmt(il['radius_from_10nm_after_100h_nm'])} нм", ""]
    f = document["fatigue"]
    lines += ["Coffin–Manson (Strain_life_relationship.pdf, таблицы 1–3; кода exe нет)",
              f"  Hastelloy X 816°C, N=100: Δε/2={_fmt(f['hastelloy_x_816c_N100_amplitude'])}, "
              f"Δε={_fmt(f['hastelloy_x_816c_N100_range'])}",
              f"  SS304 430°C 10cpm row0, N=100: Δε/2={_fmt(f['ss304_430c_10cpm_row0_N100_amplitude'])}, "
              f"Δε={_fmt(f['ss304_430c_10cpm_row0_N100_range'])}",
              "  SS304 430°C row0: " + "; ".join(
                  f"N={_fmt(r['cycles_N'])} -> {_fmt(r['amplitude'])}" for r in f["ss304_430c_10cpm_row0_amplitude_table"]),
              f"  обращение: амплитуда 0.01 -> N={_fmt(f['inverse_example']['cycles_to_failure'])} "
              f"(обратно {_fmt(f['inverse_example']['back_check_amplitude'])})", "",
              "b,c — фиты пользователя (fatigueplot.html: remain user-defined); σf'=σu, εf'=εf — подход статьи."]
    (OUT_DIR / "examples.txt").write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")


def main() -> None:
    document = {
        "schema": "thermogar-wave27e-examples-1",
        "warning": "All numbers are ThermoGar calculations; no JMatPro executable or GUI was run.",
        "apb": apb_section(),
        "sfe": sfe_section(),
        "coarsening": coarsening_section(),
        "fatigue": fatigue_section(),
    }
    (OUT_DIR / "examples.json").write_text(
        json.dumps(document, ensure_ascii=False, indent=1) + "\n", encoding="utf-8", newline="\n")
    _write_text(document)
    print("wrote", OUT_DIR / "examples.json", "and examples.txt")
    print("APB", document["apb"]["dCalcAPBE_result_j_m2"])
    print("SFE", document["sfe"]["sfe_mJ_per_m2"])
    print("k", document["coarsening"]["synthetic"]["k_m3_s"])
    print("rate", document["coarsening"]["synthetic"]["dCoarsenRateCal_nm_h_minus_one_third"])


if __name__ == "__main__":
    main()
