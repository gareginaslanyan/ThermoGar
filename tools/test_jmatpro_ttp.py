# -*- coding: utf-8 -*-
"""Тесты модели TTP M(C,N) (волна 30-Б, ``ttpcn.exe``).

Проверяет численную связь параметров ``configs/jmatpro_ttt/ttpconfig.json``
(n, Nv, theta, k, alpha, L0, DG, IFE) с кинетикой TTP, восстановленную
статически из ``ttpcn.exe`` (REA 6.9.0 + Ghidra 12.2; exe не запускался):

* конфиги: ttp_model.json (константы с адресами, атрибуция, sha256 бинаря),
  ttpconfig.json (18 записей, 2 модели), манифест configs/jmatpro_ttp;
* диффузия: D0_avg/Q_avg-смешение diffCalc0 совпадает с creep-модулем 27-В
  на той же diffusion.def (одинаковые ключи и формула средних);
* кинетика: контрольные числа Nr/Gr/t (формулы с адресами), переключение
  режима насыщения мест (Nr·t > n·Nv), гварды TTTCalc (Veq=0, X≥1,
  T≈Tst, K≤1e-60), фактор смачивания f(θ) и dNrRatio=50·(xV+xTi+xNb);
* форма кривых: C-образность (нос), монотонность t(0.999) ≥ t(0.001),
  GB медленнее Matrix при одинаковых термодинамических входах;
* честность: адаптер pycalphad не обязателен (тесты без pycalphad, входы —
  фикстура), все числа конечны или HOLE=−1.

Запуск из корня рабочего дерева::

    $env:PYTHONHASHSEED = '0'
    & 'D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe' -B -X utf8 -m pytest tools/test_jmatpro_ttp.py -v
"""
from __future__ import annotations

import hashlib
import math
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

import thermogar_jmatpro_ttp as ttp  # noqa: E402
from thermogar_jmatpro_creep import effective_diffusivity  # noqa: E402

# sha256/размеры входных артефактов (28-В/27-Г фиксируют).
TTPCN_SHA256 = "10c427c82b085f6a76cfcf3802065e7bf3c377fc3dced94bc3e44e9cb96ae6a7"
TTPCONFIG_SHA256 = "46cba7a9c25ad98be6551d4276a5e85207c2fc76d31c55ed9bc318bf07ba8c2d"


def steel_nb() -> dict[str, float]:
    """Нержавеющая сталь с Nb (демо-состав 30-Б, масс.%)."""
    return {"FE": 67.0, "CR": 18.0, "NI": 12.0, "MN": 1.5, "MO": 0.5,
            "SI": 0.5, "C": 0.08, "N": 0.02, "NB": 0.4}


def thermo_fixture() -> dict:
    """Синтетические таблицы «T Veq DG HM» (демо-вход, не выгрузка JMatPro).

    Solvus 1200 K; Veq растёт при охлаждении, DG = 8000·(1200−T)/300 Дж/моль,
    HM = 30000 Дж/моль — величины (как в ttp_mcn.in: положительные).
    """
    temps = [1300.0 - 25.0 * i for i in range(17)]  # 1300..900 K
    veq = [0.0 if t >= 1200.0 else min(0.01 * (1200.0 - t) / 30.0 + 0.002, 0.02)
           for t in temps]
    dg = [0.0 if t >= 1200.0 else 8000.0 * (1200.0 - t) / 300.0 for t in temps]
    hm = [0.0 if t >= 1200.0 else 30000.0 for t in temps]
    return {"temperatures_K": temps, "veq": veq,
            "delta_gm_j_mol": dg, "delta_hm_j_mol": hm}


