# -*- coding: utf-8 -*-
"""FE4N / pycalphad ``pdens>=100`` на ``databases/jmatpro/Fe.tdb`` (волна 28-Ж).

Проверяется:

* конвертер ``tools/hser_to_tdb.py`` воспроизводит модель ``FE4N`` из HSER
  верно — 24 записи (12 конечных членов + 12 взаимодействий, из них одно
  нулевое ``CR,MN:N;0`` корректно не пишется), стехиометрия ``4 1``,
  конституенты ``(CR,FE,MN,NI):(C,N,VA)``; ни один ненулевой параметр не
  потерян и ни один лишний конституент не добавлен;
* ``calculate()`` на ``FE4N`` при ``pdens=500`` даёт только конечные GM —
  сетка базы не содержит NaN, то есть дефект не в модели/конвертере;
* полный 27-фазный ``equilibrium`` возвращает ``GM=NaN`` и пустой список фаз
  при ``pdens>=100`` и конечный результат при ``pdens=60``; ``FE4N`` одна при
  ``pdens=500`` тоже даёт ``GM=NaN`` при конечной сетке — причина в
  минимизаторе pycalphad 0.11.2 (``hyperplane``/``lower_convex_hull``);
* обход ``app/thermogar_jmatpro_fe_equilibrium.jmatpro_fe_equilibrium_phases``
  явно исключает ``FE4N`` из рабочего набора (с пометкой), не трогая TDB, и
  равновесие без ``FE4N`` на ``pdens=500`` даёт конечный результат.

Запуск:

    $env:PYTHONHASHSEED = "0"
    .venv-windows/Scripts/python.exe -B -X utf8 -m pytest tools/test_jmatpro_fe4n.py -v
"""
from __future__ import annotations

import json
import math
import re
import sys
import warnings
from pathlib import Path

import numpy as np
import pytest

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))
if str(ROOT / "tools") not in sys.path:
    sys.path.insert(0, str(ROOT / "tools"))

import hser_to_tdb as conv  # noqa: E402
from thermogar_jmatpro_fe_equilibrium import (  # noqa: E402
    JMATPRO_FE_PYCALPHAD_EXCLUDED_PHASES,
    JMATPRO_FE_PYCALPHAD_EXCLUDED_REASONS,
    jmatpro_fe_equilibrium_phases,
)

HSER_DIR = conv.DEFAULT_HSER_DIR
MAP_PATH = conv.DEFAULT_MAP
TDB_PATH = ROOT / "databases" / "jmatpro" / "Fe.tdb"
MANIFEST_PATH = ROOT / "databases" / "jmatpro" / "_manifest.json"

HAVE_SOURCES = (HSER_DIR / "Fe.json").is_file() and MAP_PATH.is_file()

pytestmark = pytest.mark.skipif(
    not HAVE_SOURCES or not MANIFEST_PATH.is_file() or not TDB_PATH.is_file(),
    reason="JMatPro Reverse HSER extract or generated wave27-A TDB is not available",
)

WT_PERCENT = {
    "CR": 17.3, "NI": 13.1, "MO": 2.66, "MN": 1.74, "SI": 0.73, "C": 0.023,
    "FE": 100.0 - (17.3 + 13.1 + 2.66 + 1.74 + 0.73 + 0.023),
}


# ---------------------------------------------------------------------------
# Конвертер: модель FE4N совпадает с HSER
# ---------------------------------------------------------------------------

def _fe4n_hser() -> dict:
    src = json.loads((HSER_DIR / "Fe.json").read_text("utf-8"))
    return next(p for p in src["phases"] if p["name"] == "FE4N")


def _hser_key(fe4n: dict, q: dict) -> str:
    groups, order = conv.parameter_key(fe4n, q)
    return conv.key_text(groups, order)


def _emitted_fe4n_keys() -> set[str]:
    text, _ = conv.convert_system("Fe", HSER_DIR, MAP_PATH)
    keys = set()
    for line in text.splitlines():
        if line.startswith("PARAMETER ") and "(FE4N," in line:
            match = re.search(r"\(FE4N,([^)]*)\)", line)
            assert match is not None, line
            keys.add(match.group(1))
    return keys


