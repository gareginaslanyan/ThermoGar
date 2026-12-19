# -*- coding: utf-8 -*-
"""Тесты загрузчика и расчёта физических свойств JMatPro 7 (волна 27-Б).

Запуск из корня рабочего дерева::

    $env:PYTHONHASHSEED = '0'
    & 'D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe' -B -X utf8 -m pytest tools/test_props_cdb.py -v

Числа-эталоны взяты из текста самих записей CDB (см. docstring каждого теста);
это не подгонка под результат модуля.  Тесты не запускают pycalphad-расчёт
равновесий: они проверяют загрузку таблиц, полиномы, CEF-смешение по
подрешёткам и смешение фаз по долям.
"""
from __future__ import annotations

import hashlib
import json
import math
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))
if str(ROOT / "tools") not in sys.path:
    sys.path.insert(0, str(ROOT / "tools"))

import thermogar_jmatpro_properties as jp  # noqa: E402
import jmatpro_property_export as export  # noqa: E402

R = 8.31446261815324


# ---------------------------------------------------------------------------
# загрузка и целостность
# ---------------------------------------------------------------------------
def test_eight_tables_load_with_expected_counts():
    expected = {
        # public key: (functions, parameters)
        "youngs_modulus": (403, 4093),
        "bulk_modulus": (39, 36),
        "poissons_ratio": (280, 4067),
        "molar_volume": (367, 4415),
        "thermal_conductivity": (454, 8271),  # 342 FUN + 112 XFN; 4283 PAR + 3988 XPR
        "viscosity": (0, 93),
        "surface_tension": (46, 42),
        "hall_petch": (2, 187),
    }
    for public, (n_fun, n_par) in expected.items():
        table = jp.load_property_table(public)
        assert len(table.functions) == n_fun, public
        assert len(table.parameters) == n_par, public
        assert "JMatPro 7" in table.attribution
        assert table.sha256 and len(table.sha256) == 64


def test_manifest_hashes_match_committed_json():
    directory = jp.properties_data_dir()
    manifest = jp.load_manifest()
    assert manifest["schema"] == "thermogar-jmatpro-property-manifest-1"
    assert len(manifest["properties"]) == 8
    for item in manifest["properties"]:
        path = directory / item["json"]
        assert hashlib.sha256(path.read_bytes()).hexdigest() == item["json_sha256"], item["json"]
        payload = json.loads(path.read_text("utf-8"))
        assert payload["schema"] == jp.SCHEMA
        assert payload["name"] == item["name"]
        assert payload["source"]["sha256"] == item["source_sha256"]


def test_export_is_reproducible_from_raw_cdb_when_available(tmp_path):
    source = Path(r"D:\Pets\JMatPro Reverse\extract\decrypted\property")
    if not (source / "Bulk_Modulus.CDB").is_file():
        pytest.skip("расшифрованные исходные CDB недоступны на этой машине")
    export.export_all(source, tmp_path)
    committed = jp.properties_data_dir()
    for name in ("Bulk_Modulus.json", "Hall_Petch.json", "Viscosity.json",
                 "Thermal_Conductivity.json", "Molar_Volume.json"):
        assert (tmp_path / name).read_bytes() == (committed / name).read_bytes(), name


def test_logical_records_keep_comment_inside_record_and_bang_split():
    text = (
        "FUN A 273.15 +1+2*T; 6000.00 N !\n"
        "XPR P(PHASE,FE|CR:VA;0) 273.15 +100-0.2*T;\n"
        "$XPR P(PHASE,FE|CR:VA;0) 273.15 +70-0.1*T; !\n"
        "6000.00 N !\n"
        "PAR P(PHASE,GRAPHITE;0) 273.15 +3+4*T; !\n"
        "6000.00 N !\n"
    )
    comments, records = export.logical_records(text)
    assert len(records) == 3
    assert any("FE|CR" in record and "100-0.2*T" in record and "6000.00" in record
               for record in records)
    assert any("GRAPHITE" in record and "6000.00" in record for record in records)
    assert len(comments) == 1


def test_normalize_expression_known_source_typos():
    fixed, notes = export.normalize_expression("+1E-6+0.5E-12*T*82+2E-17*T**3")
    assert fixed == "+1E-6+0.5E-12*T**2+2E-17*T**3"
    assert notes
    fixed, _ = export.normalize_expression("+0.75*PRFCCCR+0.25*PRFCC V")
    assert fixed == "+0.75*PRFCCCR+0.25*PRFCCV"
    fixed, _ = export.normalize_expression("0.09994E-12*T*2+2.8936E-16*T**3")
    assert fixed == "0.09994E-12*T**2+2.8936E-16*T**3"


