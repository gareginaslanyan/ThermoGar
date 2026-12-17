# -*- coding: utf-8 -*-
"""Тесты LSW-укрупнения JMatPro 7 (волна 27-Е).

Запуск из корня рабочего дерева::

    $env:PYTHONHASHSEED = '0'
    & 'D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe' -B -X utf8 -m pytest tools/test_jmatpro_coarsen.py -v

Тесты лёгкие; pycalphad/exe не запускаются.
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

import thermogar_jmatpro_coarsen as co  # noqa: E402
import jmatpro_wave27e_export as export  # noqa: E402

CONFIG_DIR = ROOT / "configs" / "jmatpro_coarsening"
EQ_316L = ROOT / "results" / "wave27_a" / "equilibrium_316L_1173.15K.json"


def test_config_and_manifest():
    cfg = co.load_config()
    assert cfg["schema"] == co.SCHEMA_COARSEN
    assert "JMatPro 7" in cfg["attribution"]
    assert "Sente Software" in cfg["attribution"]
    manifest = json.loads((CONFIG_DIR / "_manifest.json").read_text("utf-8"))
    assert manifest["schema"] == co.SCHEMA_MANIFEST
    assert set(manifest["files"]) == {"coarsening.json"}
    for name, row in manifest["files"].items():
        data = (CONFIG_DIR / name).read_bytes()
        assert row["bytes"] == len(data)
        assert row["sha256"] == hashlib.sha256(data).hexdigest()
    assert manifest["raw_sources"]["coarse.exe"]["sha256"] == export.COARSE_SHA
    assert cfg["source"]["exe"]["sha256"] == export.COARSE_SHA


def test_constants_match_binary_pool_and_identities():
    cfg = co.load_config()
    c = cfg["constants"]
    assert c["eight"] == 8.0 and c["nine"] == 9.0
    assert c["gas_constant"] == 8.3144
    assert c["exponent"] == 0.3333          # литерал, не 1/3
    assert c["time_factor_s"] == 3600.0
    assert c["nanometres_per_metre"] == 1.0e9
    assert c["return_factor"] == 2.0
    assert c["phi_main"] == 2.0
    assert c["hm_to_sigma"] == 7e-06
    assert c["missing_ife_fallback"] == 0.3
    pool = cfg["raw_double_pool_in_rdata"]
    assert pool == {"0x451310": 8.0, "0x451318": 9.0, "0x451320": 8.3144,
                    "0x451328": 0.3333, "0x451330": 3600.0, "0x451338": 1e9}
    assert cfg["source"]["functions"]["dCoarsenRateCal"].startswith("0x40656c")


def test_tttconfig_ife_not_theta():
    cfg = co.load_config()
    ie = cfg["interfacial_energy"]
    assert ie["tttconfig_ife_count"] == 7
    assert ie["tttconfig_theta_count"] == 86
    assert ie["alloys_with_ife"] == ["Martensitic Stainless Steel"]
    assert set(ie["tttconfig_ife"]["Martensitic Stainless Steel"]) == {
        "M(C,N)", "Z_PHASE", "LAVES", "M6C", "M7C3", "M23C6", "M2(C,N)"}
    assert co.tttconfig_ife("Martensitic Stainless Steel", "M23C6") == pytest.approx(0.2)
    assert co.tttconfig_ife("Martensitic Stainless Steel", "LAVES") == pytest.approx(2.0)
    assert co.tttconfig_ife("Austenitic Stainless Steel", "M23C6") is None
    assert co.tttconfig_ife("No Such", "M23C6") is None
    assert "theta" in ie["theta_note"]
    assert "НЕ читает" in ie["theta_note"]


def test_interfacial_energy_branches():
    # Ni-based: sigma = 7e-6 * Hm (hm обязателен)
    sigma, how = co.interfacial_energy_for_alloy("Nickel Based Superalloy", "GAMMA_PRIME", hm=8000.0)
    assert sigma == pytest.approx(0.056)
    assert how == "hm_x_7e-6"
    with pytest.raises(co.CoarsenModelError):
        co.interfacial_energy_for_alloy("Nickel Based Superalloy", "GAMMA_PRIME")
    # Steel branch: IFE нет -> заглушка 0.3 (как в exe)
    sigma, how = co.interfacial_energy_for_alloy("Austenitic Stainless Steel", "M23C6")
    assert sigma == pytest.approx(0.3)
    assert how == "missing_ife_fallback_0.3"
    # Martensitic в _main не обрабатывается, несмотря на IFE в tttconfig
    with pytest.raises(co.CoarsenModelError):
        co.interfacial_energy_for_alloy("Martensitic Stainless Steel", "M23C6")
    with pytest.raises(co.CoarsenModelError):
        co.interfacial_energy_for_alloy("Aluminium Alloy", "AL2CU")
    # hm не влияет на steel-ветку
    assert co.interfacial_energy_for_alloy("Ferritic Stainless Steel", "M23C6", hm=1.0)[0] == pytest.approx(0.3)


def test_sigma_from_hm_linearity():
    assert co.sigma_from_hm(8000.0) == pytest.approx(0.056)
    assert co.sigma_from_hm(16000.0) == pytest.approx(2.0 * co.sigma_from_hm(8000.0))
    with pytest.raises(co.CoarsenModelError):
        co.sigma_from_hm(-1.0)
    with pytest.raises(co.CoarsenModelError):
        co.sigma_from_hm(float("nan"))


# ---------------------------------------------------------------------------
# Формула LSW и dCoarsenRateCal
# ---------------------------------------------------------------------------
SIGMA, D, VM, NA, NB, T = 0.2, 1.0e-17, 7.0e-6, 0.05, 0.18, 1173.15


def _manual_k(sig=SIGMA, d=D, vm=VM, na=NA, nb=NB, t=T, phi=2.0):
    return 8.0 * sig * d * na * (1.0 - na) * vm / (
        9.0 * phi * (nb - na) ** 2 * 8.3144 * t)


def _manual_rate(k, exponent=0.3333):
    return 2.0 * (k ** exponent) * 1e9 * (3600.0 ** exponent)


def test_k_control_number_and_literal_formula():
    k = co.coarsen_rate_k(SIGMA, D, VM, NA, NB, T)
    assert k == pytest.approx(1.7929491115484326e-27, rel=1e-14)
    assert k == pytest.approx(_manual_k(), rel=1e-15)


def test_d_coarsen_rate_cal_control_number_and_literal_exponent():
    k = co.coarsen_rate_k(SIGMA, D, VM, NA, NB, T)
    got = co.d_coarsen_rate_cal(SIGMA, D, NA, VM, 2.0, NB, T)
    assert got == pytest.approx(37.30437956699999, rel=1e-12)
    assert got == pytest.approx(_manual_rate(k), rel=1e-15)
    # литерал 0.3333, а не 1/3: результат отличается от честного кубического корня
    honest = _manual_rate(k, exponent=1.0 / 3.0)
    assert got != pytest.approx(honest, rel=1e-6)
    # результат — именно 2 * (k*3600)^(1/3) * 1e9
    assert got == pytest.approx(2.0 * (k * 3600.0) ** 0.3333 * 1e9, rel=1e-14)


def test_code_rate_and_k_roundtrip():
    rate = co.d_coarsen_rate_cal(SIGMA, D, NA, VM, 2.0, NB, T)
    assert co.k_from_code_rate(rate) == pytest.approx(
        co.coarsen_rate_k(SIGMA, D, VM, NA, NB, T), rel=1e-12)
    with pytest.raises(co.CoarsenModelError):
        co.k_from_code_rate(0.0)
    with pytest.raises(co.CoarsenModelError):
        co.k_from_code_rate(-1.0)


def test_phi_and_gas_constant_are_literal():
    k1 = co.coarsen_rate_k(SIGMA, D, VM, NA, NB, T, phi=2.0)
    k2 = co.coarsen_rate_k(SIGMA, D, VM, NA, NB, T, phi=4.0)
    assert k2 == pytest.approx(k1 / 2.0, rel=1e-15)
    # R = 8.3144, не CODATA 8.314462618
    assert co.coarsen_rate_k(SIGMA, D, VM, NA, NB, T) * 8.3144 == pytest.approx(
        8.0 * SIGMA * D * NA * (1 - NA) * VM / (9.0 * 2.0 * (NB - NA) ** 2 * T), rel=1e-14)


def test_monotonicity_in_inputs():
    base = co.coarsen_rate_k(SIGMA, D, VM, NA, NB, T)
    assert co.coarsen_rate_k(2 * SIGMA, D, VM, NA, NB, T) == pytest.approx(2 * base)
    assert co.coarsen_rate_k(SIGMA, 2 * D, VM, NA, NB, T) == pytest.approx(2 * base)
    assert co.coarsen_rate_k(SIGMA, D, 2 * VM, NA, NB, T) == pytest.approx(2 * base)
    assert co.coarsen_rate_k(SIGMA, D, VM, NA, NB, 2 * T) == pytest.approx(base / 2)
    assert co.coarsen_rate_k(SIGMA, D, VM, NA, NB, T, phi=4.0) < base
    # Nα(1−Nα) растёт до Nα=0.5
    assert co.coarsen_rate_k(SIGMA, D, VM, 0.10, NB, T) > base
    # |Nβ−Nα| больше -> k меньше
    assert co.coarsen_rate_k(SIGMA, D, VM, NA, 0.30, T) < base
    # Nβ< Nα допускается кодом (квадрат), результат тот же по модулю разности
    assert co.coarsen_rate_k(SIGMA, D, VM, 0.18, 0.05, T) == pytest.approx(base)
    # T↑ -> k↓; sigma↑ -> k↑ (монотонность по температуре)
    assert co.coarsen_rate_k(SIGMA, D, VM, NA, NB, 1500.0) < base


def test_rate_monotonic_and_magnitude():
    r1 = co.d_coarsen_rate_cal(SIGMA, D, NA, VM, 2.0, NB, T)
    r2 = co.d_coarsen_rate_cal(SIGMA, 2 * D, NA, VM, 2.0, NB, 2 * T)
    # 2D и 2T: k не меняется? D*2 / T*2 = то же -> rate одинаков
    assert r2 == pytest.approx(r1, rel=1e-12)
    r3 = co.d_coarsen_rate_cal(SIGMA, D, NA, VM, 2.0, NB, T * 2)
    assert r3 < r1
    assert 30.0 < r1 < 45.0


def test_rate_input_errors():
    with pytest.raises(co.CoarsenModelError):
        co.coarsen_rate_k(0.0, D, VM, NA, NB, T)
    with pytest.raises(co.CoarsenModelError):
        co.coarsen_rate_k(SIGMA, 0.0, VM, NA, NB, T)
    with pytest.raises(co.CoarsenModelError):
        co.coarsen_rate_k(SIGMA, D, 0.0, NA, NB, T)
    with pytest.raises(co.CoarsenModelError):
        co.coarsen_rate_k(SIGMA, D, VM, NA, NB, 0.0)
    with pytest.raises(co.CoarsenModelError):
        co.coarsen_rate_k(SIGMA, D, VM, NA, NB, T, phi=0.0)
    with pytest.raises(co.CoarsenModelError):
        co.coarsen_rate_k(SIGMA, D, VM, 0.1, 0.1, T)         # Nβ == Nα
    with pytest.raises(co.CoarsenModelError):
        co.coarsen_rate_k(SIGMA, D, VM, -0.1, NB, T)
    with pytest.raises(co.CoarsenModelError):
        co.coarsen_rate_k(SIGMA, D, VM, NA, 1.2, T)
    with pytest.raises(co.CoarsenModelError):
        co.coarsen_rate_k(float("nan"), D, VM, NA, NB, T)


# ---------------------------------------------------------------------------
# r(t)
# ---------------------------------------------------------------------------
def test_radius_law_r3_minus_r0_cubed_equals_k_t():
    k = co.coarsen_rate_k(SIGMA, D, VM, NA, NB, T)
    r0 = 10e-9
    for time_s in (0.0, 3600.0, 360000.0, 3.6e6):
        r = co.radius_from_k(r0, k, time_s)
        assert r ** 3 - r0 ** 3 == pytest.approx(k * time_s, rel=1e-13, abs=1e-30)
    r1 = co.radius_from_k(r0, k, 360000.0)
    r2 = co.radius_from_k(r0, k, 4 * 360000.0)
    assert r2 > r1
    assert r1 == pytest.approx(86.46644338205438e-9, rel=1e-12)


def test_time_to_radius_roundtrip_and_errors():
    k = co.coarsen_rate_k(SIGMA, D, VM, NA, NB, T)
    r0 = 10e-9
    target = 50e-9
    t = co.time_to_radius_s(r0, target, k)
    assert co.radius_from_k(r0, k, t) == pytest.approx(target, rel=1e-12)
    assert t == pytest.approx((target ** 3 - r0 ** 3) / k, rel=1e-14)
    with pytest.raises(co.CoarsenModelError):
        co.radius_from_k(0.0, k, 1.0)
    with pytest.raises(co.CoarsenModelError):
        co.radius_from_k(r0, -1.0, 1.0)
    with pytest.raises(co.CoarsenModelError):
        co.radius_from_k(r0, k, -1.0)
    with pytest.raises(co.CoarsenModelError):
        co.time_to_radius_s(r0, r0 / 2, k)
    with pytest.raises(co.CoarsenModelError):
        co.time_to_radius_s(r0, target, 0.0)


def test_coarsening_assessment_summary():
    result = co.coarsening_assessment(SIGMA, D, VM, NA, NB, T, r0_m=10e-9, time_s=360000.0)
    assert result["k_m3_s"] == pytest.approx(co.coarsen_rate_k(SIGMA, D, VM, NA, NB, T))
    assert result["code_rate_nm_h_minus_one_third"] == pytest.approx(
        37.30437956699999, rel=1e-10)
    assert result["radius_m"] == pytest.approx(86.46644338205438e-9, rel=1e-12)


# ---------------------------------------------------------------------------
# Никелевые списки элементов (ReadCoarIn)
# ---------------------------------------------------------------------------
def test_nickel_solute_fraction_lists():
    values = {"NI": 0.70, "Al_M": 0.10, "Nb_M": 0.02, "Ti_M": 0.03, "Cr": 0.15}
    assert co.nickel_solute_fraction(values, "matrix") == pytest.approx(0.15)
    ppt = {"Ni": 0.70, "Al": 0.18, "Ti": 0.07, "Nb": 0.05}
    assert co.nickel_solute_fraction(ppt, "precipitate") == pytest.approx(0.30)
    # _M-ключи не входят в ppt-список и наоборот
    assert co.nickel_solute_fraction({"Al_M": 0.2}, "precipitate") == 0.0
    assert co.nickel_solute_fraction({"Al": 0.2}, "matrix") == 0.0
    with pytest.raises(co.CoarsenModelError):
        co.nickel_solute_fraction(values, "other")
    with pytest.raises(co.CoarsenModelError):
        co.nickel_solute_fraction({"Al_M": 0.7, "Ti_M": 0.6}, "matrix")


# ---------------------------------------------------------------------------
# Диффузия по diffCalc0
# ---------------------------------------------------------------------------
def test_coarse_diffusivity_316l_900c():
    if not EQ_316L.exists():
        pytest.skip("нет 27-А равновесия 316L 1173.15K")
    eq = json.loads(EQ_316L.read_text("utf-8"))
    got = co.coarse_effective_diffusivity("Austenitic Stainless Steel",
                                          eq["mole_fractions"], 1173.15)
    assert got == pytest.approx(2.79511732540892e-16, rel=1e-10)
    # и это НЕ то же число, что 27-В (нормировка только на покрытые элементы)
    import thermogar_jmatpro_creep as creep
    r = creep.effective_diffusivity("FCC-FE", eq["mole_fractions"], 1173.15, 1.5e7)
    assert r.d_effective_m2_s == pytest.approx(1.7163405709687134e-16, rel=1e-10)
    assert got > r.d_effective_m2_s
    with pytest.raises(co.CoarsenModelError):
        co.coarse_effective_diffusivity("No Such Alloy", eq["mole_fractions"], 1173.15)
    with pytest.raises(co.CoarsenModelError):
        co.coarse_effective_diffusivity("Austenitic Stainless Steel", {}, 1173.15)
    with pytest.raises(co.CoarsenModelError):
        co.coarse_effective_diffusivity("Austenitic Stainless Steel",
                                        eq["mole_fractions"], -1.0)


def test_diffusion_json_is_27v_source():
    cfg = co.load_config()
    assert cfg["source"]["configs"]["diffusion.def"]["sha256"] == export.DIFF_SHA
    assert cfg["source"]["configs"]["creep.def"]["sha256"] == export.CREEP_SHA
    d = json.loads((ROOT / "configs" / "jmatpro_creep" / "diffusion.json").read_text("utf-8"))
    assert d["alloy_map"]["Austenitic Stainless Steel"] == "FCC-FE"
    assert cfg["diffusion_diffcalc0"]["D"].startswith("D = D0_avg")
