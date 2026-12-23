# -*- coding: utf-8 -*-
"""Тесты слоя «экраны моделей» (волна 28-В).

Проверяет чистый слой ``app/thermogar_jmatpro_models_report.py``, который
готовит данные шести блоков вкладки «Модели» из входов равновесия 28-Г.
Тесты не запускают pycalphad и не импортируют Streamlit: каждый блок
прогоняется на фикстуре (синтетические входы, сверенные с числами волн 27).

Проверяется честность чисел:

* каждый из шести блоков рендерится на фикстуре и даёт конечные значения;
* ``quality`` каждого входа — только ``данные`` или ``оценка``, и ``sources``
  заполнены;
* ошибки входа не глотаются (сталь, VeqF, структура, цементит, b/c усталости);
* прочерк и причина для недоступного блока (несталь, HCP-ZR/BCC-ZR).

Запуск из корня рабочего дерева::

    $env:PYTHONHASHSEED = '0'
    & 'D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe' -B -X utf8 -m pytest tools/test_tab_models.py -v
"""
from __future__ import annotations

import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

import thermogar_jmatpro_models_report as report  # noqa: E402
from thermogar_jmatpro_temper import MatrixProperties  # noqa: E402


# ---------------------------------------------------------------------------
# фикстуры
# ---------------------------------------------------------------------------
def steel_5140() -> dict[str, float]:
    """Сталь 5140 (Fe–0.42C–0.68Mn–0.16Si–0.93Cr, масс.%)."""
    return {"FE": 97.65, "C": 0.42, "MN": 0.68, "SI": 0.16, "CR": 0.93}


def veq_table() -> tuple[list[float], list[float]]:
    """Синтетическая таблица VeqF(T) для TTT/CCT (не pycalphad)."""
    return (
        [1173.15, 1123.15, 1073.15, 1023.15, 973.15, 923.15, 873.15, 823.15],
        [0.0, 0.0, 0.0, 0.01, 0.2, 0.5, 0.8, 0.9],
    )


def matrix_ferrite() -> MatrixProperties:
    """Матрица феррита при RT (как в примерах 27-Ж, тестовый вход)."""
    return MatrixProperties(80e9, 170e9, 210e9, 0.3)


# ---------------------------------------------------------------------------
# 1. TTT/CCT
# ---------------------------------------------------------------------------
def test_ttt_report_steel_5140():
    veq_t, veq_f = veq_table()
    block = report.build_ttt_report(
        steel_5140(), TFs_K=1023.15, TPs_K=998.15, veq_T=veq_t, veq_F=veq_f,
        start_temp_K=1123.15, grain=8.0,
    )
    assert block["available"] is True
    # Ms и Bs — контрольные числа 27-Г.
    assert block["values"]["Ms_C"] == pytest.approx(335.2155, rel=1e-4)
    assert block["values"]["Bs_C"] == pytest.approx(577.3628, rel=1e-4)
    # Носы TTT — конечные (T, время) для феррита/перлита/бейнита.
    for phase in ("ferrite", "pearlite", "bainite"):
        nose = block["ttt_nose"][phase]
        assert nose is not None
        assert nose[0] > 0.0 and nose[1] > 0.0
    # CCT: выбрано 6 кривых, у каждой есть колонки стартов.
    assert len(block["cct"]) == 6
    first = block["cct"][0]
    for key in ("ferrite_start_K", "pearlite_start_K", "bainite_start_K"):
        assert key in first
    # Качество и источники.
    assert block["quality"]["Ms"] == "данные"
    assert block["quality"]["TFs"] == "оценка"
    assert block["sources"]["times"]


def test_ttt_report_not_steel_unavailable():
    block = report.build_ttt_report(
        {"NI": 100.0}, TFs_K=1000.0, TPs_K=900.0,
        veq_T=[1100.0, 800.0], veq_F=[0.0, 1.0],
    )
    assert block["available"] is False
    assert "сталь" in block["reason"]


def test_ttt_report_requires_veq():
    with pytest.raises(ValueError):
        report.build_ttt_report(steel_5140(), TFs_K=1023.15, TPs_K=998.15)