def test_normalizations_are_recorded_in_tables():
    thermal = jp.load_property_table("thermal_conductivity")
    molar = jp.load_property_table("molar_volume")
    poisson = jp.load_property_table("poissons_ratio")
    assert len(thermal.normalizations) == 1
    assert len(molar.normalizations) == 14
    assert len(poisson.normalizations) == 2
    assert any("2.7199E-17E-12" in n["raw"] for n in molar.normalizations)


# ---------------------------------------------------------------------------
# полиномы из отчёта (FUN-часть)
# ---------------------------------------------------------------------------
def test_e_fcc_al_formula_from_report_at_three_temperatures():
    table = jp.load_property_table("youngs_modulus")
    for temperature in (300.0, 600.0, 900.0):
        expected = 75.0 - 0.019 * temperature - 2.2e-5 * temperature ** 2
        assert table.evaluate_function("EFCCAL", temperature) == pytest.approx(expected, rel=1e-13)


def test_poisson_fcc_al_formula_from_report():
    table = jp.load_property_table("poissons_ratio")
    for temperature in (300.0, 600.0, 900.0):
        expected = 0.3324 + 1.37e-5 * temperature + 4.03e-8 * temperature ** 2
        assert table.evaluate_function("PRFCCAL", temperature) == pytest.approx(expected, rel=1e-13)
    assert table.evaluate_function("PRFCCAL", 300.0) == pytest.approx(0.340137, rel=1e-12)


def test_thermal_conductivity_fcc_al_base_formula_from_report():
    """SVODKA §1: TCFCCAL = 110 + 0.02*T + 3e-6*T^2 - 12000/T (FUN-часть)."""
    table = jp.load_property_table("thermal_conductivity")
    for temperature in (300.0, 600.0, 900.0):
        expected = 110.0 + 0.02 * temperature + 3.0e-6 * temperature ** 2 - 12000.0 / temperature
        assert table.evaluate_function("TCFCCAL", temperature) == pytest.approx(expected, rel=1e-13)
    # XFN — отдельная «избыточная» часть; полная σ чистой FCC-Al = FUN + XFN.
    assert table.evaluate_function("XTCFCCAL", 300.0) == pytest.approx(
        204.5 - 0.12 * 300.0 - 3.0e-6 * 300.0 ** 2 - 2000.0 / 300.0, rel=1e-13)
    assert table.evaluate_function("TCFCCAL", 300.0) + table.evaluate_function("XTCFCCAL", 300.0) == pytest.approx(
        237.83333333333331, rel=1e-12)


def test_surface_tension_liquid_ag_formula_from_report():
    table = jp.load_property_table("surface_tension")
    for temperature in (1000.0, 1235.0, 1500.0):
        expected = 1200.46 - 0.19 * temperature
        assert table.evaluate_function("STLIQAG", temperature) == pytest.approx(expected, rel=1e-13)
    assert table.evaluate_function("STLIQAG", 1235.0) == pytest.approx(965.81, rel=1e-12)


def test_bulk_modulus_liquid_ag_formula_from_report():
    table = jp.load_property_table("bulk_modulus")
    for temperature in (300.0, 1000.0, 1500.0):
        expected = 114.0 - 0.0631 * temperature
        assert table.evaluate_function("BLIQAG", temperature) == pytest.approx(expected, rel=1e-13)
    assert table.evaluate_function("BLIQAG", 300.0) == pytest.approx(95.07, rel=1e-12)


def test_molar_volume_polynomials_and_typo_normalisation():
    table = jp.load_property_table("molar_volume")
    # MVFCCAL: 9.8252E-6 + 490.7667E-12*T + 0.29328E-12*T**2 + 1.9650E-17*T**3
    t = 600.0
    expected = 9.8252e-6 + 490.7667e-12 * t + 0.29328e-12 * t ** 2 + 1.9650e-17 * t ** 3
    assert table.evaluate_function("MVFCCAL", t) == pytest.approx(expected, rel=1e-14)
    # MVBCCAU содержит опечатку T*82; нормализовано в T**2 и записано в normalizations.
    value = table.evaluate_function("MVBCCAU", 500.0)
    expected = 10.0799e-6 + 405.2115e-12 * 500.0 + 0.03326e-12 * 500.0 ** 2 + 3.0240e-17 * 500.0 ** 3
    assert value == pytest.approx(expected, rel=1e-12)
    assert any("MVBCCAU" in item["where"] for item in table.normalizations)


def test_temperature_outside_cdb_domain_is_rejected():
    table = jp.load_property_table("thermal_conductivity")
    with pytest.raises(jp.PropertyTemperatureError):
        table.evaluate_function("TCFCCAL", 200.0)
    with pytest.raises(jp.PropertyTemperatureError):
        table.evaluate_function("TCFCCAL", 6001.0)
    with pytest.raises(jp.PropertyTemperatureError):
        jp.phase_property("thermal_conductivity", "FCC_A1",
                          ({"AL": 1.0}, {"VA": 1.0}), 100.0)
    with pytest.raises(jp.PropertyTemperatureError):
        jp.phase_property("thermal_conductivity", "FCC_A1",
                          ({"AL": 1.0}, {"VA": 1.0}), 0.0)