def test_fe4n_model_matches_hser() -> None:
    fe4n = _fe4n_hser()
    assert [float(sl["stoich"]) for sl in fe4n["sublattices"]] == [4.0, 1.0]
    assert [
        [c["name"].rstrip("%").upper() for c in sl["constituents"]]
        for sl in fe4n["sublattices"]
    ] == [["CR", "FE", "MN", "NI"], ["C", "N", "VA"]]

    g_records = [q for q in fe4n["parameters"] if q["type"] == "G"]
    l_records = [q for q in fe4n["parameters"] if q["type"] == "L"]
    assert len(g_records) == 12
    assert len(l_records) == 12
    assert len(fe4n["parameters"]) == fe4n["header"]["records"] == 24

    emitted = _emitted_fe4n_keys()
    # Все 12 конечных членов — на месте, ни одного пропуска.
    for q in g_records:
        key = _hser_key(fe4n, q)
        coeffs = [float(x) for r in q["ranges"] for x in r["coeffs"]]
        assert any(c != 0.0 for c in coeffs), f"нулевой G-член {q['name']}"
        assert key in emitted, f"потерян конечный член {key}"

    # Из 12 взаимодействий одно нулевое (CR,MN:N;0) — оно корректно не пишется;
    # остальные 11 ненулевых — на месте.
    zero_l = []
    for q in l_records:
        key = _hser_key(fe4n, q)
        rows = q.get("coeffs") or []
        coeffs = [float(x) for row in rows for x in row]
        if all(c == 0.0 for c in coeffs):
            zero_l.append(key)
            assert key not in emitted, f"нулевое взаимодействие {key} записано"
        else:
            assert key in emitted, f"потеряно взаимодействие {key}"
    assert zero_l == ["CR,MN:N;0"]

    # Ни лишних конституентов, ни лишних параметров: 12 + 11 = 23 строки.
    assert len(emitted) == 23


def test_fe4n_exclusion_is_documented_and_only_fe4n() -> None:
    assert JMATPRO_FE_PYCALPHAD_EXCLUDED_PHASES == frozenset({"FE4N"})
    assert "FE4N" in JMATPRO_FE_PYCALPHAD_EXCLUDED_REASONS
    reason = JMATPRO_FE_PYCALPHAD_EXCLUDED_REASONS["FE4N"]
    assert "pycalphad" in reason
    assert ("остаётся в TDB" in reason) or ("не удаляется из базы" in reason)


def test_helper_excludes_fe4n_from_explicit_set() -> None:
    kept, excluded = jmatpro_fe_equilibrium_phases(
        None, [], candidate_phases=["FCC_A1", "FE4N", "BCC_A2"])
    assert kept == ["FCC_A1", "BCC_A2"]
    assert excluded == ["FE4N"]
    # Набор без FE4N не меняется.
    kept, excluded = jmatpro_fe_equilibrium_phases(
        None, [], candidate_phases=["FCC_A1", "BCC_A2", "CEMENTITE"])
    assert kept == ["FCC_A1", "BCC_A2", "CEMENTITE"]
    assert excluded == []


# ---------------------------------------------------------------------------
# Равновесие: воспроизведение NaN и работоспособный обход (медленно)
# ---------------------------------------------------------------------------

@pytest.fixture(scope="module")
def dbf():
    from pycalphad import Database
    return Database(str(TDB_PATH))


@pytest.fixture(scope="module")
def fe_mole_and_components(dbf):
    moles = {el: w / float(dbf.refstates[el]["mass"]) for el, w in WT_PERCENT.items()}
    total = sum(moles.values())
    mole = {el: n / total for el, n in sorted(moles.items())}
    components = sorted(WT_PERCENT) + ["VA"]
    return mole, components


@pytest.fixture(scope="module")
def active_phases(dbf, fe_mole_and_components):
    from pycalphad.core.utils import filter_phases, unpack_species
    _mole, components = fe_mole_and_components
    return sorted(filter_phases(dbf, unpack_species(dbf, components)))


def _conditions(fe_mole_and_components, temperature_k: float) -> dict:
    from pycalphad import variables as v
    mole, _components = fe_mole_and_components
    conditions = {v.N: 1.0, v.P: 101325.0, v.T: temperature_k}
    for el, x in mole.items():
        if el != "FE":
            conditions[v.X(el)] = x
    return conditions


