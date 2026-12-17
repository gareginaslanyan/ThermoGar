# -*- coding: utf-8 -*-
"""Тесты волны 27-З: реаустенитизация JMatPro 7 (reaus.exe).

Контрольные числа — расчёт ThermoGar по модели, восстановленной из
reaus.exe (REA 6.9.0 + Ghidra 12.2), не выгрузка JMatPro.  Равновесные
входы (Ae1, TMs, доли фаз, ΔG(T), Aeq(T)) — синтетический тестовый набор
``results/wave27_z/scripts/demo_reaus.py``: в exe их считает createIN
(библиотека термодинамики JMatPro), а не reAust.  exe не запускался.
"""
from __future__ import annotations

import hashlib
import json
import math
import sys
from dataclasses import replace
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

import thermogar_jmatpro_reaus as reaus  # noqa: E402

CFG = ROOT / "configs" / "jmatpro_reaus"
RESULTS = ROOT / "results" / "wave27_z"
SRC = Path(r"D:\JMatPro7")


def _sha(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def _example_inputs() -> reaus.ReaustenitisationInputs:
    """Тот же тестовый вход, что в results/wave27_z/scripts/demo_reaus.py."""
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


def _approx(x, rel=1e-9):
    return pytest.approx(x, rel=rel, abs=1e-15)


# ---------------------------------------------------------------------------
# Конфиги, манифест, атрибуция
# ---------------------------------------------------------------------------


def test_config_files_and_manifest():
    for name in ("reaconfig.json", "reaus_model.json", "_manifest.json"):
        assert (CFG / name).is_file(), name
    manifest = json.loads((CFG / "_manifest.json").read_text(encoding="utf-8"))
    assert manifest["schema"] == "thermogar-jmatpro-reaus-manifest-1"
    assert "JMatPro 7" in manifest["attribution"]
    assert "Sente Software" in manifest["attribution"]
    assert manifest["counts"] == {
        "config_entries": 16,
        "config_comments": 3,
        "config_blank_lines": 2,
        "parameter_sets": 2,
        "models_per_set": 2,
        "fields_per_model": 4,
        "literal_doubles": 22,
        "globals": 38,
        "functions": 10,
    }
    for item in manifest["files"]:
        path = CFG / item["name"]
        assert path.stat().st_size == item["bytes"]
        assert _sha(path) == item["sha256"]
    assert manifest["raw_sources"]["reaus.exe"]["sha256"] == (
        "c4a32e4677be4b1b059bdd0637100450598f5c266d16bac57b54fcae9574a0df")
    assert manifest["raw_sources"]["reaus.exe"]["bytes"] == 2099293
    assert manifest["raw_sources"]["configs/reaconfig.def"]["sha256"] == (
        "960804806892dc64176d20d4215ca95cc9d9d010e67b34bcc50ac06c08c33de7")
    assert manifest["raw_sources"]["configs/reaconfig.def"]["bytes"] == 743
    model = reaus.load_reaconfig(CFG / "reaus_model.json")
    assert model["schema"] == "thermogar-jmatpro-reaus-model-1"
    assert "JMatPro 7" in model["attribution"]
    assert model["binary"]["sha256"] == manifest["raw_sources"]["reaus.exe"]["sha256"]


def test_reaconfig_entries_lines_and_comments():
    cfg = reaus.load_reaconfig()
    assert cfg["schema"] == "thermogar-jmatpro-reaus-config-1"
    assert "JMatPro 7" in cfg["attribution"]
    assert cfg["counts"] == {
        "entries": 16, "comments": 3, "blank": 2,
        "sets": 2, "models_per_set": 2, "fields_per_model": 4,
    }
    assert cfg["source"]["sha256"] == (
        "960804806892dc64176d20d4215ca95cc9d9d010e67b34bcc50ac06c08c33de7")
    assert cfg["source"]["bytes"] == 743
    assert cfg["source"]["newline"] == "CRLF"
    entries = cfg["entries"]
    assert [e["line"] for e in entries] == list(range(2, 21))[:1] + list(range(3, 8)) + [9, 10] + list(range(12, 18)) + [19, 20]
    assert len({e["key"] for e in entries}) == 16
    comments = {c["line"]: c["text"] for c in cfg["comment_lines"]}
    assert "normalised" in comments[1]
    assert "quenched" in comments[1]
    assert comments[8] == "#[Reaustenitisation,N-FATOA-k]=1.75e+8"
    assert comments[18] == "#[Reaustenitisation,Q-FATOA-k]=2.0e+8"
    # все строки — ровно из активных записей; закомментированные k не попали
    raw_values = {(e["set"], e["model"], e["field"]): e["value_text"] for e in entries}
    assert raw_values[("N", "FATOA", "k")] == "1.0e+7"
    assert raw_values[("Q", "FATOA", "k")] == "2.0e+7"


def test_growth_parameters_from_config():
    n_ptoa = reaus.growth_parameters("N", "PTOA")
    n_fatoa = reaus.growth_parameters("N", "FATOA")
    q_ptoa = reaus.growth_parameters("Q", "PTOA")
    q_fatoa = reaus.growth_parameters("Q", "FATOA")
    assert (n_ptoa.p, n_ptoa.Nv, n_ptoa.k, n_ptoa.L0) == (3.0, 1e18, 3.0e7, 2.5e-9)
    assert (n_fatoa.p, n_fatoa.Nv, n_fatoa.k, n_fatoa.L0) == (3.0, 1e18, 1.0e7, 2.5e-9)
    assert (q_ptoa.p, q_ptoa.Nv, q_ptoa.k, q_ptoa.L0) == (3.0, 5.0e20, 3.0e7, 2.5e-9)
    assert (q_fatoa.p, q_fatoa.Nv, q_fatoa.k, q_fatoa.L0) == (3.0, 5.0e20, 2.0e7, 2.5e-9)
    sets = reaus.parameter_sets_from_config()
    assert set(sets) == {"N", "Q"}
    assert sets["Q"]["FATOA"] == q_fatoa
    assert all(p.p == 3.0 and p.L0 == 2.5e-9 for s in sets.values() for p in s.values())
    with pytest.raises(reaus.ReaustenitisationError):
        reaus.growth_parameters("X", "PTOA")
    with pytest.raises(reaus.ReaustenitisationError):
        reaus.growth_parameters("N", "BAD")


def test_model_literals_and_addresses():
    model = reaus.load_reaconfig(CFG / "reaus_model.json")
    lit = {x["name"]: x for x in model["literals"]}
    expected = {
        "D0_carbon_diffusion_m2_per_s": (1.5e-5, "0x4c17d0"),
        "Q_carbon_diffusion_J_per_mol": (136000.0, "0x4c17d8"),
        "homogenisation_integral_limit_N": (3e-7, "0x4c17e8"),
        "homogenisation_integral_limit_Q": (6e-8, "0x4c17f0"),
        "homogenisation_austenite_fraction_threshold": (0.95, "0x4c17f8"),
        "ferrite_stage_start_fraction_normalised": (0.1, "0x4c1808"),
        "completion_fraction": (0.999, "0x4c1810"),
        "reference_temperature_K": (298.15, "0x4c1818"),
        "minus_R_gas": (-8.3144, "0x4c1820"),
        "homogenisation_prefactor": (0.0003, "0x4c1830"),
        "homogenisation_exponent_K": (-33026.640206867516, "0x4c1838"),
        "grain_growth_prefactor": (4.948e13, "0x4c1840"),
        "grain_growth_exponent_K": (-63900.0, "0x4c1848"),
        "grain_growth_power": (0.25, "0x4c1850"),
        "grain_growth_scale": (1000.0, "0x4c1858"),
        "grain_growth_offset": (6.0, "0x4c1860"),
        "kelvin_to_celsius": (273.15, "0x4c1868"),
        "three_in_GetNG": (3.0, "0x4c1870"),
        "R_gas": (8.3144, "0x4c1878"),
    }
    for name, (value, address) in expected.items():
        assert lit[name]["value"] == value, name
        assert lit[name]["address"] == address, name
        assert lit[name]["hex_ieee754_le"] == value.hex() or len(lit[name]["hex_ieee754_le"]) == 16
    # IEEE hex, читаемый из PE, совпадает со значением
    for item in model["literals"]:
        import struct
        assert struct.unpack("<d", bytes.fromhex(item["hex_ieee754_le"]))[0] == item["value"]


def test_model_functions_and_global_addresses():
    model = reaus.load_reaconfig(CFG / "reaus_model.json")
    f = model["functions"]
    assert f["reAust"]["address"] == "0x42cb3e"
    assert f["dGrowthCalc"]["address"] == "0x432516"
    assert f["GetNG"]["address"] == "0x43248c"
    assert f["GetX"]["address"] == "0x4324ce"
    assert f["_main"]["address"] == "0x42c8be"
    assert f["createIN"]["address"] == "0x426f9e"
    g = model["globals"]
    assert g["_dGPA"]["address"] == "0x4c7148"
    assert g["_dGFAA"]["address"] == "0x4c7154"
    assert g["_dGTemp"]["address"] == "0x4c7160"
    assert g["_dPeaFraTPs"]["address"] == "0x4c7178"
    assert g["_dFerFraTPs"]["address"] == "0x4c7170"
    assert g["_TPs"]["address"] == "0x4ba018"
    assert g["_TMs"]["address"] == "0x4c7198"
    assert g["_dAusFraCHT"]["address"] == "0x4c7204"
    assert g["_dTimeCHT"]["address"] == "0x4c7234"
    assert g["_HeatingRate"]["address"] == "0x4c72f0"
    assert g["_dTst"]["address"] == "0x4c7308"
    assert g["_dStopTime"]["address"] == "0x4c7310"
    assert model["dGrowthCalc"]["formula"] == "(param_1 * param_2 * param_3) / 8.3144 / param_4"
    assert "Nv" in model["GetNG"]["formula"]
    assert "1 − exp" in model["GetX"]["formula"] or "1 - exp" in model["GetX"]["formula"]


# ---------------------------------------------------------------------------
# Формулы exe
# ---------------------------------------------------------------------------


def test_carbon_diffusivity_values_and_arrhenius():
    d1000 = reaus.carbon_diffusivity(1000.0)
    assert d1000 == _approx(1.1810422172944213e-12, 1e-12)
    assert reaus.carbon_diffusivity(1200.0) == _approx(1.8039994255798224e-11, 1e-12)
    assert reaus.carbon_diffusivity(1100.0) > d1000
    # отношение D(T2)/D(T1) = exp(-Q/R (1/T2-1/T1))
    expected_ratio = math.exp(-reaus.Q_CARBON_J_PER_MOL / reaus.R_GAS
                              * (1.0 / 1200.0 - 1.0 / 1000.0))
    assert reaus.carbon_diffusivity(1200.0) / d1000 == _approx(expected_ratio, 1e-12)
    with pytest.raises(reaus.ReaustenitisationError):
        reaus.carbon_diffusivity(0.0)
    with pytest.raises(reaus.ReaustenitisationError):
        reaus.carbon_diffusivity(-10.0)


def test_dGrowthCalc_formula_and_argument_order():
    d = reaus.carbon_diffusivity(1000.0)
    value = reaus.d_growth_calc(3.0e7, d, 1000.0, 1000.0)
    assert value == _approx(4.2614339602175315e-06, 1e-12)
    assert value == _approx(3.0e7 * d * 1000.0 / 8.3144 / 1000.0, 1e-14)
    # аргументы именно (k, D, ΔG, T): перестановка меняет результат
    assert reaus.d_growth_calc(1.0e7, d, 300.0, 1100.0) == _approx(
        1.0e7 * d * 300.0 / 8.3144 / 1100.0, 1e-14)
    assert reaus.d_growth_calc(3.0e7, d, 1000.0, 1000.0) != reaus.d_growth_calc(
        1000.0, d, 1000.0, 3.0e7)
    with pytest.raises(reaus.ReaustenitisationError):
        reaus.d_growth_calc(1.0, 1.0, 1.0, 0.0)


def test_GetNG_and_GetX_formulas():
    assert reaus.get_ng(1e18, 1e-6, 2.5e-9, 3.0) == _approx(1.0, 1e-12)
    assert reaus.get_ng(1e18, 2e-6, 2.5e-9, 3.0) == _approx(8.0, 1e-12)
    # при p=3 L0 входит в нулевой степени: от L0 не зависит
    assert reaus.get_ng(1e18, 1e-6, 2.5e-9, 3.0) == _approx(
        reaus.get_ng(1e18, 1e-6, 77.0, 3.0), 1e-13)
    # при p=2 L0^(3-p)=L0
    assert reaus.get_ng(1e18, 1e-6, 2.5e-9, 2.0) == _approx(
        1e18 * 1e-12 * 2.5e-9, 1e-12)
    assert reaus.get_x(1.0, 1.0, 3.0) == _approx(1.0 - math.exp(-1.0), 1e-14)
    assert reaus.get_x(1.0, 2.0, 3.0) == _approx(1.0 - math.exp(-8.0), 1e-13)
    assert reaus.get_x(0.0, 5.0, 3.0) == 0.0
    assert reaus.get_x(1.0, math.inf, 3.0) == 1.0
    # GetX обращает effective_time_from_fraction
    ng, p = 0.01, 3.0
    for f in (0.01, 0.1, 0.5, 0.9, 0.999):
        x = reaus.effective_time_from_fraction(ng, f, p)
        assert reaus.get_x(ng, x, p) == _approx(f, 1e-11)
    assert reaus.effective_time_from_fraction(0.0, 0.5, 3.0) == 0.0
    assert math.isinf(reaus.effective_time_from_fraction(0.01, 1.0, 3.0))


def test_linear_interpolate_like_dLinInter():
    xs = [0.0, 10.0, 20.0]
    ys = [0.0, 10.0, 50.0]
    assert reaus.linear_interpolate(xs, ys, 5.0) == 5.0
    assert reaus.linear_interpolate(xs, ys, 15.0) == 30.0
    assert reaus.linear_interpolate(xs, ys, 0.0) == 0.0
    assert reaus.linear_interpolate(xs, ys, 10.0) == 10.0
    # вне диапазона — экстраполяция крайним отрезком
    assert reaus.linear_interpolate(xs, ys, -5.0) == -5.0
    assert reaus.linear_interpolate(xs, ys, 25.0) == 70.0
    # нисходящая сетка
    assert reaus.linear_interpolate([20.0, 10.0, 0.0], [50.0, 10.0, 0.0], 15.0) == 30.0
    assert reaus.linear_interpolate([], [], 1.0) == 0.0


def test_grain_and_homogenisation_formulas():
    assert reaus.grain_size_from_exposure(1100.0, 1.0) == _approx(7.307576497735914, 1e-13)
    assert reaus.grain_size_from_exposure(1100.0, 0.0) == 6.0
    assert reaus.grain_size_from_exposure(1100.0, 100.0) > reaus.grain_size_from_exposure(1100.0, 1.0)
    assert reaus.homogenisation_increment(1100.0, 1.0) == _approx(5.2346113995914e-09, 1e-12)
    assert reaus.homogenisation_increment(1100.0, 4.0) == _approx(
        2.0 * reaus.homogenisation_increment(1100.0, 1.0), 1e-12)


# ---------------------------------------------------------------------------
# Модель: CHT, TTA, изотерма
# ---------------------------------------------------------------------------


def test_cht_reference_numbers():
    inputs = _example_inputs()
    curves = reaus.calculate_reaustenitisation(inputs).continuous
    assert [c.heating_rate_K_per_s for c in curves] == [1.0, 10.0, 100.0]
    c1, c10, c100 = curves
    # скорость 1 K/s, T≈1000.15 K: первая точка выше Ae1, стадия FATOA ещё выключена
    i = c1.index_at_temperature(1000.0)
    assert c1.temperature_K[i] == _approx(1000.15, 1e-12)
    assert c1.time_s[i] == _approx(702.0, 1e-12)
    assert c1.austenite[i] == _approx(0.0005469751720655336, 1e-11)
    assert c1.pearlite[i] == _approx(0.24945302482793447, 1e-11)
    assert c1.ferrite[i] == 0.75
    # скорость 10 K/s при T≈1020.15
    i = c10.index_at_temperature(1020.0)
    assert c10.temperature_K[i] == _approx(1020.15, 1e-12)
    assert c10.austenite[i] == _approx(0.05236812680693753, 1e-11)
    assert c10.pearlite[i] == _approx(0.1976378461978594, 1e-11)
    assert c10.ferrite[i] == _approx(0.749994026995203, 1e-11)
    # скорость 100 K/s при T≈1040.15 и 1080.15
    i = c100.index_at_temperature(1040.0)
    assert c100.austenite[i] == _approx(0.0024918206222982187, 1e-11)
    assert c100.pearlite[i] == _approx(0.24750817937770178, 1e-11)
    assert c100.ferrite[i] == 0.75
    i = c100.index_at_temperature(1080.0)
    assert c100.austenite[i] == _approx(0.16835882768677446, 1e-11)
    assert c100.ferrite[i] == _approx(0.7498069019266407, 1e-11)
    # T≥TMs — принудительно полный аустенит
    i = c1.index_at_temperature(1100.0)
    assert c1.temperature_K[i] == _approx(1100.15, 1e-12)
    assert c1.austenite[i] == 1.0 and c1.pearlite[i] == 0.0 and c1.ferrite[i] == 0.0
    # grain size включается с первого шага f≥0.999; homogenised — позже
    assert c1.grain_size[i] == _approx(7.310168197494387, 1e-12)
    assert c1.homogenised[i] is False
    i = c1.index_at_temperature(1140.0)
    assert c1.homogenised[i] is True
    assert c1.grain_size[i] == _approx(11.483854653572603, 1e-12)
    i = c1.index_at_temperature(1150.0)
    assert c1.temperature_K[i] == _approx(1149.15, 1e-12)  # хвост сетки отброшен trunc
    assert c1.grain_size[i] == _approx(12.43838891988857, 1e-12)


def test_tta_reference_numbers():
    inputs = replace(_example_inputs(), calc_type=1)
    result = reaus.calculate_reaustenitisation(inputs)
    assert result.mode == "tta" and result.isothermal is None
    tta = {r.heating_rate_K_per_s: r for r in result.tta}
    assert tta[1.0].start_temperature_K == _approx(1002.15, 1e-12)
    assert tta[10.0].start_temperature_K == _approx(1014.15, 1e-12)
    assert tta[100.0].start_temperature_K == _approx(1051.15, 1e-12)
    assert all(r.end_temperature_K == _approx(1100.15, 1e-12) for r in result.tta)
    assert tta[1.0].homogenisation_temperature_K == _approx(1140.15, 1e-12)
    assert tta[10.0].homogenisation_temperature_K is None
    assert tta[100.0].homogenisation_temperature_K is None
    # быстрый нагрев — старт позже
    starts = [tta[r].start_temperature_K for r in (1.0, 10.0, 100.0)]
    assert starts == sorted(starts) and len(set(starts)) == 3


def test_isothermal_hold_reference_numbers():
    inputs = replace(_example_inputs(), final_temperature_K=1060.0)
    result = reaus.calculate_reaustenitisation(inputs)
    iso = result.isothermal
    assert iso is not None
    assert len(iso.time_s) == 3601
    assert iso.time_s[0] == _approx(7.61, 1e-12)
    assert iso.temperature_K[0] == _approx(1060.0, 1e-12)
    assert iso.austenite[0] == _approx(0.028827747480414917, 1e-11)
    assert iso.pearlite[0] == _approx(0.22117230529508097, 1e-11)
    assert iso.ferrite[0] == _approx(0.7499999472245041, 1e-11)
    assert iso.time_s[1] == _approx(8.61, 1e-12)
    assert iso.austenite[1] == _approx(0.2577768050218238, 1e-11)
    assert iso.ferrite[1] == _approx(0.7422231949781761, 1e-11)
    assert iso.pearlite[1] == 0.0
    # к 10-й секунде выдержки — предел равновесия Aeq(1060)=0.52
    assert iso.austenite[10] == _approx(0.52, 1e-12)
    assert iso.ferrite[10] == _approx(0.48, 1e-12)
    assert iso.austenite[-1] == _approx(0.52, 1e-12)
    assert iso.time_s[-1] == _approx(3607.61, 1e-12)


def test_monotonicity_temperature_and_time():
    inputs = _example_inputs()
    result = reaus.calculate_reaustenitisation(inputs)
    # T↑ вдоль CHT: аустенит не убывает, перлит не растёт; сумма долей = 1
    for curve in result.continuous:
        for i in range(1, len(curve.austenite)):
            assert curve.austenite[i] >= curve.austenite[i - 1] - 1e-12
            assert curve.pearlite[i] <= curve.pearlite[i - 1] + 1e-12
            assert curve.pearlite[i] + curve.ferrite[i] + curve.austenite[i] == _approx(1.0, 1e-11)
        assert curve.austenite[-1] == 1.0
    # при фиксированной T рост t (изотермическая выдержка) — полнее, не убывает
    iso = reaus.calculate_reaustenitisation(
        replace(inputs, final_temperature_K=1060.0)).isothermal
    for i in range(1, len(iso.austenite)):
        assert iso.austenite[i] >= iso.austenite[i - 1] - 1e-12
        assert iso.ferrite[i] <= iso.ferrite[i - 1] + 1e-12
        assert iso.pearlite[i] + iso.ferrite[i] + iso.austenite[i] == _approx(1.0, 1e-11)
    assert iso.austenite[-1] > iso.austenite[0]
    # при фиксированном времени выдержки T↑ (1020→1080 K) — полнее
    ends = []
    for T_K in (1020.0, 1030.0, 1040.0, 1050.0, 1060.0, 1070.0, 1080.0):
        r = reaus.calculate_reaustenitisation(replace(
            inputs, final_temperature_K=T_K, heating_rates_K_per_s=(100.0,),
            isothermal_stop_time_s=3600))
        ends.append(r.isothermal.austenite[-1])
    assert all(b >= a for a, b in zip(ends, ends[1:]))
    assert ends[0] == _approx(0.16, 1e-12) and ends[-1] == _approx(0.76, 1e-12)
    assert len(set(ends)) == len(ends)


def test_heating_rate_is_faster_less_complete_at_same_temperature():
    curves = {c.heating_rate_K_per_s: c for c in reaus.calculate_reaustenitisation(_example_inputs()).continuous}
    vals = []
    for rate in (1.0, 10.0, 100.0):
        c = curves[rate]
        vals.append(c.austenite[c.index_at_temperature(1060.0)])
    assert vals[0] == _approx(0.5218000000000012, 1e-11)
    assert vals[1] == _approx(0.3483477855144421, 1e-11)
    assert vals[2] == _approx(0.03213289295537644, 1e-11)
    assert vals[0] > vals[1] > vals[2]


def test_exe_gate_artifact_before_ferrite_stage_is_reproduced():
    """Крошечный немонотонный шаг exe: флаг f_P≥0.1 включает cap по Aeq.

    При dG_PA=(50,500), dG_FATOA=(20,200) на скорости 1 K/s на шаге T=1002.15
    доля падает 0.02258→0.0172: до гейта 0.1 cap Aeq не применялся, после
    включения FATOA — применился.  Это поведение самого reaus.exe, не
    округление; канонический пример выше подобран без него.
    """
    inp = replace(_example_inputs(),
                  dG_pearlite_to_austenite_J_per_mol=(50.0, 500.0),
                  dG_ferrite_plus_austenite_to_austenite_J_per_mol=(20.0, 200.0))
    c = reaus.simulate_continuous_heating(inp, 1.0)
    assert c.temperature_K[703] == _approx(1001.15, 1e-12)
    assert c.temperature_K[704] == _approx(1002.15, 1e-12)
    assert c.austenite[703] == _approx(0.022580847177100155, 1e-11)
    assert c.austenite[704] == _approx(0.01719999999999982, 1e-11)
    assert c.austenite[704] < c.austenite[703]


def test_microstructure_set_N_vs_Q_changes_kinetics():
    base = _example_inputs()
    tta_n = reaus.calculate_reaustenitisation(replace(base, calc_type=1, microstructure_type=0)).tta
    tta_q = reaus.calculate_reaustenitisation(replace(base, calc_type=1, microstructure_type=1)).tta
    starts_n = {r.heating_rate_K_per_s: r.start_temperature_K for r in tta_n}
    starts_q = {r.heating_rate_K_per_s: r.start_temperature_K for r in tta_q}
    # Q: Nv=5e20 (в 500 раз больше), поэтому старт раньше при 10 и 100 K/s
    assert starts_q[10.0] < starts_n[10.0]
    assert starts_q[100.0] < starts_n[100.0]
    assert starts_q[1.0] == _approx(1002.15, 1e-12)
    # порог hom у Q ниже (6e-8 vs 3e-7), но Nv другой — гомогенизация Q раньше
    hom_n = {r.heating_rate_K_per_s: r.homogenisation_temperature_K for r in tta_n}
    hom_q = {r.heating_rate_K_per_s: r.homogenisation_temperature_K for r in tta_q}
    assert hom_q[1.0] < hom_n[1.0]


def test_boundary_modes_no_ferrite_and_no_pearlite():
    # только перлит: _bNoF=1 — стадия феррита пропущена
    perlite_only = reaus.ReaustenitisationInputs(
        ae1_K=1000.0, full_austenite_K=1100.0,
        pearlite_fraction=1.0, ferrite_fraction=0.0,
        b_no_f=True,
        driving_force_temperature_K=(1000.0, 1100.0),
        dG_pearlite_to_austenite_J_per_mol=(30.0, 300.0),
        dG_ferrite_plus_austenite_to_austenite_J_per_mol=(10.0, 100.0),
        equilibrium_austenite_temperature_K=(1000.0, 1050.0, 1100.0),
        equilibrium_austenite_fraction=(0.0, 0.4, 1.0),
        heating_rates_K_per_s=(1.0,), final_temperature_K=1150.0)
    c = reaus.simulate_continuous_heating(perlite_only, 1.0)
    assert max(c.ferrite) == 0.0
    assert c.austenite[-1] == 1.0
    # нет перлита (_bNoCm=1): порог старта FATOA = 0, есть начальный аустенит
    no_pearlite = replace(
        perlite_only, b_no_f=False, b_no_cm=True,
        pearlite_fraction=0.0, ferrite_fraction=0.65, initial_austenite_fraction=0.35)
    c = reaus.simulate_continuous_heating(no_pearlite, 1.0)
    assert max(c.pearlite) == 0.0
    assert c.austenite[0] == _approx(0.35, 1e-12)
    assert c.austenite[-1] == 1.0
    for i in range(len(c.austenite)):
        assert c.pearlite[i] + c.ferrite[i] + c.austenite[i] == _approx(1.0, 1e-10)


def test_first_active_step_closed_form():
    """Проверка первого шага PTOA по замкнутой формуле f=1−exp(−NG·dt^p)."""
    # Ae1=298.65 K, Tst=299.15 → шаги 298.15 (ниже Ae1) и 299.15 (выше Ae1)
    inp = reaus.ReaustenitisationInputs(
        ae1_K=298.65, full_austenite_K=500.0,
        pearlite_fraction=0.25, ferrite_fraction=0.75,
        driving_force_temperature_K=(298.65, 500.0),
        dG_pearlite_to_austenite_J_per_mol=(1.0e9, 1.0e9),
        dG_ferrite_plus_austenite_to_austenite_J_per_mol=(1.0e9, 1.0e9),
        equilibrium_austenite_temperature_K=(298.65, 500.0),
        equilibrium_austenite_fraction=(0.0, 1.0),
        heating_rates_K_per_s=(2.0,), final_temperature_K=299.15)
    c = reaus.simulate_continuous_heating(inp, 2.0)
    assert c.temperature_K == (298.15, 299.15)
    assert c.time_s == (0.0, 0.5)
    assert c.austenite[0] == 0.25 * 0.0
    P = reaus.growth_parameters("N", "PTOA")
    T = 299.15
    dt = 0.5
    g = reaus.d_growth_calc(P.k, reaus.carbon_diffusivity(T), 1.0e9, T)
    ng = reaus.get_ng(P.Nv, g, P.L0, P.p)
    f_p = 1.0 - math.exp(-ng * dt ** P.p)
    assert f_p < 0.1  # FATOA ещё не включается
    assert c.austenite[1] == _approx(0.25 * f_p, 1e-12)
    assert c.pearlite[1] == _approx(0.25 * (1.0 - f_p), 1e-12)
    assert c.ferrite[1] == 0.75


def test_input_validation_errors():
    base = _example_inputs()
    with pytest.raises(reaus.ReaustenitisationError):
        replace(base, ae1_K=1100.0)  # Ae1 >= full_austenite
    with pytest.raises(reaus.ReaustenitisationError):
        replace(base, ae1_K=200.0)   # ниже 298.15
    with pytest.raises(reaus.ReaustenitisationError):
        replace(base, heating_rates_K_per_s=(0.0,))
    with pytest.raises(reaus.ReaustenitisationError):
        replace(base, dG_pearlite_to_austenite_J_per_mol=(1.0,))
    with pytest.raises(reaus.ReaustenitisationError):
        replace(base, pearlite_fraction=1.5)
    with pytest.raises(reaus.ReaustenitisationError):
        replace(base, calc_type=2)
    with pytest.raises(reaus.ReaustenitisationError):
        reaus.simulate_continuous_heating(base, -1.0)
    with pytest.raises(reaus.ReaustenitisationError):
        reaus.growth_parameters("N", "PTOA", path=CFG / "no_such.json")


def test_results_files_and_examples_are_consistent():
    for name in ("examples.json", "examples.txt", "README.md", "reverse_reaus.md",
                 "test_jmatpro_reaus.txt", "test_version_consistency.txt"):
        assert (RESULTS / name).is_file(), name
    data = json.loads((RESULTS / "examples.json").read_text(encoding="utf-8"))
    assert data["schema"] == "thermogar-jmatpro-reaus-examples-1"
    assert "синтетический" in data["note_ru"].lower()
    assert [b["heating_rate_K_per_s"] for b in data["cht"]] == [1.0, 10.0, 100.0]
    # контрольное число из examples.json совпадает с модулем
    row = next(r for r in data["cht"][2]["rows"] if abs(r["T_K"] - 1060.15) < 1e-9)
    inp = _example_inputs()
    c = reaus.simulate_continuous_heating(inp, 100.0)
    assert row["austenite"] == _approx(c.austenite[c.index_at_temperature(1060.0)], 1e-12)
    assert row["austenite"] == _approx(0.03213289295537644, 1e-11)
    assert data["fundamental"]["D_1000K_m2_per_s"] == _approx(1.1810422172944213e-12, 1e-12)
    assert data["isothermal_T1060_rate100"]["rows"][1]["austenite"] == _approx(
        0.2577768050218238, 1e-11)


def test_source_hashes_if_installed():
    if not SRC.exists():
        pytest.skip("JMatPro 7 не установлен на этой машине")
    exe = SRC / "reaus.exe"
    cfg = SRC / "configs" / "reaconfig.def"
    if exe.exists():
        assert _sha(exe) == "c4a32e4677be4b1b059bdd0637100450598f5c266d16bac57b54fcae9574a0df"
    if cfg.exists():
        assert _sha(cfg) == "960804806892dc64176d20d4215ca95cc9d9d010e67b34bcc50ac06c08c33de7"


def test_pycalphad_adapter_is_optional_present():
    # тяжёлый pycalphad не импортируется при импорте модуля; функция есть
    assert callable(reaus.equilibrium_phase_fractions_pycalphad)
    assert callable(reaus.mass_to_mole)