# ---------------------------------------------------------------------------
# 1б. TTP M(C,N)
# ---------------------------------------------------------------------------
def ttp_thermo_fixture() -> dict:
    """Синтетические таблицы «T Veq DG HM» M(C,N) (демо-вход 30-Б)."""
    temps = [1300.0 - 25.0 * i for i in range(17)]
    veq = [0.0 if t >= 1200.0 else min(0.01 * (1200.0 - t) / 30.0 + 0.002, 0.02)
           for t in temps]
    dg = [0.0 if t >= 1200.0 else 8000.0 * (1200.0 - t) / 300.0 for t in temps]
    hm = [0.0 if t >= 1200.0 else 30000.0 for t in temps]
    return {"temperatures_K": temps, "veq": veq,
            "delta_gm_j_mol": dg, "delta_hm_j_mol": hm}


def test_ttp_report_available():
    comp = {"FE": 67.0, "CR": 18.0, "NI": 12.0, "MN": 1.5, "MO": 0.5,
            "SI": 0.5, "C": 0.08, "N": 0.02, "NB": 0.4}
    block = report.build_ttp_report(comp, solution_temperature_k=1300.0,
                                    **ttp_thermo_fixture())
    assert block["available"] is True
    # Обе модели дали носы по доле 0.001.
    for name in ("M(C,N) GB", "M(C,N) Matrix"):
        nose = block["noses"][name]
        assert nose is not None
        assert nose[0] > 0.0 and nose[1] > 0.0
    # Строки кривых: время 0.001 и 0.999 для обеих моделей.
    assert len(block["rows"]) == 17
    first_active = next(r for r in block["rows"]
                        if r["M(C,N) GB;t0"] > 0.0)
    assert first_active["M(C,N) GB;t1"] > first_active["M(C,N) GB;t0"]
    # Качество: кинетика и диффузия — данные, термодинамика — оценка.
    assert block["quality"]["ttp_times"] == "данные"
    assert block["quality"]["ttp_veq"] == "оценка"
    assert block["quality"]["ttp_diff"] == "данные"
    assert block["sources"]["ttp_times"]


def test_ttp_report_not_steel_unavailable():
    block = report.build_ttp_report({"NI": 100.0}, **ttp_thermo_fixture())
    assert block["available"] is False
    assert "Fe" in block["reason"]


def test_ttp_report_all_holes_unavailable():
    """Без физичного M(C,N) (все точки пустые) — честный недоступный блок."""
    thermo = ttp_thermo_fixture()
    block = report.build_ttp_report(
        {"FE": 99.0, "C": 0.5, "MN": 0.5},  # без Nb/Ti/V и без N
        temperatures_K=thermo["temperatures_K"],
        veq=[0.0] * len(thermo["temperatures_K"]),
        delta_gm_j_mol=[0.0] * len(thermo["temperatures_K"]),
        delta_hm_j_mol=[0.0] * len(thermo["temperatures_K"]),
    )
    assert block["available"] is False
    assert "не дала физичного M(C,N)" in block["reason"]


# ---------------------------------------------------------------------------
# 2. Ползучесть
# ---------------------------------------------------------------------------
def test_creep_report_fcc_control_numbers():
    block = report.build_creep_report(
        {"FE": 100.0}, structure="FCC-FE", temperature_k=1000.0, sigma_mpa=100.0,
        E_GPa=150.0, G_GPa=60.0, sfe_J_m2=0.05,
    )
    assert block["available"] is True
    # Контрольные числа 27-В (чистое Fe, FCC-FE, T=1000 K, σ=100 МПа).
    assert block["values"]["rate_per_s"] == pytest.approx(2.235358539454e-10, rel=1e-6)
    assert block["values"]["rupture_hours"] == pytest.approx(30908.55, rel=1e-4)
    assert block["quality"]["rate"] == "данные"
    assert block["quality"]["sfe"] == "оценка"
    assert block["quality"]["sigma_p"] == "оценка"


def test_creep_report_unsupported_structure():
    block = report.build_creep_report(
        {"ZR": 100.0}, structure="HCP-ZR", temperature_k=1000.0, sigma_mpa=100.0,
        E_GPa=100.0, G_GPa=40.0,
    )
    assert block["available"] is False
    assert "HCP-ZR" in block["reason"]