# ---------------------------------------------------------------------------
# свойства чистых фаз (Al / Ni / Fe) на 300/600/900 K
# ---------------------------------------------------------------------------
FCC_AL = ({"AL": 1.0}, {"VA": 1.0})
FCC_NI = ({"NI": 1.0}, {"VA": 1.0})
BCC_FE = ({"FE": 1.0}, {"VA": 1.0})
LIQ_AL = ({"AL": 1.0}, {"VA": 1.0})
LIQ_NI = ({"NI": 1.0}, {"VA": 1.0})
LIQ_AG = ({"AG": 1.0}, {"VA": 1.0})


def test_pure_fcc_al_properties_at_three_temperatures():
    expected_e = {300.0: 67.32, 600.0: 55.68, 900.0: 40.08}
    expected_nu = {300.0: 0.340137, 600.0: 0.355128, 900.0: 0.377373}
    # По умолчанию — базовая PAR-модель, т.е. ровно FUN-часть из SVODKA.
    expected_lambda = {300.0: 76.27, 600.0: 103.08, 900.0: 117.09666666666668}
    # Полный вариант с XFN/XPR-слоем (thermal_excess=True): FUN + XFN для Al.
    expected_lambda_excess = {300.0: 237.83333333333331, 600.0: 231.16666666666663,
                              900.0: 208.94444444444446}
    expected_v = {300.0: 9.99935576e-6, 600.0: 1.022948522e-5, 900.0: 1.051877168e-5}
    for temperature in (300.0, 600.0, 900.0):
        e = jp.phase_property("youngs_modulus", "FCC_A1", FCC_AL, temperature)
        nu = jp.phase_property("poissons_ratio", "FCC_A1", FCC_AL, temperature)
        lam = jp.phase_property("thermal_conductivity", "FCC_A1", FCC_AL, temperature)
        vm = jp.phase_property("molar_volume", "FCC_A1", FCC_AL, temperature)
        k = jp.phase_property("hall_petch", "FCC_A1", FCC_AL, temperature)
        assert e.value == pytest.approx(expected_e[temperature], rel=1e-12) and e.coverage == 1.0
        assert nu.value == pytest.approx(expected_nu[temperature], rel=1e-12)
        assert lam.value == pytest.approx(expected_lambda[temperature], rel=1e-12)
        assert lam.value == pytest.approx(lam.components["par_part"], rel=1e-15)
        assert lam.components["xpr_excess_included"] == 0.0
        assert lam.components["xpr_excess_part"] > 0.0  # XFN Al сохранён в таблице
        lam_excess = jp.phase_property("thermal_conductivity", "FCC_A1", FCC_AL,
                                        temperature, thermal_excess=True)
        assert lam_excess.value == pytest.approx(expected_lambda_excess[temperature], rel=1e-12)
        assert lam_excess.value == pytest.approx(lam.components["par_part"] + lam.components["xpr_excess_part"], rel=1e-15)
        assert lam_excess.components["xpr_excess_included"] == 1.0
        assert vm.value == pytest.approx(expected_v[temperature], rel=1e-10)
        assert k.value == pytest.approx(0.06, rel=1e-12)
        assert e.unit == "GPa" and lam.unit == "W/(m*K)" and vm.unit == "m^3/mol"
        assert k.unit == "MPa*m^(1/2)"


def test_pure_fcc_ni_properties_at_three_temperatures():
    expected_e = {300.0: 208.7, 600.0: 192.8, 900.0: 173.3}
    expected_nu = {300.0: 0.32, 600.0: 0.332, 900.0: 0.344}
    # По умолчанию — PAR-часть TCFCCNI = 12 + 0.0214*T.
    expected_lambda = {300.0: 18.42, 600.0: 24.84, 900.0: 31.26}
    # С XFN-слоем (+38.4): 56.82 / 63.24 / 69.66.
    expected_lambda_excess = {300.0: 56.82, 600.0: 63.24, 900.0: 69.66}
    expected_v = {300.0: 6.588900167e-6, 600.0: 6.674038136e-6, 900.0: 6.772099709e-6}
    for temperature in (300.0, 600.0, 900.0):
        assert jp.phase_property("youngs_modulus", "FCC_A1", FCC_NI, temperature).value == pytest.approx(
            expected_e[temperature], rel=1e-12)
        assert jp.phase_property("poissons_ratio", "FCC_A1", FCC_NI, temperature).value == pytest.approx(
            expected_nu[temperature], rel=1e-12)
        assert jp.phase_property("thermal_conductivity", "FCC_A1", FCC_NI, temperature).value == pytest.approx(
            expected_lambda[temperature], rel=1e-12)
        assert jp.phase_property("thermal_conductivity", "FCC_A1", FCC_NI, temperature,
                                 thermal_excess=True).value == pytest.approx(
            expected_lambda_excess[temperature], rel=1e-12)
        assert jp.phase_property("molar_volume", "FCC_A1", FCC_NI, temperature).value == pytest.approx(
            expected_v[temperature], rel=1e-10)
        assert jp.phase_property("hall_petch", "FCC_A1", FCC_NI, temperature).value == pytest.approx(0.22)