# ---------------------------------------------------------------------------
# 1. Конфиги и атрибуция
# ---------------------------------------------------------------------------
def test_ttp_model_constants_file():
    bundle = ttp.load_ttp_model_constants()
    assert bundle["schema"] == "thermogar-jmatpro-ttp-model-1"
    assert "JMatPro 7" in bundle["attribution"]
    assert "Sente Software" in bundle["attribution"]
    assert bundle["source"]["sha256"] == TTPCN_SHA256
    assert bundle["source"]["bytes"] == 2554659
    # Ключевые константы с адресами.
    const = bundle["constants"]
    assert const["gas_constant_J_mol_K"] == {"value": 8.3144,
                                             "address": "0x50d6f0",
                                             "unit": "J/(mol*K)"}
    assert const["a0_m"]["value"] == 3.515e-10
    assert const["a0_m"]["address"] == "0x50d6e8"
    assert const["a0_m"]["unit"] == "m"
    assert const["hole"]["value"] == -1.0
    assert const["hole"]["address"] == "0x50d5a0"
    assert const["nr_ratio_constant"]["value"] == 50.0
    assert const["nr_ratio_constant"]["address"] == "0x505048"
    assert const["nr_ratio_elements"] == {
        "value": ["V", "Ti", "Nb"],
        "addresses": ["0x50db2c", "0x50db2e", "0x50db31"],
    }
    assert bundle["function_addresses"]["TTTCalc"] == "0x43448e"
    assert bundle["function_addresses"]["nucCalc"] == "0x43862e"
    assert bundle["function_addresses"]["GetNG"] == "0x43397a"
    assert bundle["function_addresses"]["diffCalc0"] == "0x4037be"
    assert bundle["function_addresses"]["growthCalc"] == "0x437bce"
    assert bundle["function_addresses"]["createIN"] == "0x44038e"


def test_manifest_ttp():
    manifest_path = ttp.DATA_DIR / "_manifest.json"
    manifest = __import__("json").loads(manifest_path.read_text("utf-8"))
    assert manifest["schema"] == "thermogar-jmatpro-ttp-manifest-1"
    assert manifest["binary_ttpcn"]["sha256"] == TTPCN_SHA256
    assert manifest["parameter_source"]["sha256"] == TTPCONFIG_SHA256
    assert manifest["parameter_source"]["file"] == "configs/jmatpro_ttt/ttpconfig.json"
    files = {entry["name"]: entry for entry in manifest["files"]}
    assert set(files) == {"ttp_model.json"}
    payload = (ttp.DATA_DIR / "ttp_model.json").read_bytes()
    assert files["ttp_model.json"]["sha256"] == hashlib.sha256(payload).hexdigest()
    assert files["ttp_model.json"]["bytes"] == len(payload)


def test_ttpconfig_models():
    payload = ttp.load_ttp_config()
    assert payload["entry_count"] == 18
    models = ttp.ttp_models(payload)
    assert set(models) == {"M(C,N) GB", "M(C,N) Matrix"}
    gb = models["M(C,N) GB"]
    mx = models["M(C,N) Matrix"]
    assert gb["n"] == 2.25 and mx["n"] == 2.25
    assert gb["Nv"] == 2.0e17 and mx["Nv"] == 3.0e21
    assert gb["theta"] == 10.0 and mx["theta"] == 35.0
    assert gb["k"] == 4.5e7 and mx["k"] == 9.0e7
    assert gb["alpha"] == 0.4 and mx["alpha"] == 0.4
    assert gb["L0"] == 50e-9 and mx["L0"] == 10e-9
    assert gb["DG"] == 1.0 and mx["DG"] == 1.0
    # IFE — уровень фазы, приписан обеим моделям (27-Г).
    assert gb["IFE"] == 0.5 and mx["IFE"] == 0.5
    assert gb["IFE_phase_level"] is True