def _run_equilibrium(dbf, fe_mole_and_components, phases, pdens, temperature_k):
    from pycalphad import equilibrium
    components = sorted(WT_PERCENT) + ["VA"]
    conditions = _conditions(fe_mole_and_components, temperature_k)
    with warnings.catch_warnings(record=True) as caught:
        warnings.simplefilter("always")
        result = equilibrium(dbf, components, list(phases), conditions,
                             calc_opts={"pdens": int(pdens)})
    gm = float(np.asarray(result.GM.values, dtype=float).ravel()[0])
    names = np.asarray(result.Phase.values, dtype=str).ravel()
    amounts = np.asarray(result.NP.values, dtype=float).ravel()
    present = {str(n): float(a) for n, a in zip(names, amounts)
               if n and np.isfinite(a) and float(a) > 1e-12}
    return gm, present, [str(w.message) for w in caught]


@pytest.mark.slow
def test_fe4n_calculate_grid_is_finite_at_pdens500(dbf, fe_mole_and_components):
    from pycalphad import calculate
    _mole, components = fe_mole_and_components
    with warnings.catch_warnings(record=True) as caught:
        warnings.simplefilter("always")
        calc = calculate(dbf, components, "FE4N", T=1373.15, P=101325.0,
                         N=1.0, pdens=500, output="GM")
    vals = np.asarray(calc.GM.values, dtype=float).ravel()
    assert vals.size > 0
    assert np.isfinite(vals).all(), \
        f"FE4N содержит {int((~np.isfinite(vals)).sum())} неконечных точек"


@pytest.mark.slow
def test_full_27_phase_equilibrium_nan_at_high_pdens(
    dbf, fe_mole_and_components, active_phases
):
    assert len(active_phases) == 27
    assert "FE4N" in active_phases

    gm_ok, present_ok, warn_ok = _run_equilibrium(
        dbf, fe_mole_and_components, active_phases, pdens=60, temperature_k=1373.15)
    assert math.isfinite(gm_ok)
    assert "FCC_A1" in present_ok

    gm_bad, present_bad, warn_bad = _run_equilibrium(
        dbf, fe_mole_and_components, active_phases, pdens=200, temperature_k=1373.15)
    assert not math.isfinite(gm_bad)  # NaN
    assert present_bad == {}


@pytest.mark.slow
def test_single_fe4n_nan_at_pdens500(dbf, fe_mole_and_components):
    """Минимальный пример: одна фаза FE4N при pdens=500 → GM=NaN, хотя сетка
    конечна (см. test_fe4n_calculate_grid_is_finite_at_pdens500)."""
    gm, present, warn = _run_equilibrium(
        dbf, fe_mole_and_components, ["FE4N"], pdens=500, temperature_k=1373.15)
    assert not math.isfinite(gm)  # NaN
    assert present == {}


@pytest.mark.slow
def test_workaround_without_fe4n_is_finite_at_pdens500(
    dbf, fe_mole_and_components, active_phases
):
    manifest = json.loads(MANIFEST_PATH.read_text("utf-8"))
    collision_names = {r["tdb"] for r in manifest["systems"]["Fe"]["phase_names"]
                       if r["collision"]}
    canonical = [p for p in active_phases if p not in collision_names]
    assert len(canonical) == 20
    assert "FE4N" in canonical

    # Обход: helper по полному активному набору убирает ровно FE4N.
    _mole, components = fe_mole_and_components
    kept, excluded = jmatpro_fe_equilibrium_phases(
        dbf, components, candidate_phases=None)
    assert excluded == ["FE4N"]
    assert "FE4N" not in kept
    assert len(kept) == len(active_phases) - 1

    # Рабочий набор без FE4N (19 канонических фаз) считает на pdens=500.
    no_fe4n = [p for p in canonical if p != "FE4N"]
    assert len(no_fe4n) == 19
    gm, present, warn = _run_equilibrium(
        dbf, fe_mole_and_components, no_fe4n, pdens=500, temperature_k=1373.15)
    assert math.isfinite(gm)
    assert "FCC_A1" in present
    assert present["FCC_A1"] > 0.99
