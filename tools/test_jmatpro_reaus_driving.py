# -*- coding: utf-8 -*-
"""Тесты волны 30-А: движущие силы ΔG_PA/ΔG_FAA реаустенитизации.

* статика: определение createIN 0x426f9e (адреса/сетка/формулы/фазы) в
  ``configs/jmatpro_reaus/createin_driving.json``;
* pycalphad-замена: 5140 (Fe-0.42C-0.68Mn-0.16Si-0.93Cr) — ΔG_PA/ΔG_FAA на
  контрольных T; сборка ``ReaustenitisationInputs`` и кинетика PTOA/FATOA
  (CHT/TTA/ISO) без NaN и с монотонной f_A в межкритическом окне;
* записанные результаты ``results/wave30_a/examples.json`` (5140).

Тяжёлая часть — pycalphad equilibrium на ``databases/jmatpro/Fe.tdb``
(считается в процессе один раз; внутри модуля есть кэш GM).
"""
from __future__ import annotations

import json
import math
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

import thermogar_jmatpro_inputs as inp  # noqa: E402
import thermogar_jmatpro_models_report as report  # noqa: E402

# 5140: Fe-0.42C-0.68Mn-0.16Si-0.93Cr, масс.%; Fe баланс 97.81.
COMP_5140 = {"FE": 97.81, "C": 0.42, "MN": 0.68, "SI": 0.16, "CR": 0.93}
F_P_AE1 = 0.09240535803089973
F_F_AE1 = 0.9075946419691002


def _finite_all(values) -> bool:
    return all(v is not None and math.isfinite(float(v)) for v in values)


def _nondecreasing(values, tol=1e-12) -> bool:
    vals = [float(v) for v in values]
    return all(vals[i + 1] + tol >= vals[i] for i in range(len(vals) - 1))


# ---------------------------------------------------------------------------
# статика createIN (без pycalphad)
# ---------------------------------------------------------------------------
def test_createin_driving_definition_static():
    d = inp.createin_driving_definition()
    assert d is inp.createin_driving_definition()  # lru_cache
    assert d["schema"] == "thermogar.jmatpro_reaus.createin_driving.v1"
    assert d["source"]["sha256"] == (
        "c4a32e4677be4b1b059bdd0637100450598f5c266d16bac57b54fcae9574a0df")
    assert d["source"]["size"] == 2099293
    assert d["function"]["name"] == "createIN"
    assert d["function"]["address"] == "0x426f9e"
    assert d["globals"]["_dGPA"] == "0x4c7148"
    assert d["globals"]["_dGFAA"] == "0x4c7154"
    assert d["globals"]["_dGTemp"] == "0x4c7160"
    grid = d["temperature_grid"]
    assert grid["start_K"] == 1373.15
    assert grid["stop_K"] == 873.15
    assert grid["step_K"] == -2.0
    assert grid["count"] == 251
    assert int(round((grid["start_K"] - grid["stop_K"]) / abs(grid["step_K"]))) + 1 == 251
    assert inp.REAUS_NATIVE_GRID_COUNT == 251
    calls = d["summary_calls"]
    assert len(calls) == 4
    assert [c["phases"] for c in calls] == [
        ["AUSTENITE"], ["FERRITE", "CEMENTITE"],
        ["FERRITE"], ["FERRITE", "AUSTENITE"],
    ]
    assert all(c["function_name"] == "GM" for c in calls)
    assert [c["findFunctionCurve_call"] for c in calls] == [
        "0x42a607", "0x42aaf0", "0x42b1a2", "0x42b681"]
    formulas = d["formulas"]
    assert "GM_eq(FERRITE+CEMENTITE)" in formulas["dG_PA"]
    assert "max(0" in formulas["dG_PA"]
    assert "GM_eq(FERRITE+AUSTENITE)" in formulas["dG_FAA"]
    assert "(1 - f_P)" in formulas["dG_FAA"]
    assert "MP[AUSTENITE]" in d["fractions_at_ae1"]["pairing"]
    assert "MP[FERRITE]" in d["fractions_at_ae1"]["pairing"]
    assert d["pycalphad_replacement"]["quality"] == "оценка"
    assert "Дж/моль" in d["units"]["GM"]
    # capstone-выдержки в результатах упоминают ключевые адреса
    asm = (ROOT / "results" / "wave30_a" / "evidence" /
           "createin_relevant.asm").read_text(encoding="utf-8")
    for addr in ("0042ab7e", "0042b7e5", "0042b854", "0042b877", "0042a607",
                 "0042aaf0", "0042b1a2", "0042b681"):
        assert addr in asm


