# -*- coding: utf-8 -*-
"""Тесты волны 27-Ж: отпуск JMatPro 7 (temper.exe) и configs/jmatpro_temper.

Контрольные числа — расчёт ThermoGar по восстановленной модели, не выгрузка
JMatPro.  Матричные свойства (G=80 ГПа, B=170 ГПа, E=210 ГПа, nu=0.3) —
тестовый вход, а не измеренные свойства конкретной стали: в exe они берутся
из coldfire.out (getYS 0x4280ee).  Углерод 0.42 масс.% — состав стали 5140
из TTT_CCT_Steels.pdf (Fig.1), как в волне 27-Г.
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

import thermogar_jmatpro_temper as temper  # noqa: E402

CFG = ROOT / "configs" / "jmatpro_temper"
SRC = Path(r"D:\JMatPro7")
RESULTS = ROOT / "results" / "wave27_zh"

MATRIX = temper.MatrixProperties(
    shear_modulus_pa=80e9,
    bulk_modulus_pa=170e9,
    youngs_modulus_pa=210e9,
    poisson_ratio=0.3,
)

EXE_DEFAULTS = {
    "TaylorFactor": 3.1,
    "BurgersVector": 2.51e-10,
    "NumberNucleationSite": 5e21,
    "D0_CarbonDiffusion": 4.25e-8,
    "Q_CarbonDiffusion": -85000.0,
    "GasConstant": 8.3145,
    "MolarVolumeCementite": 7.16e-6,
    "InterfacialEnergyCementite": 1.0,
    "DeltaCementite": 0.03096,
    "CoherencyCementite": 0.89,
}


def _sha(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


# ---------------------------------------------------------------------------
# Конфиги, атрибуция, манифест
# ---------------------------------------------------------------------------


def test_config_files_and_manifest():
    for name in ("sh_cfg.json", "temper_model.json", "_manifest.json"):
        assert (CFG / name).is_file(), name
    manifest = json.loads((CFG / "_manifest.json").read_text(encoding="utf-8"))
    assert manifest["schema"] == "thermogar-jmatpro-temper-manifest-1"
    assert "JMatPro 7" in manifest["attribution"]
    assert "Sente Software" in manifest["attribution"]
    assert manifest["counts"] == {
        "sh_cfg_entries": 100,
        "sh_cfg_groups": 8,
        "global_defaults": 10,
        "literal_groups": 7,
    }
    for item in manifest["files"]:
        path = CFG / item["name"]
        assert path.stat().st_size == item["bytes"]
        assert _sha(path) == item["sha256"]
    assert manifest["raw_sources"]["sh.cfg"]["sha256"] == (
        "f902d609b7f52fc6260ee20b98e2a9e417c6a7f49be73cda28299762b81e9208")
    assert manifest["raw_sources"]["sh.cfg"]["bytes"] == 4346
    assert manifest["raw_sources"]["temper.exe"]["sha256"] == (
        "d67100312ee87ef74ad267b70120869163203f0f9cc8391af8d67362663c9d73")
    assert manifest["raw_sources"]["temper.exe"]["bytes"] == 2340234
    model = temper.load_model()
    assert model["schema"] == "thermogar-jmatpro-temper-model-1"
    assert "JMatPro 7" in model["attribution"]


def test_sh_cfg_raw_entries():
    payload = temper.load_sh_cfg()
    assert payload["entry_count"] == 100
    assert payload["source"]["bytes"] == 4346
    assert payload["source"]["lines"] == 120
    counts = payload["counts"]
    assert counts["groups"] == 8
    assert counts["comments"] == 6
    entries = payload["entries"]
    assert len(entries) == 100
    assert [e["group"] for e in entries].count("maxValue") == 30
    for group in ("CoefA", "CoefB", "CoefC", "CoefD", "CoefE", "FStrA", "FStrB"):
        assert [e["group"] for e in entries].count(group) == 10
    # Записи перенесены дословно, включая raw и номер строки.
    first = entries[0]
    assert first["line"] == 6
    assert first["key"] == "CoefA-Martensitic Stainless Steel"
    assert first["value_text"] == "0.1634"
    assert first["value_float"] == 0.1634
    assert first["raw"] == "[CoefA-Martensitic Stainless Steel]=0.1634"
    by_group = payload["by_group"]
    assert by_group["CoefA"]["General Steel"] == 0.1675
    assert by_group["CoefB"]["General Steel"] == -0.0007
    assert by_group["CoefC"]["General Steel"] == 2.9
    assert by_group["CoefD"]["General Steel"] == 4.5e-4
    assert by_group["CoefE"]["General Steel"] == -9.38e-7
    assert by_group["FStrA"]["General Steel"] == 1.8328
    assert by_group["FStrB"]["General Steel"] == -0.0079
    assert by_group["maxValue"]["Yield Stress-General Steel"] == 3500.0
    assert by_group["maxValue"]["Hardness-General Steel"] == 1000.0
    assert by_group["maxValue"]["Tensile Stress-General Steel"] == 4000.0
    # Физических констант temper-модели в sh.cfg нет — они в .data exe.
    keys = " ".join(e["key"] for e in entries)
    for name in EXE_DEFAULTS:
        assert name not in keys
    model_not_in_sh = temper.load_model()["not_in_sh_cfg"]
    assert all(name in model_not_in_sh for name in EXE_DEFAULTS)


def test_global_defaults_and_addresses():
    model = temper.load_model()
    globals_ = model["global_defaults"]
    assert temper.exe_defaults() == pytest.approx(EXE_DEFAULTS)
    assert globals_["TaylorFactor"]["address"] == "0x4e8010"
    assert globals_["BurgersVector"]["address"] == "0x4e8018"
    assert globals_["NumberNucleationSite"]["address"] == "0x4e8020"
    assert globals_["D0_CarbonDiffusion"]["address"] == "0x4e8028"
    assert globals_["Q_CarbonDiffusion"]["address"] == "0x4e8030"
    assert globals_["GasConstant"]["address"] == "0x4e8038"
    assert globals_["MolarVolumeCementite"]["address"] == "0x4e8040"
    assert globals_["InterfacialEnergyCementite"]["address"] == "0x4e8048"
    assert globals_["DeltaCementite"]["address"] == "0x4e8050"
    assert globals_["CoherencyCementite"]["address"] == "0x4e8058"
    assert temper.exe_defaults()["Q_CarbonDiffusion"] < 0.0
    addresses = model["addresses"]
    assert addresses["calcTemper"] == "0x425b2e"
    assert addresses["dCemStrength"] == "0x403cec"
    assert addresses["dOrowan"] == "0x403c4e"
    assert addresses["getEqMFraM3C"] == "0x425b0e"
    assert addresses["getSHValue"] == "0x4013de"
    assert addresses["getSHValue_second_overload"] == "0x4015ce"
    assert addresses["ys_to_ts"] == "0x401fc4"
    assert addresses["ys_to_h"] == "0x4020d0"
    assert addresses["getYS"] == "0x4280ee"
    assert addresses["_main"] == "0x42b76e"


def test_literals_with_addresses():
    literals = temper.load_model()["literals"]
    ct = literals["calcTemper"]
    expected = {
        "pow_exponent_1_over_3": ("0x4ef210", 1.0 / 3.0),
        "initial_radius_prefactor": ("0x4ef218", 0.2387318563789152),
        "metres_to_nanometres": ("0x4ef220", 1_000_000_000.0),
        "growth_exponent_per_K": ("0x4ef228", 0.0069),
        "growth_prefactor_s_per_m": ("0x4ef230", 5e-6),
        "three": ("0x4ef238", 3.0),
        "five": ("0x4ef240", 5.0),
        "eight": ("0x4ef248", 8.0),
        "nine": ("0x4ef250", 9.0),
        "kelvin_offset_273_15": ("0x4ef258", 273.15),
        "ferrite_strength_slope_per_K": ("0x4ef260", 0.15),
        "ferrite_strength_at_273K_MPa": ("0x4ef268", 630.0),
        "MPa_to_Pa": ("0x4ef270", 1e6),
        "HRc_sqrt_offset_Hv": ("0x4ef278", 20.0),
        "square_root_exponent": ("0x4ef280", 0.5),
        "HRc_numerator_1659_2": ("0x4ef288", 1659.2),
        "HRc_intercept_122": ("0x4ef290", 122.0),
    }
    for role, (address, value) in expected.items():
        assert ct[role]["address"] == address, role
        assert ct[role]["value"] == value, role
    dc = literals["dCemStrength"]
    assert dc["three_over_two_pi"]["address"] == "0x4ec328"
    assert dc["three_over_two_pi"]["value"] == 0.477464829275686
    assert dc["three_halves"]["value"] == 1.5
    assert dc["one_half"]["value"] == 0.5
    do = literals["dOrowan"]
    assert do["two_pi_over_three"]["value"] == 2.0943953333333334
    assert do["sqrt_eight_over_three"]["value"] == 1.632993161855452
    assert do["two_pi_digits_6_283186"]["address"] == "0x4ec2f8"
    assert do["two_pi_digits_6_283186"]["value"] == 6.283186
    assert do["zero_point_eight_four"]["value"] == 0.84
    eq = literals["getEqMFraM3C"]
    assert eq["m3c_per_carbon"]["address"] == "0x4eef50"
    assert eq["m3c_per_carbon"]["value"] == 0.15575
    assert eq["m3c_intercept"]["value"] == -0.0025
    assert literals["getSHValue_wrapper"]["temperature_K_298_15"]["value"] == 298.15
    assert literals["ys_to_ts"]["base_40"]["value"] == 40.0
    assert literals["ys_to_ts"]["numerator_12_5"]["value"] == 12.5
    assert literals["ys_to_ts"]["fraction_lower_floor_0_0001"]["value"] == 0.0001
    assert literals["ys_to_h"]["divide_9_8"]["value"] == 9.8
    formulas = temper.load_model()["formulas_ru"]
    assert "1659.2" in formulas["hrc_from_hv"]
    assert "630.0" in formulas["ferrite_strength"]
    assert "0.2387318563789152" in formulas["initial_radius"]


# ---------------------------------------------------------------------------
# Отдельные формулы exe
# ---------------------------------------------------------------------------


def test_equilibrium_m3c_and_carbon_fraction():
    assert temper.carbon_weight_fraction(0.42) == pytest.approx(0.0042)
    assert temper.equilibrium_m3c_fraction(0.0042) == pytest.approx(
        0.06291499999999998, rel=1e-15)
    assert temper.equilibrium_m3c_from_wt_percent(0.42) == pytest.approx(
        0.06291499999999998, rel=1e-15)
    assert temper.equilibrium_m3c_fraction(0.0001) == pytest.approx(
        -0.0009425, abs=1e-15)
    assert temper.equilibrium_m3c_fraction(0.0001) < 0.0
    assert temper.equilibrium_m3c_fraction(0.0) == -0.0025
    # порог f=0: x_C = 0.0025/(0.15575*100) = 0.00016051364365971108
    threshold = 0.0025 / (0.15575 * 100.0)
    assert temper.equilibrium_m3c_fraction(threshold) == pytest.approx(
        0.0, abs=1e-18)
    with pytest.raises(temper.TemperModelError):
        temper.carbon_weight_fraction(0.0)


def test_initial_radius_m():
    f = temper.equilibrium_m3c_from_wt_percent(0.42)
    r0 = temper.initial_radius_m(f)
    assert r0 == pytest.approx(1.4428843532354752e-08, rel=1e-14)
    assert r0 * 1e9 == pytest.approx(14.428843532354753, rel=1e-14)
    expected = math.pow(0.2387318563789152 * (f / 5e21), 1.0 / 3.0)
    assert r0 == pytest.approx(expected, rel=1e-15)
    # N→8N уменьшает радиус в 2 раза
    assert temper.initial_radius_m(f, number_nucleation_sites_m3=8 * 5e21) == (
        pytest.approx(r0 / 2.0, rel=1e-14))
    with pytest.raises(temper.TemperModelError):
        temper.initial_radius_m(0.0)
    with pytest.raises(temper.TemperModelError):
        temper.initial_radius_m(f, number_nucleation_sites_m3=0.0)


def test_diffusivity_and_growth_factor():
    assert temper.carbon_diffusivity(773.15) == pytest.approx(
        7.688790922937223e-14, rel=1e-13)
    assert temper.carbon_diffusivity(723.15) == pytest.approx(
        3.081827156226391e-14, rel=1e-13)
    assert temper.carbon_diffusivity(873.15) == pytest.approx(
        3.4957294857315876e-13, rel=1e-13)
    assert temper.carbon_diffusivity(773.15) == pytest.approx(
        4.25e-8 * math.exp((-85000.0 / 8.3145) / 773.15), rel=1e-15)
    assert temper.carbon_diffusivity(873.15) > temper.carbon_diffusivity(773.15)
    assert temper.growth_temperature_factor(773.15) == pytest.approx(
        0.001037088879068742, rel=1e-14)
    assert temper.growth_temperature_factor(773.15) == pytest.approx(
        5e-6 * math.exp(0.0069 * 773.15), rel=1e-15)
    assert temper.growth_temperature_factor(873.15) > (
        temper.growth_temperature_factor(773.15))
    with pytest.raises(temper.TemperModelError):
        temper.carbon_diffusivity(0.0)


def test_ferrite_strength_and_hrc_formula():
    assert temper.ferrite_strength_pa(773.15) == 555.0e6
    assert temper.ferrite_strength_pa(298.15) == 626.25e6
    assert temper.ferrite_strength_pa(783.15) == pytest.approx(553.5e6)
    assert temper.hrc_from_hv(600.0) == pytest.approx(
        55.364924474248696, rel=1e-14)
    assert temper.hrc_from_hv(600.0) == pytest.approx(
        122.0 - 1659.2 / math.sqrt(620.0), rel=1e-15)
    assert temper.hrc_from_hv(354.4032291465024) == pytest.approx(
        36.25102327286572, rel=1e-13)


def test_get_sh_value_coefficients_and_conversions():
    coef = temper.sh_coefficients("General Steel")
    assert coef == {
        "A": 0.1675, "B": -0.0007, "C": 2.9,
        "D": 0.00045, "E": -9.38e-07,
    }
    assert temper.ys_to_ts(500.0, 298.15, "General Steel") == pytest.approx(
        724.2661537733819, rel=1e-13)
    assert temper.ys_to_h(500.0, 298.15, "General Steel") == pytest.approx(
        228.68700468448043, rel=1e-13)
    assert temper.get_sh_value(
        "General Steel", "Yield Stress", "Tensile Stress", 500.0) == pytest.approx(
        724.2661537733819, rel=1e-13)
    assert temper.get_sh_value(
        "General Steel", "Yield Stress", "Hardness", 500.0) == pytest.approx(
        228.68700468448043, rel=1e-13)
    assert temper.hardness_from_yield_strength("General Steel", 500.0) == (
        pytest.approx(228.68700468448043, rel=1e-13))
    assert temper.tensile_strength_from_yield_strength(
        "General Steel", 500.0) == pytest.approx(724.2661537733819, rel=1e-13)
    # T>298.15 включает члены D/E (в calcTemper всегда 298.15).
    assert temper.ys_to_ts(500.0, 398.15) == pytest.approx(
        737.2418491062245, rel=1e-13)
    assert temper.ys_to_h(500.0, 398.15) == pytest.approx(
        232.26149252066375, rel=1e-13)
    assert temper.get_sh_value(
        "General Steel", "Yield Stress", "Yield Stress", 500.0) == 500.0
    with pytest.raises(temper.TemperModelError):
        temper.get_sh_value(
            "General Steel", "Hardness", "Yield Stress", 500.0)
    with pytest.raises(temper.TemperModelError):
        temper.sh_coefficients("No Such Alloy")


def test_d_orowan_and_d_cem_strength():
    f = 0.062915
    b = 2.51e-10
    g = 80e9
    m = 3.1
    r0 = 1.4428843532354752e-08
    assert temper.d_orowan(2.0 * 50e-9, f, b, g, m) == pytest.approx(
        193534363.4588356, rel=1e-12)
    assert temper.d_orowan(2.0 * 20e-9, f, b, g, m) == pytest.approx(
        400098259.3852042, rel=1e-12)
    # r<b: ln(1)=0 → Orowan-член 0
    assert temper.d_orowan(2.0e-11, f, b, g, m) == 0.0
    assert temper.d_cem_strength(
        2.0 * 50e-9, f, b, g, m, 170e9, 210e9, 0.3, 0.03096, 0.89, r0
    ) == pytest.approx(399575501.94398963, rel=1e-12)
    assert temper.d_cem_strength(
        2.0 * 50e-9, f, b, g, m, 170e9, 210e9, 0.3, 0.03096, 0.89, 50e-9
    ) == pytest.approx(1522646615.8526683, rel=1e-12)
    # dOrowan входит аддитивно; второй член убывает с текущим радиусом.
    c50 = temper.d_cem_strength(
        2.0 * 50e-9, f, b, g, m, 170e9, 210e9, 0.3, 0.03096, 0.89, r0)
    or50 = temper.d_orowan(2.0 * 50e-9, f, b, g, m)
    assert c50 - or50 > 0.0
    assert c50 > temper.d_cem_strength(
        2.0 * 69.22223554527216e-9, f, b, g, m,
        170e9, 210e9, 0.3, 0.03096, 0.89, r0)
    with pytest.raises(temper.TemperModelError):
        temper.d_orowan(1e-8, 0.0, b, g, m)


# ---------------------------------------------------------------------------
# Полная модель
# ---------------------------------------------------------------------------


def test_tempering_point_control_numbers():
    point = temper.tempering_point(773.15, 3600, 0.42, MATRIX)
    assert point["mole_fraction_m3c"] == pytest.approx(
        0.06291499999999998, rel=1e-15)
    assert point["initial_radius_nm"] == pytest.approx(
        14.428843532354753, rel=1e-13)
    assert point["steps"] == 3600.0
    assert point["radius_m"] == pytest.approx(6.922223554527215e-08, rel=1e-13)
    assert point["radius_nm"] == pytest.approx(69.22223554527216, rel=1e-13)
    assert point["ferrite_strength_mpa"] == pytest.approx(555.0, rel=1e-14)
    assert point["cementite_strength_mpa"] == pytest.approx(
        297.2071234091838, rel=1e-12)
    assert point["yield_strength_mpa"] == pytest.approx(
        852.2071234091837, rel=1e-12)
    assert point["tensile_strength_mpa"] == pytest.approx(
        1111.4171720669642, rel=1e-11)
    assert point["hardness_hv"] == pytest.approx(354.4032291465024, rel=1e-11)
    assert point["hardness_hrc"] == pytest.approx(
        36.25102327286572, rel=1e-11)
    # После 1 с отпуска при 500 °C прочность ещё выше, чем после часа.
    one_second = temper.tempering_point(773.15, 1, 0.42, MATRIX)
    assert one_second["radius_nm"] == pytest.approx(15.1505, abs=5e-4)
    assert one_second["yield_strength_mpa"] > point["yield_strength_mpa"]


def test_tempering_point_errors_and_input_validation():
    with pytest.raises(temper.TemperModelError):
        temper.tempering_point(773.15, 1, 0.001, MATRIX)  # f<0: нет цементита
    with pytest.raises(temper.TemperModelError):
        temper.tempering_point(773.15, 0.5, 0.42, MATRIX)
    with pytest.raises(temper.TemperModelError):
        temper.tempering_point(0.0, 1, 0.42, MATRIX)
    bad = temper.MatrixProperties(0.0, 170e9, 210e9, 0.3)
    with pytest.raises(temper.TemperModelError):
        temper.tempering_point(773.15, 1, 0.42, bad)
    with pytest.raises(temper.TemperModelError):
        temper.MatrixProperties(80e9, 170e9, 210e9, -1.0).validated()


def test_calculate_tempering_matches_point_and_order():
    rows = temper.calculate_tempering(
        [723.15, 773.15], [1.0, 10.0, 100.0], 0.42, MATRIX)
    assert len(rows) == 6
    assert [(r["temperature_k"], r["time_s"]) for r in rows] == [
        (723.15, 1.0), (723.15, 10.0), (723.15, 100.0),
        (773.15, 1.0), (773.15, 10.0), (773.15, 100.0),
    ]
    for row in rows:
        point = temper.tempering_point(
            row["temperature_k"], row["time_s"], 0.42, MATRIX)
        for key, value in point.items():
            assert row[key] == pytest.approx(value, rel=1e-14, abs=1e-18), key
    with pytest.raises(temper.TemperModelError):
        temper.calculate_tempering([], [1.0], 0.42, MATRIX)
    with pytest.raises(temper.TemperModelError):
        temper.calculate_tempering([773.15], [], 0.42, MATRIX)


def test_monotonic_softening_with_time():
    times = [1.0, 10.0, 100.0, 1000.0, 3600.0]
    rows = temper.calculate_tempering([773.15], times, 0.42, MATRIX)
    for a, b in zip(rows, rows[1:]):
        assert b["radius_nm"] > a["radius_nm"]
        assert b["yield_strength_mpa"] < a["yield_strength_mpa"]
        assert b["tensile_strength_mpa"] < a["tensile_strength_mpa"]
        assert b["hardness_hv"] < a["hardness_hv"]
        assert b["hardness_hrc"] < a["hardness_hrc"]
        assert b["cementite_strength_mpa"] < a["cementite_strength_mpa"]
    # Ферритная составляющая от времени не зависит — ее задаёт только T.
    assert len({r["ferrite_strength_mpa"] for r in rows}) == 1


def test_monotonic_softening_with_temperature():
    temps = [723.15, 773.15, 823.15, 873.15]
    rows = temper.calculate_tempering(temps, [3600.0], 0.42, MATRIX)
    for a, b in zip(rows, rows[1:]):
        assert b["radius_nm"] > a["radius_nm"]
        assert b["ferrite_strength_mpa"] < a["ferrite_strength_mpa"]
        assert b["yield_strength_mpa"] < a["yield_strength_mpa"]
        assert b["tensile_strength_mpa"] < a["tensile_strength_mpa"]
        assert b["hardness_hv"] < a["hardness_hv"]
        assert b["hardness_hrc"] < a["hardness_hrc"]
    # Контрольные значения сетки 4×5 (тест — от восстановленной модели).
    grid = temper.calculate_tempering(temps, [1.0, 10.0, 100.0, 1000.0, 3600.0],
                                      0.42, MATRIX)
    assert grid[-1]["radius_nm"] == pytest.approx(133.1036, abs=5e-4)
    assert grid[-1]["yield_strength_mpa"] == pytest.approx(
        703.544, abs=5e-3)
    assert grid[0]["radius_nm"] == pytest.approx(14.6554, abs=5e-4)
    assert grid[0]["yield_strength_mpa"] == pytest.approx(1772.681, abs=5e-3)


def test_examples_and_results_files():
    for name in ("README.md", "reverse_temper.md", "examples.json",
                 "examples.txt", "hashes.sha256",
                 "test_jmatpro_temper.txt", "test_version_consistency.txt"):
        assert (RESULTS / name).is_file(), name