# ---------------------------------------------------------------------------
# 2. Диффузия (diffCalc0)
# ---------------------------------------------------------------------------
def test_diffusion_averages_match_creep_module():
    """D0_avg/Q_avg тождественны creep-модулю 27-В (та же diffusion.def)."""
    comp = steel_nb()
    d0, q = ttp.diffusion_averages(ttp.DEFAULT_DIFFUSION_STRUCTURE, comp)
    creep = effective_diffusivity(ttp.DEFAULT_DIFFUSION_STRUCTURE, comp,
                                  1000.0, d_ratio=1.0)
    assert d0 == pytest.approx(creep.d0_avg_m2_s, rel=1e-12)
    assert q == pytest.approx(creep.q_avg_j_mol, rel=1e-12)
    # Латтис-ветвь: D = D0_avg·exp(−Q_avg/(R·T)).
    d = ttp.lattice_diffusivity_m2_s(ttp.DEFAULT_DIFFUSION_STRUCTURE, comp, 1000.0)
    assert d == pytest.approx(d0 * math.exp(-q / (ttp.R_GAS * 1000.0)), rel=1e-15)
    assert d == pytest.approx(creep.d_m2_s, rel=1e-12)


def test_diffusion_no_data_raises():
    with pytest.raises(ttp.TtpModelError):
        ttp.diffusion_averages("FCC-FE", {"XX": 100.0})


def test_diffusion_grows_with_temperature():
    comp = steel_nb()
    d_low = ttp.lattice_diffusivity_m2_s("FCC-FE", comp, 900.0)
    d_high = ttp.lattice_diffusivity_m2_s("FCC-FE", comp, 1200.0)
    assert d_high > d_low


# ---------------------------------------------------------------------------
# 3. Кинетика: контрольные числа формул
# ---------------------------------------------------------------------------
def test_wetting_factor():
    # f(θ) = (2 − 3cosθ + cos³θ)/4; θ=0 → 0, θ=180 → 1.
    assert ttp.wetting_factor(0.0) == pytest.approx(0.0, abs=1e-15)
    assert ttp.wetting_factor(180.0) == pytest.approx(1.0, abs=1e-12)
    # Контрольные числа θ=10° и 35° (модели GB/Matrix).
    assert ttp.wetting_factor(10.0) == pytest.approx(0.00017222665546862137,
                                                     rel=1e-12)
    assert ttp.wetting_factor(35.0) == pytest.approx(0.023050783293803667,
                                                     rel=1e-12)


def test_nucleation_energy_factor():
    # f(θ)·(16π/3)·α³; GB: f(10°)·(16π/3)·0.4³.
    expected = ttp.wetting_factor(10.0) * (ttp.SIXTEEN_PI / 3.0) * 0.4 ** 3
    assert ttp.nucleation_energy_factor(10.0, 0.4) == pytest.approx(expected,
                                                                    rel=1e-15)


def test_nr_ratio():
    comp = steel_nb()  # Nb 0.4 → 50·0.4 = 20
    assert ttp.nr_ratio_default(comp) == pytest.approx(20.0, rel=1e-12)
    comp2 = {"FE": 99.0, "C": 0.5, "MN": 0.5}  # нет V/Ti/Nb → floor → 1.0
    assert ttp.nr_ratio_default(comp2) == pytest.approx(1.0, rel=1e-12)
    comp3 = {"FE": 90.0, "C": 1.0, "TI": 0.02, "V": 0.01, "NB": 0.03}
    assert ttp.nr_ratio_default(comp3) == pytest.approx(50.0 * 0.06, rel=1e-12)


def test_nucleation_rate_control_number():
    """Nr = Nv·D·exp(−Y/(R·T))/a0²·dNrRatio; ручной расчёт контрольного числа."""
    t = 1100.0
    model = ttp.ttp_models()["M(C,N) GB"]
    d = ttp.lattice_diffusivity_m2_s("FCC-FE", steel_nb(), t)
    dg = 8000.0 * (1200.0 - t) / 300.0
    hm = 30000.0
    nr = ttp.nucleation_rate_per_m3_s(
        t, nv_per_m3=model["Nv"], diffusivity_m2_s=d,
        delta_hm_j_mol=hm, delta_gm_j_mol=dg,
        theta_deg=model["theta"], alpha=model["alpha"],
        dnr_ratio=20.0)
    y = (ttp.nucleation_energy_factor(model["theta"], model["alpha"])
         * hm ** 3 / dg ** 2)
    expected = (model["Nv"] * d * math.exp(-y / (ttp.R_GAS * t))
                / ttp.A0_M ** 2 * 20.0)
    assert nr == pytest.approx(expected, rel=1e-12)
    assert nr > 0.0