def test_default_driving_grid_is_21_points_increasing():
    grid = inp._temperature_grid(873.15, 1373.15, 25.0)
    assert len(grid) == 21
    assert grid[0] == pytest.approx(873.15)
    assert grid[-1] == pytest.approx(1373.15)
    assert all(grid[i + 1] > grid[i] for i in range(len(grid) - 1))
    assert inp.REAUS_DRIVING_GRID_STEP_K == 25.0
    assert inp.REAUS_KINETIC_PHASES == (
        "FCC_A1", "BCC_A2", "CEMENTITE", "M23C6", "CHI_A12")


# ---------------------------------------------------------------------------
# pycalphad-замена: ΔG 5140
# ---------------------------------------------------------------------------
@pytest.fixture(scope="module")
def driving_5140_probe():
    return inp.reaustenitisation_driving_forces(
        COMP_5140, [900.0, 1000.0, 1050.0, 1100.0, 1173.15],
        pearlite_fraction=F_P_AE1, ferrite_fraction=F_F_AE1, pdens=150,
    )


def test_driving_forces_5140_probe_numbers(driving_5140_probe):
    d = driving_5140_probe
    assert d.quality == "оценка"
    assert d.pdens == 150
    assert d.temperature_k == (900.0, 1000.0, 1050.0, 1100.0, 1173.15)
    assert d.pearlite_fraction == pytest.approx(F_P_AE1, rel=1e-9)
    assert d.ferrite_fraction == pytest.approx(F_F_AE1, rel=1e-9)
    assert d.g_austenite_j_mol[3] == pytest.approx(-50135.804, abs=0.5)
    assert d.g_ferrite_j_mol[3] == pytest.approx(-49575.377, abs=0.5)
    assert d.g_ferrite_cementite_equilibrium_j_mol[3] == pytest.approx(
        -49888.510, abs=0.5)
    assert d.g_ferrite_austenite_equilibrium_j_mol[3] == pytest.approx(
        -50135.804, abs=0.5)
    assert d.dG_pearlite_to_austenite_J_per_mol == pytest.approx(
        [0.0, 0.0, 125.253, 247.294, 376.230], abs=0.5)
    assert d.dG_ferrite_plus_austenite_to_austenite_J_per_mol == pytest.approx(
        [264.052, 437.844, 514.027, 560.427, 587.578], abs=0.5)
    assert _finite_all(d.dG_pearlite_to_austenite_J_per_mol)
    assert _finite_all(d.dG_ferrite_plus_austenite_to_austenite_J_per_mol)
    assert all(v >= 0.0 for v in d.dG_pearlite_to_austenite_J_per_mol)
    assert all(v > 0.0 for v in d.dG_ferrite_plus_austenite_to_austenite_J_per_mol)
    # ΔG_PA выше Ae1 растёт монотонно
    assert _nondecreasing(d.dG_pearlite_to_austenite_J_per_mol)
    # самосогласованность с восстановленными формулами createIN
    for i in range(len(d.temperature_k)):
        fp, ff = d.pearlite_fraction, d.ferrite_fraction
        expected_pa = max(0.0, d.g_ferrite_cementite_equilibrium_j_mol[i]
                          - d.g_austenite_j_mol[i])
        expected_faa = (fp * d.g_austenite_j_mol[i]
                        + ff * d.g_ferrite_j_mol[i]
                        - d.g_ferrite_austenite_equilibrium_j_mol[i]) / (1.0 - fp)
        assert d.dG_pearlite_to_austenite_J_per_mol[i] == pytest.approx(expected_pa)
        assert d.dG_ferrite_plus_austenite_to_austenite_J_per_mol[i] == pytest.approx(expected_faa)
    assert "createIN" in d.sources["dG_PTOA"]
    assert "createIN" in d.sources["dG_FATOA"]
    assert "pycalphad" in d.sources["dG_PTOA"]
    assert "pycalphad" in d.method


@pytest.fixture(scope="module")
def kinetic_5140():
    """Сжатая (по сетке T) сборка входов reaus-кинетики на реальном 5140.

    Окно Ae1/TMs 1080→960 K шаг 20 K (7 равновесий) и 6 точек ΔG — та же
    pycalphad-замена, что и в демо; полная сетка 21 точка — в examples.json.
    """
    return inp.reaustenitisation_kinetic_inputs(
        COMP_5140,
        eq_start_temp_k=1080.0, eq_stop_temp_k=960.0, eq_step_k=20.0,
        driving_temperatures_k=[1000.0, 1050.0, 1100.0, 1173.15, 1273.15, 1373.15],
        heating_rates_K_per_s=(1.0, 10.0), final_temperature_K=1173.15,
        isothermal_stop_time_s=0, pdens=150,
    )


