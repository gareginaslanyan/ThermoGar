# -*- coding: utf-8 -*-
"""Тесты волны 30-Ж: verified-слой на jm_* (после перевода дефолта на jm_ni).

Проверяются четыре починенных отказа, вскрытых волной 30-Е:

* «Одна температура» на `jm_ni` идёт через общий движок равновесия (не
  `DATABASE_KEY_REJECTED`);
* экраны «Свойств» на `jm_*`: плотность считается по общей базе плотностей
  элементов, упругость — через JMatPro E/ν/Vm и чистый VRH;
* ползучесть/ЭДУ на чистом Ni больше не падают «degrees of freedom»;
* отказ verified-слоя с `reason_code` показывает на экране причину.

Запуск из корня рабочего дерева::

    $env:PYTHONHASHSEED = '0'
    & 'D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe' -B -X utf8 -m pytest tools/test_wave30_zh.py -v
"""
from __future__ import annotations

import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

from pycalphad import Database, equilibrium, variables as v  # noqa: E402

import thermogar_jmatpro_inputs as ji  # noqa: E402
from thermogar_app_common import prepare_calculation  # noqa: E402

NI_TDB = ROOT / "databases" / "jmatpro" / "Ni.tdb"
PDB_PATH = ROOT / "databases" / "physical" / "original" / "physical_data_v103.pdb"

_MODEL_PHASES = (
    "FCC_A1", "BCC_A2", "HCP_A3", "GAMMA_PRIME", "M23C6", "CHI_A12", "CEMENTITE",
)


@pytest.fixture(scope="module")
def jm_ni_db():
    return Database(str(NI_TDB))


def _model_phases(db) -> tuple[str, ...]:
    return tuple(p for p in _MODEL_PHASES if p in db.phases)


# ---------------------------------------------------------------------------
# US3 — ползучесть/ЭДУ на чистом Ni (degrees of freedom)
# ---------------------------------------------------------------------------
def test_run_equilibrium_pure_nickel_no_dof_error(jm_ni_db):
    """Чистый Ni больше не даёт «Number of degrees of freedom is not zero»."""
    run = ji.run_equilibrium(
        {"NI": 100.0}, 1200.0, database=jm_ni_db, family="ni",
        phases=list(_model_phases(jm_ni_db)), pdens=150,
    )
    assert "FCC_A1" in run.phase_fractions
    assert run.phase_fractions["FCC_A1"] > 0.99


def test_equilibrium_inputs_pure_nickel_computes_sfe(jm_ni_db):
    """Входы моделей (ползучесть + ЭДУ) на чистом Ni считаются до конца."""
    inp = ji.equilibrium_inputs(
        {"NI": 100.0}, 1200.0, database=jm_ni_db, family="ni",
        phases=list(_model_phases(jm_ni_db)), pdens=150, compute_sfe=True,
    )
    assert inp.phase_fractions
    assert inp.sfe is not None
    assert inp.sfe.sfe_j_m2 > 0.0


# ---------------------------------------------------------------------------
# US1 — «Одна температура» на jm_ni через общий движок
# ---------------------------------------------------------------------------
def _direct_single(db, entered: dict) -> list[str]:
    components, conditions, _ox, _ow, phases = prepare_calculation(
        db, "jm_ni", entered, "wt", "NI", "metastable"
    )
    eq = equilibrium(
        db, components, phases,
        {**conditions, v.N: 1.0, v.P: 101325.0, v.T: 1200.0},
        calc_opts={"pdens": 500},
    )
    return [str(n) for n in eq.Phase.values.ravel() if str(n)]


def test_single_point_direct_engine_pure_nickel(jm_ni_db):
    names = _direct_single(jm_ni_db, {})
    assert "FCC_A1" in names


def test_single_point_direct_engine_alloy(jm_ni_db):
    names = _direct_single(jm_ni_db, {"AL": 15.0})
    assert names


# ---------------------------------------------------------------------------
# US2 — экраны «Свойств» на jm_*
# ---------------------------------------------------------------------------
def test_jm_ni_density_single_point_via_physical_database(jm_ni_db):
    """Плотность одной точки на jm_ni — конечное число (та же база, что скан)."""
    from thermogar_physical import PhysicalDensityDatabase, calculate_physical_properties

    physical_db = PhysicalDensityDatabase(PDB_PATH)
    components, conditions, _ox, _ow, phases = prepare_calculation(
        jm_ni_db, "jm_ni", {}, "wt", "NI", "metastable"
    )
    eq = equilibrium(
        jm_ni_db, components, phases,
        {**conditions, v.N: 1.0, v.P: 101325.0, v.T: 1200.0},
        calc_opts={"pdens": 500},
    )
    props = calculate_physical_properties(jm_ni_db, eq, components, 1200.0, physical_db)
    assert props.alloy_density_kg_m3 is not None
    # Плотность чистого Ni ~8.9 г/см³; широкий физический допуск.
    assert 5000.0 < props.alloy_density_kg_m3 < 12000.0
    assert props.mole_coverage_pct > 90.0


def test_jmatpro_elastic_vrh_from_e_and_nu():
    """VRH из JMatPro E/ν (изотропные K/G) воспроизводит однофазные E и ν."""
    from thermogar_properties import vrh_homogenization

    e_gpa, nu = 200.0, 0.31
    shear = e_gpa / (2.0 * (1.0 + nu))
    bulk = e_gpa / (3.0 * (1.0 - 2.0 * nu))
    _table, summary = vrh_homogenization(
        [{"phase": "FCC_A1", "volume_fraction": 1.0, "bulk_gpa": bulk, "shear_gpa": shear}]
    )
    assert summary["E_Hill_GPa"] == pytest.approx(e_gpa, rel=1e-9)
    assert summary["nu_Hill"] == pytest.approx(nu, rel=1e-6)
    assert summary["G_Hill_GPa"] == pytest.approx(shear, rel=1e-9)


def test_jmatpro_database_routes_all_jm_keys():
    """Все 11 jm_* баз распознаются как JMatPro (для jm-ветки экранов)."""
    from thermogar_app_texts import DATABASE_DEFINITIONS
    from thermogar_jmatpro_report import is_jmatpro_database

    jm_keys = [key for key in DATABASE_DEFINITIONS if key.startswith("jm_")]
    assert len(jm_keys) == 11
    for key in jm_keys:
        assert is_jmatpro_database(key) is True, key
    for key in ("ni", "al", "fe"):
        assert is_jmatpro_database(key) is False, key


# ---------------------------------------------------------------------------
# US4 — реальная причина вместо общего текста
# ---------------------------------------------------------------------------
def test_friendly_error_shows_verified_reason():
    """Ошибка verified-слоя с reason_code показывает причину, а не общий текст."""
    from thermogar_verified_loaders import ReasonCode, VerifiedLoaderError
    from thermogar_stage14 import _friendly_error_text

    error = VerifiedLoaderError(
        ReasonCode.DATABASE_KEY_REJECTED, "Generic equilibrium accepts only ni or al."
    )
    title, detail = _friendly_error_text(error, "равновесие")
    assert "Расчёт не выполнен" in title
    assert "не поддерживается" in detail
    assert "DATABASE_KEY_REJECTED" not in detail


def test_friendly_error_data_unavailable_reason():
    from thermogar_verified_loaders import ReasonCode, VerifiedLoaderError
    from thermogar_stage14 import _friendly_error_text

    error = VerifiedLoaderError(
        ReasonCode.DATA_UNAVAILABLE, "Canonical TDB and physical PDB must both be bound."
    )
    _title, detail = _friendly_error_text(error, "плотность")
    assert "нет требуемых данных" in detail