def test_growth_rate_control_number():
    t = 1100.0
    model = ttp.ttp_models()["M(C,N) Matrix"]
    d = ttp.lattice_diffusivity_m2_s("FCC-FE", steel_nb(), t)
    dg = 8000.0 * (1200.0 - t) / 300.0
    gr = ttp.growth_rate_m_per_s(t, kappa=model["k"], diffusivity_m2_s=d,
                                 delta_gm_j_mol=dg)
    assert gr == pytest.approx(model["k"] * d * dg / (ttp.R_GAS * t), rel=1e-12)
    assert gr > 0.0


def test_rate_constants_getng():
    """K1 = Nr·Gr^(n−1)·L0^(4−n)/n; K2 = Nv·Gr^(n−1)·L0^(4−n) (GetNG)."""
    nr, gr, n, nv, l0 = 1.0e15, 1.0e-9, 2.25, 2.0e17, 50e-9
    common = gr ** (n - 1.0) * l0 ** (4.0 - n)
    assert ttp.rate_constant(nr, gr, n, nv, l0,
                             saturated=False) == pytest.approx(
        nr * common / n, rel=1e-12)
    assert ttp.rate_constant(nr, gr, n, nv, l0,
                             saturated=True) == pytest.approx(
        nv * common, rel=1e-12)


def test_time_to_fraction_continuous_regime():
    """Непрерывный режим: t = (−ln(1−X)/K1)^(1/n) при Nr·t ≤ n·Nv."""
    nr, gr, n, nv, l0 = 1.0e10, 1.0e-9, 2.25, 1.0e20, 50e-9
    t = ttp.time_to_fraction(0.001, nr=nr, gr=gr, n=n, nv_per_m3=nv, l0_m=l0)
    k1 = ttp.rate_constant(nr, gr, n, nv, l0, saturated=False)
    assert t == pytest.approx((-math.log(0.999) / k1) ** (1.0 / n), rel=1e-12)
    assert nr * t <= n * nv  # режим не переключился


def test_time_to_fraction_saturation_regime():
    """Насыщение мест: t = (−ln(1−X)/K2)^(1/(n−1)) при Nr·t > n·Nv."""
    nr, gr, n, nv, l0 = 1.0e21, 1.0e-9, 2.25, 1.0e14, 50e-9
    t = ttp.time_to_fraction(0.001, nr=nr, gr=gr, n=n, nv_per_m3=nv, l0_m=l0)
    k2 = ttp.rate_constant(nr, gr, n, nv, l0, saturated=True)
    assert t == pytest.approx((-math.log(0.999) / k2) ** (1.0 / (n - 1.0)),
                              rel=1e-12)
    assert nr * t > n * nv  # режим переключился


def test_time_to_fraction_holes():
    # X ≥ 1 → HOLE.
    assert ttp.time_to_fraction(1.0, nr=1e15, gr=1e-9, n=2.25,
                                nv_per_m3=1e17, l0_m=50e-9) == ttp.HOLE
    # K1 ≤ 1e-60 → HOLE (Nr=0).
    assert ttp.time_to_fraction(0.001, nr=0.0, gr=1e-9, n=2.25,
                                nv_per_m3=1e17, l0_m=50e-9) == ttp.HOLE


def test_nucleation_rate_rejects_zero_dg():
    with pytest.raises(ttp.TtpModelError):
        ttp.nucleation_rate_per_m3_s(
            1000.0, nv_per_m3=1e17, diffusivity_m2_s=1e-15,
            delta_hm_j_mol=30000.0, delta_gm_j_mol=0.0,
            theta_deg=10.0, alpha=0.4)