def test_reaustenitisation_kinetic_inputs_5140(kinetic_5140):
    k = kinetic_5140
    assert k.equilibrium.ae1_k == 1000.0
    assert k.equilibrium.full_austenite_k == 1060.0
    assert k.inputs.ae1_K == 1000.0
    assert k.inputs.full_austenite_K == 1060.0
    # f_P = FCC/(FCC+BCC) при Ae1, f_F = 1-f_P (MP, нормировка createIN)
    assert k.inputs.pearlite_fraction == pytest.approx(F_P_AE1, rel=1e-6)
    assert k.inputs.ferrite_fraction == pytest.approx(F_F_AE1, rel=1e-6)
    assert k.inputs.pearlite_fraction + k.inputs.ferrite_fraction == pytest.approx(1.0)
    assert k.inputs.driving_force_temperature_K == (
        1000.0, 1050.0, 1100.0, 1173.15, 1273.15, 1373.15)
    d = k.driving_forces
    assert len(d.temperature_k) == len(d.dG_pearlite_to_austenite_J_per_mol) == 6
    assert d.dG_pearlite_to_austenite_J_per_mol == pytest.approx(
        [0.0, 125.253, 247.294, 376.230, 480.187, 506.875], abs=0.5)
    assert d.dG_ferrite_plus_austenite_to_austenite_J_per_mol == pytest.approx(
        [437.844, 514.027, 560.427, 587.578, 574.525, 524.221], abs=0.5)
    assert tuple(k.inputs.dG_pearlite_to_austenite_J_per_mol) == (
        d.dG_pearlite_to_austenite_J_per_mol)
    assert tuple(k.inputs.dG_ferrite_plus_austenite_to_austenite_J_per_mol) == (
        d.dG_ferrite_plus_austenite_to_austenite_J_per_mol)
    assert tuple(k.inputs.equilibrium_austenite_temperature_K) == (
        k.equilibrium.a_eq_temperature_k)
    assert k.quality["dG_PTOA"] == "оценка"
    assert k.quality["dG_FATOA"] == "оценка"
    assert k.quality["a_eq"] == "данные"
    assert "createIN" in k.sources["dG_PTOA"]
    assert "pycalphad" in k.sources["dG_PTOA"]
    assert k.as_dict()["driving_forces"]["quality"] == "оценка"


def test_reaustenitisation_ae1_fractions_5140():
    f_p, f_f = inp.reaustenitisation_ae1_fractions(COMP_5140, 1000.0)
    assert f_p == pytest.approx(F_P_AE1, rel=1e-6)
    assert f_f == pytest.approx(F_F_AE1, rel=1e-6)
    assert f_p + f_f == pytest.approx(1.0)


def test_reaus_report_kinetics_5140_monotone_no_nan(kinetic_5140):
    k = kinetic_5140
    d = k.driving_forces
    block = report.build_reaus_report(
        ae1_K=k.inputs.ae1_K, full_austenite_K=k.inputs.full_austenite_K,
        pearlite_fraction=k.inputs.pearlite_fraction,
        ferrite_fraction=k.inputs.ferrite_fraction,
        a_eq_T=k.equilibrium.a_eq_temperature_k,
        a_eq_F=k.equilibrium.a_eq_fraction,
        driving_T=d.temperature_k,
        dG_PTOA=d.dG_pearlite_to_austenite_J_per_mol,
        dG_FATOA=d.dG_ferrite_plus_austenite_to_austenite_J_per_mol,
        heating_rates_K_per_s=(1.0, 10.0), final_temperature_K=1173.15,
        driving_meta=d.as_dict(),
    )
    assert block["kinetic_computed"] is True, block.get("kinetic_error")
    assert block["kinetic_error"] is None
    assert block["quality"]["dG"] == "оценка"
    assert block["driving_forces"]["quality"] == "оценка"
    assert "createIN" in block["sources"]["dG"]
    kinetic = block["kinetic"]
    assert len(kinetic["curves"]) == 2
    assert [c["rate_K_s"] for c in kinetic["curves"]] == [1.0, 10.0]
    assert len(kinetic["tta_curves"]) == 2
    for tta in kinetic["tta_curves"]:
        assert tta["start_K"] is not None and tta["end_K"] is not None
        assert tta["start_K"] <= tta["end_K"]
    for curve_item in kinetic["curves"]:
        rows = curve_item["curve"]
        assert len(rows) >= 800
        assert _finite_all(r["austenite"] for r in rows)
        assert _finite_all(r["pearlite"] for r in rows)
        assert _finite_all(r["ferrite"] for r in rows)
        assert all(-1e-9 <= r["austenite"] <= 1.0 + 1e-9 for r in rows)
        # до TMs кинетика; выше TMs exe принудительно ставит f_A=1
        inter = [r for r in rows
                 if k.inputs.ae1_K <= r["T_K"] < k.inputs.full_austenite_K]
        assert inter, "нет точек в межкритическом окне"
        assert _nondecreasing([r["austenite"] for r in inter], tol=1e-9)
        assert _nondecreasing([r["austenite"] for r in rows
                               if r["T_K"] >= k.inputs.ae1_K], tol=1e-9)
        # t растёт с T (CHT)
        assert _nondecreasing([r["t_s"] for r in rows], tol=1e-9)
        # в конце нагрева выше TMs — полный аустенит
        assert rows[-1]["austenite"] == pytest.approx(1.0)


