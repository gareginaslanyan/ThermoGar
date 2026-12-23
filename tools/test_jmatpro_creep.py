# -*- coding: utf-8 -*-
"""Тесты модели ползучести JMatPro 7 (волна 27-В).

Запуск из корня рабочего дерева::

    $env:PYTHONHASHSEED = '0'
    & 'D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe' -B -X utf8 -m pytest tools/test_jmatpro_creep.py -v

Числа-эталоны для 316L получены из сохранённого равновесия 27-Б
(``results/wave27_b/equilibrium_316l_properties.json``, FCC_A1, 900 и 1100 °C)
и формул, восстановленных из ``creep.exe``.  SFE в 27-Б нет: в тестах это
явно заданный вход 0.05 Дж/м² (не измеренное и не рекомендованное значение
для 316L).  sigma_p=0, т.к. предел текучести выделений в 27-Б не считается;
это нижняя оценка back-stress.  Тесты не запускают pycalphad и creep.exe.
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

import thermogar_jmatpro_creep as cr  # noqa: E402
import jmatpro_creep_export as export  # noqa: E402

R = 8.3144
CONFIG_DIR = ROOT / "configs" / "jmatpro_creep"
EQ_316L = ROOT / "results" / "wave27_b" / "equilibrium_316l_properties.json"


# ---------------------------------------------------------------------------
# конфигурация: загрузка, целостность, значения
# ---------------------------------------------------------------------------
def test_configs_load_with_expected_counts_and_attribution():
    cfg = cr.load_configs()
    assert cfg.creep["schema"] == cr.SCHEMA_CREEP
    assert cfg.diffusion["schema"] == cr.SCHEMA_DIFFUSION
    assert cfg.constants["schema"] == cr.SCHEMA_CONSTANTS
    for doc in (cfg.creep, cfg.diffusion, cfg.constants):
        assert "JMatPro 7" in doc["attribution"]
        assert "right holder allowed use" in doc["attribution"]
    assert cfg.creep["counts"] == {
        "alloy_map": 14, "structures": 10, "parameter_entries": 189,
        "unique_parameters": 188, "param_names": 31,
    }
    assert cfg.diffusion["counts"] == {
        "alloy_map": 18, "structures": 11, "elements": 28, "d0_q_pairs": 100,
    }
    # В creep.def BCC-TI,O-A встречается дважды с одинаковым значением 1.0;
    # readConfigFile (std::map) оставляет последнее — это записано явно.
    assert cfg.creep["duplicates"] == [{
        "area": "BCC-TI", "param": "O-A", "lines": [213, 225],
        "first_raw": "1.0", "last_raw": "1.0", "same_value": True,
    }]


def test_manifest_hashes_match_committed_json():
    manifest = json.loads((CONFIG_DIR / "_manifest.json").read_text("utf-8"))
    assert manifest["schema"] == cr.SCHEMA_MANIFEST
    assert len(manifest["files"]) == 3
    for item in manifest["files"]:
        path = CONFIG_DIR / item["name"]
        data = path.read_bytes()
        assert hashlib.sha256(data).hexdigest() == item["sha256"], item["name"]
        assert len(data) == item["bytes"]
    assert manifest["raw_sources"]["creep.def"]["sha256"] == (
        "3a0ca43bb33b975d8279b67b1b5c306e026169bfa19367d4a46385fcbd5e082a")
    assert manifest["raw_sources"]["diffusion.def"]["sha256"] == (
        "007f0573f93d236d8e7711f53dbb2350c19ed364096b01d5b7f4ec6ccad54025")
    assert manifest["raw_sources"]["creep.exe"]["sha256"] == (
        "e56001fc0ddb96245b8bf7753cdf012982aeaad15944ecb6e20052a7c7c79c72")
    assert manifest["raw_sources"]["creep.exe"]["bytes"] == 1542903


def test_creep_parameters_match_creep_def():
    cfg = cr.load_configs()
    fcc_fe = cfg.creep_parameters("FCC-FE")
    assert (fcc_fe["NCreep-A"], fcc_fe["AIndex-A"]) == (4.0, 25.3)
    assert fcc_fe["DRatio-A"] == 1.5e7
    assert (fcc_fe["ARupture-A"], fcc_fe["BRupture-A"]) == (0.4, -0.875)
    assert (fcc_fe["ACorr-A"], fcc_fe["BCorr-A"]) == (0.010667, 0.841369)
    assert fcc_fe["C-A"] == fcc_fe["Si-A"] == fcc_fe["Fe-A"] == 1.0
    assert all(value == 1.0 for value in cfg.creep_element_coefficients("FCC-FE").values())

    bcc_fe = cfg.creep_parameters("BCC-FE")
    assert (bcc_fe["NCreep-A"], bcc_fe["AIndex-A"]) == (3.0, 20.5)
    assert (bcc_fe["ACorr-A"], bcc_fe["BCorr-A"]) == (0.00030, 0.60)
    assert (bcc_fe["ARupture-A"], bcc_fe["BRupture-A"]) == (0.2424, -0.85)
    assert "ARupture-P" not in bcc_fe

    fcc_gs = cfg.creep_parameters("FCC-FE-GS")
    assert (fcc_gs["NCreep-A"], fcc_gs["AIndex-A"]) == (6.67, 35.2)
    assert (fcc_gs["DRatio-A"], fcc_gs["ACorr-A"], fcc_gs["BCorr-A"]) == (
        1.5e7, 0.010667, 0.841369)

    fcc_ni = cfg.creep_parameters("FCC-NI")
    assert (fcc_ni["ARupture-A"], fcc_ni["BRupture-A"]) == (0.2, -1.0)
    assert (fcc_ni["ARupture-P"], fcc_ni["BRupture-P"]) == (0.4, -0.85)
    assert (fcc_ni["ARupture-T"], fcc_ni["BRupture-T"]) == (1.07, -0.85)

    # ZR-структуры действительно неполные: только DRatio-A.
    assert set(cfg.creep_parameters("HCP-ZR")) == {"DRatio-A"}
    assert set(cfg.creep_parameters("BCC-ZR")) == {"DRatio-A"}
    assert cfg.creep["alloy_map"]["Austenitic Stainless Steel"] == "FCC-FE"
    assert cfg.creep["alloy_map"]["General Steel"] == "FCC-FE"
    assert cfg.creep["alloy_map"]["Single Crystal"] == "FCC-NI"


def test_diffusion_parameters_match_diffusion_def():
    cfg = cr.load_configs()
    rows = cfg.diffusion["structures"]["FCC-FE"]
    assert rows["Fe"]["D0"]["value"] == 3.0e-4
    assert rows["Fe"]["Q"]["value"] == 274600.0
    assert rows["Ni"]["D0"]["value"] == 2.325e-4
    assert rows["Ni"]["Q"]["value"] == 289727.0
    assert rows["Cr"]["Q"]["value"] == 260000.0
    assert rows["Si"]["D0"]["value"] == 1.1e-4
    assert "RE" not in rows and "RU" not in rows  # активные Re/Ru есть только в FCC-NI
    ni = cfg.diffusion["structures"]["FCC-NI"]
    assert ni["Re"]["D0"]["value"] == 1e-4 and ni["Re"]["Q"]["value"] == 311000.0
    # пробел вокруг '=' в [Diff-BCC-FE,W-Q] =267537 не меняет значение
    assert cfg.diffusion["structures"]["BCC-FE"]["W"]["Q"]["value"] == 267537.0
    for structure, elements in cfg.diffusion["structures"].items():
        for element, pair in elements.items():
            assert set(pair) == {"D0", "Q"}, (structure, element)
            assert pair["D0"]["value"] > 0 and pair["Q"]["value"] > 0
    assert cfg.diffusion["alloy_map"]["Austenitic Stainless Steel"] == "FCC-FE"
    assert "FCC-FE-GS" not in cfg.diffusion["structures"]


def test_hard_coded_constants_from_creep_exe():
    cfg = cr.load_configs()
    k = cfg.constants
    assert k["gas_constant_J_mol_K"] == 8.3144
    b = k["burgers_vector_m"]
    assert (b["default"], b["steels"], b["titanium"]) == (2.54e-10, 2.48e-10, 2.86e-10)
    sc = k["single_crystal"]
    assert sc["NCreep-A"] == 5.0
    assert (sc["ARupture-A"], sc["BRupture-A"]) == (0.52, -0.8)
    assert sc["A_scale"] == pytest.approx(1.0 / (0.0004 * 9.0))
    assert (k["prefactor_A"]["precipitate_offset"], k["prefactor_A"]["base"],
            k["prefactor_A"]["min_element_coefficient"]) == (0.005, 10.0, 0.01)
    assert k["back_stress"]["threshold_factor"] == 1.333
    assert k["rupture"]["seconds_per_hour"] == 3600.0
    assert k["rupture"]["ni_co_precip_temperature_K"] == 1034.0
    assert k["binary"]["sha256"] == (
        "e56001fc0ddb96245b8bf7753cdf012982aeaad15944ecb6e20052a7c7c79c72")
    assert any(e["symbol"] == "runCreepCalc2" and e["address"] == "0x40630c"
               for e in k["evidence"])


def test_export_is_reproducible_from_raw_jmatpro_configs(tmp_path):
    src = Path(r"D:\JMatPro7\configs")
    if not (src / "creep.def").is_file() or not (src / "diffusion.def").is_file():
        pytest.skip("исходные configs JMatPro недоступны")
    export.export_all(src, tmp_path)
    for name in ("creep.json", "diffusion.json", "model_constants.json", "_manifest.json"):
        assert (tmp_path / name).read_bytes() == (CONFIG_DIR / name).read_bytes(), name


# ---------------------------------------------------------------------------
# выбор структуры, b, упругие модули из 27-Б
# ---------------------------------------------------------------------------
def test_resolve_structure_and_diffusion_mapping():
    assert cr.resolve_structure("Austenitic Stainless Steel") == "FCC-FE"
    assert cr.resolve_structure("Nickel Based Superalloy") == "FCC-NI"
    assert cr.resolve_structure("Single Crystal") == "FCC-NI"
    assert cr.resolve_structure("Titanium Alloy") == "BCC-TI"
    assert cr.resolve_structure("Austenitic Stainless Steel", "General Steel") == "FCC-FE-GS"
    assert cr.resolve_structure("Ferritic Stainless Steel", "General Steel") == "BCC-FE-GS"
    assert cr.resolve_structure("Ferritic Stainless Steel", "Ferritic Stainless Steel") == "BCC-FE"
    assert cr.resolve_diffusion_structure("Austenitic Stainless Steel") == "FCC-FE"
    with pytest.raises(cr.CreepModelError):
        cr.resolve_structure("Unobtainium")
    with pytest.raises(cr.CreepModelError):
        cr.resolve_diffusion_structure("General Steel")


def test_burgers_vector_selection_follows_readCreepIn():
    assert cr.burgers_vector_m("FCC-FE", "Austenitic Stainless Steel") == 2.48e-10
    assert cr.burgers_vector_m(None, "Ferritic Stainless Steel") == 2.48e-10
    assert cr.burgers_vector_m(None, "Duplex Stainless Steel") == 2.48e-10
    assert cr.burgers_vector_m(None, "General Steel") == 2.48e-10
    assert cr.burgers_vector_m(None, "Titanium Alloy") == 2.86e-10
    # в creep.exe сравнение идёт ровно с "Titanium Alloy": Alpha/Beta → default
    assert cr.burgers_vector_m(None, "Alpha Titanium Alloy") == 2.54e-10
    assert cr.burgers_vector_m(None, "Beta Titanium Alloy") == 2.54e-10
    assert cr.burgers_vector_m(None, "Nickel Based Superalloy") == 2.54e-10
    assert cr.burgers_vector_m("BCC-TI", None) == 2.86e-10
    assert cr.burgers_vector_m("FCC-FE-GS", None) == 2.48e-10


def test_elastic_moduli_from_27b_for_316l_fcc():
    eq = json.loads(EQ_316L.read_text("utf-8"))
    point = next(p for p in eq["points"] if abs(float(p["temperature_k"]) - 1173.15) < 1e-6)
    phase = next(p for p in point["phases"] if p["phase"] == "FCC_A1")
    m = cr.elastic_moduli_from_27b("FCC_A1", phase["site_fractions"], 1173.15)
    assert m.E_GPa == pytest.approx(127.64082723538657, rel=1e-12)
    assert m.nu == pytest.approx(0.33742881595587176, rel=1e-12)
    assert m.G_GPa == pytest.approx(47.718736770360586, rel=1e-12)
    assert m.G_GPa == pytest.approx(m.E_GPa / (2.0 * (1.0 + m.nu)), rel=1e-15)
    assert m.coverage_E == m.coverage_nu == 1.0
    # нет такого свойства/фазы → наша ошибка данных, не None в расчёт
    with pytest.raises(cr.CreepDataError):
        cr.elastic_moduli_from_27b("NOT_A_PHASE", {"FE": 1.0}, 1000.0)


# ---------------------------------------------------------------------------
# диффузия
# ---------------------------------------------------------------------------
def test_effective_diffusivity_pure_fe_and_extra_term():
    T, dr = 1000.0, 1.5e7
    D0, Q = 3.0e-4, 274600.0
    d = D0 * math.exp(-Q / (R * T))
    extra = (D0 / dr) * math.exp(-(Q / 2.0) / (R * T))
    result = cr.effective_diffusivity("FCC-FE", {"Fe": 1.0}, T, dr)
    assert result.d0_avg_m2_s == pytest.approx(D0, rel=1e-15)
    assert result.q_avg_j_mol == pytest.approx(Q, rel=1e-15)
    assert result.d_m2_s == pytest.approx(d, rel=1e-15)
    assert result.d_ratio_term_m2_s == pytest.approx(extra, rel=1e-15)
    assert result.d_effective_m2_s == pytest.approx(d + extra, rel=1e-15)
    assert result.d_m2_s > 0 and result.d_ratio_term_m2_s > 0
    assert result.covered_fraction == 1.0 and result.missing_elements == ()
    # контрольное число (полный расчёт по двум слагаемым)
    assert result.d_effective_m2_s == pytest.approx(2.70717302202546e-18, rel=1e-12)


def test_effective_diffusivity_weighted_and_missing_elements():
    T, dr = 1000.0, 1.5e7
    result = cr.effective_diffusivity("FCC-FE", {"Fe": 0.5, "Cr": 0.5}, T, dr)
    assert result.d0_avg_m2_s == pytest.approx((0.5 * 3.0e-4 + 0.5 * 0.5e-4), rel=1e-15)
    assert result.q_avg_j_mol == pytest.approx((0.5 * 274600.0 + 0.5 * 260000.0), rel=1e-15)
    # Mn отсутствует в FCC-FE: не разбавляет средние, попадает в missing
    res = cr.effective_diffusivity("FCC-FE", {"fe": 0.5, "mn": 0.5}, T, dr)
    assert res.d0_avg_m2_s == pytest.approx(3.0e-4, rel=1e-15)
    assert res.q_avg_j_mol == pytest.approx(274600.0, rel=1e-15)
    assert res.covered_fraction == 0.5 and res.total_fraction == 1.0
    assert res.missing_elements == ("MN",)
    with pytest.raises(cr.CreepDataError):
        cr.effective_diffusivity("FCC-FE", {"Mn": 1.0}, T, dr)
    with pytest.raises(cr.CreepDataError):
        cr.effective_diffusivity("FCC-FE-GS", {"Fe": 1.0}, T, dr)


# ---------------------------------------------------------------------------
# back-stress, префактор, поправка
# ---------------------------------------------------------------------------
def test_back_stress_relation():
    assert cr.back_stress_mpa(100.0, 0.0) == 0.0
    assert cr.back_stress_mpa(100.0, 100.0) == pytest.approx(75.0)
    assert cr.back_stress_mpa(133.0, 100.0) == pytest.approx(0.75 * 133.0)
    assert cr.back_stress_mpa(133.3, 100.0) == pytest.approx(100.0)  # не строго <
    assert cr.back_stress_mpa(200.0, 100.0) == pytest.approx(100.0)
    with pytest.raises(cr.CreepModelError):
        cr.back_stress_mpa(-1.0, 100.0)


def test_precipitate_back_stress_weights():
    generic = cr.precipitate_back_stress([cr.Precipitate("M23C6", 500.0, 0.02)])
    assert generic == pytest.approx((0.33 + 2.0 * 0.02 ** 4) * 500.0, rel=1e-15)
    assert generic == pytest.approx(165.00016, rel=1e-12)
    gamma_pp = cr.precipitate_back_stress([{"name": 'GAMMA"', "yield_strength_mpa": 800.0,
                                            "fraction": 0.05}])
    assert gamma_pp == pytest.approx((0.5 + 2.0 * 0.05 ** 4) * 800.0, rel=1e-15)
    assert gamma_pp == pytest.approx(400.01, rel=1e-12)
    both = cr.precipitate_back_stress([cr.Precipitate("CHI_A12", 500.0, 0.02),
                                       cr.Precipitate('GAMMA"', 800.0, 0.05)])
    assert both == pytest.approx(generic + gamma_pp, rel=1e-15)
    assert cr.precipitate_back_stress([]) == 0.0
    with pytest.raises(cr.CreepModelError):
        cr.precipitate_back_stress([cr.Precipitate("X", -1.0, 0.1)])


def test_prefactor_A_composition_and_precipitate_terms():
    a0 = cr.prefactor_a("FCC-FE", {"Fe": 1.0})
    assert a0 == pytest.approx(10.0 ** 25.3 / 0.005, rel=1e-14)
    # Vf_prec = total/(total+matrix); для 316L @900C matrix=.979769, total=.020231
    m, p = 0.9797692875965259, 0.020230710207647554
    a1 = cr.prefactor_a("FCC-FE", {"Fe": 1.0}, matrix_fraction=m, total_precip_fraction=p)
    assert a1 == pytest.approx(10.0 ** 25.3 / (p / (p + m) + 0.005), rel=1e-14)
    assert a1 < a0
    # отсутствующий коэффициент элемента = 0 → c_el=0.01 (нижняя отсечка)
    assert cr.prefactor_a("FCC-FE", {"Xx": 1.0}) == pytest.approx(
        10.0 ** 25.3 / 0.005 / 0.01, rel=1e-14)
    # BCC-TI: Al-A=100 → c_el растёт, A падает относительно c=1
    a_al = cr.prefactor_a("BCC-TI", {"Al": 0.5, "Ti": 0.5})
    assert a_al == pytest.approx(10.0 ** 27.0 / 0.005 / ((100.0 * 0.5 + 1.0 * 0.5) / 1.0),
                                 rel=1e-14)
    # температурная поправка FCC-NI ниже 1023.15 K
    tc = cr.load_configs().constants["fcc_ni_co"]["temperature_correction"]
    t = 1000.0
    expected_factor = (1.0 + math.exp((t - tc["center_K"]) / tc["scale_K"])) / 10.0
    a_hi = cr.prefactor_a("FCC-NI", {"Ni": 1.0}, temperature_k=1100.0)
    a_lo = cr.prefactor_a("FCC-NI", {"Ni": 1.0}, temperature_k=t)
    assert a_lo == pytest.approx(10.0 ** 27.7 / 0.005 * expected_factor, rel=1e-14)
    assert a_hi == pytest.approx(10.0 ** 27.7 / 0.005, rel=1e-14)
    # Single Crystal: деление A на 0.0004*9
    a_ni = cr.prefactor_a("FCC-NI", {"Ni": 1.0}, temperature_k=1200.0)
    a_sc = cr.prefactor_a("FCC-NI", {"Ni": 1.0}, temperature_k=1200.0,
                          material_name="Single Crystal")
    assert a_sc == pytest.approx(a_ni / (0.0004 * 9.0), rel=1e-14)


def test_rate_correction_and_ni_co_composition_factor():
    ac, bc = 0.010667, 0.841369
    rate = 1.0e-9
    expected = (rate / ac) ** (1.0 / bc)
    got, changed = cr.apply_rate_correction(rate, ac, bc, structure="FCC-FE")
    assert changed is True and got == pytest.approx(expected, rel=1e-14)
    assert got > rate
    # при очень малой скорости кандидат меньше rate → поправка не применяется
    tiny = 1.0e-15
    got_tiny, changed_tiny = cr.apply_rate_correction(tiny, ac, bc, structure="FCC-FE")
    assert changed_tiny is False and got_tiny == tiny
    # FCC-NI: множитель c по Ni/Fe/Co
    comp = {"Ni": 0.6, "Fe": 0.3, "Co": 0.1}
    c = cr.fcc_ni_co_composition_factor("FCC-NI", comp)
    ratio = 0.6 / (0.3 + 0.6)  # Co<Ni → Ni/(Fe+Ni)
    expected_c = 1.0 + 1250.0 / (1.0 + math.exp((ratio - 0.5) / -0.025))
    assert c == pytest.approx(expected_c, rel=1e-14)
    got_ni, _ = cr.apply_rate_correction(1.0e-12, 0.000097, 0.547567,
                                         structure="FCC-NI", composition=comp)
    assert got_ni == pytest.approx(((1.0e-12 / 0.000097) / c) ** (1.0 / 0.547567),
                                  rel=1e-14)
    # Co>=Ni → (Ni+Co)/(Fe+Ni+Co)
    comp2 = {"Ni": 0.3, "Fe": 0.2, "Co": 0.5}
    ratio2 = (0.3 + 0.5) / (0.2 + 0.3 + 0.5)
    assert cr.fcc_ni_co_composition_factor("FCC-CO", comp2) == pytest.approx(
        1.0 + 1250.0 / (1.0 + math.exp((ratio2 - 0.5) / -0.025)), rel=1e-14)
    assert cr.fcc_ni_co_composition_factor("FCC-FE", comp) == 1.0


# ---------------------------------------------------------------------------
# скорость ползучести: формула, числа, монотонность
# ---------------------------------------------------------------------------
def test_creep_rate_pure_fe_control_number_and_formula():
    T, sigma, E, G, sfe = 1000.0, 100.0, 150.0, 60.0, 0.05
    d0, q = 3.0e-4, 274600.0
    dr = 1.5e7
    deff = (d0 * math.exp(-q / (R * T))
            + (d0 / dr) * math.exp(-(q / 2.0) / (R * T)))
    A = 10.0 ** 25.3 / 0.005
    shape = (sfe / (G * 1.0e9 * 2.48e-10)) ** 3
    uncorrected = A * deff * shape * ((sigma / (E * 1000.0)) ** 4)
    corrected = max(uncorrected, (uncorrected / 0.010667) ** (1.0 / 0.841369))
    res = cr.creep_rate("FCC-FE", T, sigma, {"Fe": 1.0}, sfe_J_m2=sfe,
                        E_GPa=E, G_GPa=G)
    assert res.n == 4.0
    assert res.prefactor_a == pytest.approx(A, rel=1e-14)
    assert res.diffusion.d_effective_m2_s == pytest.approx(deff, rel=1e-14)
    assert res.shape_factor == pytest.approx(shape, rel=1e-14)
    assert res.rate_uncorrected_per_s == pytest.approx(uncorrected, rel=1e-13)
    assert res.rate_per_s == pytest.approx(corrected, rel=1e-13)
    assert res.rate_10_7_per_s == pytest.approx(res.rate_per_s * 1.0e7, rel=1e-15)
    assert res.rate_correction_applied is True
    # контрольные числа проведённого расчёта (см. results/wave27_v/examples.json)
    assert res.rate_uncorrected_per_s == pytest.approx(8.096217976947964e-11, rel=1e-11)
    assert res.rate_per_s == pytest.approx(2.2353585394542429e-10, rel=1e-11)
    # диагностический режим без поправки
    raw = cr.creep_rate("FCC-FE", T, sigma, {"Fe": 1.0}, sfe_J_m2=sfe, E_GPa=E,
                        G_GPa=G, apply_correction=False)
    assert raw.rate_correction_applied is False
    assert raw.rate_per_s == pytest.approx(uncorrected, rel=1e-13)


def test_creep_rate_stress_and_temperature_monotonic():
    kw = dict(sfe_J_m2=0.05, E_GPa=150.0, G_GPa=60.0)
    rates_s = [cr.creep_rate("FCC-FE", 1000.0, s, {"Fe": 1.0}, **kw).rate_per_s
               for s in (80.0, 100.0, 120.0, 150.0)]
    assert all(a < b for a, b in zip(rates_s, rates_s[1:]))
    rates_t = [cr.creep_rate("FCC-FE", t, 100.0, {"Fe": 1.0}, **kw).rate_per_s
               for t in (900.0, 1000.0, 1100.0)]
    assert all(a < b for a, b in zip(rates_t, rates_t[1:]))
    # при sigma_p>0 эффективное напряжение растёт с sigma → скорость растёт
    rates_b = [cr.creep_rate("FCC-FE", 1000.0, s, {"Fe": 1.0}, sigma_p_mpa=100.0, **kw).rate_per_s
               for s in (110.0, 150.0, 200.0, 250.0)]
    assert all(a < b for a, b in zip(rates_b, rates_b[1:]))


def test_back_stress_lowers_rate():
    kw = dict(sfe_J_m2=0.05, E_GPa=150.0, G_GPa=60.0)
    free = cr.creep_rate("FCC-FE", 1000.0, 150.0, {"Fe": 1.0}, **kw)
    pinned = cr.creep_rate("FCC-FE", 1000.0, 150.0, {"Fe": 1.0},
                           sigma_p_mpa=100.0, **kw)
    assert free.sigma_back_mpa == 0.0
    assert pinned.sigma_back_mpa == pytest.approx(100.0)  # 150 >= 1.333*100
    assert pinned.rate_uncorrected_per_s < free.rate_uncorrected_per_s
    assert pinned.rate_per_s < free.rate_per_s
    # то же через список выделений
    via_prec = cr.creep_rate("FCC-FE", 1000.0, 150.0, {"Fe": 1.0}, **kw,
                             precipitates=[cr.Precipitate("M23C6", 300.0, 0.02)])
    expected_sp = (0.33 + 2.0 * 0.02 ** 4) * 300.0  # 99.000096 < 150/1.333
    assert via_prec.sigma_p_mpa == pytest.approx(expected_sp, rel=1e-15)
    assert via_prec.sigma_back_mpa == pytest.approx(expected_sp, rel=1e-15)


def test_bcc_path_uses_Gb_over_RT_and_does_not_need_sfe():
    T = 1000.0
    res = cr.creep_rate("BCC-FE", T, 100.0, {"Fe": 1.0}, E_GPa=150.0, G_GPa=60.0)
    assert res.n == 3.0
    assert res.shape_factor == pytest.approx(60.0e9 * 2.48e-10 / (R * T), rel=1e-14)
    assert res.rate_per_s > 0
    # SFE для BCC-пути не используется: любое значение даёт ту же скорость
    res2 = cr.creep_rate("BCC-FE", T, 100.0, {"Fe": 1.0}, E_GPa=150.0, G_GPa=60.0,
                         sfe_J_m2=0.5)
    assert res2.rate_per_s == pytest.approx(res.rate_per_s, rel=1e-15)
    for structure in ("FCC-FE", "FCC-NI", "FCC-FE-GS"):
        with pytest.raises(cr.CreepDataError):
            cr.creep_rate(structure, T, 100.0, {"Ni": 1.0}, E_GPa=150.0, G_GPa=60.0)


def test_single_crystal_overrides_rate_and_rupture():
    comp = {"Ni": 0.6, "Fe": 0.3, "Co": 0.1}
    common = dict(sfe_J_m2=0.05, E_GPa=150.0, G_GPa=60.0, material_type="Single Crystal")
    normal = cr.creep_rate("FCC-NI", 1100.0, 200.0, comp, **common)
    sc = cr.creep_rate("FCC-NI", 1100.0, 200.0, comp, material_name="Single Crystal", **common)
    assert sc.n == 5.0 and normal.n == 4.0
    assert sc.prefactor_a == pytest.approx(normal.prefactor_a / (0.0004 * 9.0), rel=1e-14)
    assert sc.rate_per_s != normal.rate_per_s
    rup = cr.rupture_time_hours("FCC-NI", 1.0e-8, temperature_k=1100.0,
                                material_name="Single Crystal")
    assert (rup.a, rup.b) == (0.52, -0.8)


def test_general_steel_merge_helpers_and_structure_path():
    assert cr.general_steel_cr_weight(0.03) == 0.0
    assert cr.general_steel_cr_weight(0.09) == 1.0
    assert cr.general_steel_cr_weight(0.06) == pytest.approx(0.5, rel=1e-15)
    w = cr.general_steel_cr_weight(0.075)
    assert w == pytest.approx(1.0 / (1.0 + math.exp((0.06 - 0.075) / 0.006)), rel=1e-14)
    assert w == pytest.approx(1.0 - cr.general_steel_cr_weight(0.045), rel=1e-14)
    assert cr.merge_general_steel_rates(2.0, 8.0, 0.5) == pytest.approx(4.0, rel=1e-14)
    assert cr.merge_general_steel_rates(2.0, 8.0, 0.0) == 2.0
    assert cr.merge_general_steel_rates(2.0, 8.0, 1.0) == 8.0
    kw = dict(sfe_J_m2=0.05, E_GPa=127.64082723538657, G_GPa=47.718736770360586,
              material_type="General Steel")
    high = cr.creep_rate("FCC-FE-GS", 1173.15, 100.0,
                         {"Cr": 0.18, "Ni": 0.12, "Fe": 0.70}, **kw)
    assert high.general_steel is not None
    assert high.general_steel["cr_weight"] == 1.0
    assert high.rate_per_s == pytest.approx(high.general_steel["rate2"], rel=1e-14)
    assert high.rate_per_s == pytest.approx(3.9743519034920046e-07, rel=1e-11)
    low = cr.creep_rate("FCC-FE-GS", 1173.15, 100.0,
                        {"Cr": 0.02, "Ni": 0.12, "Fe": 0.86}, **kw)
    assert low.general_steel["cr_weight"] == 0.0
    assert low.rate_per_s == pytest.approx(low.general_steel["rate1"], rel=1e-14)


def test_unsupported_and_invalid_inputs():
    kw = dict(sfe_J_m2=0.05, E_GPa=150.0, G_GPa=60.0)
    for structure in cr.UNSUPPORTED_STRUCTURES:
        with pytest.raises(cr.CreepNotSupportedError):
            cr.creep_rate(structure, 1000.0, 100.0, {"Fe": 1.0}, **kw)
    with pytest.raises(cr.CreepModelError):
        cr.creep_rate("NO_SUCH", 1000.0, 100.0, {"Fe": 1.0}, **kw)
    with pytest.raises(cr.CreepModelError):
        cr.creep_rate("FCC-FE", 1000.0, 100.0, {"Fe": -0.1}, **kw)
    with pytest.raises(cr.CreepModelError):
        cr.creep_rate("FCC-FE", 0.0, 100.0, {"Fe": 1.0}, **kw)
    with pytest.raises(cr.CreepDataError):
        cr.creep_rate("FCC-FE", 1000.0, 100.0, {"Fe": 1.0}, sfe_J_m2=0.05)
    with pytest.raises(cr.CreepModelError):
        # sigma=0 → эффективное напряжение равно нулю, скорость не определена
        cr.creep_rate("FCC-FE", 1000.0, 0.0, {"Fe": 1.0}, sigma_p_mpa=100.0, **kw)
    with pytest.raises(cr.CreepDataError):
        cr.load_configs(ROOT / "configs")  # там нет _manifest.json ползучести


# ---------------------------------------------------------------------------
# время до разрушения
# ---------------------------------------------------------------------------
def test_rupture_time_relation_and_hours_conversion():
    rate = 1.0e-9
    expected_sec = 0.4 * rate ** -0.875
    rup = cr.rupture_time_hours("FCC-FE", rate)
    assert (rup.a, rup.b) == (0.4, -0.875)
    assert rup.parameter_keys == ("ARupture-A", "BRupture-A")
    assert rup.rupture_seconds == pytest.approx(expected_sec, rel=1e-14)
    assert rup.rupture_hours == pytest.approx(expected_sec / 3600.0, rel=1e-14)
    assert rup.rupture_hours == pytest.approx(0.4 * rate ** -0.875 / 3600.0, rel=1e-14)
    # с ростом скорости время падает
    hours = [cr.rupture_time_hours("FCC-FE", r).rupture_hours
             for r in (1.0e-10, 1.0e-9, 1.0e-8)]
    assert hours[0] > hours[1] > hours[2]
    # BCC-FE — свои a,b из creep.def
    rup_bcc = cr.rupture_time_hours("BCC-FE", rate)
    assert (rup_bcc.a, rup_bcc.b) == (0.2424, -0.85)
    assert rup_bcc.rupture_hours == pytest.approx(0.2424 * rate ** -0.85 / 3600.0, rel=1e-14)
    with pytest.raises(cr.CreepModelError):
        cr.rupture_time_hours("FCC-FE", 0.0)


def test_rupture_ni_co_selection_by_precipitates_and_temperature():
    # без выделений: ARupture-A/BRupture-A (0.2,-1)
    for structure in ("FCC-NI", "FCC-CO"):
        r0 = cr.rupture_time_hours(structure, 1.0e-8, temperature_k=1100.0,
                                   has_precipitates=False)
        assert (r0.a, r0.b) == (0.2, -1.0)
        # T >= 1034 K → P
        rp = cr.rupture_time_hours(structure, 1.0e-8, temperature_k=1034.0,
                                   has_precipitates=True)
        assert (rp.a, rp.b) == (0.4, -0.85) and rp.parameter_keys == ("ARupture-P", "BRupture-P")
        # T < 1034 K → T
        rt = cr.rupture_time_hours(structure, 1.0e-8, temperature_k=1033.9,
                                   has_precipitates=True)
        assert (rt.a, rt.b) == (1.07, -0.85) and rt.parameter_keys == ("ARupture-T", "BRupture-T")
    with pytest.raises(cr.CreepDataError):
        cr.rupture_time_hours("FCC-NI", 1.0e-8, has_precipitates=True)
    # прочие структуры всегда A/B
    rti = cr.rupture_time_hours("HCP-TI", 1.0e-8, has_precipitates=True, temperature_k=500.0)
    assert (rti.a, rti.b) == (0.2065, -0.9226)
    rco = cr.rupture_time_hours("FCC-CO", 1.0e-8, material_name="Single Crystal")
    assert (rco.a, rco.b) == (0.52, -0.8)


# ---------------------------------------------------------------------------
# 316L: равновесие 27-Б + модель
# ---------------------------------------------------------------------------
def _load_316l_point(temperature_k: float):
    eq = json.loads(EQ_316L.read_text("utf-8"))
    point = next(p for p in eq["points"]
                 if abs(float(p["temperature_k"]) - temperature_k) < 1e-6)
    matrix = next(p for p in point["phases"] if p["phase"] == "FCC_A1")
    total_precip = sum(float(p["phase_fraction"]) for p in point["phases"]
                       if p["phase"] != "FCC_A1")
    composition = {str(k).upper(): float(v) for k, v in matrix["site_fractions"][0].items()}
    return matrix, total_precip, composition


def test_316l_900c_control_numbers():
    T = 1173.15
    matrix, total_precip, comp = _load_316l_point(T)
    rate, rup = cr.creep_assessment_from_properties(
        "FCC-FE", T, 100.0, comp, phase="FCC_A1", site_fractions=matrix["site_fractions"],
        sfe_J_m2=0.05, matrix_fraction=float(matrix["phase_fraction"]),
        total_precip_fraction=total_precip,
        material_type="Austenitic Stainless Steel")
    m = cr.elastic_moduli_from_27b("FCC_A1", matrix["site_fractions"], T)
    assert m.E_GPa == pytest.approx(127.64082723538657, rel=1e-12)
    assert m.G_GPa == pytest.approx(47.718736770360586, rel=1e-12)
    assert rate.n == 4.0 and rate.composition_coefficient == 1.0
    assert rate.prefactor_a == pytest.approx(7.908070343779292e26, rel=1e-12)
    assert rate.diffusion.d0_avg_m2_s == pytest.approx(2.4190112271794126e-4, rel=1e-12)
    assert rate.diffusion.q_avg_j_mol == pytest.approx(273640.66676209983, rel=1e-12)
    assert rate.diffusion.d_effective_m2_s == pytest.approx(1.715054361874157e-16, rel=1e-12)
    assert rate.shape_factor == pytest.approx(7.5420282627548e-08, rel=1e-12)
    assert rate.sigma_back_mpa == 0.0
    assert rate.rate_uncorrected_per_s == pytest.approx(3.853702005372875e-09, rel=1e-11)
    assert rate.rate_correction_applied is True
    assert rate.rate_per_s == pytest.approx(2.204122094244661e-08, rel=1e-11)
    assert rate.rate_10_7_per_s == pytest.approx(0.2204122094244661, rel=1e-11)
    assert (rup.a, rup.b) == (0.4, -0.875)
    assert rup.rupture_seconds == pytest.approx(2003220.7003335477, rel=1e-11)
    assert rup.rupture_hours == pytest.approx(556.4501945370966, rel=1e-11)


def test_316l_1100c_control_numbers():
    T = 1373.15
    matrix, total_precip, comp = _load_316l_point(T)
    assert total_precip == 0.0
    rate, rup = cr.creep_assessment_from_properties(
        "FCC-FE", T, 100.0, comp, phase="FCC_A1", site_fractions=matrix["site_fractions"],
        sfe_J_m2=0.05, matrix_fraction=float(matrix["phase_fraction"]),
        total_precip_fraction=total_precip,
        material_type="Austenitic Stainless Steel")
    m = cr.elastic_moduli_from_27b("FCC_A1", matrix["site_fractions"], T)
    assert m.E_GPa == pytest.approx(111.66179655374644, rel=1e-12)
    assert m.G_GPa == pytest.approx(41.48072148186426, rel=1e-12)
    assert rate.prefactor_a == pytest.approx(3.990524629937766e27, rel=1e-12)
    assert rate.diffusion.d_effective_m2_s == pytest.approx(9.534201838381747e-15, rel=1e-12)
    assert rate.rate_uncorrected_per_s == pytest.approx(2.8100364870883156e-06, rel=1e-11)
    assert rate.rate_per_s == pytest.approx(5.569622344174271e-05, rel=1e-11)
    assert rup.rupture_hours == pytest.approx(0.586354092716008, rel=1e-11)
    # ниже T скорость меньше при том же sigma (вход SFE тот же)
    matrix900, total900, comp900 = _load_316l_point(1173.15)
    r900 = cr.creep_rate("FCC-FE", 1173.15, 100.0, comp900, sfe_J_m2=0.05,
                         E_GPa=127.64082723538657, G_GPa=47.718736770360586,
                         matrix_fraction=float(matrix900["phase_fraction"]),
                         total_precip_fraction=total900)
    assert r900.rate_per_s < rate.rate_per_s


def test_316l_backstress_and_rupture_trends_with_sigma():
    T = 1173.15
    matrix, total_precip, comp = _load_316l_point(T)
    m = cr.elastic_moduli_from_27b("FCC_A1", matrix["site_fractions"], T)
    kw = dict(sfe_J_m2=0.05, E_GPa=m.E_GPa, G_GPa=m.G_GPa,
              matrix_fraction=float(matrix["phase_fraction"]),
              total_precip_fraction=total_precip, material_type="Austenitic Stainless Steel")
    rates, hours = [], []
    for sigma in (80.0, 100.0, 120.0, 150.0):
        r, rup = cr.creep_assessment("FCC-FE", T, sigma, comp, **kw)
        rates.append(r.rate_per_s)
        hours.append(rup.rupture_hours)
    assert all(a < b for a, b in zip(rates, rates[1:]))
    assert all(a > b for a, b in zip(hours, hours[1:]))
    # sigma_p=50 МПа: back-stress включается, скорость ниже
    r_free, _ = cr.creep_assessment("FCC-FE", T, 100.0, comp, **kw)
    r_pin, _ = cr.creep_assessment("FCC-FE", T, 100.0, comp, sigma_p_mpa=50.0, **kw)
    assert r_pin.sigma_back_mpa == pytest.approx(50.0)
    assert r_pin.rate_per_s < r_free.rate_per_s


# ---------------------------------------------------------------------------
# полная кривая ползучести ε(t) (fcreep.exe, волна 30-Г)
# ---------------------------------------------------------------------------
def test_fcreep_curve_constants_and_is_ratio():
    assert cr.FCREEP_TAU_S == 1.0e6
    assert cr.FCREEP_TERTIARY_FACTOR == 1.1
    assert cr.FCREEP_TERTIARY_POWER == 4.0
    assert cr.FCREEP_TERTIARY_PREFACTOR == 2.0
    assert cr.FCREEP_IS_RATIO_DEFAULT == 3.0
    for structure in ("FCC-FE", "BCC-FE", "FCC-NI", "FCC-FE-GS", "BCC-TI"):
        assert cr.creep_is_ratio(structure) == 3.0


def test_elastic_strain_formula():
    assert cr.elastic_strain(100.0, 150.0) == pytest.approx(100.0 / 150000.0, rel=1e-15)
    assert cr.elastic_strain(0.0, 150.0) == 0.0
    with pytest.raises(cr.CreepModelError):
        cr.elastic_strain(100.0, 0.0)
    with pytest.raises(cr.CreepModelError):
        cr.elastic_strain(-1.0, 150.0)


def test_creep_strain_point_decomposition_and_monotonic():
    rate = 2.2353585394542429e-10
    tr = 111270796.984795
    e0 = 100.0 / 150000.0
    p0 = cr.creep_strain_point(rate, 0.0, tr, initial_strain=e0, is_ratio=3.0)
    assert p0.strain_total == pytest.approx(e0, rel=1e-15)
    assert (p0.strain_primary, p0.strain_secondary, p0.strain_tertiary) == (0.0, 0.0, 0.0)
    # при t=0 полная скорость = ISRatio·α (первичная α·(IS−1) + вторичная α)
    assert p0.strain_rate_per_s == pytest.approx(3.0 * rate, rel=1e-12)
    # на разрушении третичная стадия доминирует над вторичной и первичной
    pr = cr.creep_strain_point(rate, tr, tr, initial_strain=e0, is_ratio=3.0)
    assert pr.strain_tertiary > pr.strain_secondary > pr.strain_primary > 0.0
    assert pr.strain_secondary == pytest.approx(rate * tr, rel=1e-12)
    # контрольные числа чистого Fe (FCC-FE, 1000 K, 100 МПа, E=150 ГПа)
    assert pr.strain_total == pytest.approx(0.0986184140891608, rel=1e-9)
    # монотонность по времени
    strains = [cr.creep_strain_point(rate, t, tr, initial_strain=e0,
                                     is_ratio=3.0).strain_total
               for t in (0.0, 1e6, 1e7, 1e8, tr)]
    assert all(a < b for a, b in zip(strains, strains[1:]))


def test_creep_curve_matches_assessment_and_is_monotonic():
    curve = cr.creep_curve("FCC-FE", 1000.0, 100.0, {"Fe": 1.0},
                           sfe_J_m2=0.05, E_GPa=150.0, G_GPa=60.0)
    rate, rup = cr.creep_assessment("FCC-FE", 1000.0, 100.0, {"Fe": 1.0},
                                    sfe_J_m2=0.05, E_GPa=150.0, G_GPa=60.0)
    assert curve.rate.rate_per_s == pytest.approx(rate.rate_per_s, rel=1e-15)
    assert curve.rupture.rupture_seconds == pytest.approx(rup.rupture_seconds, rel=1e-15)
    assert curve.initial_strain == pytest.approx(100.0 / 150000.0, rel=1e-15)
    assert curve.is_ratio == 3.0 and curve.tau_s == 1.0e6
    assert len(curve.time_s) == 101
    assert curve.time_s[0] == 0.0
    assert curve.time_s[-1] == pytest.approx(rup.rupture_seconds, rel=1e-12)
    assert all(a < b for a, b in zip(curve.strain, curve.strain[1:]))
    assert curve.strain_at_rupture == pytest.approx(curve.strain[-1], rel=1e-12)
    # скорость имеет классическую U-форму: первичная замедляется, третичная
    # ускоряется; на старте скорость ≈ ISRatio·α, затем падает к минимуму
    rates = curve.strain_rate_per_s
    assert rates[0] == pytest.approx(3.0 * curve.rate.rate_per_s, rel=1e-12)
    assert rates[1] < rates[0]                      # замедление первичной стадии
    assert curve.rate_at_rupture_per_s > min(rates)  # ускорение третичной стадии
    # явная сетка времени воспроизводится
    curve2 = cr.creep_curve("FCC-FE", 1000.0, 100.0, {"Fe": 1.0},
                            sfe_J_m2=0.05, E_GPa=150.0, G_GPa=60.0,
                            time_s=[0.0, 1.0e6, 1.0e8])
    assert curve2.time_s == (0.0, 1.0e6, 1.0e8)
    assert curve2.strain[0] == pytest.approx(curve2.initial_strain, rel=1e-15)


def test_time_to_strain_round_trip_and_refusals():
    rate, rup = cr.creep_assessment("FCC-FE", 1000.0, 100.0, {"Fe": 1.0},
                                    sfe_J_m2=0.05, E_GPa=150.0, G_GPa=60.0)
    e0 = cr.elastic_strain(100.0, 150.0)
    for target in (e0 * 1.5, 0.01, 0.05, 0.09):
        t = cr.time_to_strain(target, rate.rate_per_s, rup.rupture_seconds,
                              initial_strain=e0, is_ratio=3.0)
        point = cr.creep_strain_point(rate.rate_per_s, t, rup.rupture_seconds,
                                      initial_strain=e0, is_ratio=3.0)
        assert point.strain_total == pytest.approx(target, rel=1e-9)
    # цель = начальная деформация → 0
    assert cr.time_to_strain(e0, rate.rate_per_s, rup.rupture_seconds,
                             initial_strain=e0, is_ratio=3.0) == 0.0
    # цель меньше начальной → ошибка
    with pytest.raises(cr.CreepModelError):
        cr.time_to_strain(e0 - 1.0e-4, rate.rate_per_s, rup.rupture_seconds,
                          initial_strain=e0, is_ratio=3.0)
    # цель больше ε(t_r) в пределах по умолчанию t_r → ошибка
    with pytest.raises(cr.CreepModelError):
        cr.time_to_strain(1.0, rate.rate_per_s, rup.rupture_seconds,
                          initial_strain=e0, is_ratio=3.0)
    # с большим max_time_s достижима (третичная стадия ε_t ~ t^5 неограниченна)
    t_big = cr.time_to_strain(1.0, rate.rate_per_s, rup.rupture_seconds,
                              initial_strain=e0, is_ratio=3.0, max_time_s=1.0e10)
    assert t_big > rup.rupture_seconds


def test_creep_curve_unsupported_zr_and_invalid_inputs():
    for structure in cr.UNSUPPORTED_STRUCTURES:
        with pytest.raises(cr.CreepNotSupportedError):
            cr.creep_curve(structure, 1000.0, 100.0, {"Zr": 1.0},
                           E_GPa=100.0, G_GPa=40.0)
    with pytest.raises(cr.CreepModelError):
        cr.creep_strain_point(1.0e-9, -1.0, 1.0e5)  # время < 0
    with pytest.raises(cr.CreepModelError):
        cr.creep_strain_point(1.0e-9, 0.0, 0.0)  # t_r <= 0
    with pytest.raises(cr.CreepModelError):
        cr.creep_strain_point(1.0e-9, 1.0, 1.0e5, is_ratio=0.5)  # IS < 1
    with pytest.raises(cr.CreepModelError):
        cr.creep_curve("FCC-FE", 1000.0, 100.0, {"Fe": 1.0},
                       sfe_J_m2=0.05, E_GPa=150.0, G_GPa=60.0, points=1)


# ---------------------------------------------------------------------------
# Полная кривая: контрольные случаи 30-В, переведённые на канонический API
# 30-Г (creep_strain_point/time_to_strain с is_ratio). Старых имён и
# сигнатур 30-В в модуле нет — см. отчёт tasks/WAVE30_VG_INTEGR_OTCHET_RUKOVODITELU.md.
# ---------------------------------------------------------------------------
def test_creep_strain_point_control_numbers_at_zero_initial_strain():
    # rate=1e-8 1/с, t=1e6 с, t_r=1e7 с, IS=3, ε0=0.
    pt = cr.creep_strain_point(1e-8, 1e6, 1e7, initial_strain=0.0, is_ratio=3.0)
    assert pt.strain_primary == pytest.approx(0.008172396554020776, rel=1e-12)
    assert pt.strain_secondary == pytest.approx(0.01, rel=1e-12)
    assert pt.strain_tertiary == pytest.approx(2.9282e-06, rel=1e-9)
    assert pt.strain_total == pytest.approx(0.018175324754020773, rel=1e-12)
    assert pt.strain_true == pytest.approx(
        math.log(1.0 + 0.018175324754020773), rel=1e-12)
    # независимая запись первичной добавки из strain_calc
    primary = (1e-8 * 1e6) * math.log(1.0 + 2.0 * (1.0 - math.exp(-1.0)))
    assert pt.strain_primary == pytest.approx(primary, rel=1e-12)
    # канонические константы fcreep.exe (30-Г)
    assert cr.FCREEP_TAU_S == 1.0e6
    assert cr.FCREEP_TERTIARY_FACTOR == 1.1
    assert cr.FCREEP_TERTIARY_POWER == 4.0
    assert cr.FCREEP_TERTIARY_PREFACTOR == 2.0
    assert cr.FCREEP_IS_RATIO_DEFAULT == 3.0


def test_creep_strain_point_initial_strain_and_is_ratio():
    # ε0 сдвигает кривую вверх на ε0
    base = cr.creep_strain_point(1e-8, 1e6, 1e7, initial_strain=0.0, is_ratio=3.0)
    with_e0 = cr.creep_strain_point(1e-8, 1e6, 1e7, initial_strain=0.005,
                                    is_ratio=3.0)
    assert with_e0.strain_total == pytest.approx(
        base.strain_total + 0.005, rel=1e-12)
    assert with_e0.strain_true == pytest.approx(
        math.log1p(base.strain_total + 0.005), rel=1e-12)
    # IS=1 → первичной добавки нет
    ps1 = cr.creep_strain_point(1e-8, 1e6, 1e7, initial_strain=0.0, is_ratio=1.0)
    assert ps1.strain_primary == pytest.approx(0.0, abs=1e-15)
    # IS↑ → первичная добавка ↑ (при том же t)
    ps10 = cr.creep_strain_point(1e-8, 1e6, 1e7, initial_strain=0.0, is_ratio=10.0)
    assert ps10.strain_primary > base.strain_primary > ps1.strain_primary
    # начальная полная скорость = IS·α и для несимметричного IS
    at0 = cr.creep_strain_point(1e-8, 0.0, 1e7, is_ratio=10.0)
    assert at0.strain_rate_per_s == pytest.approx(10.0e-8, rel=1e-12)


def test_creep_strain_point_monotonic_and_analytic_rate():
    ts = [0.0, 1e5, 1e6, 5e6, 9e6]
    pts = [cr.creep_strain_point(1e-8, t, 1e7, is_ratio=3.0) for t in ts]
    assert all(a.strain_total < b.strain_total for a, b in zip(pts, pts[1:]))
    assert all(a.strain_true < b.strain_true for a, b in zip(pts, pts[1:]))
    # скорость положительна; при t=0 аналитическая производная даёт точно IS·α
    at0 = pts[0]
    assert at0.strain_rate_per_s == pytest.approx(3e-8, rel=1e-12)
    assert at0.strain_rate_true_per_s == pytest.approx(3e-8, rel=1e-12)
    for pt in pts[1:]:
        assert pt.strain_rate_per_s > 0.0
        # истинная скорость = ε̇/(1+ε)
        assert pt.strain_rate_true_per_s == pytest.approx(
            pt.strain_rate_per_s / (1.0 + pt.strain_total), rel=1e-13)
    # у t_r третичная расходится → скорость сильно выше вторичной
    near_rupture = cr.creep_strain_point(1e-8, 9.5e6, 1e7, is_ratio=3.0)
    assert near_rupture.strain_rate_per_s > 1e-7


def test_time_to_strain_round_trip_canonical_arguments():
    rate, tr = 1e-8, 1e7
    for target in (0.005, 0.01, 0.02, 0.05):
        t = cr.time_to_strain(target, rate, tr, is_ratio=3.0)
        back = cr.creep_strain_point(rate, t, tr, is_ratio=3.0)
        assert back.strain_total == pytest.approx(target, rel=1e-8)
        assert back.strain_true == pytest.approx(math.log1p(target), rel=1e-8)
    # с ε0 цель отсчитывается от неё
    t2 = cr.time_to_strain(0.015, rate, tr, initial_strain=0.005, is_ratio=3.0)
    back2 = cr.creep_strain_point(
        rate, t2, tr, initial_strain=0.005, is_ratio=3.0)
    assert back2.strain_total == pytest.approx(0.015, rel=1e-8)


def test_creep_strain_point_and_time_to_strain_input_errors():
    with pytest.raises(cr.CreepModelError):
        cr.creep_strain_point(0.0, 1e6, 1e7)
    with pytest.raises(cr.CreepModelError):
        cr.creep_strain_point(1e-8, -1.0, 1e7)
    with pytest.raises(cr.CreepModelError):
        cr.creep_strain_point(1e-8, 1e6, 0.0)
    # цель ниже начальной деформации → ошибка; равная ей → 0 с (канон 30-Г)
    with pytest.raises(cr.CreepModelError):
        cr.time_to_strain(0.001, 1e-8, 1e7, initial_strain=0.005)
    assert cr.time_to_strain(0.005, 1e-8, 1e7, initial_strain=0.005) == 0.0
    # цель недостижима в пределах жизни t_r по умолчанию
    with pytest.raises(cr.CreepModelError):
        cr.time_to_strain(1e9, 1e-8, 1e7)


def test_only_canonical_fcreep_curve_api_is_exported():
    """Итог слияния 30-В в 30-Г: старых дублей кривой в модуле не осталось."""
    import inspect
    assert list(inspect.signature(cr.creep_curve).parameters)[:4] == [
        "structure", "temperature_k", "sigma_mpa", "composition"]
    assert list(inspect.signature(cr.time_to_strain).parameters)[:3] == [
        "target_strain", "rate_per_s", "rupture_seconds"]
    for old_name in ("creep_strain_at_time", "_primary_secondary_ratio",
                     "_strain_components", "CreepCurvePoint",
                     "PRIMARY_DECAY_RATE", "TERTIARY_TIME_FACTOR",
                     "TERTIARY_POWER", "TERTIARY_PREFACTOR",
                     "CREEP_IS_RATIO_DEFAULT"):
        assert not hasattr(cr, old_name), old_name
        assert old_name not in cr.__all__
    for canonical_name in ("creep_strain_point", "creep_curve", "time_to_strain",
                           "creep_is_ratio", "elastic_strain",
                           "CreepStrainPoint", "CreepCurveResult",
                           "FCREEP_TAU_S", "FCREEP_TERTIARY_FACTOR",
                           "FCREEP_TERTIARY_POWER", "FCREEP_TERTIARY_PREFACTOR",
                           "FCREEP_IS_RATIO_DEFAULT"):
        assert canonical_name in cr.__all__, canonical_name