def test_creep_report_curve_present_and_monotonic():
    block = report.build_creep_report(
        {"FE": 100.0}, structure="FCC-FE", temperature_k=1000.0, sigma_mpa=100.0,
        E_GPa=150.0, G_GPa=60.0, sfe_J_m2=0.05,
    )
    assert block["available"] is True
    curve = block["curve"]
    assert len(curve["time_h"]) == 101
    assert curve["time_h"][0] == 0.0
    assert len(curve["strain"]) == 101
    assert all(a < b for a, b in zip(curve["strain"], curve["strain"][1:]))
    # разложение по стадиям заполнено и сумма совпадает с полной деформацией
    for i in range(101):
        total = (curve["strain_primary"][i] + curve["strain_secondary"][i]
                 + curve["strain_tertiary"][i])
        assert curve["strain"][i] == pytest.approx(
            block["values"]["initial_strain"] + total, rel=1e-12)
    assert block["values"]["strain_at_rupture"] == pytest.approx(
        curve["strain"][-1], rel=1e-9)
    assert block["values"]["initial_strain"] == pytest.approx(100.0 / 150000.0, rel=1e-12)
    assert block["values"]["is_ratio"] == 3.0
    assert block["quality"]["curve"] == "данные"


def test_creep_report_unknown_structure_raises():
    with pytest.raises(Exception):
        report.build_creep_report(
            {"FE": 100.0}, structure="BOGUS", temperature_k=1000.0, sigma_mpa=100.0,
            E_GPa=150.0, G_GPa=60.0, sfe_J_m2=0.05,
        )


# ---------------------------------------------------------------------------
# 3. Кривая течения
# ---------------------------------------------------------------------------
def test_flow_report_ddg_ddc_and_mechanism():
    block = report.build_flow_report(
        {"FE": 100.0}, material="General Steel", structure="FCC-FE",
        temperature_k=1173.15, strain=0.1, strain_rate_per_s=3.33e-5,
        sigma02_mpa=90.179, E_GPa=127.641, G_GPa=47.719, sfe_J_m2=0.075,
    )
    assert block["available"] is True
    values = block["values"]
    assert values["ddg_mpa"] > 0.0
    assert values["ddc_mpa"] > 0.0
    assert values["controlling_mpa"] == pytest.approx(
        min(values["ddg_mpa"], values["ddc_mpa"]), rel=1e-9)
    assert values["mechanism"] in ("DDG/deform", "DDC/creep")
    assert block["quality"]["ddg"] == "данные"
    assert block["quality"]["sfe"] == "оценка"


def test_flow_report_strain_monotonic():
    first = report.build_flow_report(
        {"FE": 100.0}, material="General Steel", structure="FCC-FE",
        temperature_k=1173.15, strain=0.01, strain_rate_per_s=3.33e-5,
        sigma02_mpa=90.179, E_GPa=127.641, G_GPa=47.719, sfe_J_m2=0.075,
    )
    second = report.build_flow_report(
        {"FE": 100.0}, material="General Steel", structure="FCC-FE",
        temperature_k=1173.15, strain=0.1, strain_rate_per_s=3.33e-5,
        sigma02_mpa=90.179, E_GPa=127.641, G_GPa=47.719, sfe_J_m2=0.075,
    )
    assert second["values"]["ddg_mpa"] > first["values"]["ddg_mpa"]


# ---------------------------------------------------------------------------
# 4. Отпуск
# ---------------------------------------------------------------------------
def test_temper_report_5140_control_numbers():
    block = report.build_temper_report(
        carbon_wt_percent=0.42, temperature_k=773.15, time_s=3600.0,
        matrix=matrix_ferrite(),
    )
    assert block["available"] is True
    values = block["values"]
    # Контрольные числа 27-Ж (5140, T=773.15 K, t=3600 с).
    assert values["yield_strength_mpa"] == pytest.approx(852.207, rel=1e-4)
    assert values["tensile_strength_mpa"] == pytest.approx(1111.417, rel=1e-4)
    assert values["hardness_hv"] == pytest.approx(354.403, rel=1e-4)
    assert values["hardness_hrc"] == pytest.approx(36.251, rel=1e-4)
    assert values["radius_nm"] == pytest.approx(69.222, rel=1e-3)
    assert values["m3c_fraction"] == pytest.approx(0.062915, rel=1e-4)
    assert block["quality"]["ys"] == "данные"
    assert block["sources"]["matrix"]