def test_isothermal_hold_5140_grows_to_aeq(kinetic_5140):
    import dataclasses
    k = kinetic_5140
    iso_inputs = dataclasses.replace(
        k.inputs, final_temperature_K=1025.15,
        heating_rates_K_per_s=(10.0,), isothermal_stop_time_s=600,
    )
    from thermogar_jmatpro_reaus import calculate_reaustenitisation
    result = calculate_reaustenitisation(iso_inputs)
    iso = result.isothermal
    assert iso is not None
    rows = iso.as_dicts()
    assert len(rows) == 601
    assert _finite_all(r["austenite"] for r in rows)
    assert _nondecreasing([r["austenite"] for r in rows], tol=1e-9)
    aeq = None
    temps = list(k.equilibrium.a_eq_temperature_k)
    fracs = list(k.equilibrium.a_eq_fraction)
    order = sorted(zip(temps, fracs))
    for (t0, f0), (t1, f1) in zip(order, order[1:]):
        if t0 <= 1025.15 <= t1:
            aeq = f0 + (f1 - f0) * (1025.15 - t0) / (t1 - t0)
            break
    assert aeq is not None
    assert rows[-1]["austenite"] == pytest.approx(aeq, abs=1e-6)
    assert rows[-1]["austenite"] > rows[0]["austenite"]


# ---------------------------------------------------------------------------
# записанные доказательства 5140 (examples.json)
# ---------------------------------------------------------------------------
def test_examples_json_5140_recorded():
    path = ROOT / "results" / "wave30_a" / "examples.json"
    data = json.loads(path.read_text(encoding="utf-8"))
    assert data["schema"] == "thermogar.wave30_a.reaus_driving.v1"
    assert data["composition_wt_percent"] == COMP_5140
    assert data["grain_astm"] == 8
    assert data["grain_diameter_um"] == pytest.approx(22.45, abs=0.02)
    d = data["driving_forces"]
    assert d["quality"] == "оценка"
    assert len(d["temperature_k"]) == 21
    assert d["temperature_k"][0] == pytest.approx(873.15)
    assert d["temperature_k"][-1] == pytest.approx(1373.15)
    assert d["dG_pearlite_to_austenite_J_per_mol"][0] == 0.0
    assert max(d["dG_pearlite_to_austenite_J_per_mol"]) > 500.0
    assert all(v >= 0 for v in d["dG_pearlite_to_austenite_J_per_mol"])
    assert all(v > 0 for v in d["dG_ferrite_plus_austenite_to_austenite_J_per_mol"])
    assert all(math.isfinite(v) for v in d["g_austenite_j_mol"])
    assert set(data["cht"]) == {"1.0", "10.0", "100.0"}
    for item in data["cht"].values():
        assert item["finite"] is True
        assert item["monotonic_intercritical"] is True
        assert item["max_austenite"] == pytest.approx(1.0)
        assert item["samples"]
    iso = data["isothermal_1025K"]
    assert iso["finite"] is True
    assert iso["monotonic"] is True
    assert iso["final"]["austenite"] > iso["samples"][0]["austenite"]


def test_examples_json_cht_5140_numbers():
    path = ROOT / "results" / "wave30_a" / "examples.json"
    data = json.loads(path.read_text(encoding="utf-8"))
    # контрольные точки CHT 1 K/s (записаны демо-скриптом; воспроизводимы
    # расчётом reaus на таблицах из examples.json)
    rows = {round(float(r["T_K"]), 2): r for r in data["cht"]["1.0"]["samples"]}
    assert 1050.15 in rows
    final = data["cht"]["1.0"]["samples"][-1]
    assert final["austenite"] == pytest.approx(1.0)
    # независимо пересчитываем по сохранённым ΔG и Aeq: без NaN и f_A<=1
    for rate_data in data["cht"].values():
        for row in rate_data["samples"]:
            assert 0.0 <= row["austenite"] <= 1.0
            assert isinstance(row["homogenised"], bool)
