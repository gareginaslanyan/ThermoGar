# -*- coding: utf-8 -*-
"""Тесты волны 27-Г: JMatPro 7 TTT/CCT сталей (hslattt.exe) и конфиги.

Контрольные числа диффузии, err/eta/rate/timeCalc получены из самого
hslattt.exe эмуляцией x87-функций (Unicorn); независимо от Python-кода
модуля.  Числа TTT/CCT — расчёт ThermoGar по восстановленной модели,
не выгрузка JMatPro.
"""
from __future__ import annotations

import hashlib
import json
import math
import shutil
import subprocess
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

import thermogar_jmatpro_ttt as ttt  # noqa: E402

CFG = ROOT / "configs" / "jmatpro_ttt"
SRC = Path(r"D:\JMatPro7\configs")
RESULTS = ROOT / "results" / "wave27_g"

# 5140 из TTT_CCT_Steels.pdf (Fig.1): Fe-0.42C-0.68Mn-0.16Si-0.93Cr (wt%)
STEEL_5140 = {"C": 0.42, "Mn": 0.68, "Si": 0.16, "Cr": 0.93}


def _sha(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


# ---------------------------------------------------------------------------
# Конфиги и атрибуция
# ---------------------------------------------------------------------------


def test_config_files_and_manifest():
    for name in ("tttconfig.json", "ttpconfig.json", "tcconfig.json",
                 "steel_model.json", "_manifest.json"):
        assert (CFG / name).is_file(), name
    manifest = json.loads((CFG / "_manifest.json").read_text(encoding="utf-8"))
    assert "Sente Software" in manifest["attribution"]
    assert "JMatPro 7" in manifest["attribution"]
    assert manifest["counts"] == {
        "tttconfig_entries": 843, "tttconfig_alloys": 10,
        "tttconfig_models": 86, "ttpconfig_entries": 18,
        "ttpconfig_models": 2, "tcconfig_entries": 2,
    }
    for item in manifest["files"]:
        path = CFG / item["name"]
        assert path.stat().st_size == item["bytes"]
        assert _sha(path) == item["sha256"]
    assert manifest["raw_sources"]["tttconfig.def"]["sha256"] == (
        "990ee89be9b21757c1965a7ee2cc67031fd2484db0241bd6020ac7efd9e0ab94")
    assert manifest["raw_sources"]["ttpconfig.def"]["sha256"] == (
        "71a8bacb04120fd4de20dc2e3dc0c9987558e1861920fe3580d26a41e128ded8")
    assert manifest["raw_sources"]["tcconfig.def"]["sha256"] == (
        "a5453411795bdf8aaf1be9eff2c8bf382fe73fc83f1c5bae0cf0889e61319455")
    assert manifest["binary_hslattt"]["sha256"] == (
        "295c111c72ef09c03efa5de2516d03290db350ed5dcf96b6607b608f93f85625")


def test_tttconfig_raw_entries():
    payload = json.loads((CFG / "tttconfig.json").read_text(encoding="utf-8"))
    assert payload["entry_count"] == 843
    assert payload["source"]["bytes"] == 34426
    assert payload["source"]["lines"] == 989
    assert len(payload["entries"]) == 843
    assert payload["alloy_order"][0] == "Martensitic Stainless Steel"
    assert payload["alloy_order"][-1] == "Aluminium Alloy"
    by_line = {e["line"]: e for e in payload["entries"]}
    assert by_line[5]["key"] == "Martensitic Stainless Steel,nPhases"
    assert by_line[5]["value"] == "7"
    assert by_line[16]["param"] == "M(C,N)-n"
    assert by_line[16]["value_float"] == 2.25
    assert by_line[18]["value_float"] == 10.0
    # Строки и сырой текст сохраняются для аудита.
    assert by_line[16]["raw"] == "[Martensitic Stainless Steel,M(C,N)-n]=2.25"
    assert any(c["line"] == 1 for c in payload["comments"])
    # 86 моделей: у Ti две ALPHA (GB/Matrix) + TI3AL (nCalc фазы =1,
    # а моделей больше — так в исходном tttconfig.def), у Zr две ALPHA.
    assert payload["counts"]["models"] == 86
    ti = payload["alloys"]["Titanium Alloy"]
    assert {"ALPHA GB", "ALPHA MATRIX", "TI3AL"} <= set(ti["models"])
    assert all(len(a["phases"]) == a["nPhases"]
               for a in payload["alloys"].values())


def test_tttconfig_model_fields():
    payload = ttt.load_precipitation_config("tttconfig")
    m = ttt.precipitation_model(payload, "Martensitic Stainless Steel", "M(C,N)")
    assert m["n"] == 2.25
    assert m["Nv"] == 1.0e21
    assert m["theta"] == 10.0
    assert m["k"] == 1.0e6
    assert m["alpha"] == 0.45
    assert m["L0"] == pytest.approx(50e-9)
    assert m["DG"] == 0.0
    assert m["IFE"] == 0.5
    z = ttt.precipitation_model(payload, "Martensitic Stainless Steel", "Z_PHASE")
    assert z["Nv"] == 1.0e19 and z["IFE"] == 0.10 and z["k"] == 1.0e7
    alpha_ti = ttt.precipitation_model(payload, "Titanium Alloy", "ALPHA GB")
    assert alpha_ti["base_phase"] == "ALPHA"
    # Все 86 моделей имеют полный набор n,Nv,theta,k,alpha,L0,DG.
    for alloy in payload["alloys"].values():
        for model in alloy["models"].values():
            for field in ("n", "Nv", "theta", "k", "alpha", "L0", "DG"):
                assert field in model, (model.get("Name-1"), field)


def test_ttpconfig_mcnt():
    payload = ttt.load_precipitation_config("ttpconfig")
    assert payload["entry_count"] == 18
    assert payload["counts"]["models"] == 2
    alloy = payload["alloys"]["Austenitic Stainless Steel"]
    assert alloy["phase_level"]["M(C,N)"]["nCalc"]["value"] == "2"
    assert alloy["phase_level"]["M(C,N)"]["IFE"]["float"] == 0.5
    gb = ttt.precipitation_model(payload, "Austenitic Stainless Steel", "M(C,N) GB")
    mx = ttt.precipitation_model(payload, "Austenitic Stainless Steel", "M(C,N) Matrix")
    assert gb["n"] == 2.25 and gb["Nv"] == 2.0e17 and gb["theta"] == 10.0
    assert gb["k"] == 4.5e7 and gb["alpha"] == 0.40 and gb["L0"] == pytest.approx(50e-9)
    assert gb["DG"] == 1.0 and gb["IFE"] == 0.5
    assert mx["Nv"] == 3.0e21 and mx["theta"] == 35.0 and mx["k"] == 9.0e7
    assert mx["L0"] == pytest.approx(10e-9) and mx["DG"] == 1.0
    # Комментарий DG flag из файла сохранён.
    assert any("DG flag" in c["text"] for c in payload["comments"])


def test_tcconfig_values_and_unused_marker():
    cc = ttt.load_tcconfig()
    assert cc["entry_count"] == 2
    assert cc["parameters"]["n-param-value"]["float"] == 1.0
    assert cc["parameters"]["excess-param-value"]["float"] == 22.5
    assert "не используются" in cc["usage"] or "НЕ используются" in cc["usage"]
    model = ttt.load_model_constants()
    assert model["addresses"]["calculateTTT"] == "0x402ac4"
    assert model["addresses"]["calculateCCT"] == "0x404718"
    assert model["beta"] == 0.25
    assert len(model["cct"]["cooling_rate_table"]) == 55
    assert model["cct"]["cooling_rate_table"][0] == 0.1
    assert model["cct"]["cooling_rate_table"][-1] == 1.0e6


@pytest.mark.skipif(not (SRC / "tttconfig.def").is_file(),
                    reason="сырые configs JMatPro 7 недоступны")
def test_exporter_is_reproducible(tmp_path):
    out = tmp_path / "jmatpro_ttt"
    env = dict(**__import__("os").environ)
    env["PYTHONHASHSEED"] = "0"
    subprocess.run(
        [sys.executable, "-B", "-X", "utf8",
         str(ROOT / "tools" / "jmatpro_ttt_export.py"),
         "--source-dir", str(SRC), "--out-dir", str(out)],
        cwd=str(ROOT), check=True, env=env, capture_output=True)
    for name in ("tttconfig.json", "ttpconfig.json", "tcconfig.json",
                 "steel_model.json", "_manifest.json"):
        assert (out / name).read_bytes() == (CFG / name).read_bytes(), name


# ---------------------------------------------------------------------------
# Композиционные параметры, Bs, Ms
# ---------------------------------------------------------------------------


def test_composition_parameters_5140():
    p = ttt.composition_parameters(STEEL_5140)
    assert p["qf"] == pytest.approx(2.96875)
    assert p["qp"] == pytest.approx(2.96875)
    assert p["sum_elements"] == pytest.approx(1.536)
    assert p["CrMo"] == 0.0
    assert p["ComF"] == pytest.approx(69.8)
    assert p["ComP"] == pytest.approx(5.4756)
    # Восстановлено из x87-стека (Mo остаётся от ComP); не -4e-4.
    assert p["ComB"] == pytest.approx(0.0010116)
    assert p["ComB"] > 0.0
    assert p["compo_factor"] == pytest.approx(2.4025)


def test_sum_elements_double_counts_v_and_w():
    p = ttt.composition_parameters({"V": 1.0, "W": 2.0, "Si": 1.0, "Mo": 1.0,
                                    "Mn": 1.0, "Cr": 1.0, "C": 1.0})
    # 2*1 + 2*2 + 0.3 + 1.4 + 0.75 + 0.6 + 1 = 10.05
    assert p["sum_elements"] == pytest.approx(10.05)
    p0 = ttt.composition_parameters({"V": 0.0, "W": 0.0})
    assert p0["sum_elements"] == 0.0
    assert p0["qf"] == 3.0 and p0["qp"] == 3.0


def test_ms_and_bs_pure_iron_and_5140():
    assert ttt.martensite_start_C({}) == pytest.approx(540.0)
    assert ttt.martensite_start_K({}) == pytest.approx(813.15)
    ms = ttt.martensite_start_C(STEEL_5140)
    assert ms == pytest.approx(335.2155035627034, rel=1e-12)
    assert ttt.martensite_start_K(STEEL_5140) == pytest.approx(608.3655035627035)
    assert ttt.bainite_start_K({}) == pytest.approx(966.15)
    assert ttt.bainite_start_K(STEEL_5140) == pytest.approx(850.5128)
    # C снижает Ms, W/Cr/Ni снижают Bs.
    assert ttt.martensite_start_C({"C": 0.8}) < ttt.martensite_start_C({"C": 0.1})
    assert ttt.bainite_start_K({"C": 0.8}) < ttt.bainite_start_K({"C": 0.1})


# ---------------------------------------------------------------------------
# Диффузия и эмпирические функции CCT: контрольные числа из бинаря
# ---------------------------------------------------------------------------


@pytest.mark.parametrize("T,expect", [
    (1000.0, 3.636572861642964e-06),
    (1100.0, 1.1354677721754152e-05),
])
def test_diffusion_ferrite_matches_binary(T, expect):
    got = ttt.diffusion_ferrite(T, STEEL_5140)
    assert got == pytest.approx(expect, rel=1e-12)


@pytest.mark.parametrize("T,expect", [
    (1000.0, 3.6288443943135977e-07),
    (1100.0, 1.6393515455787452e-06),
])
def test_diffusion_pearlite_matches_binary(T, expect):
    assert ttt.diffusion_pearlite(T, STEEL_5140) == pytest.approx(expect, rel=1e-12)


@pytest.mark.parametrize("T,expect", [
    (1000.0, 9.681271215945099e-07),
    (1100.0, 3.409304613828439e-06),
])
def test_diffusion_bainite_matches_binary(T, expect):
    assert ttt.diffusion_bainite(T, STEEL_5140) == pytest.approx(expect, rel=1e-12)


def test_diffusion_increases_with_temperature_and_boron_slows():
    for fn in (ttt.diffusion_ferrite, ttt.diffusion_pearlite, ttt.diffusion_bainite):
        assert fn(1100.0, STEEL_5140) > fn(1000.0, STEEL_5140) > fn(900.0, STEEL_5140)
    bor = dict(STEEL_5140, B=0.0002)
    assert ttt.diffusion_ferrite(1000.0, bor) < ttt.diffusion_ferrite(1000.0, STEEL_5140)
    assert ttt.diffusion_pearlite(1000.0, bor) < ttt.diffusion_pearlite(1000.0, STEEL_5140)
    assert ttt.diffusion_bainite(1000.0, bor) < ttt.diffusion_bainite(1000.0, STEEL_5140)


def test_err_eta_rate_control_numbers():
    assert ttt.err_func_973(1100.0) == pytest.approx(0.9782530460100434, rel=1e-12)
    assert ttt.err_func_973(1073.0) == pytest.approx(1.035762696236437, rel=1e-12)
    assert ttt.eta_cooling(0.1, 1100.0) == pytest.approx(0.006916433373349339, rel=1e-12)
    assert ttt.eta_cooling(1.0, 1073.15) == pytest.approx(0.03620867346938776, rel=1e-12)
    assert ttt.cooling_rate_K_per_s(
        1100.0, ttt.eta_cooling(0.1, 1100.0), ttt.err_func_973(1100.0), 0.1
    ) == pytest.approx(450.68408284648217, rel=1e-10)
    # err/eta продолжаются по веткам и дают положительную скорость.
    assert ttt.eta_cooling(0.9, 1100.0) > 0
    assert ttt.cooling_rate_K_per_s(1073.15, ttt.eta_cooling(1.0, 1073.15),
                                    ttt.err_func_973(1073.15), 1.0) > 0


def test_time_calc_matches_binary():
    assert ttt.time_calc(1.0, 2.0, 0.25, 3.0, 4.0, 5.0, 8.0) == pytest.approx(
        0.00023017798866749594, rel=1e-12)
    # 2^((g-1)/2): g=1 → множитель 1.
    assert ttt.time_calc(1.0, 1.0, 1.0, 1.0, 1.0, 0.0, 1.0) == pytest.approx(1.0)
    assert ttt.time_calc(1.0, 1.0, 1.0, 1.0, 1.0, 0.0, 3.0) == pytest.approx(0.5)


def test_integrals_control_numbers():
    assert ttt.integral_calc(0.001, 0.0) == pytest.approx(0.2943449994390468, rel=1e-12)
    assert ttt.integral_calc_F(0.0, 0.001, 0.0) == pytest.approx(
        0.28826196959288547, rel=1e-12)
    # q>0 увеличивает подынтегральную функцию → интеграл растёт.
    assert ttt.integral_calc(0.1, 2.0) > ttt.integral_calc(0.1, 0.0)
    assert math.isclose(ttt.integral_calc(0.0, 2.0), 0.0)
    with pytest.raises(ttt.TttModelError):
        ttt.integral_calc(-0.1, 0.0)


def test_dlin_inter_descending_and_extrapolation():
    xs = [1100.0, 1000.0, 900.0]
    ys = [0.0, 0.5, 0.9]
    assert ttt.dlin_inter(xs, ys, 1050.0) == pytest.approx(0.25)
    # Вне диапазона — линейная экстраполяция по первым/последним двум.
    assert ttt.dlin_inter(xs, ys, 1150.0) == pytest.approx(-0.25)
    assert ttt.dlin_inter(xs, ys, 850.0) == pytest.approx(1.1)


# ---------------------------------------------------------------------------
# TTT: форма, отсечение, контрольные числа 5140
# ---------------------------------------------------------------------------


def _veq_5140():
    return (
        [823.15, 848.15, 873.15, 898.15, 923.15, 948.15, 973.15, 998.15,
         1023.15, 1048.15, 1073.15, 1098.15, 1123.15, 1148.15, 1173.15],
        [0.923388, 0.923457, 0.923553, 0.923688, 0.923873, 0.924126,
         0.924469, 0.910364, 0.184731, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0],
    )


@pytest.fixture(scope="module")
def ttt_5140():
    veq_T, veq_F = _veq_5140()
    return ttt.calculate_ttt(
        STEEL_5140, TFs=1023.15, TPs=998.15, start_temp_K=1073.15,
        stop_temp_K=823.15, grain=8.0, veq_T=veq_T, veq_F=veq_F,
        n_flag_cutoff=1, fractions=(0.001, 0.999),
    )


def test_ttt_grid_and_starts(ttt_5140):
    r = ttt_5140
    assert r.temperatures_K[0] == pytest.approx(823.15)
    assert r.temperatures_K[-1] == pytest.approx(1063.15)
    assert len(r.temperatures_K) == 25
    assert r.temperatures_K == sorted(r.temperatures_K)
    assert r.bainite_start_K == pytest.approx(850.5128)
    assert r.martensite_start_K == pytest.approx(608.3655035627035)
    assert r.ferrite_start_K == 1023.15 and r.pearlite_start_K == 998.15
    # Выше TFs феррит = HOLE; выше TPs перлит = HOLE; выше TBs бейнит = HOLE.
    veq_T, veq_F = _veq_5140()
    r_no = ttt.calculate_ttt(
        STEEL_5140, TFs=1023.15, TPs=998.15, start_temp_K=1073.15,
        stop_temp_K=823.15, grain=8.0, veq_T=veq_T, veq_F=veq_F,
        n_flag_cutoff=1, apply_cutoff=False)
    for i, T in enumerate(r_no.temperatures_K):
        if T >= 1023.15:
            assert r_no.times["ferrite"][0][i] == -1.0
        if T >= 998.15:
            assert r_no.times["pearlite"][0][i] == -1.0
        if T >= 850.5128:
            assert r_no.times["bainite"][0][i] == -1.0


def test_ttt_shape_c_curve_5140(ttt_5140):
    r = ttt_5140
    # Феррит: нос при ~853 K, по обе стороны время больше.
    T_nose, tau_nose = r.nose("ferrite", 0)
    assert T_nose == pytest.approx(853.15)
    assert tau_nose == pytest.approx(4.144714163436151, rel=1e-9)
    cold = r.times["ferrite"][0][r.temperatures_K.index(843.15)]
    hot = r.times["ferrite"][0][r.temperatures_K.index(903.15)]
    assert cold > tau_nose and hot > tau_nose
    # В верхней ветви (T>нос, T<TFs): T↑ → время↑ (нормальная C-кривая);
    # ниже носа T↑ → время↓.  Это физика формулы Киркалди.
    upper = [r.times["ferrite"][0][r.temperatures_K.index(T)]
             for T in (873.15, 883.15, 893.15, 903.15)]
    assert all(a < b for a, b in zip(upper, upper[1:]))
    lower = [r.times["ferrite"][0][r.temperatures_K.index(T)]
             for T in (823.15, 833.15, 843.15)]
    # 823 K — HOLE отсечением, 833/843 — времена; 833→843 время падает к носу.
    assert lower[1] > lower[2]
    # Жемчужина/бейнит тоже C-образны.
    for phase in ("pearlite", "bainite"):
        Tn, taun = r.nose(phase, 0)
        vals = [(T, tau) for T, tau in zip(r.temperatures_K, r.times[phase][0])
                if tau >= 0.0]
        assert min(vals, key=lambda p: p[1])[1] == taun
        assert any(tau > taun for T, tau in vals)


def test_ttt_control_numbers_5140(ttt_5140):
    r = ttt_5140
    def at(phase, T, fi=0):
        return r.times[phase][fi][r.temperatures_K.index(T)]
    # Точные числа ThermoGar по восстановленной модели (не JMatPro output).
    assert at("ferrite", 953.15) == pytest.approx(12.374, abs=2e-3)
    assert at("ferrite", 973.15) == pytest.approx(25.644, abs=2e-3)
    assert at("ferrite", 1013.15) == pytest.approx(2287.246, abs=2e-3)
    assert at("pearlite", 953.15) == pytest.approx(44.689, abs=2e-3)
    assert at("pearlite", 953.15, 1) == pytest.approx(608.379, abs=2e-3)
    assert at("bainite", 833.15) == pytest.approx(5.775, abs=2e-3)
    assert at("bainite", 823.15) == pytest.approx(2.846, abs=2e-3)
    # HOLE при отсечении: ферритное начало выше TFs и ниже области устойчивости.
    assert at("ferrite", 1043.15) == -1.0
    assert at("ferrite", 823.15) == -1.0


def test_ttt_cutoff_hides_competition(ttt_5140):
    r = ttt_5140
    # При nFlagCutOff=1 бейнит быстрее перлита уже при 833.15 K → P = -1;
    # при 823.15 K бейнит быстрее и феррита → F/P = -1.
    i = r.temperatures_K.index(833.15)
    assert r.times["bainite"][0][i] > 0.0
    assert r.times["pearlite"][0][i] == -1.0
    assert r.times["ferrite"][0][i] > 0.0
    j = r.temperatures_K.index(823.15)
    assert r.times["bainite"][0][j] > 0.0
    assert r.times["ferrite"][0][j] == -1.0
    assert r.times["pearlite"][0][j] == -1.0
    # Отключение отсечения возвращает ненулевые времена.
    veq_T, veq_F = _veq_5140()
    r0 = ttt.calculate_ttt(
        STEEL_5140, TFs=1023.15, TPs=998.15, start_temp_K=1073.15,
        stop_temp_K=823.15, grain=8.0, veq_T=veq_T, veq_F=veq_F,
        n_flag_cutoff=0, fractions=(0.001, 0.999))
    assert r0.times["pearlite"][0][i] > 0.0
    assert r0.times["ferrite"][0][j] > 0.0
    # maxTime обнуляет всё, что медленнее.
    r_short = ttt.calculate_ttt(
        STEEL_5140, TFs=1023.15, TPs=998.15, start_temp_K=1073.15,
        stop_temp_K=823.15, grain=8.0, veq_T=veq_T, veq_F=veq_F,
        n_flag_cutoff=0, max_time=10.0, apply_cutoff=True)
    assert all(v == -1.0 or v <= 10.0
               for ph in r_short.times.values() for row in ph for v in row)


def test_ttt_errors():
    with pytest.raises(ttt.TttModelError):
        ttt.calculate_ttt(STEEL_5140)  # нет TFs/TPs
    with pytest.raises(ttt.TttModelError):
        ttt.calculate_ttt(STEEL_5140, TFs=1000.0, TPs=900.0,
                          fractions=(0.0,))
    with pytest.raises(ttt.TttModelError):
        ttt.normalize_composition({"C": -1.0})


# ---------------------------------------------------------------------------
# CCT: аддитивность 55 кривых
# ---------------------------------------------------------------------------


@pytest.fixture(scope="module")
def cct_5140():
    veq_T, veq_F = _veq_5140()
    # Короткая сетка (100 K) и 4 табличных параметра — для скорости теста.
    return ttt.calculate_cct(
        STEEL_5140, TFs=1023.15, TPs=998.15, start_temp_K=1023.15,
        stop_temp_K=923.15, grain=8.0, fractions=(0.001, 0.999),
        veq_T=veq_T, veq_F=veq_F, TMs=608.3655,
        cooling_table=[0.1, 1.0, 100.0, 1000.0],
    )


def test_cct_structure_and_monotone_rate(cct_5140):
    r = cct_5140
    assert len(r.temperatures_K) == 100  # start - TMs = 414.6 -> 415? см. ниже
    assert r.temperatures_K[0] == pytest.approx(1022.15)
    assert r.temperatures_K[-1] == pytest.approx(923.15)
    assert len(r.curves) == 4
    rates = [c.cooling_rate_K_per_s for c in r.curves]
    assert all(a > b for a, b in zip(rates, rates[1:]))
    assert all(rate > 0.0 for rate in rates)
    # Феррит считается только для доли 0; для доли 1 — None.
    for c in r.curves:
        assert c.crossings["ferrite"][1] is None
    # На медленном охлаждении (1000) феррит/перлит/бейнит успевают.
    slow = r.curves[-1]
    assert slow.crossings["ferrite"][0] is not None
    assert slow.crossings["pearlite"][0] is not None
    assert slow.crossings["ferrite"][0].additivity >= 1.0
    assert 0.0 < slow.crossings["ferrite"][0].temperature_K < 1023.15
    assert slow.crossings["ferrite"][0].time_s > 0.0
    # Для каждой найденной точки время = (start-T)/rate.
    for c in r.curves:
        for ph, rows in c.crossings.items():
            for point in rows:
                if point is not None:
                    assert point.time_s == pytest.approx(
                        (r.start_temp_K - point.temperature_K)
                        / c.cooling_rate_K_per_s, rel=1e-9)


def test_full_cct_table_has_55_curves():
    # Только проверка константы: полный расчёт 55×200 K в тестах не нужен.
    table = ttt.load_model_constants()["cct"]["cooling_rate_table"]
    assert len(table) == 55
    assert table[9] == 1.0 and table[29] == 100.0
    assert table[39] == 1000.0 and table[54] == 1000000.0


# ---------------------------------------------------------------------------
# TTP M(C,N): конфиги + опубликованное JMA-ядро
# ---------------------------------------------------------------------------


def test_kwn_site_saturation_kernel():
    # X=1-exp(-(π/3) N0 Gr^3 t^3): при t из формулы получаем X.
    n0, gr = 2.0e17, 1.0e-10
    dt = ttt.kwn_time_to_fraction(0.5, n0, gr, avrami_n=3.0)
    x_back = 1.0 - math.exp(-(math.pi / 3.0) * n0 * (gr * dt) ** 3)
    assert x_back == pytest.approx(0.5, rel=1e-12)
    assert ttt.kwn_time_to_fraction(0.9, n0, gr) > dt
    with pytest.raises(ttt.TttModelError):
        ttt.kwn_time_to_fraction(1.0, n0, gr)


def test_pycalphad_adapter_artifact_if_present():
    path = RESULTS / "thermo_5140_pycalphad.json"
    if not path.is_file():
        pytest.skip("нет results/wave27_g/thermo_5140_pycalphad.json")
    thermo = json.loads(path.read_text(encoding="utf-8"))
    assert thermo["TFs"] == pytest.approx(1023.15)
    assert thermo["TPs"] == pytest.approx(998.15)
    assert len(thermo["rows"]) == 15
    assert thermo["phases"] == ["FCC_A1", "BCC_A2", "CEMENTITE"]
    # Верхняя точка — чистый FCC, ниже Ae3 появляется BCC.
    assert thermo["rows"][0]["fcc_fraction"] == pytest.approx(1.0, abs=1e-6)
    assert thermo["rows"][0]["bcc_fraction"] == pytest.approx(0.0, abs=1e-6)
    assert thermo["rows"][6]["bcc_fraction"] > 0.1
    assert thermo["veq_T"] == sorted(thermo["veq_T"])
    assert len(thermo["veq_T"]) == len(thermo["veq_F"]) == 15