def test_temper_no_cementite_raises():
    with pytest.raises(Exception):
        report.build_temper_report(
            carbon_wt_percent=0.0, temperature_k=773.15, time_s=3600.0,
            matrix=matrix_ferrite(),
        )


# ---------------------------------------------------------------------------
# 5. Реаустенитизация
# ---------------------------------------------------------------------------
_REAUS_T = [1000.0, 1050.0, 1100.0]
_REAUS_F = [0.0, 0.4, 1.0]


def test_reaus_report_equilibrium_only():
    block = report.build_reaus_report(
        ae1_K=1000.0, full_austenite_K=1100.0, pearlite_fraction=0.25,
        ferrite_fraction=0.75, a_eq_T=_REAUS_T, a_eq_F=_REAUS_F,
    )
    assert block["available"] is True
    assert block["kinetic_computed"] is False
    assert len(block["a_eq"]["T_K"]) == 3
    assert block["values"]["ae1_K"] == 1000.0
    assert block["quality"]["ae1"] == "оценка"
    assert block["quality"]["a_eq"] == "данные"
    assert block["kinetic"] is None
    assert block["driving_forces"] is None
    assert "pycalphad" in block["note"]
    assert block["quality"]["dG"] == "оценка"


def test_reaus_report_kinetic_with_driving_forces():
    block = report.build_reaus_report(
        ae1_K=1000.0, full_austenite_K=1100.0, pearlite_fraction=0.25,
        ferrite_fraction=0.75, a_eq_T=_REAUS_T, a_eq_F=_REAUS_F,
        driving_T=[1000.0, 1100.0], dG_PTOA=[30.0, 300.0],
        dG_FATOA=[10.0, 100.0], heating_rates_K_per_s=(1.0,),
        final_temperature_K=1150.0,
    )
    assert block["kinetic_computed"] is True
    curve = block["kinetic"]["curve"]
    assert curve  # CHT-траектория непуста
    near_1000 = [p for p in curve if abs(p["T_K"] - 1000.15) < 0.6]
    assert near_1000
    # Контрольное число 27-З: f_A(1000.15 K) ≈ 0.000547.
    assert near_1000[0]["austenite"] == pytest.approx(0.0005469752, rel=1e-4)
    # Режим кривых (calc_type=0): TTA-сводка не считается.
    assert block["kinetic"]["tta"] is None
    # Но CHT-кривые и TTA по скоростям (для экрана) присутствуют.
    assert len(block["kinetic"]["curves"]) == 1
    assert block["kinetic"]["curves"][0]["rate_K_s"] == 1.0
    assert block["kinetic"]["tta_curves"][0]["rate_K_s"] == 1.0
    assert block["kinetic"]["tta_curves"][0]["start_K"] is not None
    assert block["driving_forces"]["dG_PTOA_J_per_mol"] == [30.0, 300.0]
    assert block["quality"]["dG"] == "оценка"


def test_reaus_report_driving_meta_marks_estimate_and_method():
    meta = {
        "quality": "оценка",
        "sources": {"dG_PTOA": "createIN [Н]: max(0, GM_eq(F+C)-GM(A)); pycalphad — оценка"},
        "method": "createIN 0x426f9e -> pycalphad",
        "pearlite_fraction": 0.09, "ferrite_fraction": 0.91,
        "g_austenite_j_mol": [-40000.0, -40000.0],
        "g_ferrite_j_mol": [-39900.0, -39900.0],
        "g_ferrite_cementite_equilibrium_j_mol": [-39950.0, -39950.0],
        "g_ferrite_austenite_equilibrium_j_mol": [-40000.0, -40000.0],
    }
    block = report.build_reaus_report(
        ae1_K=1000.0, full_austenite_K=1100.0, pearlite_fraction=0.09,
        ferrite_fraction=0.91, a_eq_T=_REAUS_T, a_eq_F=_REAUS_F,
        driving_T=[1000.0, 1100.0], dG_PTOA=[30.0, 300.0],
        dG_FATOA=[10.0, 100.0], heating_rates_K_per_s=(1.0, 10.0),
        final_temperature_K=1150.0, driving_meta=meta,
    )
    assert block["quality"]["dG"] == "оценка"
    assert "createIN" in block["sources"]["dG"]
    assert block["driving_forces"]["quality"] == "оценка"
    assert block["driving_forces"]["method"] == "createIN 0x426f9e -> pycalphad"
    assert block["driving_forces"]["g_austenite_j_mol"] == [-40000.0, -40000.0]
    assert len(block["kinetic"]["curves"]) == 2
    rates = [row["rate_K_s"] for row in block["kinetic"]["curves"]]
    assert rates == [1.0, 10.0]
    assert len(block["kinetic"]["tta_curves"]) == 2


