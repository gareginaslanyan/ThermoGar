# -*- coding: utf-8 -*-
"""Тесты слоя «входы моделей от равновесия» (волна 28-Г).

Запуск из корня рабочего дерева::

    $env:PYTHONHASHSEED = '0'
    & 'D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe' -B -X utf8 -m pytest tools/test_jmatpro_inputs.py -v

Тяжёлая часть — равновесие pycalphad 316L на ``databases/jmatpro/Fe.tdb``
(считается один раз в module-scope фикстуре и переиспользуется).  Числа
сверяются с 27-Б (E/G/ν и доли фаз 316L@900 °C) и 27-Д (σ_y dHTSol), то есть
это репродукция уже принятых волн, а не новые подогнанные значения.  SFE и
ΔG — [В]-модель 27-Е и помечены ``quality == "оценка"``.
"""
from __future__ import annotations

import math
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))
if str(ROOT / "tools") not in sys.path:
    sys.path.insert(0, str(ROOT / "tools"))

import thermogar_jmatpro_inputs as inp  # noqa: E402

# 316L (27-Б/27-А): Fe баланс, Cr 17.3, Ni 13.1, Mo 2.66, Mn 1.74, Si 0.73, C 0.023.
COMP_316L = {
    "FE": 64.447, "CR": 17.3, "NI": 13.1, "MO": 2.66,
    "MN": 1.74, "SI": 0.73, "C": 0.023,
}


@pytest.fixture(scope="module")
def database():
    return inp.jmatpro_database(family="fe")


@pytest.fixture(scope="module")
def inputs_900(database):
    return inp.equilibrium_inputs(COMP_316L, 1173.15, database=database, family="fe")


@pytest.fixture(scope="module")
def inputs_1100(database):
    return inp.equilibrium_inputs(COMP_316L, 1373.15, database=database, family="fe")


@pytest.fixture(scope="module")
def sfe_table(database, inputs_900):
    return inp.sfe_delta_g_table(
        COMP_316L, [1073.15, 1173.15, 1273.15], database=database,
        molar_volume_m3_mol=inputs_900.sfe.molar_volume_m3_mol,
    )


# ---------------------------------------------------------------------------
# модуль и соглашения
# ---------------------------------------------------------------------------
def test_module_metadata():
    assert inp.QUALITY_DATA == "данные"
    assert inp.QUALITY_ESTIMATE == "оценка"
    assert "JMatPro 7" in inp.ATTRIBUTION
    assert "allowed use" in inp.ATTRIBUTION
    assert set(inp.FAMILY_TDB) >= {"fe", "ni", "al", "co", "mg", "ti", "zr",
                                   "solder", "ci", "gs", "ss"}
    assert (inp.JMATPRO_DB_DIR / "Fe.tdb").is_file()


def test_mass_to_mole_and_balance():
    class FakeDb:
        refstates = {
            "FE": {"mass": 55.845}, "CR": {"mass": 51.9961},
            "NI": {"mass": 58.6934}, "C": {"mass": 12.0107},
        }
    mole = inp.mass_to_mole({"FE": 50.0, "NI": 50.0}, FakeDb())
    assert mole == {"FE": pytest.approx(0.51244, abs=1e-4),
                    "NI": pytest.approx(0.48756, abs=1e-4)}
    assert sum(mole.values()) == pytest.approx(1.0)
    assert inp.balance_element(mole) == "FE"
    assert inp.balance_element({"AL": 0.9, "CU": 0.1}) == "AL"


def test_substitutional_composition_drops_interstitials():
    sub = inp.substitutional_composition(COMP_316L)
    assert "C" not in sub
    assert "FE" in sub and "CR" in sub and "NI" in sub
    assert sum(sub.values()) == pytest.approx(100.0 - 0.023)


def test_invalid_temperature_rejected():
    with pytest.raises(inp.InputsModelError):
        inp.run_equilibrium(COMP_316L, 0.0, family="fe")


# ---------------------------------------------------------------------------
# доли фаз (равновесие)
# ---------------------------------------------------------------------------
def test_phase_fractions_316l_900(inputs_900):
    fractions = inputs_900.phase_fractions
    assert sum(fractions.values()) == pytest.approx(1.0, abs=1e-6)
    # 27-Б: FCC_A1 0.979769 + CHI_A12 0.018869 + M23C6 0.001362
    assert fractions["FCC_A1"] == pytest.approx(0.97977, abs=2e-4)
    assert fractions["CHI_A12"] == pytest.approx(0.01887, abs=2e-4)
    assert fractions["M23C6"] == pytest.approx(0.00136, abs=5e-4)
    assert inputs_900.matrix_phase == "FCC_A1"
    assert inputs_900.quality["phase_fractions"] == inp.QUALITY_DATA


def test_phase_fractions_316l_1100_single_austenite(inputs_1100):
    fractions = inputs_1100.phase_fractions
    assert fractions["FCC_A1"] == pytest.approx(1.0, abs=1e-3)
    assert inputs_1100.matrix_phase == "FCC_A1"