def test_pure_bcc_fe_properties_at_three_temperatures():
    # EBCCFE = 171 + 0.15*T - 2.6e-4*T^2 + 7.35e-8*T^3 + 5000/T
    expected_e = {300.0: 211.25116666666665, 600.0: 191.60933333333338, 900.0: 154.53705555555555}
    # PRBCCFE = 0.278 + 4.0e-5*T
    expected_nu = {300.0: 0.29, 600.0: 0.302, 900.0: 0.314}
    # По умолчанию — PAR-часть TCBCCFE = 13.9 + 0.012*T.
    expected_lambda = {300.0: 17.5, 600.0: 21.1, 900.0: 24.7}
    # Полный FUN+XFN: 80.76314 / 53.57312 / 37.97078 (XFN XTCBCCFE).
    expected_lambda_excess = {300.0: 80.76314, 600.0: 53.57312, 900.0: 37.97078}
    expected_v = {300.0: 7.09663979831e-6, 600.0: 7.18175000648e-6, 900.0: 7.28074443437e-6}
    for temperature in (300.0, 600.0, 900.0):
        e = jp.phase_property("youngs_modulus", "BCC_A2", BCC_FE, temperature)
        nu = jp.phase_property("poissons_ratio", "BCC_A2", BCC_FE, temperature)
        lam = jp.phase_property("thermal_conductivity", "BCC_A2", BCC_FE, temperature)
        vm = jp.phase_property("molar_volume", "BCC_A2", BCC_FE, temperature)
        assert e.value == pytest.approx(expected_e[temperature], rel=1e-12)
        assert nu.value == pytest.approx(expected_nu[temperature], rel=1e-12)
        assert lam.value == pytest.approx(expected_lambda[temperature], rel=1e-12)
        assert jp.phase_property("thermal_conductivity", "BCC_A2", BCC_FE, temperature,
                                 thermal_excess=True).value == pytest.approx(
            expected_lambda_excess[temperature], rel=1e-12)
        assert vm.value == pytest.approx(expected_v[temperature], rel=1e-10)
        assert jp.phase_property("hall_petch", "BCC_A2", BCC_FE, temperature).value == pytest.approx(0.6)


def test_pure_liquid_al_and_ni_thermal_and_viscosity():
    for temperature, expected in ((800.0, 85.72), (1000.0, 92.4), (1200.0, 99.08)):
        # TCLIQAL = 59 + 0.0334*T
        assert jp.phase_property("thermal_conductivity", "LIQUID", LIQ_AL, temperature).value == pytest.approx(
            expected, rel=1e-12)
    # TCLIQNI = 10 + 0.0214*T
    assert jp.phase_property("thermal_conductivity", "LIQUID", LIQ_NI, 1800.0).value == pytest.approx(48.52, rel=1e-12)
    assert jp.phase_property("thermal_conductivity", "LIQUID", LIQ_NI, 2000.0).value == pytest.approx(52.8, rel=1e-12)
    eta_al_1000 = jp.phase_property("viscosity", "LIQUID", LIQ_AL, 1000.0)
    assert eta_al_1000.value == pytest.approx(0.155 * math.exp(16500.0 / (R * 1000.0)), rel=1e-12)
    assert eta_al_1000.value == pytest.approx(1.1276814335714647, rel=1e-10)
    assert eta_al_1000.components["A_mPa_s"] == pytest.approx(0.155)
    assert eta_al_1000.components["Q_J_mol"] == pytest.approx(16500.0)
    eta_ni_1800 = jp.phase_property("viscosity", "LIQUID", LIQ_NI, 1800.0)
    assert eta_ni_1800.value == pytest.approx(0.1663 * math.exp(50200.0 / (R * 1800.0)), rel=1e-12)
    assert eta_ni_1800.value == pytest.approx(4.76025126401684, rel=1e-10)