def test_reaus_report_partial_driving_forces_raise():
    with pytest.raises(ValueError):
        report.build_reaus_report(
            ae1_K=1000.0, full_austenite_K=1100.0, pearlite_fraction=0.25,
            ferrite_fraction=0.75, a_eq_T=_REAUS_T, a_eq_F=_REAUS_F,
            driving_T=[1000.0, 1100.0], dG_PTOA=[30.0, 300.0],
        )


# ---------------------------------------------------------------------------
# 6. SFE / LSW / усталость
# ---------------------------------------------------------------------------
def test_sfe_summary_is_estimate():
    block = report.sfe_summary(
        sfe_j_m2=0.134498, delta_g_j_mol=4451.2, temperature_k=1000.0,
    )
    assert block["values"]["sfe_mJ_m2"] == pytest.approx(134.498, rel=1e-6)
    assert block["values"]["delta_g_j_mol"] == pytest.approx(4451.2)
    assert block["quality"]["sfe"] == "оценка"
    assert "не калибрована" in block["note"]


def test_coarsen_report_lsw_control_numbers():
    block = report.build_coarsen_report(
        sigma_j_m2=0.2, d_eff_m2_s=1e-17, v_molar_m3_mol=7e-6,
        n_alpha=0.05, n_beta=0.18, temperature_k=1173.15,
        r0_m=10e-9, time_s=100 * 3600.0,
    )
    assert block["available"] is True
    # Контрольные числа 27-Е.
    assert block["values"]["k_m3_s"] == pytest.approx(1.79294911155e-27, rel=1e-6)
    assert block["values"]["radius_nm"] == pytest.approx(86.466443, rel=1e-4)
    assert block["quality"]["sigma"] == "оценка"
    assert block["quality"]["d_eff"] == "данные"


def test_fatigue_report_life_and_quality():
    block = report.build_fatigue_report(
        sigma_u_mpa=1000.0, epsilon_f_prime=0.2, E_GPa=200.0,
        b=-0.07, c=-0.75, total_strain_range=0.02,
    )
    assert block["available"] is True
    values = block["values"]
    assert values["cycles_N"] > 0.0
    assert values["reversals_2n"] == pytest.approx(2.0 * values["cycles_N"], rel=1e-9)
    assert block["quality"]["b"] == "оценка"
    assert block["quality"]["c"] == "оценка"
    assert "пользовательск" in block["sources"]["b"]


def test_fatigue_invalid_b_raises():
    with pytest.raises(Exception):
        report.build_fatigue_report(
            sigma_u_mpa=1000.0, epsilon_f_prime=0.2, E_GPa=200.0,
            b=0.07, c=-0.75, total_strain_range=0.02,
        )


# ---------------------------------------------------------------------------
# прочерк и качество
# ---------------------------------------------------------------------------
def test_format_number_dash():
    assert report.format_number(None) == "—"
    assert report.format_number(float("nan")) == "—"
    assert report.format_number(float("inf")) == "—"
    assert report.format_number(76.27) == "76.27"


def test_is_steel_composition():
    assert report.is_steel_composition({"FE": 90.0, "C": 0.4}) is True
    assert report.is_steel_composition({"FE": 90.0}) is False
    assert report.is_steel_composition({"NI": 100.0}) is False