# ---------------------------------------------------------------------------
# E / G / ν (27-Б)
# ---------------------------------------------------------------------------
def test_moduli_316l_900_reproduce_27b(inputs_900):
    # 27-Б: FCC_A1 900 °C E=127.6408 ГПа, ν=0.337429, G=47.7187 ГПа
    assert inputs_900.youngs_modulus_gpa == pytest.approx(127.6408, abs=0.01)
    assert inputs_900.poissons_ratio == pytest.approx(0.337429, abs=1e-4)
    assert inputs_900.shear_modulus_gpa == pytest.approx(47.7187, abs=0.01)
    assert inputs_900.bulk_modulus_gpa is None  # CDB: B только для LIQUID


def test_moduli_decrease_with_temperature(inputs_900, inputs_1100):
    assert inputs_900.youngs_modulus_gpa > inputs_1100.youngs_modulus_gpa > 0.0
    assert inputs_900.shear_modulus_gpa > inputs_1100.shear_modulus_gpa > 0.0
    assert 0.0 < inputs_1100.poissons_ratio < 0.5
    assert 100.0 < inputs_1100.youngs_modulus_gpa < 200.0  # аустенит


# ---------------------------------------------------------------------------
# σ_y (27-Д) и σp (27-В)
# ---------------------------------------------------------------------------
def test_sigma_y_reproduce_27d_values(inputs_900, inputs_1100):
    # 27-Д: dHTSol 316L 900 °C σ_y=90.1793 МПа; 1100 °C 92.0040 МПа
    # (небольшой рост с T — от изменения состава FCC и F_S, как в 27-Д).
    assert inputs_900.sigma_y_mpa == pytest.approx(90.1793, abs=0.05)
    assert inputs_900.sigma_y_mpa > 0.0
    assert inputs_1100.sigma_y_mpa == pytest.approx(92.0040, abs=0.05)
    assert inputs_900.quality["sigma_y"] == inp.QUALITY_DATA


def test_sigma_p_zero_lower_estimate(inputs_900):
    # без YS выделений σp=0 (нижняя оценка) — помечено «оценка»
    assert inputs_900.sigma_p_mpa == 0.0
    assert inputs_900.quality["sigma_p"] == inp.QUALITY_ESTIMATE
    assert "оценка" in inputs_900.sources["sigma_p"]


# ---------------------------------------------------------------------------
# SFE и ΔG(T) (27-Е, [В])
# ---------------------------------------------------------------------------
def test_sfe_is_estimate_and_reasonable(inputs_900):
    sfe = inputs_900.sfe
    assert sfe is not None
    assert sfe.quality == inp.QUALITY_ESTIMATE
    assert sfe.sfe_j_m2 > 0.0
    assert 1e-3 < sfe.sfe_j_m2 < 0.5  # порядок мДж/м²..сотни мДж/м²
    assert sfe.delta_g_j_mol > 0.0  # FCC стабильнее HCP → ΔG>0
    assert math.isfinite(sfe.g_fcc_j_mol) and math.isfinite(sfe.g_hcp_j_mol)


def test_sfe_delta_g_table_estimate_and_positive(sfe_table):
    assert len(sfe_table) == 3
    for row in sfe_table:
        assert row.quality == inp.QUALITY_ESTIMATE
        assert row.delta_g_j_mol > 0.0
        assert row.sfe_j_m2 > 0.0
        assert math.isfinite(row.g_fcc_j_mol)
    # разумность: ΔG одного порядка на соседних T
    deltas = [row.delta_g_j_mol for row in sfe_table]
    assert max(deltas) < 5.0 * min(deltas)


def test_quality_marking_consistency(inputs_900):
    q = inputs_900.quality
    assert q["youngs_modulus"] == inp.QUALITY_DATA
    assert q["shear_modulus"] == inp.QUALITY_DATA
    assert q["sfe"] == inp.QUALITY_ESTIMATE
    assert q["sfe_delta_g"] == inp.QUALITY_ESTIMATE
    assert q["sigma_p"] == inp.QUALITY_ESTIMATE


# ---------------------------------------------------------------------------
# реаустенитизация (27-З): равновесные входы
# ---------------------------------------------------------------------------
def test_reaus_validation_without_pycalphad():
    with pytest.raises(inp.InputsModelError):
        inp.reaustenitisation_equilibrium_inputs(
            COMP_316L, family="fe", start_temp_k=700.0, stop_temp_k=1200.0)


def test_reaus_equilibrium_scan_316l(database):
    # 316L аустенитный: FCC≈1 в интервале, Ae1 (появление феррита) не найден.
    result = inp.reaustenitisation_equilibrium_inputs(
        COMP_316L, database=database, family="fe",
        start_temp_k=1400.0, stop_temp_k=1200.0, step_k=100.0,
    )
    assert result.full_austenite_k is not None
    assert result.ae1_k is None  # FCC не исчезает в интервале (аустенит)
    assert len(result.a_eq_temperature_k) == len(result.a_eq_fraction) >= 2
    assert result.quality["a_eq"] == inp.QUALITY_DATA
    assert result.quality["ae1"] == inp.QUALITY_ESTIMATE
    assert all(0.0 <= f <= 1.0 for f in result.a_eq_fraction)