# ---------------------------------------------------------------------------
# смешение по химии: PAR-взаимодействия, XPR-слой, RK, вязкость, σ
# ---------------------------------------------------------------------------
def test_viscosity_ideal_A_and_pair_interaction_Q_linear_liq_alni():
    """LIQUID Al0.5Ni0.5: A = Σ x_i A_i; Q = Σ x_i Q_i + x_Al*x_Ni*37500."""
    temperature = 1600.0
    result = jp.phase_property("viscosity", "LIQUID", ({"AL": 0.5, "NI": 0.5}, {"VA": 1.0}), temperature)
    a_expected = 0.5 * 0.1550 + 0.5 * 0.1663
    q_expected = 0.5 * 16500.0 + 0.5 * 50200.0 + 0.25 * 37500.0
    assert result.components["A_mPa_s"] == pytest.approx(a_expected, rel=1e-13)
    assert result.components["Q_J_mol"] == pytest.approx(q_expected, rel=1e-13)
    assert result.value == pytest.approx(a_expected * math.exp(q_expected / (R * temperature)), rel=1e-12)
    assert result.coverage == pytest.approx(1.0)
    assert result.value == pytest.approx(3.9873248298587156, rel=1e-10)


def test_thermal_conductivity_liq_alni_is_par_only():
    """LIQUID: XPR нет. T = 1000 K, x_Al = 0.3, x_Ni = 0.7:
    λ = x_Al*TCLIQAL + x_Ni*TCLIQNI + x_Al*x_Ni*(-70 - 0.035*T)."""
    temperature = 1000.0
    x_al, x_ni = 0.3, 0.7
    expected = (x_al * (59 + 0.0334 * temperature) + x_ni * (10 + 0.0214 * temperature)
                + x_al * x_ni * (-70 - 0.035 * temperature))
    result = jp.phase_property("thermal_conductivity", "LIQUID",
                               ({"AL": x_al, "NI": x_ni}, {"VA": 1.0}), temperature)
    assert result.value == pytest.approx(expected, rel=1e-12)
    assert result.components["xpr_excess_part"] == 0.0
    assert result.coverage == pytest.approx(1.0)


def test_thermal_conductivity_fcc_alni_excess_layer_and_par_rk():
    """FCC_A1 Al0.2Ni0.8, T = 900 K.

    PAR: Σ x_i*(TC_i) + x_Al*x_Ni*L0, L0 = -110 - 0.035*T, L1 нет.
    XPR: Σ x_i*XFN_i + x_Al**2*x_Ni*XPR(AL|NI=50) + x_Ni**2*x_Al*XPR(NI|AL=12).
    Направленное произведение — принятая интерпретация (см. docstring модуля).
    """
    temperature = 900.0
    x_al, x_ni = 0.2, 0.8
    tc_al, x_al_xfn = 110 + 0.02 * temperature + 3e-6 * temperature ** 2 - 12000 / temperature, (
        204.5 - 0.12 * temperature - 3e-6 * temperature ** 2 - 2000 / temperature)
    tc_ni, x_ni_xfn = 12 + 0.0214 * temperature, 38.4
    l0 = -110 - 0.035 * temperature
    par = x_al * tc_al + x_ni * tc_ni + x_al * x_ni * l0
    excess = (x_al * x_al_xfn + x_ni * x_ni_xfn
              + x_al ** 2 * x_ni * 50.0 + x_ni ** 2 * x_al * 12.0)
    result = jp.phase_property("thermal_conductivity", "FCC_A1",
                               ({"AL": x_al, "NI": x_ni}, {"VA": 1.0}), temperature)
    assert result.components["par_part"] == pytest.approx(par, rel=1e-12)
    assert result.components["xpr_excess_part"] == pytest.approx(excess, rel=1e-12)
    # По умолчанию XPR-слой НЕ добавляется: только PAR-модель (формула SVODKA).
    assert result.value == pytest.approx(par, rel=1e-12)
    assert result.components["xpr_excess_included"] == 0.0
    assert par == pytest.approx(25.787333333333333, rel=1e-10)
    # Полный вариант FUN+XFN+XPR (thermal_excess=True) — для прозрачности слоя.
    full = jp.phase_property("thermal_conductivity", "FCC_A1",
                             ({"AL": x_al, "NI": x_ni}, {"VA": 1.0}), temperature,
                             thermal_excess=True)
    assert full.components["par_part"] == pytest.approx(par, rel=1e-12)
    assert full.components["xpr_excess_part"] == pytest.approx(excess, rel=1e-12)
    assert full.value == pytest.approx(par + excess, rel=1e-12)
    assert full.value == pytest.approx(78.0128888888889, rel=1e-10)
    # Направленные XPR-члены: при обмене Al и Ni вклады x_i**2*x_j*XPR(i|j) разные.
    swapped = (x_ni ** 2 * x_al * 50.0 + x_al ** 2 * x_ni * 12.0)
    assert swapped != pytest.approx(x_al ** 2 * x_ni * 50.0 + x_ni ** 2 * x_al * 12.0)


