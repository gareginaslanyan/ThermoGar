# -*- coding: utf-8 -*-
"""Тесты SFE/APB JMatPro 7 (волна 27-Е).

Запуск из корня рабочего дерева::

    $env:PYTHONHASHSEED = '0'
    & 'D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe' -B -X utf8 -m pytest tools/test_jmatpro_sfe.py -v

Тесты лёгкие: pycalphad не запускается.  Число для Ni3Al@1000K — расчёт
ThermoGar по dCalcAPBE с энергиями образования из TDB (сохранён в
examples.json и в apb.json); это НЕ выгрузка JMatPro GUI.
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

import thermogar_jmatpro_sfe as sfe  # noqa: E402
import jmatpro_wave27e_export as export  # noqa: E402

CONFIG_DIR = ROOT / "configs" / "jmatpro_sfe"
JMATPRO = Path(r"D:\JMatPro7")


def _sha(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


# ---------------------------------------------------------------------------
# конфигурация и источник
# ---------------------------------------------------------------------------
def test_configs_and_manifest_hashes():
    apb = sfe.load_apb_config()
    sfecfg = sfe.load_sfe_config()
    assert apb["schema"] == sfe.SCHEMA_APB
    assert sfecfg["schema"] == sfe.SCHEMA_SFE
    for doc in (apb, sfecfg):
        assert "JMatPro 7" in doc["attribution"]
        assert "Sente Software" in doc["attribution"]
        assert "attribution" in doc["attribution"]
        assert "allowed use" in doc["attribution"]
    manifest = json.loads((CONFIG_DIR / "_manifest.json").read_text("utf-8"))
    assert manifest["schema"] == sfe.SCHEMA_MANIFEST
    assert manifest["file_count"] == 2
    assert set(manifest["files"]) == {"apb.json", "sfe.json"}
    for name, row in manifest["files"].items():
        data = (CONFIG_DIR / name).read_bytes()
        assert row["bytes"] == len(data)
        assert row["sha256"] == hashlib.sha256(data).hexdigest()
    assert manifest["raw_sources"]["heist.exe"]["sha256"] == export.HEIST_SHA
    assert apb["source"]["exe"]["sha256"] == export.HEIST_SHA


def test_exporter_is_reproducible(tmp_path):
    raw = JMATPRO / "configs" / "tttconfig.def"
    if not raw.exists():
        pytest.skip("нет D:\\JMatPro7\\configs\\tttconfig.def")
    export.export_all(tmp_path, JMATPRO)
    for name in ("apb.json", "sfe.json", "_manifest.json"):
        assert (tmp_path / "jmatpro_sfe" / name).read_bytes() == (CONFIG_DIR / name).read_bytes()
    for name in ("coarsening.json", "_manifest.json"):
        assert (tmp_path / "jmatpro_coarsening" / name).read_bytes() == (
            ROOT / "configs" / "jmatpro_coarsening" / name).read_bytes()
    for name in ("fatigue.json", "_manifest.json"):
        assert (tmp_path / "jmatpro_fatigue" / name).read_bytes() == (
            ROOT / "configs" / "jmatpro_fatigue" / name).read_bytes()


def test_apb_constants_match_binary_pool():
    apb = sfe.load_apb_config()
    c = apb["constants"]
    assert c["p3_divisor"] == 1.075
    assert c["term3"] == 3.0
    assert c["w1_factor"] == 0.75
    assert c["w3_factor"] == 0.125
    assert c["w3_energy_factor"] == 4.0
    assert c["w2_energy_factor"] == 3.0
    assert c["numerator"] == 0.013806
    assert c["scale"] == 1000.0
    # тождества из пула double (0x47bd70..): не выдуманы, а произведения
    assert c["w1_denominator"] == pytest.approx(-24.0 * 8.3144, rel=1e-15)
    assert c["w2_denominator"] == pytest.approx(12.0 * 8.3144, rel=1e-15)
    assert c["geometry"] == pytest.approx(1.732 * 0.36 ** 2, rel=1e-15)
    pool = apb["raw_double_pool_in_rdata"]
    assert pool["0x47bd70"] == 8.3144
    assert pool["0x47bd78"] == 0.36
    assert pool["0x47bd80"] == 1.075
    assert pool["0x47bdb8"] == 0.013806
    assert apb["source"]["function"]["ghidra_va"] == "0x4250fe"
    assert apb["source"]["function"]["name"] == "dCalcAPBE"
    assert apb["source"]["evidence"].endswith("heist_dCalcAPBE.c")


def test_attribution_marks_pdf_vs_code():
    apb = sfe.load_apb_config()
    sfecfg = sfe.load_sfe_config()
    assert "dCalcAPBE" in apb["title_ru"]
    assert "PDF" in sfecfg["title_ru"]
    assert sfecfg["model"]["sigma_interface_j_m2"]["default"] == 0.0
    assert sfecfg["model"]["coefficient_default"] == 2.0
    assert sfecfg["constants"]["coefficient_default"] == 2.0
    assert "Olson" in " ".join(sfecfg["model"]["assumptions"])
    assert "Miodownik" in " ".join(sfecfg["model"]["assumptions"])
    assert "coefficient=2.0" in " ".join(sfecfg["model"]["calibration_28z"])
    assert "Ag 300 K" in " ".join(sfecfg["model"]["calibration_28z"])
    assert "не сверена" in " ".join(sfecfg["notes_ru"]).lower() or "нет" in " ".join(sfecfg["notes_ru"])


# ---------------------------------------------------------------------------
# APB: dCalcAPBE
# ---------------------------------------------------------------------------
def test_apb_solute_fraction_excludes_ni_co_fe():
    assert sfe.apb_solute_fraction(["NI", "AL"], [0.75, 0.25]) == 0.25
    assert sfe.apb_solute_fraction(["Ni", "Al", "Cr"], [0.7, 0.2, 0.1]) == pytest.approx(0.3)
    assert sfe.apb_solute_fraction(["CO", "FE", "TI"], [0.2, 0.3, 0.1]) == pytest.approx(0.1)
    with pytest.raises(sfe.SfeModelError):
        sfe.apb_solute_fraction(["NI"], [1.0])            # x == 0 -> exe exit
    with pytest.raises(sfe.SfeModelError):
        sfe.apb_solute_fraction(["AL"], [1.0])            # x == 1 -> exe exit
    with pytest.raises(sfe.SfeModelError):
        sfe.apb_solute_fraction(["NI", "AL"], [0.9, -0.1])
    with pytest.raises(sfe.SfeModelError):
        sfe.apb_solute_fraction(["NI", "AL"], [1.0])
    with pytest.raises(sfe.SfeModelError):
        sfe.apb_solute_fraction(["NI", "AL"], [1.0, 0.0])


def _independent_apb(elements, fractions, p3, p4):
    """Независимая запись той же алгебры по псевдокоду (не вызывает модуль)."""
    x = sum(f for n, f in zip(elements, fractions) if n.upper() not in ("NI", "CO", "FE"))
    one = 1.0 - x
    e1 = p3 / 1.075
    e2 = p4 - e1
    q = ((one * e2) / x + e1 * 3.0) / (one * x * -199.54559999999998)
    w1 = q * 0.75
    w2 = ((1.0 - x) * e2 - x * e1) / ((1.0 - x) * x * 99.77279999999999 * x)
    w3 = q * 0.125
    return ((((w3 * 4.0 + (w1 - w2 * 3.0)) * 0.013806) / 0.22446719999999998) / 1000.0)


def test_apb_weights_algebra_matches_literal_code():
    el, fr = ["NI", "AL", "CR"], [0.70, 0.25, 0.05]
    p3, p4 = -30000.0, -34000.0
    w = sfe.apb_weights(el, fr, p3, p4)
    x = 0.30
    e1, e2 = p3 / 1.075, p4 - p3 / 1.075
    q = (((1.0 - x) * e2) / x + e1 * 3.0) / ((1.0 - x) * x * -199.54559999999998)
    assert w[0] == pytest.approx(q * 0.75, rel=1e-15)
    assert w[2] == pytest.approx(q * 0.125, rel=1e-15)
    assert w[1] == pytest.approx(((1.0 - x) * e2 - x * e1)
                                 / ((1.0 - x) * x * 99.77279999999999 * x), rel=1e-15)
    assert w[2] / w[0] == pytest.approx(1.0 / 6.0, rel=1e-15)


def test_apb_111_literal_matches_independent_formula():
    el, fr = ["NI", "AL", "CR"], [0.70, 0.25, 0.05]
    got = sfe.apb_energy_111(el, fr, -30000.0, -34000.0)
    assert got == pytest.approx(_independent_apb(el, fr, -30000.0, -34000.0), rel=1e-14)


def test_apb_control_number_ni3al_1000k():
    # Энергии — из TDB Ni.tdb через pycalphad 0.11.2 при 1000 K (results/.../thermo_examples.json).
    got = sfe.apb_energy_111(["NI", "AL"], [0.75, 0.25],
                             -34123.27270496426, -36673.6684509798)
    assert got == pytest.approx(0.05890105116345474, rel=1e-12)
    w = sfe.apb_weights(["NI", "AL"], [0.75, 0.25],
                        -34123.27270496426, -36673.6684509798)
    assert w[0] == pytest.approx(2205.4308459407657, rel=1e-12)
    assert w[1] == pytest.approx(906.0217715336229, rel=1e-12)
    assert w[2] == pytest.approx(367.57180765679425, rel=1e-12)
    apb = sfe.load_apb_config()["example_1000K_from_TDB"]
    assert got == pytest.approx(apb["apb_111_j_m2"], rel=1e-12)
    assert apb["ordering_energy_gamma_prime_minus_gamma_j_mol"] == pytest.approx(
        apb["energy_gamma_prime_j_mol"] - apb["energy_gamma_j_mol"], rel=1e-12)


def test_apb_is_linear_in_energies():
    el, fr = ["NI", "AL"], [0.75, 0.25]
    base = sfe.apb_energy_111(el, fr, -10000.0, -12000.0)
    assert sfe.apb_energy_111(el, fr, -20000.0, -24000.0) == pytest.approx(2.0 * base, rel=1e-14)
    # добавка постоянной к обеим энергиям — не то же самое, что масштаб (p3/1.075)
    other = sfe.apb_energy_111(el, fr, -10000.0 + 1000.0, -12000.0 + 1000.0)
    assert other != pytest.approx(base, rel=1e-6)


def test_apb_w3_relation_and_different_composition():
    w1 = sfe.apb_weights(["NI", "AL"], [0.80, 0.20], -20000.0, -25000.0)
    assert w1[2] / w1[0] == pytest.approx(1.0 / 6.0, rel=1e-15)
    a = sfe.apb_energy_111(["NI", "AL"], [0.75, 0.25], -20000.0, -25000.0)
    b = sfe.apb_energy_111(["NI", "AL"], [0.80, 0.20], -20000.0, -25000.0)
    assert a != b


def test_apb_negative_energy_allowed_but_nonfinite_rejected():
    assert math.isfinite(sfe.apb_energy_111(["NI", "AL"], [0.75, 0.25], -1.0, -2.0))
    for bad in (float("nan"), float("inf"), -float("inf")):
        with pytest.raises(sfe.SfeModelError):
            sfe.apb_energy_111(["NI", "AL"], [0.75, 0.25], bad, -2.0)
        with pytest.raises(sfe.SfeModelError):
            sfe.apb_weights(["NI", "AL"], [0.75, 0.25], -1.0, bad)


# ---------------------------------------------------------------------------
# APB: уравнения CALPHAD-Ni-super 1–4
# ---------------------------------------------------------------------------
def test_paper_equation_2_first_neighbour():
    w1, a = 3000.0, 0.36
    got = sfe.apb_first_neighbour_j_m2(w1, a, 1, 1, 1)
    expected = w1 * a ** -2 * 1.0 / math.sqrt(3.0) * 1e18 / sfe.AVOGADRO
    assert got == pytest.approx(expected, rel=1e-15)
    # [001] по ур.2 равно нулю — в статье это и отмечено
    assert sfe.apb_first_neighbour_j_m2(w1, a, 0, 0, 1) == 0.0
    with pytest.raises(sfe.SfeModelError):
        sfe.apb_first_neighbour_j_m2(w1, a, 0, 0, 0)
    with pytest.raises(sfe.SfeModelError):
        sfe.apb_first_neighbour_j_m2(w1, 0.0, 1, 1, 1)


def test_paper_equation_3_and_4():
    w1, w2, w3, a = 3000.0, 1000.0, 500.0, 0.36
    e111 = sfe.apb_l12_111_j_m2(w1, w2, w3, a)
    exp111 = math.sqrt(3.0) / a ** 2 * (w1 - 3.0 * w2 + 4.0 * w3) * 1e18 / sfe.AVOGADRO
    assert e111 == pytest.approx(exp111, rel=1e-15)
    e001 = sfe.apb_l12_001_j_m2(w2, w3, a)
    exp001 = (-w2 + 4.0 * w3) / a ** 2 * 1e18 / sfe.AVOGADRO
    assert e001 == pytest.approx(exp001, rel=1e-15)
    # при W2=0, W3=0 ур.3 = sqrt(3)/a^2*W1/NA*1e18 > 0
    assert sfe.apb_l12_111_j_m2(3000.0, 0.0, 0.0, a) > 0
    # размерность: Дж/моль / (нм^2 * N_A) -> Дж/м^2
    assert sfe.apb_l12_111_j_m2(1.0, 0.0, 0.0, a) > 0


def test_paper_vs_code_prefactor_are_distinct():
    # dCalcAPBE: множитель 0.013806/0.2244672/1000; статья: sqrt(3)/a^2 * 1e18/NA.
    code_factor = 0.013806 / 0.2244672 / 1000.0
    paper_factor = math.sqrt(3.0) / 0.36 ** 2 * 1e18 / sfe.AVOGADRO
    assert code_factor == pytest.approx(6.150564536823197e-05, rel=1e-12)
    assert code_factor / paper_factor == pytest.approx(2.7713, rel=1e-3)
    assert code_factor != pytest.approx(paper_factor, rel=1e-2)


# ---------------------------------------------------------------------------
# SFE
# ---------------------------------------------------------------------------
def test_sfe_constants_and_example_consistency():
    cfg = sfe.load_sfe_config()
    assert cfg["constants"]["avogadro_per_mol"] == sfe.AVOGADRO
    assert cfg["constants"]["fcc_atoms_per_cell"] == 4.0
    ex = cfg["example_pure_ni_1000K"]
    assert ex["delta_g_hcp_minus_fcc_j_mol"] == pytest.approx(
        ex["g_hcp_j_mol"] - ex["g_fcc_j_mol"], rel=1e-14)
    assert ex["lattice_parameter_m"] == pytest.approx(
        sfe.fcc_lattice_parameter_m(ex["molar_volume_fcc_m3_mol"]), rel=1e-14)
    assert ex["molar_area_111_m2_per_mol"] == pytest.approx(
        sfe.molar_area_111_m2_per_mol(ex["molar_volume_fcc_m3_mol"]), rel=1e-14)


def test_sfe_control_number_pure_ni_1000k():
    # По умолчанию coefficient=2.0 (множитель 2 классической формы γ=2ρΔG+2σ).
    got = sfe.sfe_from_gibbs(-44814.72877641624, -40363.52877641624, 6.806965e-06)
    assert got == pytest.approx(0.2689968294714501, rel=1e-13)
    assert 265.0 < got * 1000.0 < 275.0           # мДж/м²
    # coefficient=1 даёт ровно половину (прежняя реконструкция 27-Е).
    half = sfe.sfe_from_gibbs(-44814.72877641624, -40363.52877641624, 6.806965e-06,
                              coefficient=1.0)
    assert half == pytest.approx(0.13449841473572505, rel=1e-13)
    a = sfe.fcc_lattice_parameter_m(6.806965e-06)
    assert a == pytest.approx(3.5624944970529857e-10, rel=1e-15)
    assert sfe.molar_area_111_m2_per_mol(6.806965e-06) == pytest.approx(
        33094.813858930065, rel=1e-12)


def test_sfe_coefficient_2_matches_literature_ag_cu():
    """28-З: coefficient=2.0 сверяет Ag и Cu с экспериментом (Cockayne et al. 1971).

    ΔG и Vm — из databases/jmatpro/Solder.tdb через pycalphad (results/wave28_z/
    sfe_comparison.json); числа эталонов — расчёт ThermoGar, а не подгонка.
    """
    # Ag 300 K: γ = 17.9 мДж/м² против 16.3±1.7 (DOI 10.1080/14786437108217419)
    ag = sfe.sfe_from_gibbs(-12765.145402915834, -12375.145402915827, 1.0269337215e-05)
    assert ag * 1000.0 == pytest.approx(17.917416736262002, rel=1e-13)
    assert 14.6 < ag * 1000.0 < 18.0            # в пределах ошибки эксперимента
    # Cu 300 K: γ = 38.8 мДж/м² против 41±9 (тот же источник)
    cu = sfe.sfe_from_gibbs(-9945.139085825453, -9285.139085825445, 7.092787877e-06)
    assert cu * 1000.0 == pytest.approx(38.8065486123817, rel=1e-13)
    assert 32.0 < cu * 1000.0 < 50.0            # в пределах ошибки эксперимента


def test_sfe_interfacial_term_adds_two_sigma():
    kw = dict(g_fcc_j_mol=-44814.72877641624, g_hcp_j_mol=-40363.52877641624,
              molar_volume_m3_mol=6.806965e-06)
    base = sfe.sfe_from_gibbs(**kw)
    with_sigma = sfe.sfe_from_gibbs(sigma_interface_j_m2=8.0e-3, **kw)   # σ=8 мДж/м²
    assert with_sigma == pytest.approx(base + 2.0 * 8.0e-3, rel=1e-15)
    # σ по умолчанию 0, вклад линейный
    assert sfe.sfe_from_gibbs(**kw) == pytest.approx(base, rel=1e-15)


def test_sfe_linearity_sign_and_coefficient():
    kw = dict(g_fcc_j_mol=-44814.72877641624, g_hcp_j_mol=-40363.52877641624,
              molar_volume_m3_mol=6.806965e-06)
    base = sfe.sfe_from_gibbs(coefficient=1.0, **kw)
    assert sfe.sfe_from_gibbs(g_fcc_j_mol=-44814.72877641624,
                              g_hcp_j_mol=-40363.52877641624 + 1000.0,
                              molar_volume_m3_mol=6.806965e-06) > base
    assert sfe.sfe_from_gibbs(-100.0, -100.0, 6.8e-6) == 0.0
    assert sfe.sfe_from_gibbs(-100.0, -90.0, 6.8e-6) > 0.0
    assert sfe.sfe_from_gibbs(-90.0, -100.0, 6.8e-6) < 0.0
    assert sfe.sfe_from_gibbs(coefficient=2.0, **kw) == pytest.approx(2.0 * base, rel=1e-15)
    assert sfe.sfe_from_gibbs(coefficient=0.5, **kw) == pytest.approx(0.5 * base, rel=1e-15)


def test_sfe_decreases_with_larger_molar_volume():
    a = sfe.sfe_from_gibbs(-1000.0, 1000.0, 6.8e-6)
    b = sfe.sfe_from_gibbs(-1000.0, 1000.0, 6.9e-6)
    assert b < a


def test_sfe_rejects_bad_inputs():
    with pytest.raises(sfe.SfeModelError):
        sfe.sfe_from_gibbs(0.0, 1.0, 0.0)
    with pytest.raises(sfe.SfeModelError):
        sfe.sfe_from_gibbs(0.0, 1.0, -1e-6)
    with pytest.raises(sfe.SfeModelError):
        sfe.sfe_from_gibbs(float("nan"), 1.0, 6.8e-6)
    with pytest.raises(sfe.SfeModelError):
        sfe.sfe_from_gibbs(0.0, 1.0, 6.8e-6, coefficient=float("inf"))
    with pytest.raises(sfe.SfeModelError):
        sfe.pure_gibbs_fcc_hcp("nonexistent.tdb", "Ni", -1.0)


def test_pure_element_helper_is_lazy():
    # вызов с заведомо плохой T падает ДО импорта pycalphad (ленивость)
    with pytest.raises(sfe.SfeModelError):
        sfe.pure_gibbs_fcc_hcp(ROOT / "databases" / "jmatpro" / "Ni.tdb", "Ni", 0.0)
    # пиклафад не должен быть импортирован модулем на уровне import
    assert "pycalphad" not in sfe.__dict__