def test_all_quality_labels_are_data_or_estimate():
    veq_t, veq_f = veq_table()
    blocks = [
        report.build_ttt_report(
            steel_5140(), TFs_K=1023.15, TPs_K=998.15, veq_T=veq_t, veq_F=veq_f),
        report.build_creep_report(
            {"FE": 100.0}, structure="FCC-FE", temperature_k=1000.0,
            sigma_mpa=100.0, E_GPa=150.0, G_GPa=60.0, sfe_J_m2=0.05),
        report.build_flow_report(
            {"FE": 100.0}, material="General Steel", structure="FCC-FE",
            temperature_k=1173.15, strain=0.1, strain_rate_per_s=3.33e-5,
            sigma02_mpa=90.179, E_GPa=127.641, G_GPa=47.719, sfe_J_m2=0.075),
        report.build_temper_report(
            carbon_wt_percent=0.42, temperature_k=773.15, time_s=3600.0,
            matrix=matrix_ferrite()),
        report.build_reaus_report(
            ae1_K=1000.0, full_austenite_K=1100.0, pearlite_fraction=0.25,
            ferrite_fraction=0.75, a_eq_T=_REAUS_T, a_eq_F=_REAUS_F),
        report.sfe_summary(sfe_j_m2=0.1, delta_g_j_mol=1000.0, temperature_k=1000.0),
        report.build_coarsen_report(
            sigma_j_m2=0.2, d_eff_m2_s=1e-17, v_molar_m3_mol=7e-6,
            n_alpha=0.05, n_beta=0.18, temperature_k=1173.15,
            r0_m=10e-9, time_s=3600.0),
        report.build_fatigue_report(
            sigma_u_mpa=1000.0, epsilon_f_prime=0.2, E_GPa=200.0,
            b=-0.07, c=-0.75, total_strain_range=0.02),
    ]
    for block in blocks:
        for label in block["quality"].values():
            assert label in ("данные", "оценка")
        assert block["sources"], "sources не заполнены"


def test_alloy_presets_resolve_to_creep_structure():
    from thermogar_jmatpro_creep import resolve_structure
    for alloy in report.ALLOY_PRESETS:
        structure = resolve_structure(alloy)
        assert structure


# ---------------------------------------------------------------------------
# 7. Ti и γ′/γ″ (волна 30-В)
#
# Полная кривая ползучести — канон 30-Г: её отчёт и UI проверяют
# test_creep_report_curve_present_and_monotonic выше. Дублирующий отчёт
# 30-В build_full_creep_curve_report при слиянии убран.
# ---------------------------------------------------------------------------
def test_ti_strength_report():
    block = report.build_ti_strength_report(1.0, 2.0, 3.0, 4.0, 5.0, 6.0)
    assert block["available"] is True
    assert block["values"]["sigma_mpa"] == pytest.approx(-10.857142857142854, rel=1e-12)
    assert block["quality"]["sigma_ti"] == "данные"
    assert block["quality"]["ti_inputs"] == "оценка"
    assert block["sources"]["sigma_ti"] and block["sources"]["ti_inputs"]


def test_precipitate_strength_report_gamma_prime_and_double_prime():
    block = report.build_precipitate_strength_report(
        1000.0, 300.0, 200.0, "BCC-FE", ["Fe"], [1.0],
        gamma_kind=report.GAMMA_PRIME,
    )
    assert block["available"] is True
    assert block["values"]["sigma_mpa"] == pytest.approx(87.26253625694125, rel=1e-11)
    assert block["values"]["gamma_kind"] == "gamma_prime"
    assert block["quality"]["gamma_precip"] == "данные"
    assert block["quality"]["precip_rt"] == "оценка"
    # γ″ — другой результат
    block_dp = report.build_precipitate_strength_report(
        1000.0, 300.0, 200.0, "BCC-FE", ["Fe"], [1.0],
        gamma_kind=report.GAMMA_DOUBLE_PRIME,
    )
    assert block_dp["values"]["gamma_kind"] == "gamma_double_prime"
    assert block_dp["values"]["sigma_mpa"] != pytest.approx(
        block["values"]["sigma_mpa"], rel=1e-6)


def test_new_report_blocks_quality_labels_are_data_or_estimate():
    blocks = [
        report.build_ti_strength_report(1.0, 2.0, 3.0, 4.0, 5.0, 6.0),
        report.build_precipitate_strength_report(
            1000.0, 300.0, 200.0, "BCC-FE", ["Fe"], [1.0]),
    ]
    for block in blocks:
        for label in block["quality"].values():
            assert label in ("данные", "оценка")
        assert block["sources"], "sources не заполнены"