def test_youngs_fcc_feni_pair_interaction():
    """FCC_A1 Fe0.5Ni0.5, 900 K: E = 0.5*(EFCCFE+EFCCNI) + 0.25*50 (PAR FE,NI;0)."""
    temperature = 900.0
    e_fe = 225 - 0.085 * temperature - 6.70e-6 * temperature ** 2
    e_ni = 221 - 0.035 * temperature - 2.0e-5 * temperature ** 2
    expected = 0.5 * e_fe + 0.5 * e_ni + 0.25 * 50.0
    result = jp.phase_property("youngs_modulus", "FCC_A1",
                               ({"FE": 0.5, "NI": 0.5}, {"VA": 1.0}), temperature)
    assert result.value == pytest.approx(expected, rel=1e-12)
    assert result.value == pytest.approx(170.6865, rel=1e-10)


def test_molar_volume_redlich_kister_degree1_and_degree0_liq_cfe():
    """LIQUID C0.1Fe0.9, 1800 K: учтены L0=-5.30e-6 и L1=-3.79e-6 (RK-степень 1)."""
    temperature = 1800.0
    x_c, x_fe = 0.1, 0.9
    table = jp.load_property_table("molar_volume")
    pure = x_c * table.evaluate_function("MVLIQC", temperature) + x_fe * table.evaluate_function(
        "MVLIQFE", temperature)
    interaction = x_c * x_fe * (-5.30e-6 + (x_c - x_fe) * (-3.79e-6))
    result = jp.phase_property("molar_volume", "LIQUID", ({"C": x_c, "FE": x_fe}, {"VA": 1.0}),
                               temperature)
    assert result.value == pytest.approx(pure + interaction, rel=1e-13)
    assert result.value == pytest.approx(7.46122270224e-6, rel=1e-9)
    # L1 меняет знак при перестановке C и Fe — порядок конституентов ключа важен.
    swapped = x_c * x_fe * (-5.30e-6 + (x_fe - x_c) * (-3.79e-6))
    assert interaction != pytest.approx(swapped)


def test_surface_tension_ideal_mixing_and_unassigned_elements():
    # Ag0.5Au0.5 при 1100 K: 0.5*STLIQAG + 0.5*STLIQAU (STLIQAU = 1503 - 0.25*T)
    temperature = 1100.0
    expected = 0.5 * (1200.46 - 0.19 * temperature) + 0.5 * (1503.0 - 0.25 * temperature)
    result = jp.phase_property("surface_tension", "LIQUID",
                               ({"AG": 0.5, "AU": 0.5}, {"VA": 1.0}), temperature)
    assert result.value == pytest.approx(expected, rel=1e-12)
    assert result.coverage == pytest.approx(1.0)
    # B имеет ST_UN_ASS=0 — это заглушка, а не физический нуль: B не покрыт.
    result = jp.phase_property("surface_tension", "LIQUID",
                               ({"AG": 0.8, "B": 0.2}, {"VA": 1.0}), temperature)
    assert result.value == pytest.approx(1200.46 - 0.19 * temperature, rel=1e-12)
    assert result.coverage == pytest.approx(0.8)
    assert "B" not in result.components
    # Для твёрдой фазы поверхностного натяжения в CDB нет.
    solid = jp.phase_property("surface_tension", "FCC_A1", FCC_AL, 900.0)
    assert solid.value is None and solid.coverage == 0.0
    # Чистый жидкий Ag даёт ровно формулу из отчёта.
    assert jp.phase_property("surface_tension", "LIQUID", LIQ_AG, 1235.0).value == pytest.approx(965.81)


def test_bulk_modulus_only_liquid_is_available():
    value = jp.phase_property("bulk_modulus", "LIQUID", LIQ_AG, 1500.0)
    assert value.value == pytest.approx(114.0 - 0.0631 * 1500.0, rel=1e-12)
    missing = jp.phase_property("bulk_modulus", "FCC_A1", FCC_AL, 300.0)
    assert missing.value is None and missing.coverage == 0.0
    assert "LIQUID" in jp.load_property_table("bulk_modulus").phases()


def test_hall_petch_k_values_and_grain_size_contribution():
    assert jp.phase_property("hall_petch", "FCC_A1", FCC_AL, 300.0).value == pytest.approx(0.06)
    assert jp.phase_property("hall_petch", "FCC_A1", FCC_NI, 300.0).value == pytest.approx(0.22)
    assert jp.phase_property("hall_petch", "BCC_A2", BCC_FE, 300.0).value == pytest.approx(0.6)
    # FCC Al0.5Ni0.5: k = 0.5*0.06 + 0.5*0.22 = 0.14 (слой VA=1)
    mixed = jp.phase_property("hall_petch", "FCC_A1",
                              ({"AL": 0.5, "NI": 0.5}, {"VA": 1.0}), 300.0)
    assert mixed.value == pytest.approx(0.14)
    # σ_y = k/sqrt(d), k в МПа*m^(1/2): d=10 мкм -> 189.737 МПа для BCC Fe (k=0.6)
    assert jp.hall_petch_strengthening(0.6, 10.0) == pytest.approx(0.6 / math.sqrt(1e-5), rel=1e-13)
    assert jp.hall_petch_strengthening(0.6, 10.0) == pytest.approx(189.73665961010275, rel=1e-10)
    assert jp.hall_petch_strengthening(0.06, 10.0) == pytest.approx(18.973665961010276, rel=1e-10)
    assert jp.hall_petch_strengthening(0.6, 1e-5, grain_size_unit="m") == pytest.approx(
        0.6 / math.sqrt(1e-5), rel=1e-13)
    with pytest.raises(jp.JMatProPropertyError):
        jp.hall_petch_strengthening(0.6, 0.0)


