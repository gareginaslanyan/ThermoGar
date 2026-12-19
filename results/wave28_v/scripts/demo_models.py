# -*- coding: utf-8 -*-
"""Демо-числа вкладки «Модели» (волна 28-В).

Прогоняет шесть блоков по составу 316L (jm_fe) и стали 5140, как в отчёте.
Запуск из корня рабочего дерева::

    $env:PYTHONHASHSEED = '0'
    & 'D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe' -B -X utf8 results/wave28_v/scripts/demo_models.py
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]  # scripts -> wave28_v -> results -> root
APP = ROOT / "app"
sys.path.insert(0, str(APP))

import thermogar_jmatpro_inputs as ji  # noqa: E402
import thermogar_jmatpro_models_report as mr  # noqa: E402
import thermogar_jmatpro_creep as jcreep  # noqa: E402
import thermogar_jmatpro_ttt as jttt  # noqa: E402
import thermogar_jmatpro_temper as jtemper  # noqa: E402
import thermogar_jmatpro_coarsen as jcoarsen  # noqa: E402

OUT = Path(__file__).resolve().parent.parent

# 316L (27-Б/27-А): Fe баланс, Cr 17.3, Ni 13.1, Mo 2.66, Mn 1.74, Si 0.73, C 0.023.
COMP_316L = {
    "FE": 64.447, "CR": 17.3, "NI": 13.1, "MO": 2.66,
    "MN": 1.74, "SI": 0.73, "C": 0.023,
}
# 5140 (27-Г): Fe баланс, C 0.42, Mn 0.68, Si 0.16, Cr 0.93.
COMP_5140 = {"FE": 97.81, "C": 0.42, "MN": 0.68, "SI": 0.16, "CR": 0.93}

family = "fe"
database = ji.jmatpro_database(family=family)
phases = ("FCC_A1", "BCC_A2", "M23C6", "CHI_A12")


def dump(name: str, value) -> None:
    print(f"== {name} ==")
    print(json.dumps(value, ensure_ascii=False, indent=2, default=str))
    print()


summary: dict = {}

# --- 316L @ 900 °C: входы равновесия (один расчёт) ---
inp = ji.equilibrium_inputs(COMP_316L, 1173.15, database=database, family=family,
                            phases=phases, compute_sfe=True)
summary["equilibrium_316l_900"] = inp.as_dict()

# --- ползучесть ---
creep_block = mr.build_creep_report(
    COMP_316L, structure="FCC-FE", temperature_k=1173.15, sigma_mpa=100.0,
    E_GPa=inp.youngs_modulus_gpa, G_GPa=inp.shear_modulus_gpa,
    sfe_J_m2=inp.sfe.sfe_j_m2, sigma_p_mpa=inp.sigma_p_mpa,
)
summary["creep_316l_900"] = creep_block

# --- кривая течения ---
flow_block = mr.build_flow_report(
    COMP_316L, material="General Steel", structure="FCC-FE", temperature_k=1173.15,
    strain=0.1, strain_rate_per_s=3.33e-5, sigma02_mpa=inp.sigma_y_mpa,
    E_GPa=inp.youngs_modulus_gpa, G_GPa=inp.shear_modulus_gpa,
    sfe_J_m2=inp.sfe.sfe_j_m2, sigma_p_mpa=inp.sigma_p_mpa,
)
summary["flow_316l_900"] = flow_block

# --- SFE ---
summary["sfe_316l_900"] = mr.sfe_summary(
    sfe_j_m2=inp.sfe.sfe_j_m2, delta_g_j_mol=inp.sfe.delta_g_j_mol,
    temperature_k=inp.sfe.temperature_k, g_fcc_j_mol=inp.sfe.g_fcc_j_mol,
    g_hcp_j_mol=inp.sfe.g_hcp_j_mol,
)

# --- отпуск 5140 (матрица — черновой тестовый вход, как в 27-Ж: coldfire FERRITE RT) ---
matrix = jtemper.MatrixProperties(80e9, 170e9, 210e9, 0.3)
temper_block = mr.build_temper_report(
    carbon_wt_percent=0.42, temperature_k=773.15, time_s=3600.0, matrix=matrix,
)
summary["temper_5140"] = temper_block

# --- TTT/CCT 5140 ---
thermo = jttt.thermo_inputs_pycalphad(
    COMP_5140, tdb_path=str(ji.JMATPRO_DB_DIR / "Fe.tdb"),
    start_temp_K=1123.15, stop_temp_K=823.15, step_K=25.0,
)
ttt_block = mr.build_ttt_report(
    COMP_5140, TFs_K=thermo["TFs"], TPs_K=thermo["TPs"],
    veq_T=thermo["veq_T"], veq_F=thermo["veq_F"], start_temp_K=1123.15, grain=8.0,
)
summary["ttt_5140"] = {
    "thermo": {k: thermo[k] for k in ("TFs", "TPs", "thresholds")},
    "report": ttt_block,
}

# --- реаустенитизация (316L — аустенитный; ожидаем Ae1 None) ---
reaus_phases = tuple(p for p in ("FCC_A1", "BCC_A2", "CEMENTITE", "M23C6", "CHI_A12")
                     if p in {str(x).upper() for x in database.phases})
reaus_eq = ji.reaustenitisation_equilibrium_inputs(
    COMP_316L, database=database, family=family, phases=reaus_phases,
)
summary["reaus_316l"] = reaus_eq.as_dict()

# --- LSW (316L, D_eff из diffusion.def, σ — заглушка) ---
d_eff = jcoarsen.coarse_effective_diffusivity(
    mr.coarsen_alloy_name("General Steel"), COMP_316L, 1173.15)
coarsen_block = mr.build_coarsen_report(
    sigma_j_m2=0.3, d_eff_m2_s=d_eff, v_molar_m3_mol=7e-6,
    n_alpha=0.05, n_beta=0.18, temperature_k=1173.15,
    r0_m=10e-9, time_s=100 * 3600.0,
)
summary["coarsen_316l"] = coarsen_block

# --- усталость (синтетические σu/εf, пользовательские b/c) ---
fatigue_block = mr.build_fatigue_report(
    sigma_u_mpa=1000.0, epsilon_f_prime=0.2, E_GPa=200.0, b=-0.07, c=-0.75,
    total_strain_range=0.02,
)
summary["fatigue"] = fatigue_block

# Итоговый JSON.
(OUT / "examples.json").write_text(
    json.dumps(summary, ensure_ascii=False, indent=2, default=str), encoding="utf-8")

# Ключевые числа одной строкой.
print("equilibrium 316L@900:", "E=", round(inp.youngs_modulus_gpa, 4),
      "G=", round(inp.shear_modulus_gpa, 4), "sigma_y=", round(inp.sigma_y_mpa, 4),
      "SFE=", round(inp.sfe.sfe_j_m2 * 1000, 3), "mJ/m2")
print("creep:", "eps_dot=", f'{creep_block["values"]["rate_per_s"]:.6g}',
      "1/s", "t_r=", f'{creep_block["values"]["rupture_hours"]:.6g}', "h")
print("flow:", "DDG=", f'{flow_block["values"]["ddg_mpa"]:.4f}',
      "DDC=", f'{flow_block["values"]["ddc_mpa"]:.4f}',
      "механизм=", flow_block["values"]["mechanism"])
print("temper:", "YS=", f'{temper_block["values"]["yield_strength_mpa"]:.3f}',
      "TS=", f'{temper_block["values"]["tensile_strength_mpa"]:.3f}',
      "Hv=", f'{temper_block["values"]["hardness_hv"]:.3f}',
      "HRc=", f'{temper_block["values"]["hardness_hrc"]:.3f}')
print("TTT 5140:", "Ms=", round(ttt_block["values"]["Ms_C"], 2),
      "Bs=", round(ttt_block["values"]["Bs_C"], 2),
      "TFs=", round(ttt_block["values"]["TFs_C"], 2),
      "TPs=", round(ttt_block["values"]["TPs_C"], 2))
print("coarsen:", "r(100h)=", f'{coarsen_block["values"]["radius_nm"]:.4f}', "nm")
print("fatigue:", "N=", f'{fatigue_block["values"]["cycles_N"]:.4g}', "циклов")
print("WROTE", OUT / "examples.json")