def test_ttp_curve_guards():
    thermo = thermo_fixture()
    model = ttp.ttp_models()["M(C,N) GB"]
    curve = ttp.ttp_curve(model, composition=steel_nb(),
                          fractions=(0.001, 0.999), **thermo)
    # T≈Tst (1300 K): HOLE (|T−Tst|<1).
    p1300 = curve.points[0]
    assert p1300.temperature_k == 1300.0
    assert p1300.time("0.001") == ttp.HOLE
    # Veq=0 (1250 K > solvus): HOLE.
    p1250 = curve.points[2]
    assert p1250.veq == 0.0 and p1250.time("0.001") == ttp.HOLE
    # В области выделения — конечные времена, t(0.999) ≥ t(0.001).
    for point in curve.points:
        if point.veq > 0.0 and point.nucleation_rate_per_m3_s > 0.0:
            assert point.time("0.001") > 0.0
            assert point.time("0.999") > point.time("0.001")


def test_ttp_curve_c_shape():
    """C-образность: выше носа T↑ → t↑, ниже носа T↑ → t↓ (к носу)."""
    thermo = thermo_fixture()
    model = ttp.ttp_models()["M(C,N) GB"]
    curve = ttp.ttp_curve(model, composition=steel_nb(),
                          fractions=(0.001, 0.999), **thermo)
    nose = curve.nose("0.001")
    assert nose is not None
    nose_t = nose[0]
    valid = [(p.temperature_k, p.time("0.001")) for p in curve.points
             if p.time("0.001") > 0.0]
    valid.sort()
    upper = [(t, tau) for t, tau in valid if t > nose_t]
    lower = [(t, tau) for t, tau in valid if t < nose_t]
    assert upper and lower
    # Верхняя ветвь: T↑ → время растёт (медленнее).
    for (t1, tau1), (t2, tau2) in zip(upper, upper[1:]):
        assert tau2 > tau1
    # Нижняя ветвь: T↑ (к носу) → время падает.
    for (t1, tau1), (t2, tau2) in zip(lower, lower[1:]):
        assert tau2 < tau1


def test_ttp_curve_matrix_faster_than_gb():
    """Matrix (Nv=3e21) даёт быстрее старт, чем GB (Nv=2e17)."""
    thermo = thermo_fixture()
    models = ttp.ttp_models()
    gb = ttp.ttp_curve(models["M(C,N) GB"], composition=steel_nb(),
                       fractions=(0.001, 0.999), **thermo)
    mx = ttp.ttp_curve(models["M(C,N) Matrix"], composition=steel_nb(),
                       fractions=(0.001, 0.999), **thermo)
    nose_gb = gb.nose("0.001")
    nose_mx = mx.nose("0.001")
    assert nose_gb is not None and nose_mx is not None
    assert nose_mx[1] < nose_gb[1]


def test_ttp_curve_invalid_n_rejected():
    model = dict(ttp.ttp_models()["M(C,N) GB"])
    model["n"] = 4.5
    thermo = thermo_fixture()
    with pytest.raises(ttp.TtpModelError):
        ttp.ttp_curve(model, composition=steel_nb(), **thermo)


def test_ttp_curve_invalid_tables_rejected():
    model = ttp.ttp_models()["M(C,N) GB"]
    with pytest.raises(ttp.TtpModelError):
        ttp.ttp_curve(model, temperatures_K=[1000.0, 900.0],
                      veq=[0.01], delta_gm_j_mol=[100.0],
                      delta_hm_j_mol=[30000.0], composition=steel_nb())


def test_ttp_curve_requires_composition_for_dnr():
    model = ttp.ttp_models()["M(C,N) GB"]
    thermo = thermo_fixture()
    with pytest.raises(ttp.TtpModelError):
        ttp.ttp_curve(model, dnr_ratio=None, composition=None, **thermo)