def test_partial_constituent_coverage_is_reported_not_silently_renormalised():
    # Второй элемент XX отсутствует в property-базе: вес конечного члена AL:VA = 0.9.
    result = jp.phase_property("youngs_modulus", "FCC_A1",
                               ({"AL": 0.9, "XX": 0.1}, {"VA": 1.0}), 300.0)
    assert result.coverage == pytest.approx(0.9)
    assert result.value == pytest.approx(0.9 * 67.32, rel=1e-12)
    assert result.note


def test_site_fractions_are_normalised_and_validated():
    result = jp.phase_property("youngs_modulus", "FCC_A1",
                               ({"AL": 2.0}, {"VA": 4.0}), 300.0)
    assert result.value == pytest.approx(67.32, rel=1e-12)
    assert result.coverage == pytest.approx(1.0)
    with pytest.raises(jp.JMatProPropertyError):
        jp.phase_property("youngs_modulus", "FCC_A1", ({"AL": -0.1, "NI": 1.1}, {"VA": 1.0}), 300.0)
    with pytest.raises(jp.JMatProPropertyError):
        jp.phase_property("youngs_modulus", "FCC_A1", ({"AL": 0.0}, {"VA": 1.0}), 300.0)


# ---------------------------------------------------------------------------
# смешение фаз по равновесию
# ---------------------------------------------------------------------------
def test_alloy_mixture_weighted_by_phase_fractions():
    phases = [
        jp.EquilibriumPhase("FCC_A1", 0.7, FCC_AL),
        jp.EquilibriumPhase("BCC_A2", 0.3, BCC_FE),
    ]
    temperature = 900.0
    e = jp.alloy_mixture("youngs_modulus", phases, temperature)
    assert e.value == pytest.approx(0.7 * 40.08 + 0.3 * 154.53705555555555, rel=1e-10)
    assert e.covered_fraction == pytest.approx(1.0)
    assert e.missing_phases == () and e.unit == "GPa"
    lam = jp.alloy_mixture("thermal_conductivity", phases, temperature)
    assert lam.value == pytest.approx(0.7 * 117.09666666666668 + 0.3 * 24.7, rel=1e-10)
    lam_excess = jp.alloy_mixture("thermal_conductivity", phases, temperature, thermal_excess=True)
    assert lam_excess.value == pytest.approx(
        0.7 * 208.94444444444446 + 0.3 * 37.97078, rel=1e-10)
    # K есть только у LIQUID: у твёрдой смеси значения нет.
    k = jp.alloy_mixture("bulk_modulus", phases, temperature)
    assert k.value is None and k.covered_fraction == 0.0
    assert k.missing_phases == ("BCC_A2", "FCC_A1")


def test_alloy_mixture_reports_missing_phase_and_normalises_over_covered():
    phases = [
        {"phase": "FCC_A1", "phase_fraction": 0.6, "site_fractions": [dict(x) for x in FCC_AL]},
        {"phase": "BCC_A2", "phase_fraction": 0.2, "site_fractions": [dict(x) for x in BCC_FE]},
        {"phase": "UNOBTAINIUM", "phase_fraction": 0.2, "site_fractions": [{"X": 1.0}]},
    ]
    temperature = 900.0
    result = jp.alloy_mixture("youngs_modulus", phases, temperature)
    assert result.covered_fraction == pytest.approx(0.8)
    assert result.missing_phases == ("UNOBTAINIUM",)
    assert result.value == pytest.approx((0.6 * 40.08 + 0.2 * 154.53705555555555) / 0.8, rel=1e-10)
    assert result.available


