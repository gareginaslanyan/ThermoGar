# -*- coding: utf-8 -*-
"""Тесты flow stress JMatPro 7 (волна 27-Д).

Запуск из корня рабочего дерева::

    $env:PYTHONHASHSEED = '0'
    & 'D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe' -B -X utf8 -m pytest tools/test_jmatpro_flow.py -v

Числа-эталоны для 316L берутся из сохранённого равновесия 27-Б
(``results/wave27_b/equilibrium_316l_properties.json``) и формул, восстановленных
из ``ttpcn.exe``/``heist.exe``.  SFE в 27-Б нет: для DDC-проверки это явный
тестовый вход 0.05 Дж/м² (не свойство 316L).  sigma_p=0 — нижняя оценка
back-stress.  Тесты не запускают pycalphad, exe JMatPro и приложение.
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

import thermogar_jmatpro_flow as fl  # noqa: E402
import jmatpro_flow_export as export  # noqa: E402

CONFIG_DIR = ROOT / "configs" / "jmatpro_flow"
EQ_316L = ROOT / "results" / "wave27_b" / "equilibrium_316l_properties.json"


def _load_316l_point(temperature_k: float):
    eq = json.loads(EQ_316L.read_text("utf-8"))
    point = next(p for p in eq["points"]
                 if abs(float(p["temperature_k"]) - temperature_k) < 1e-6)
    matrix = next(p for p in point["phases"] if p["phase"] == "FCC_A1")
    props = point["phase_properties"][point["phases"].index(matrix)]["properties"]
    total_precip = sum(float(p["phase_fraction"]) for p in point["phases"]
                       if p["phase"] != "FCC_A1")
    return matrix, props, total_precip


# ---------------------------------------------------------------------------
# конфигурация
# ---------------------------------------------------------------------------
def test_configs_load_with_expected_counts_and_attribution():
    cfg = fl.load_configs()
    assert cfg.srs["schema"] == fl.SCHEMA_SRS
    assert cfg.str_comp["schema"] == fl.SCHEMA_STRCOMP
    assert cfg.sh_cfg["schema"] == fl.SCHEMA_SHCFG
    assert cfg.flow_stress_cdb["schema"] == fl.SCHEMA_CDB
    assert cfg.constants["schema"] == fl.SCHEMA_CONSTANTS
    for doc in (cfg.srs, cfg.str_comp, cfg.sh_cfg, cfg.flow_stress_cdb,
                cfg.constants, cfg.manifest):
        assert "JMatPro 7" in doc["attribution"]
        assert "right holder allowed use" in doc["attribution"]
    assert len(cfg.srs["alloy_to_structure"]) == 9
    assert len(cfg.srs["structures"]) == 5
    assert cfg.str_comp["counts"] == {
        "alloy_map": 11, "areas": 4, "parameter_entries": 186,
        "unique_parameters": 186, "elements": 62,
    }
    assert cfg.str_comp["duplicates"] == []
    assert cfg.sh_cfg["counts"] == {"alloys": 10, "entries": 100, "prefixes": 10}
    cdb_counts = cfg.flow_stress_cdb["counts"]
    assert cdb_counts["FUN"] == 2 and cdb_counts["PAR"] == 303
    assert cdb_counts["numeric"] == 166 and cdb_counts["references"] == 137
    assert cdb_counts["degree0"] == 298 and cdb_counts["degree1"] == 5
    assert cdb_counts["refs"] == {"FS_UN_ASS": 137}
    assert cfg.flow_stress_cdb["functions"] == {"ZERO": 0.0, "FS_UN_ASS": 0.0}
    assert cfg.manifest["counts"] == {
        "srs_alloy_maps": 9, "srs_structures": 5, "str_comp_alloys": 11,
        "str_comp_areas": 4, "str_comp_parameters": 186, "sh_cfg_alloys": 10,
        "sh_cfg_entries": 100, "flow_stress_par": 303,
        "flow_stress_numeric": 166, "flow_stress_refs": 137,
    }


def test_manifest_hashes_match_committed_json():
    manifest = json.loads((CONFIG_DIR / "_manifest.json").read_text("utf-8"))
    assert manifest["schema"] == fl.SCHEMA_MANIFEST
    assert len(manifest["files"]) == 5
    for item in manifest["files"]:
        data = (CONFIG_DIR / item["name"]).read_bytes()
        assert hashlib.sha256(data).hexdigest() == item["sha256"], item["name"]
        assert len(data) == item["bytes"]
    assert manifest["raw_sources"]["srs.def"]["sha256"] == (
        "7681aa4667eccacb35f07836e81092505e196de472ff634d93bccf81dada3b98")
    assert manifest["raw_sources"]["str_comp.def"]["sha256"] == (
        "ee188abf1b8367449676c631a260eb483e6cb6a486c0906ef94697da5edb899c")
    assert manifest["raw_sources"]["sh.cfg"]["sha256"] == (
        "f902d609b7f52fc6260ee20b98e2a9e417c6a7f49be73cda28299762b81e9208")
    assert manifest["raw_sources"]["Flow_Stress.CDB"]["sha256"] == (
        "24b12734a55aa2e7dff1d78da9ef9f6dd3f311ce8c314217634c5af6932a2e22")
    assert manifest["raw_sources"]["ttpcn.exe"]["sha256"] == (
        "10c427c82b085f6a76cfcf3802065e7bf3c377fc3dced94bc3e44e9cb96ae6a7")
    assert manifest["raw_sources"]["heist.exe"]["sha256"] == (
        "7e23196bc8ed228c5f897d1cc4a2bdea8f621f860e2f3165e350ce60f4ee9209")
    assert manifest["raw_sources"]["fcreep.exe"]["sha256"] == (
        "0392a5214fec6427c52fc766ef58a8e79d9db2c1917239dfdaca0be03717e824")


def test_srs_values_and_general_steel_mapping_discrepancy():
    cfg = fl.load_configs()
    assert fl.strain_rate_sensitivity("FCC-FE") == 0.035
    assert fl.strain_rate_sensitivity("BCC-FE") == 0.018
    assert fl.strain_rate_sensitivity("FCC-NI") == 0.01
    assert fl.strain_rate_sensitivity("FCC-CO") == 0.01
    assert fl.strain_rate_sensitivity("BCC-TI") == 0.018
    assert fl.strain_rate_sensitivity("Austenitic Stainless Steel") == 0.035
    assert fl.strain_rate_sensitivity("Titanium Alloy") == 0.018
    assert fl.srs_structure_for_alloy("Austenitic Stainless Steel") == "FCC-FE"
    assert cfg.srs["structures"]["FCC-FE"]["raw"] == "0.035"
    # Наблюдаемое расхождение карт: General Steel → BCC-FE в srs.def,
    # но General Steel → FCC-FE в str_comp.def.  Модуль его не «исправляет».
    assert cfg.srs["alloy_to_structure"]["General Steel"] == "BCC-FE"
    assert cfg.str_comp["alloy_to_structure"]["General Steel"] == "FCC-FE"
    with pytest.raises(fl.FlowModelError):
        fl.strain_rate_sensitivity("Unobtainium")


def test_str_comp_values_match_def():
    cfg = fl.load_configs()
    bcc = cfg.str_comp["areas"]["BCC-FE"]
    assert bcc["C"] == {"Alpha": 0.8, "Beta": 100.0, "AE": 5000.0}
    assert bcc["Fe"] == {"Alpha": 0.65, "Beta": 100.0, "AE": 2500.0}
    fcc = cfg.str_comp["areas"]["FCC"]
    assert fcc["Fe"] == {"Alpha": 0.60, "Beta": 85.0, "AE": 2500.0}
    assert fcc["Cr"] == {"Alpha": 0.45, "Beta": 100.0, "AE": 3200.0}
    assert fcc["C"] == {"Alpha": 0.8, "Beta": 100.0, "AE": 5000.0}
    hcp = cfg.str_comp["areas"]["HCP-TI"]
    assert hcp["Ti"] == {"Alpha": 0.65, "Beta": 100.0, "AE": 3000.0}
    assert hcp["V"] == {"Alpha": 0.65, "Beta": 100.0, "AE": 3000.0}
    bcti = cfg.str_comp["areas"]["BCC-TI"]
    assert bcti["V"] == {"Alpha": 0.65, "Beta": 100.0, "AE": 3000.0}
    assert cfg.str_comp["areas"]["FCC"].keys() == {
        "C", "Si", "Mn", "Cr", "Mo", "Ni", "Co", "Cu", "Ti", "Nb", "N",
        "Al", "Zr", "W", "Fe"}
    assert fl.canonical_element("CR") == "Cr"
    assert fl.canonical_element("ni") == "Ni"
    assert fl.normalize_phase_area("FCC-FE") == "FCC"
    assert fl.normalize_phase_area("FCC-NI") == "FCC"
    assert fl.normalize_phase_area("FCC-CO") == "FCC"
    assert fl.normalize_phase_area("BCC-FE") == "BCC-FE"
    assert fl.normalize_phase_area("BCC-TI") == "BCC-TI"
    assert fl.normalize_phase_area("HCP-TI") == "HCP-TI"


def test_sh_cfg_values_match_file():
    cfg = fl.load_configs()
    a = cfg.sh_cfg["alloys"]["Austenitic Stainless Steel"]
    assert (a["CoefA"], a["CoefB"], a["CoefC"], a["CoefD"], a["CoefE"]) == (
        0.3254, -0.0015, 3.5, 4.5e-4, -9.38e-7)
    assert (a["FStrA"], a["FStrB"]) == (1.0244, 0.0656)
    g = cfg.sh_cfg["alloys"]["General Steel"]
    assert (g["CoefA"], g["CoefB"], g["CoefD"], g["CoefE"]) == (
        0.1675, -0.0007, 4.5e-4, -9.38e-7)
    assert (g["FStrA"], g["FStrB"]) == (1.8328, -0.0079)
    assert cfg.sh_cfg["alloys"]["Titanium Alloy"]["FStrA"] == 3.6901
    assert len(cfg.sh_cfg["alloys"]) == 10


def test_flow_stress_cdb_values_and_unassigned_entries():
    assert fl.flow_stress_cdb_lookup("FCC_A1", "FE:VA") == 85.0
    assert fl.flow_stress_cdb_lookup("FCC_A1", "AL,FE:VA") == 1148.52
    assert fl.flow_stress_cdb_lookup("FCC_A1", "CR,NI:VA") == 1150.0
    assert fl.flow_stress_cdb_lookup("FCC_A1", "NI,ZR:VA") == 31504.2
    assert fl.flow_stress_cdb_lookup("BCC_A2", "V:VA") == 303.0
    assert fl.flow_stress_cdb_lookup("BCC_A2", "TI:C,VA") == 56000.0
    assert fl.flow_stress_cdb_lookup("BCC_A2", "TI:N,VA") == 213000.0
    assert fl.flow_stress_cdb_lookup("BCC_A2", "AL,TI:VA", degree=1) == 3500.0
    assert fl.flow_stress_cdb_lookup("HCP_A3", "TI:O,VA") == 22000.0
    assert fl.flow_stress_cdb_lookup("HCP_A3", "TI:VA") == 79.0
    # FS_UN_ASS — функция FUN, равная +0.0 (не «нет данных»)
    assert fl.flow_stress_cdb_lookup("FCC_A1", "AL:C") == 0.0
    assert fl.flow_stress_cdb_lookup("FCC_A1", "NO_SUCH:VA") is None
    cfg = fl.load_configs()
    unassigned = [p for p in cfg.flow_stress_cdb["parameters"]
                  if p["reference"] == "FS_UN_ASS"]
    assert len(unassigned) == 137
    assert all(p["value"] == 0.0 for p in unassigned)
    assert cfg.flow_stress_cdb["source"]["sha256"] == (
        "24b12734a55aa2e7dff1d78da9ef9f6dd3f311ce8c314217634c5af6932a2e22")


def test_export_is_reproducible_from_raw_jmatpro_configs(tmp_path):
    src = Path(r"D:\JMatPro7\configs")
    cdb_json = Path(r"D:\Pets\JMatPro Reverse\extract\json\property_cdb_full.json")
    cdb_file = Path(r"D:\JMatPro7\dbs\property\Flow_Stress.CDB")
    exe_dir = Path(r"D:\JMatPro7")
    if not all((src / n).is_file() for n in ("srs.def", "str_comp.def", "sh.cfg")) \
            or not cdb_json.is_file() or not cdb_file.is_file() \
            or not all((exe_dir / n).is_file() for n in ("ttpcn.exe", "heist.exe", "fcreep.exe")):
        pytest.skip("исходные файлы JMatPro недоступны")
    export.export_all(src, tmp_path, cdb_json=cdb_json, cdb_file=cdb_file, exe_dir=exe_dir)
    for name in ("srs.json", "str_comp.json", "sh_cfg.json",
                 "flow_stress_cdb.json", "model_constants.json", "_manifest.json"):
        assert (tmp_path / name).read_bytes() == (CONFIG_DIR / name).read_bytes(), name


def test_hard_coded_constants_from_exe():
    k = fl.load_configs().constants
    assert fl.EPS0 == 0.002 and fl.EPS_DOT_REF == 3.33e-5
    assert fl.R_DHTSOL == 8.314 and fl.T_REFERENCE_K == 298.15
    assert fl.INV_T_REFERENCE == 0.0033540164346805303
    assert k["reference_state"]["proof_strain_address"] == "0x50a340"
    assert k["reference_state"]["reference_strain_rate_address"] == "0x50a350"
    assert k["reference_state"]["gas_constant_address"] == "0x50d160"
    assert k["reference_state"]["gas_constant_literal"] == -8.314
    assert k["reference_state"]["inverse_reference_temperature_address"] == "0x50d168"
    assert k["ttpcn"]["addresses"]["dStressStrain_7_impl"] == "0x405718"
    assert k["ttpcn"]["addresses"]["dStressStrain_6_wrapper"] == "0x40559e"
    assert k["ttpcn"]["addresses"]["getWHCoeff_2"] == "0x4021be"
    assert k["ttpcn"]["addresses"]["getWHCoeff_3"] == "0x402346"
    assert k["ttpcn"]["addresses"]["GetU_Str"] == "0x4bec10"
    assert k["heist"]["addresses"]["runHighTemp"] == "0x40d3ae"
    assert k["heist"]["addresses"]["dHTSol"] == "0x42ae0e"
    assert k["heist"]["addresses"]["dCreepStrCalc"] == "0x40afc4"
    assert k["heist"]["constants"]["defaults"] == {
        "Alpha": 0.65, "Beta": 100.0, "AE": 3500.0}
    assert k["heist"]["constants"]["pure_Fe_overrides"] == {
        "Alpha": 0.75, "Beta": 0.0, "AE": 5000.0}
    assert k["fcreep"]["addresses"]["dStressStrain_6"] == "0x404d0a"


# ---------------------------------------------------------------------------
# n, eps_f, dHTSol, Flow_Stress.CDB
# ---------------------------------------------------------------------------
def test_work_hardening_exponent_and_fracture_strain_control_numbers():
    mat = "Austenitic Stainless Steel"
    ys = 90.17929849341547
    n0 = fl.work_hardening_exponent(mat, ys)
    assert n0 == pytest.approx(0.28423070417718904, rel=1e-12)
    # n0 = CoefA*exp(CoefB*ys) — независимая проверка формулы
    assert n0 == pytest.approx(0.3254 * math.exp(-0.0015 * ys), rel=1e-12)
    nT = fl.work_hardening_exponent(mat, ys, 1173.15)
    x = 1173.15 - 298.15
    assert nT == pytest.approx(n0 * (1.0 + 4.5e-4 * x - 9.38e-7 * x * x), rel=1e-12)
    assert nT == pytest.approx(0.19202448730020777, rel=1e-12)
    # T<298.15: множитель ровно 1 (ветка if T<298.15)
    assert fl.work_hardening_exponent(mat, ys, 200.0) == n0
    assert fl.work_hardening_exponent(mat, ys, 298.15) == n0
    # нижний кламп 1e-4 (при огромном sigma или подавленном T-факторе)
    assert fl.work_hardening_exponent("Austenitic Stainless Steel", 50000.0) == 1e-4
    eps_f = fl.fracture_strain(mat, ys)
    assert eps_f == pytest.approx(1.0244 * n0 / (1.0 - n0) + 0.0656, rel=1e-12)
    assert eps_f == pytest.approx(0.47238740350884045, rel=1e-12)


def test_dhtsol_pure_fe_bcc_override_and_default_terms():
    terms = fl.solid_solution_terms("BCC-FE", ["FE"], [1.0])
    assert terms.pure_fe_override is True
    assert (terms.alpha, terms.beta_mpa, terms.activation_j_mol) == (0.75, 0.0, 5000.0)
    assert terms.weight_sum == 1.0
    t = 1000.0
    expected = 300.0 - (1.0 - math.exp((-5000.0 / 8.314) * (1.0 / 298.15 - 1.0 / t))) * (
        0.75 * 300.0)
    got = fl.high_temperature_solid_solution_strength(t, 300.0, "BCC-FE", ["Fe"], [1.0])
    assert got == pytest.approx(expected, rel=1e-13)
    assert got == pytest.approx(129.6203285206587, rel=1e-12)
    # при T=298.15 dHTSol тождественно возвращает эталон
    assert fl.high_temperature_solid_solution_strength(
        298.15, 300.0, "BCC-FE", ["Fe"], [1.0]) == pytest.approx(300.0, rel=1e-14)
    # по умолчанию (элемент без параметров) 0.65/100/3500
    terms_unknown = fl.solid_solution_terms("FCC-FE", ["Unobtainium"], [1.0])
    assert (terms_unknown.alpha, terms_unknown.beta_mpa,
            terms_unknown.activation_j_mol) == (0.65, 100.0, 3500.0)
    assert terms_unknown.pure_fe_override is False


def test_dhtsol_316l_terms_and_high_temperature_strength():
    # Состав FCC_A1 при 1100 °C (27-Б), первая подрешётка
    matrix, props, _ = _load_316l_point(1373.15)
    sites = matrix["site_fractions"]
    ss = fl.solid_solution_flow_stress("FCC_A1", sites)
    assert ss.sigma_mpa == pytest.approx(202.01625106069025, rel=1e-12)
    assert ss.matched_parameters == 23
    elements = list(sites[0])
    fractions = [sites[0][e] for e in elements]
    terms = fl.solid_solution_terms("FCC-FE", elements, fractions)
    assert terms.weight_sum == pytest.approx(1.0, rel=1e-12)
    assert terms.alpha == pytest.approx(0.5318828871623197, rel=1e-10)
    assert terms.beta_mpa == pytest.approx(83.93756205413393, rel=1e-10)
    assert terms.activation_j_mol == pytest.approx(2707.945477398222, rel=1e-10)
    assert terms.pure_fe_override is False
    assert terms.area == "FCC"
    T1 = 1373.15
    sig1 = fl.high_temperature_solid_solution_strength(
        T1, ss.sigma_mpa, "FCC-FE", elements, fractions)
    assert sig1 == pytest.approx(92.00404327237601, rel=1e-11)
    # независимая запись формулы exe в Па
    X_pa = ss.sigma_mpa * 1e6
    expected_pa = X_pa - (1 - math.exp((terms.activation_j_mol / -8.314) *
                                       (0.0033540164346805303 - 1.0 / T1))) * (
        terms.alpha * X_pa + terms.beta_mpa * 1e6)
    assert sig1 == pytest.approx(expected_pa / 1e6, rel=1e-12)
    # 900 °C
    matrix2, _, _ = _load_316l_point(1173.15)
    ss2 = fl.solid_solution_flow_stress("FCC_A1", matrix2["site_fractions"])
    assert ss2.sigma_mpa == pytest.approx(194.64151309478248, rel=1e-12)
    e2 = list(matrix2["site_fractions"][0])
    f2 = [matrix2["site_fractions"][0][e] for e in e2]
    sig2 = fl.high_temperature_solid_solution_strength(
        1173.15, ss2.sigma_mpa, "FCC-FE", e2, f2)
    assert sig2 == pytest.approx(90.17929849341547, rel=1e-11)
    # T↑ → прочность ↓ (X фиксирован, alpha*X+beta>0)
    lower = fl.high_temperature_solid_solution_strength(
        900.0, 202.0, "FCC-FE", elements, fractions)
    higher = fl.high_temperature_solid_solution_strength(
        1300.0, 202.0, "FCC-FE", elements, fractions)
    assert 0.0 < higher < lower < 202.0
    # HCP-TI: в str_comp.def есть параметры; dHTSol-нормализация exe HCP не
    # обрабатывает — наша функция распространяет ту же формулу [В].
    hcp = fl.solid_solution_terms("HCP-TI", ["Ti", "Al"], [0.9, 0.1])
    assert hcp.area == "HCP-TI"
    assert hcp.alpha == pytest.approx(0.65, rel=1e-12)
    assert hcp.beta_mpa == pytest.approx(100.0, rel=1e-12)
    assert hcp.activation_j_mol == pytest.approx(3000.0, rel=1e-12)


def test_cef_flow_stress_pure_phases_and_carbon_effect():
    assert fl.solid_solution_flow_stress(
        "FCC_A1", [{"FE": 1.0}, {"VA": 1.0}]).sigma_mpa == 85.0
    assert fl.solid_solution_flow_stress(
        "BCC_A2", [{"FE": 1.0}, {"VA": 1.0}]).sigma_mpa == 36.0
    assert fl.solid_solution_flow_stress(
        "HCP_A3", [{"TI": 1.0}, {"VA": 1.0}]).sigma_mpa == 79.0
    # сокращённая запись: одна подрешётка → вторая VA=1
    quick = fl.solid_solution_flow_stress("FCC_A1", {"FE": 1.0})
    assert quick.sigma_mpa == 85.0 and quick.matched_parameters == 1
    # углерод в FCC Fe повышает прочность (Fe:C = 4400, Fe:C,VA=2000)
    c0 = fl.solid_solution_flow_stress(
        "FCC_A1", [{"FE": 1.0}, {"VA": 1.0}]).sigma_mpa
    c1 = fl.solid_solution_flow_stress(
        "FCC_A1", [{"FE": 0.99}, {"C": 0.01, "VA": 0.99}]).sigma_mpa
    c5 = fl.solid_solution_flow_stress(
        "FCC_A1", [{"FE": 0.95}, {"C": 0.05, "VA": 0.95}]).sigma_mpa
    assert c0 == pytest.approx(85.0)
    assert c0 < c1 < c5
    assert c1 == pytest.approx(147.95000000000002, rel=1e-12)
    assert c5 == pytest.approx(395.75, rel=1e-12)
    # 900 °C и 1100 °C 27-Б, FCC_A1
    m9, _, _ = _load_316l_point(1173.15)
    m11, _, _ = _load_316l_point(1373.15)
    assert fl.solid_solution_flow_stress("FCC_A1", m9["site_fractions"]).sigma_mpa == (
        pytest.approx(194.64151309478248, rel=1e-12))
    assert fl.solid_solution_flow_stress("FCC_A1", m11["site_fractions"]).sigma_mpa == (
        pytest.approx(202.01625106069025, rel=1e-12))
    with pytest.raises(fl.FlowModelError):
        fl.solid_solution_flow_stress("LIQUID", {"AL": 1.0})


# ---------------------------------------------------------------------------
# DDG
# ---------------------------------------------------------------------------
def _ddg_316l(T, strain=0.1, rate=3.33e-5):
    matrix, props, _ = _load_316l_point(T)
    ss = fl.solid_solution_flow_stress("FCC_A1", matrix["site_fractions"])
    elements = list(matrix["site_fractions"][0])
    fractions = [matrix["site_fractions"][0][e] for e in elements]
    sigma_y = fl.high_temperature_solid_solution_strength(
        T, ss.sigma_mpa, "FCC-FE", elements, fractions)
    E = props["youngs_modulus"]["value"]
    return fl.flow_stress_ddg("Austenitic Stainless Steel", sigma_y, E, T,
                               strain, rate)


def test_ddg_control_numbers_316l_900c():
    r = _ddg_316l(1173.15)
    assert r.sigma02_mpa == pytest.approx(90.17929849341547, rel=1e-11)
    assert r.E_GPa == pytest.approx(127.64082723538657, rel=1e-12)
    assert r.n == pytest.approx(0.19202448730020777, rel=1e-12)
    assert r.n0 == pytest.approx(0.28423070417718904, rel=1e-12)
    assert r.K_mpa == pytest.approx(297.42343421367286, rel=1e-11)
    assert r.m == 0.035 and r.structure == "FCC-FE"
    assert r.elastic_strain == pytest.approx(0.0007065082579503573, rel=1e-12)
    assert r.fracture_strain == pytest.approx(0.47238740350884045, rel=1e-12)
    assert r.sigma_mpa == pytest.approx(191.61190533267322, rel=1e-11)
    assert r.elastic is False and r.above_fracture_strain is False
    # независимая формула: sigma0.2*( (eps-eps_el+eps0)/eps0 )**n
    expected = r.sigma02_mpa * (
        (0.1 - r.elastic_strain + 0.002) / 0.002) ** r.n
    assert r.sigma_mpa == pytest.approx(expected, rel=1e-12)
    # скорость 1/с: множитель (1/3.33e-5)^0.035
    r2 = _ddg_316l(1173.15, rate=1.0)
    assert r2.sigma_mpa == pytest.approx(274.87607524644517, rel=1e-11)
    assert r2.sigma_mpa / r.sigma_mpa == pytest.approx(
        (1.0 / 3.33e-5) ** 0.035, rel=1e-12)


def test_ddg_elastic_branch_and_continuity():
    ys, E, T = 90.17929849341547, 127.64082723538657, 1173.15
    eps_el = ys / (1000.0 * E)
    r_el = fl.flow_stress_ddg("Austenitic Stainless Steel", ys, E, T,
                              0.0005, 3.33e-5)
    assert r_el.elastic is True
    assert r_el.sigma_mpa == pytest.approx(1000.0 * E * 0.0005, rel=1e-13)
    r_at = fl.flow_stress_ddg("Austenitic Stainless Steel", ys, E, T,
                              eps_el, 3.33e-5)
    assert r_at.elastic is True
    assert r_at.sigma_mpa == pytest.approx(ys, rel=1e-12)
    r_after = fl.flow_stress_ddg("Austenitic Stainless Steel", ys, E, T,
                                 eps_el * (1 + 1e-9), 3.33e-5)
    assert r_after.elastic is False
    assert r_after.sigma_mpa == pytest.approx(ys, rel=1e-7)
    # нулевая деформация → нулевое напряжение (elastic branch)
    r0 = fl.flow_stress_ddg("Austenitic Stainless Steel", ys, E, T, 0.0, 3.33e-5)
    assert r0.sigma_mpa == 0.0 and r0.elastic is True


def test_ddg_monotonic_strain_rate_and_temperature():
    # eps↑ → sigma↑ при n>0 (и в упругой, и в пластической ветке)
    strains = [1e-4, 3e-4, 5e-4, 7e-4, 0.001, 0.002, 0.01, 0.05, 0.1, 0.2, 0.3, 0.4]
    stresses = [_ddg_316l(1173.15, strain=e).sigma_mpa for e in strains]
    assert all(a < b for a, b in zip(stresses, stresses[1:])), stresses
    # eps_dot↑ → sigma↑ при m=0.035>0
    rates = [3.33e-5, 1e-4, 1e-3, 1e-2, 0.1, 1.0, 100.0]
    rs = [_ddg_316l(1173.15, rate=r).sigma_mpa for r in rates]
    assert all(a < b for a, b in zip(rs, rs[1:])), rs
    assert all(s > 0.0 for s in rs)
    # T↑ → sigma↓ на равновесиях 27-Б при фиксированной eps=0.1 и epsdot:
    # хотя sigma_ref(C, T) слегка растёт из-за состава FCC (900°C: матрица
    # обеднена C и др. — 90.18 МПа против 92.00 МПа при 1100°C), падение E и
    # T-фактора n перевешивает, и напряжение течения 900→1100°C падает.
    r900 = _ddg_316l(1173.15)
    r1100 = _ddg_316l(1373.15)
    assert r1100.E_GPa < r900.E_GPa
    assert r1100.sigma_mpa < r900.sigma_mpa
    assert r1100.sigma_mpa == pytest.approx(143.51759468110828, rel=1e-10)
    # чистая проверка T-фактора n: при фиксированных sigma02 и E рост T
    # уменьшает n (для 316L при T>298.15) и понижает sigma при eps=0.1
    fixed = []
    for T in (1173.15, 1273.15, 1373.15, 1473.15):
        fixed.append(fl.flow_stress_ddg("Austenitic Stainless Steel", 100.0,
                                        127.64082723538657, T, 0.1, 3.33e-5).sigma_mpa)
    assert all(a > b for a, b in zip(fixed, fixed[1:])), fixed


def test_ddg_fracture_flag_does_not_truncate_stress():
    r = _ddg_316l(1173.15, strain=0.6)
    assert r.above_fracture_strain is True
    assert r.sigma_mpa == pytest.approx(269.745608451254, rel=1e-10)
    # до eps_f флаг False
    r2 = _ddg_316l(1173.15, strain=0.4)
    assert r2.above_fracture_strain is False
    assert r2.sigma_mpa < r.sigma_mpa


def test_fcreep_variant_is_different_from_ttpcn():
    ys, E, T = 90.17929849341547, 127.64082723538657, 1173.15
    true_stress = fl.fcreep_true_stress("Austenitic Stainless Steel", ys, E, T, 0.1)
    assert true_stress == pytest.approx(174.1926412115211, rel=1e-11)
    ddg = fl.flow_stress_ddg("Austenitic Stainless Steel", ys, E, T, 0.1, 3.33e-5)
    # fcreep делит на 1+eps и не содержит множителя скорости
    assert ddg.sigma_mpa / (1.0 + 0.1) == pytest.approx(true_stress, rel=1e-12)
    # граница упругой ветки в fcreep — 0.002, а не sigma0.2/E; делит и её
    small = fl.fcreep_true_stress("Austenitic Stainless Steel", ys, E, T, 0.001)
    assert small == pytest.approx(1000.0 * E * 0.001 / 1.001, rel=1e-13)
    ttpcn_small = fl.flow_stress_ddg("Austenitic Stainless Steel", ys, E, T,
                                     0.001, 3.33e-5)
    assert ttpcn_small.elastic is False
    assert ttpcn_small.sigma_mpa == pytest.approx(92.58188274008752, rel=1e-10)


# ---------------------------------------------------------------------------
# DDC (обращение ползучести 27-В)
# ---------------------------------------------------------------------------
def _creep_kwargs_316l(T):
    from thermogar_jmatpro_creep import elastic_moduli_from_27b
    matrix, _, total = _load_316l_point(T)
    moduli = elastic_moduli_from_27b("FCC_A1", matrix["site_fractions"], T)
    composition = {str(k).upper(): float(v)
                   for k, v in matrix["site_fractions"][0].items()}
    kw = dict(sfe_J_m2=0.05, E_GPa=moduli.E_GPa, G_GPa=moduli.G_GPa,
              matrix_fraction=float(matrix["phase_fraction"]),
              total_precip_fraction=total,
              material_type="Austenitic Stainless Steel")
    return composition, kw


def test_invert_rate_generic():
    sigma, it = fl.invert_rate(lambda s: 1.0e-8 * (s / 100.0) ** 4, 2.0e-8)
    assert sigma == pytest.approx(100.0 * 2.0 ** 0.25, rel=1e-10)
    assert it > 0
    with pytest.raises(fl.FlowModelError):
        fl.invert_rate(lambda s: s, 0.0)
    with pytest.raises(fl.FlowModelError):
        fl.invert_rate(lambda s: s, 1e9, max_sigma_mpa=1e3)


def test_ddc_stress_inverts_27v_creep_rate_316l():
    # 900 °C: при sigma=100 МПа rate=2.204122094244661e-8 1/с (27-В)
    T = 1173.15
    comp, kw = _creep_kwargs_316l(T)
    res = fl.ddc_stress_from_rate("FCC-FE", T, 2.204122094244661e-8, comp, **kw)
    assert res.sigma_mpa == pytest.approx(100.0, rel=1e-7)
    assert res.structure == "FCC-FE" and res.iterations > 0
    # 1100 °C: sigma=100 МПа → rate=5.569622344174271e-5 1/с
    T2 = 1373.15
    comp2, kw2 = _creep_kwargs_316l(T2)
    res2 = fl.ddc_stress_from_rate("FCC-FE", T2, 5.569622344174271e-5, comp2, **kw2)
    assert res2.sigma_mpa == pytest.approx(100.0, rel=1e-7)
    # скорость 3.33e-5 при 900 °C → sigma ~466.36 МПа (выше DDG ~90 МПа)
    res3 = fl.ddc_stress_from_rate("FCC-FE", T, 3.33e-5, comp, **kw)
    assert res3.sigma_mpa == pytest.approx(466.3606372922659, rel=1e-7)
    assert res3.sigma_mpa > 90.0
    # монотонность: eps_dot↑ → sigma_DDC↑
    lo = fl.ddc_stress_from_rate("FCC-FE", T, 1.0e-8, comp, **kw).sigma_mpa
    hi = fl.ddc_stress_from_rate("FCC-FE", T, 1.0e-6, comp, **kw).sigma_mpa
    assert 0.0 < lo < hi


def test_controlling_mechanism_is_min_of_deform_and_creep():
    c = fl.controlling_strength(90.17929849341547, 466.3606372922659)
    assert c.sigma_mpa == 90.17929849341547 and c.mechanism == "DDG/deform"
    c2 = fl.controlling_strength(500.0, 466.36)
    assert c2.sigma_mpa == 466.36 and c2.mechanism == "DDC/creep"
    tie = fl.controlling_strength(100.0, 100.0)
    assert tie.sigma_mpa == 100.0 and tie.mechanism == "DDG/deform"
    with pytest.raises(fl.FlowModelError):
        fl.controlling_strength(-1.0, 100.0)


# ---------------------------------------------------------------------------
# ошибки входа
# ---------------------------------------------------------------------------
def test_input_errors():
    with pytest.raises(fl.FlowModelError):
        fl.work_hardening_exponent("Austenitic Stainless Steel", 0.0)
    with pytest.raises(fl.FlowModelError):
        fl.work_hardening_exponent("No Such Material", 100.0)
    with pytest.raises(fl.FlowModelError):
        fl.flow_stress_ddg("Austenitic Stainless Steel", 90.0, 127.6, 1173.15, -0.1, 1.0)
    with pytest.raises(fl.FlowModelError):
        fl.flow_stress_ddg("Austenitic Stainless Steel", 90.0, 127.6, 1173.15, 0.1, 0.0)
    with pytest.raises(fl.FlowModelError):
        fl.flow_stress_ddg("Austenitic Stainless Steel", 0.0, 127.6, 1173.15, 0.1, 1.0)
    with pytest.raises(fl.FlowModelError):
        fl.flow_stress_ddg("No Such Material", 90.0, 127.6, 1173.15, 0.1, 1.0)
    with pytest.raises(fl.FlowModelError):
        fl.high_temperature_solid_solution_strength(1000.0, 0.0, "FCC-FE",
                                                    ["Fe"], [1.0])
    with pytest.raises(fl.FlowModelError):
        fl.high_temperature_solid_solution_strength(1000.0, 100.0, "LIQUID",
                                                    ["Fe"], [1.0])
    with pytest.raises(fl.FlowModelError):
        fl.high_temperature_solid_solution_strength(1000.0, 100.0, "FCC-FE",
                                                    ["Fe", "Cr"], [1.0])
    with pytest.raises(fl.FlowModelError):
        fl.ddc_stress_from_rate("FCC-FE", 1173.15, 0.0, {"FE": 1.0})


# ---------------------------------------------------------------------------
# Ti (dTiStrength) и γ′/γ″ (dHTSol-overload) — волна 30-В
# ---------------------------------------------------------------------------
def test_ti_strength_formula_and_control_number():
    # dTiStrength(a,b,c,d,e,f): r=f/e; w2=a²r/(ar+c); w1=c²/(ar+c);
    # σ=(1−w1−w2)(c·d+a·b)+w1·d+w2·b.
    r = fl.ti_strength(1.0, 2.0, 3.0, 4.0, 5.0, 6.0)
    assert r.ratio == pytest.approx(1.2, rel=1e-15)
    assert r.w2 == pytest.approx(1.2 / 4.2, rel=1e-14)
    assert r.w1 == pytest.approx(9.0 / 4.2, rel=1e-14)
    assert r.cross_term == pytest.approx(14.0, rel=1e-14)
    expected = (1.0 - 9.0 / 4.2 - 1.2 / 4.2) * 14.0 + (9.0 / 4.2) * 4.0 \
        + (1.2 / 4.2) * 2.0
    assert r.sigma_mpa == pytest.approx(expected, rel=1e-13)
    assert r.sigma_mpa == pytest.approx(-10.857142857142854, rel=1e-12)
    # r=f/e: одновременное масштабирование e и f не меняет результат
    scaled = fl.ti_strength(1.0, 2.0, 3.0, 4.0, 50.0, 60.0)
    assert scaled.sigma_mpa == pytest.approx(r.sigma_mpa, rel=1e-13)


def test_ti_strength_input_errors():
    with pytest.raises(fl.FlowModelError):
        fl.ti_strength(1.0, 2.0, 3.0, 4.0, 0.0, 6.0)   # r = f/0
    with pytest.raises(fl.FlowModelError):
        fl.ti_strength(1.0, 2.0, -2.0, 4.0, 1.0, 2.0)  # a·r+c = 0
    with pytest.raises(fl.FlowModelError):
        fl.ti_strength(float("nan"), 2.0, 3.0, 4.0, 5.0, 6.0)


def test_precipitate_strength_gamma_prime_control_number():
    # BCC-FE чистое Fe → override alpha=0.75, beta=0, AE=5000; X2=200>100 МПа
    T, X, X2 = 1000.0, 300.0, 200.0
    res = fl.high_temperature_precipitate_strength(
        T, X, X2, "BCC-FE", ["Fe"], [1.0], gamma_kind=fl.GAMMA_PRIME)
    assert res.area == "BCC-FE" and res.gamma_kind == fl.GAMMA_PRIME
    assert (res.alpha, res.beta_mpa, res.activation_j_mol) == (0.75, 0.0, 5000.0)
    # независимая формула exe в Па
    x_pa, x2_pa = X * 1e6, X2 * 1e6
    arg = (5000.0 / -8.314) * (1.0 / 298.15 - 1.0 / T)
    precip_pa = x2_pa - (1.0 - math.exp(arg)) * (0.75 * x2_pa + 0.0)
    gamma_pa = (x_pa - x2_pa) * math.exp(
        fl.GAMMA_PRIME_B * math.exp(fl.GAMMA_PRIME_A / T))
    assert res.sigma_mpa == pytest.approx((precip_pa + gamma_pa) / 1e6, rel=1e-12)
    assert res.precipitate_high_t_mpa == pytest.approx(precip_pa / 1e6, rel=1e-11)
    assert res.gamma_term_mpa == pytest.approx(gamma_pa / 1e6, rel=1e-9)
    assert res.precipitate_high_t_mpa == pytest.approx(86.41355234710579, rel=1e-11)
    assert res.gamma_term_mpa == pytest.approx(0.8489839098354623, rel=1e-8)
    assert res.sigma_mpa == pytest.approx(87.26253625694125, rel=1e-11)
    # γ″ отличается от γ′
    res_dp = fl.high_temperature_precipitate_strength(
        T, X, X2, "BCC-FE", ["Fe"], [1.0], gamma_kind=fl.GAMMA_DOUBLE_PRIME)
    assert res_dp.gamma_kind == fl.GAMMA_DOUBLE_PRIME
    assert res_dp.sigma_mpa != pytest.approx(res.sigma_mpa, rel=1e-6)


def test_precipitate_strength_low_strength_branch_and_clamp():
    # X2 <= 100 МПа → упрощённая ветка (1.15, −601.3952 = −5000/8.314)
    T, X, X2 = 1000.0, 300.0, 50.0
    res = fl.high_temperature_precipitate_strength(
        T, X, X2, "FCC-FE", ["Fe"], [1.0], gamma_kind=fl.GAMMA_PRIME)
    x_pa, x2_pa = X * 1e6, X2 * 1e6
    arg = (1.0 / 298.15 - 1.0 / T) * fl.PRECIP_LOW_STRENGTH_ACTIVATION
    precip_pa = x2_pa - (1.0 - math.exp(arg)) * (x2_pa * fl.PRECIP_LOW_STRENGTH_FACTOR)
    gamma_pa = (x_pa - x2_pa) * math.exp(
        fl.GAMMA_PRIME_B * math.exp(fl.GAMMA_PRIME_A / T))
    assert res.sigma_mpa == pytest.approx((precip_pa + gamma_pa) / 1e6, rel=1e-12)
    # γ-член клампится к 0, когда X < X2 (разность отрицательна)
    res_neg = fl.high_temperature_precipitate_strength(
        T, 50.0, 200.0, "BCC-FE", ["Fe"], [1.0], gamma_kind=fl.GAMMA_PRIME)
    assert res_neg.gamma_term_mpa == 0.0
    assert res_neg.sigma_mpa == pytest.approx(res_neg.precipitate_high_t_mpa, rel=1e-14)
    # T=298.15 → factor=0, precip = X2 (полная ветка тождественна эталону)
    res_rt = fl.high_temperature_precipitate_strength(
        298.15, 300.0, 200.0, "BCC-FE", ["Fe"], [1.0], gamma_kind=fl.GAMMA_PRIME)
    assert res_rt.precipitate_high_t_mpa == pytest.approx(200.0, rel=1e-12)
    # константы γ′/γ″ — из .rdata ttpcn.exe
    assert fl.GAMMA_PRIME_A == -3608.3714216983403
    assert fl.GAMMA_PRIME_B == -176.0
    assert fl.GAMMA_DOUBLE_PRIME_A == -3127.2552321385615
    assert fl.GAMMA_DOUBLE_PRIME_B == -30.0
    assert fl.PRECIP_STRENGTH_THRESHOLD_PA == 1.0e8
    assert fl.PRECIP_LOW_STRENGTH_ACTIVATION == pytest.approx(-5000.0 / 8.314, rel=1e-12)


def test_precipitate_strength_input_errors():
    with pytest.raises(fl.FlowModelError):
        fl.high_temperature_precipitate_strength(
            1000.0, 0.0, 200.0, "BCC-FE", ["Fe"], [1.0])
    with pytest.raises(fl.FlowModelError):
        fl.high_temperature_precipitate_strength(
            1000.0, 300.0, 200.0, "BCC-FE", ["Fe"], [1.0], gamma_kind="bogus")
    with pytest.raises(fl.FlowModelError):
        fl.high_temperature_precipitate_strength(
            1000.0, 300.0, 200.0, "LIQUID", ["Fe"], [1.0])
    with pytest.raises(fl.FlowModelError):
        fl.high_temperature_precipitate_strength(
            1000.0, 300.0, 200.0, "BCC-FE", ["Fe", "Cr"], [1.0])