# 30-И: рендер Ti/γ′/γ″ в «Моделях»
# ---------------------------------------------------------------------------
def test_ti_strength_input_errors():
    """Ошибки входа dTiStrength не глотаются (e=0, знаменатель a·r+c=0)."""
    from thermogar_jmatpro_flow import FlowModelError

    with pytest.raises(FlowModelError):
        report.build_ti_strength_report(1.0, 2.0, 3.0, 4.0, 0.0, 6.0)  # e = 0
    with pytest.raises(FlowModelError):
        report.build_ti_strength_report(0.0, 2.0, 0.0, 4.0, 5.0, 6.0)  # a·r + c = 0


def test_precipitate_strength_input_errors():
    """Ошибки входа dHTSol-overload не глотаются (длины, температура)."""
    from thermogar_jmatpro_flow import FlowModelError

    with pytest.raises(FlowModelError):
        # elements/fractions разной длины.
        report.build_precipitate_strength_report(
            1000.0, 300.0, 200.0, "BCC-FE", ["Fe"], [1.0, 2.0])
    with pytest.raises(FlowModelError):
        # temperature_k <= 0.
        report.build_precipitate_strength_report(
            0.0, 300.0, 200.0, "BCC-FE", ["Fe"], [1.0])
    with pytest.raises(FlowModelError):
        # пустые элементы.
        report.build_precipitate_strength_report(
            1000.0, 300.0, 200.0, "BCC-FE", [], [])


def test_ti_and_precip_blocks_wired_in_models_tab():
    """Блоки Ti и γ′/γ″ вложены в «Кривую течению», отдельной подвкладки нет."""
    import ast

    source = Path(ROOT / "app" / "thermogar_tab_models.py").read_text("utf-8")
    tree = ast.parse(source)
    names = {node.name for node in ast.walk(tree)
             if isinstance(node, ast.FunctionDef)}
    assert "_render_ti_strength_block" in names
    assert "_render_precipitate_strength_block" in names
    render = next(node for node in ast.walk(tree)
                  if isinstance(node, ast.FunctionDef)
                  and node.name == "render_models_tab")
    body = ast.unparse(render)
    # Вложены в «Кривую течению» двумя раскрытиями.
    assert "Прочность Ti (dTiStrength)" in body
    assert "Прочность γ′/γ″ (dHTSol-overload)" in body
    assert "_render_ti_strength_block(services=services)" in body
    assert "_render_precipitate_strength_block(services=services)" in body
    # Список подвкладок — снова семь, без отдельной «Прочность Ti и γ′/γ″».
    tabs_call = next(node for node in ast.walk(tree)
                     if isinstance(node, ast.Call)
                     and isinstance(node.func, ast.Attribute)
                     and node.func.attr == "tabs")
    tabs = [ast.literal_eval(item) for item in tabs_call.args[0].elts]
    assert len(tabs) == 7
    assert "Прочность Ti и γ′/γ″" not in tabs
    assert "Кривая течения" in tabs


# 30-Е: база по умолчанию — JMatPro, поэтому вкладка «Модели» доступна сразу
# ---------------------------------------------------------------------------
def test_default_database_is_jmatpro_and_models_tab_is_available():
    """Новый сеанс открывается на jm_ni; «Модели» — только для баз JMatPro.

    До 30-Е новым сеансом была mc_fe, и вкладка «Модели» показывала отказ
    «Для этой базы данных моделей нет». Теперь база по умолчанию — jm_ni,
    то есть модели ДОЛЖНЫ быть доступны без выбора другой базы.
    """
    from thermogar_app_texts import DATABASE_DEFINITIONS, DEFAULT_DATABASE_KEY
    from thermogar_jmatpro_report import is_jmatpro_database

    assert DEFAULT_DATABASE_KEY == "jm_ni"
    assert DEFAULT_DATABASE_KEY in DATABASE_DEFINITIONS
    assert is_jmatpro_database(DEFAULT_DATABASE_KEY) is True
    # У моделей есть никелевое семейство: по умолчанию не steel-only.
    assert "Nickel Based Superalloy" in report.ALLOY_PRESETS
    creep = report.build_creep_report(
        {"NI": 100.0}, structure="FCC-NI", temperature_k=1000.0,
        sigma_mpa=100.0, E_GPa=150.0, G_GPa=60.0, sfe_J_m2=0.05,
    )
    assert creep["available"] is True, creep.get("reason")
    assert creep["values"]["rate_per_s"] > 0.0