def test_calculate_equilibrium_properties_returns_every_property_for_phases_and_alloy():
    phases = [
        jp.EquilibriumPhase("FCC_A1", 0.5, ({"AL": 0.9, "NI": 0.1}, {"VA": 1.0})),
        jp.EquilibriumPhase("LIQUID", 0.5, ({"AL": 1.0}, {"VA": 1.0})),
    ]
    result = jp.calculate_equilibrium_properties(phases, 1000.0)
    assert result.temperature_k == 1000.0
    assert [row.phase for row in result.phases] == ["FCC_A1", "LIQUID"]
    assert set(result.alloy) == set(jp.PROPERTY_TABLES)
    for public in jp.PROPERTY_TABLES:
        for row in result.phases:
            assert public in row.properties
        assert result.alloy[public].property == public
    # Теплопроводность: 0.5*λ_FCC(Al0.9Ni0.1) + 0.5*λ_LIQ(Al)
    fcc = result.phases[0].properties["thermal_conductivity"].value
    liquid = result.phases[1].properties["thermal_conductivity"].value
    assert result.alloy["thermal_conductivity"].value == pytest.approx(0.5 * fcc + 0.5 * liquid, rel=1e-13)
    assert result.alloy["thermal_conductivity"].covered_fraction == pytest.approx(1.0)
    # Вязкость FCC_A1 с Al/Ni есть (A,Q в CDB), LIQUID тоже.
    assert result.phases[0].properties["viscosity"].value is not None
    assert result.alloy["youngs_modulus"].value == pytest.approx(0.5 * result.phases[0].properties[
        "youngs_modulus"].value + 0.5 * result.phases[1].properties["youngs_modulus"].value, rel=1e-13)


def test_unknown_property_and_unknown_function_raise():
    with pytest.raises(jp.JMatProPropertyError):
        jp.load_property_table("not_a_property")
    table = jp.load_property_table("thermal_conductivity")
    with pytest.raises(jp.JMatProPropertyError):
        table.evaluate_function("NO_SUCH_FUNCTION", 300.0)
    with pytest.raises(jp.JMatProPropertyError):
        jp.alloy_mixture("youngs_modulus", [], 300.0)


# ---------------------------------------------------------------------------
# 28-З: роль XFN/XPR в теплопроводности (сверка с открытыми данными)
# ---------------------------------------------------------------------------
def test_thermal_xfn_xpr_is_electronic_excess_for_pure_metals():
    """PAR — решёточная часть; PAR+XFN/XPR — полная λ. Сверка с литературой.

    Полный вариант (thermal_excess=True) даёт физическую λ чистых металлов:
    Al ~237, Fe ~80, Ti ~22 Вт/(м·К) (Engineering ToolBox/TPRC, см.
    results/wave28_z/).  PAR-база для чистых металлов занижена в 2–4 раза.
    """
    al_full = jp.phase_property("thermal_conductivity", "FCC_A1", FCC_AL, 300.0,
                                thermal_excess=True)
    assert al_full.value == pytest.approx(237.83333333333331, rel=1e-12)
    assert abs(al_full.value - 237.0) < 3.0
    fe_full = jp.phase_property("thermal_conductivity", "BCC_A2", BCC_FE, 300.0,
                                thermal_excess=True)
    assert fe_full.value == pytest.approx(80.76314, rel=1e-12)
    assert abs(fe_full.value - 80.0) < 4.0
    ti_full = jp.phase_property("thermal_conductivity", "HCP_A3",
                                ({"TI": 1.0}, {"VA": 1.0}), 300.0, thermal_excess=True)
    assert abs(ti_full.value - 22.0) < 4.0
    # PAR-база (по умолчанию) для чистых металлов — только решёточная часть
    assert jp.phase_property("thermal_conductivity", "FCC_A1", FCC_AL, 300.0).value == pytest.approx(76.27)


def test_thermal_par_base_matches_316l_kim_1975_and_excess_overpredicts():
    """PAR-база для 316L ~ Kim 1975 (ANL-75-55, DOI 10.2172/4152287); XFN/XPR завышает.

    Состав FCC_A1 316L — из 27-Б (thermal_excess_diagnostic.json).  Полный
    вариант даёт 34–40 Вт/(м·К) против 13.96 при 300 K у Kim — аддитивный
    электронный избыток не учитывает рост электросопротивления сплава.
    """
    sites = (
        {"CR": 0.18532347400004973, "FE": 0.6427952742290873, "MN": 0.017641303350973265,
         "MO": 0.01544316057448937, "NI": 0.12431949920183812, "SI": 0.014477288643562247},
        {"C": 0.001066603323269921, "VA": 0.9989333966767301},
    )
    base_300 = jp.phase_property("thermal_conductivity", "FCC_A1", sites, 300.0)
    full_300 = jp.phase_property("thermal_conductivity", "FCC_A1", sites, 300.0,
                                 thermal_excess=True)
    assert abs(base_300.value - 13.96) < 1.0            # Kim 1975 Table 10, 300 K
    assert full_300.value > 30.0                        # завышение (34.3)
    # 900 °C (1173.15 K): PAR остаётся в диапазоне 316L, полный — нет
    base_900 = jp.phase_property("thermal_conductivity", "FCC_A1", sites, 1173.15)
    assert 20.0 < base_900.value < 30.0
    assert jp.phase_property("thermal_conductivity", "FCC_A1", sites, 1173.15,
                             thermal_excess=True).value > base_900.value + 10.0
