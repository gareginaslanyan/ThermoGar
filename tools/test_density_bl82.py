#!/usr/bin/env python3
"""Плотность гипотетических карбидов и нитридов `HCP_A3` (волна 26-А, `BL-82`).

Проверяется поведение, а не факт вызова:

* в файле поправок шесть записей ``kind: density_parameter`` на фазу ``HCP_A3``
  с источником, DOI и неопределённостью; все помечены ``estimate``, потому что
  плотность гексагональной фазы не измерена, а посчитана из параметра решётки
  соединения той же стехиометрии; седьмая запись ``HCP_A3`` — замена
  ``DP(HCP_A3,CR:N)`` по JMatPro 7 (волна 27, BL-86) — проверяется отдельно в
  ``tools/test_density_bl86.py``;
* плотность каждого члена равна арифметике ρ = Z·M/(N_A·V) по параметрам
  решётки источника — числа пересчитаны в тесте заново, а не списаны;
* у 316L при 400–600 °C до поправки плотности сплава нет (покрытие 99,397 %,
  дыра — ``HCP_A3``), после — покрытие 100 % и закреплённые числа;
* фаза получает статус «оценка эндмемберов модели», а предупреждение о поправке
  показывается один раз, а не на каждую из семи записей HCP_A3;
* механизм отвергает запись на несуществующую фазу и не то число подрешёток;
* с выключенными поправками поведение прежнее.

Запуск:
    <root>/.venv-windows/Scripts/python.exe -B -X utf8 -m pytest \
        tools/test_density_bl82.py -v
"""

from __future__ import annotations

import json
import math
import sys
from pathlib import Path
from typing import Any

import pytest
from pycalphad import Database, equilibrium, variables as v
from pycalphad.core.utils import filter_phases, unpack_species

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

import thermogar_database_repair as repair  # noqa: E402
from thermogar_physical import (  # noqa: E402
    OVERRIDES_OFF_BY_USER,
    PhysicalDensityDatabase,
    calculate_physical_properties,
    default_overrides_path,
    load_physical_overrides,
)
from thermogar_user_errors import UserValueError  # noqa: E402

PDB_PATH = ROOT / "databases/physical/original/physical_data_v103.pdb"
FE_TDB = ROOT / "databases/converted/fe/mc_fe_v2062_with_mobility.thermogar.tdb"

NA = 6.02214076e23
MOLAR_MASS = {
    "C": 12.011,
    "N": 14.007,
    "CR": 51.996,
    "FE": 55.845,
    "MO": 95.95,
    "NI": 58.693,
}

# 316L, вариант ASTM F138 — тот же состав, что у марок «Лилит»
# (tasks/lilith_16A/marki_16A.csv, строка W-4), мольные доли.
ALLOY = {
    "elements": ["C", "CR", "FE", "MO", "N", "NI"],
    "X": {
        "C": 0.0006991009416078069,
        "CR": 0.19378955480386265,
        "FE": 0.6546711207381514,
        "MO": 0.015314828000927457,
        "N": 0.001998263108838764,
        "NI": 0.13352713240661201,
    },
}

EXPECTED_DOI = {
    "hcp-fe2c-endmember": "10.1016/j.heliyon.2017.e00408",
    "hcp-fe2n-endmember": "10.1016/0925-8388(95)02097-7",
    "hcp-cr2c-endmember": "10.3390/ma17143498",
    "hcp-mo2n-endmember": "10.31857/S0002337X2011010X",
    "hcp-ni2c-endmember": "10.1103/PhysRevB.95.024113",
    "hcp-ni2n-endmember": "10.1088/2516-1075/aae7f4",
}


def _hex_volume(a: float, c: float) -> float:
    """Объём гексагональной ячейки, Å³."""

    return a * a * c * math.sqrt(3.0) / 2.0


def _density_kg_m3(volume_a3: float, formula_mass: float, z: float) -> float:
    """ρ = Z·M/(N_A·V) в кг/м³; объём ячейки — в Å³."""

    return 1000.0 * z * formula_mass / (NA * volume_a3 * 1e-24)


_MASTER: dict[str, Any] = {}


def _database() -> Any:
    if "fe" not in _MASTER:
        if not FE_TDB.is_file():
            pytest.skip(f"Нет базы: {FE_TDB}")
        database = Database(str(FE_TDB))
        repair.repair_database(database, database_label=FE_TDB.name)
        _MASTER["fe"] = database
    return _MASTER["fe"]


def _equilibrium(temperature_k: float) -> tuple[Any, list[str]]:
    """Одно равновесие 316L; от поправок плотности оно не зависит."""

    database = _database()
    components = list(ALLOY["elements"]) + ["VA"]
    phases = sorted(filter_phases(database, unpack_species(database, components)))
    phases, _removed = repair.drop_broken_order_disorder(
        database, components, phases
    )
    conditions: dict[Any, float] = {
        v.N: 1.0,
        v.P: 101325.0,
        v.T: float(temperature_k),
    }
    conditions.update(
        {
            v.X(element): value
            for element, value in ALLOY["X"].items()
            if element != "FE"
        }
    )
    # 26-А+25-В, BL-51: было ``pdens=50``. На такой грубой сетке у 316L при
    # 500–550 °C почти вырождены два набора фаз (CHI_A12 против SIGMA+BCC_B2),
    # и pycalphad выбирает его по порядку обхода множеств, который зависит от
    # PYTHONHASHSEED: при затравке 0 — CHI_A12 и 7827,753 кг/м³, при 2 —
    # SIGMA и 7828,418 кг/м³. Это не утечка между тестами (она не
    # воспроизводится при общей затравке 0), а недостаточная выборка сетки.
    # Штатный путь приложения (thermogar_verified_physical._default_backend)
    # считает с ``pdens=500``; здесь та же сетка — фазы и числа сходятся, от
    # затравки остаётся только шум в последних знаках (~2e-6 кг/м³).
    result = equilibrium(
        database, components, phases, conditions, calc_opts={"pdens": 500}
    )
    return result, list(ALLOY["elements"])


_AUTO = object()


def _physical(overrides: Any = _AUTO) -> PhysicalDensityDatabase:
    """С поправками по умолчанию; ``_physical(None)`` — строго по базе."""

    if overrides is _AUTO:
        return PhysicalDensityDatabase(PDB_PATH)
    return PhysicalDensityDatabase(PDB_PATH, overrides=overrides)


# --------------------------------------------------------------------------- #
# 1. Файл поправок: шесть оценок, у каждой источник
# --------------------------------------------------------------------------- #


def test_override_file_has_six_hcp_estimates_with_sources() -> None:
    """Шесть членов ``HCP_A3`` — ``density_parameter``, ``estimate``, с DOI."""

    overrides = load_physical_overrides(default_overrides_path())
    entries = [
        entry for entry in overrides.entries
        if entry.kind == "density_parameter" and entry.phase == "HCP_A3"
    ]
    # Волна 27 (BL-86) добавила седьмую запись HCP_A3 — замену существующей
    # DP(HCP_A3,CR:N) молярным объёмом JMatPro; шесть оценок 26-А остались.
    assert len(entries) == 7
    assert any(entry.identifier == "hcp-crn-jmatpro-molar-volume" for entry in entries)
    entries = [
        entry for entry in entries
        if entry.identifier != "hcp-crn-jmatpro-molar-volume"
    ]
    assert len(entries) == 6
    for entry in entries:
        assert entry.phase == "HCP_A3"
        assert entry.estimate is True, entry.identifier
        assert entry.is_filled, entry.identifier
        assert entry.constituents, entry.identifier
        document = json.loads(entry.source)
        source = document["источник"]
        assert source["doi"] == EXPECTED_DOI[entry.identifier]
        assert "неопределённость" in document
        assert document["структура"]
        assert "ρ = Z·M/(N_A·V)" in document["пересчёт"]
        # Оценка названа оценкой и для пользователя.
        assert "ОЦЕНКА" in entry.user_message
        assert "не измеренная плотность" in entry.user_message
    assert {entry.identifier for entry in entries} == set(EXPECTED_DOI)


def test_endmember_density_is_lattice_arithmetic() -> None:
    """Число каждого члена — арифметика по параметрам решётки источника."""

    pdb = _physical()
    parameters = {
        tuple(parameter.constituent_array): parameter
        for parameter in pdb.parameters_by_phase["HCP_A3"]
    }

    def value(constituents: tuple[tuple[str, ...], ...]) -> float:
        return pdb.parameter_value(parameters[constituents], 298.15)

    # Fe2C, гексагональная ячейка Jack-1: a0 = 2,834, c0 = 4,1673 Å, Z = 1.
    assert value((("FE",), ("C",))) == pytest.approx(
        _density_kg_m3(
            _hex_volume(2.834, 4.1673),
            2 * MOLAR_MASS["FE"] + MOLAR_MASS["C"],
            1.0,
        ),
        rel=1e-5,
    )
    # ζ-Fe2N, Pbcn: a = 4,4373, b = 5,5413, c = 4,8429 Å, Z = 4.
    assert value((("FE",), ("N",))) == pytest.approx(
        _density_kg_m3(
            4.4373 * 5.5413 * 4.8429,
            2 * MOLAR_MASS["FE"] + MOLAR_MASS["N"],
            4.0,
        ),
        rel=1e-5,
    )
    # Cr2C, P-3m1: a = 2,833, c = 4,259 Å, Z = 1.
    assert value((("CR",), ("C",))) == pytest.approx(
        _density_kg_m3(
            _hex_volume(2.833, 4.259),
            2 * MOLAR_MASS["CR"] + MOLAR_MASS["C"],
            1.0,
        ),
        rel=1e-5,
    )
    # γ-Mo2N, Fm-3m: a = 4,1714 Å, Z = 2 (4 Mo + 2 N).
    assert value((("MO",), ("N",))) == pytest.approx(
        _density_kg_m3(
            4.1714 ** 3,
            2 * MOLAR_MASS["MO"] + MOLAR_MASS["N"],
            2.0,
        ),
        rel=1e-5,
    )
    # Ni2C, Pbcn: a = 4,19, b = 5,51, c = 4,94 Å, Z = 4.
    assert value((("NI",), ("C",))) == pytest.approx(
        _density_kg_m3(
            4.19 * 5.51 * 4.94,
            2 * MOLAR_MASS["NI"] + MOLAR_MASS["C"],
            4.0,
        ),
        rel=1e-5,
    )
    # Ni2N, P4/mmm: a = 2,815, c = 3,665 Å, Z = 1.
    assert value((("NI",), ("N",))) == pytest.approx(
        _density_kg_m3(
            2.815 * 2.815 * 3.665,
            2 * MOLAR_MASS["NI"] + MOLAR_MASS["N"],
            1.0,
        ),
        rel=1e-5,
    )
    # Порядок величины: это карбиды и нитриды, а не титан.
    six = [
        (("FE",), ("C",)),
        (("FE",), ("N",)),
        (("CR",), ("C",)),
        (("MO",), ("N",)),
        (("NI",), ("C",)),
        (("NI",), ("N",)),
    ]
    assert all(6500.0 < value(c) < 9600.0 for c in six)


# --------------------------------------------------------------------------- #
# 2. 316L: дыра закрывается, числа закреплены
# --------------------------------------------------------------------------- #


def test_316l_hcp_a3_closes_by_estimates() -> None:
    """До поправки — отказ с названной дырой, после — 100 % и число."""

    equilibrium_result, elements = _equilibrium(673.15)
    before = calculate_physical_properties(
        _database(), equilibrium_result, elements, 673.15, _physical(None)
    )
    assert before.alloy_density_kg_m3 is None
    assert before.mole_coverage_pct == pytest.approx(99.397, abs=0.01)
    assert list(before.missing_table["Фаза"]) == ["HCP_A3"]

    after = calculate_physical_properties(
        _database(), equilibrium_result, elements, 673.15, _physical()
    )
    assert after.missing_table.empty
    assert after.mole_coverage_pct == pytest.approx(100.0, abs=1e-3)
    assert after.mass_coverage_pct == pytest.approx(100.0, abs=1e-3)
    # Волна 27 (BL-86): DP(HCP_A3,CR:N) переведён с плотности Mo2C на
    # CrN0,5 по JMatPro 7; было 7820,2 (pdens=50) / 7820,25 (pdens=500).
    assert after.alloy_density_kg_m3 == pytest.approx(7809.9, rel=5.0e-5)
    row = after.phase_table.set_index("Фаза").loc["HCP_A3"]
    assert row["Плотность фазы, кг/м³"] == pytest.approx(6638.2, rel=5.0e-5)
    assert row["Статус данных"] == "оценка эндмемберов модели"
    # Поправка названа один раз, а не на каждую из семи записей HCP_A3.
    notes = [
        note
        for note in after.warnings
        if "поправками проекта ThermoGar" in note and "HCP_A3" in note
    ]
    assert len(notes) == 1, after.warnings


@pytest.mark.parametrize(
    ("temperature_c", "expected_density"),
    [
        (400, 7809.9),
        (450, 7797.9),
        (500, 7814.4),
        (550, 7819.7),
        (600, 7805.8),
    ],
)
def test_316l_density_between_400_and_600_is_pinned(
    temperature_c: int, expected_density: float
) -> None:
    """316L, 400–600 °C на сошедшейся сетке ``pdens=500`` (как в приложении).

    Волна 26-А закрепляла числа на ``pdens=50`` (results/wave26_a/posle.txt):
    7820,2 / 7808,2 / 7819,6 / 7827,8 / 7814,6. Сетка 50 даёт два почти
    вырожденных равновесия, выбор между ними зависит от PYTHONHASHSEED (BL-51),
    поэтому закреплены числа сошедшейся сетки 500. Волна 27 (BL-86) заменила
    DP(HCP_A3,CR:N) плотностью Cr2N по JMatPro 7: было 7820,2 / 7808,2 /
    7824,6 / 7829,4 / 7814,6, стало 7809,9 / 7797,9 / 7814,4 / 7819,7 / 7805,8
    кг/м³ (results/bl86/posle_pdens500.txt).
    """

    temperature_k = temperature_c + 273.15
    equilibrium_result, elements = _equilibrium(temperature_k)
    after = calculate_physical_properties(
        _database(), equilibrium_result, elements, temperature_k, _physical()
    )
    assert after.alloy_density_kg_m3 == pytest.approx(
        expected_density, rel=5.0e-5
    )


def test_switch_off_keeps_the_refusal() -> None:
    """С выключенными поправками поведение прежнее — отказ, а не число."""

    equilibrium_result, elements = _equilibrium(673.15)
    off = PhysicalDensityDatabase(PDB_PATH, overrides=OVERRIDES_OFF_BY_USER)
    result = calculate_physical_properties(
        _database(), equilibrium_result, elements, 673.15, off
    )
    assert result.alloy_density_kg_m3 is None
    assert list(result.missing_table["Фаза"]) == ["HCP_A3"]
    assert off.suppressed_overrides
    assert any("HCP_A3" in note for note in result.warnings)


# --------------------------------------------------------------------------- #
# 3. Механизм: запись проверяется, а не применяется вслепую
# --------------------------------------------------------------------------- #


def _override_document_with(entry: dict[str, Any]) -> dict[str, Any]:
    document = json.loads(default_overrides_path().read_text(encoding="utf-8"))
    document["overrides"] = [entry]
    return document


def _write(tmp_path: Path, document: dict[str, Any]) -> Path:
    path = tmp_path / "overrides.json"
    path.write_text(json.dumps(document, ensure_ascii=False), encoding="utf-8")
    return path


def _entry(**changes: Any) -> dict[str, Any]:
    entry = {
        "id": "probe",
        "status": "filled",
        "kind": "density_parameter",
        "phase": "HCP_A3",
        "constituents": [["FE"], ["C"]],
        "order": 0,
        "name": "DP(HCP_A3,FE:C)",
        "expression": "7086.6",
        "estimate": True,
        "source": {"источник": {"doi": "10.0000/probe"}},
        "user_message": "проба",
    }
    entry.update(changes)
    return entry


def test_mechanism_rejects_a_phase_without_a_density_model(
    tmp_path: Path,
) -> None:
    document = _override_document_with(_entry(phase="SUPERPHASE_X"))
    with pytest.raises(UserValueError, match="SUPERPHASE_X"):
        _physical(_write(tmp_path, document))


def test_mechanism_rejects_a_wrong_number_of_sublattices(tmp_path: Path) -> None:
    document = _override_document_with(_entry(constituents=[["FE"]]))
    with pytest.raises(UserValueError, match="подрешёток"):
        _physical(_write(tmp_path, document))


def test_mechanism_serves_the_new_endmember(tmp_path: Path) -> None:
    """Дописанный член действительно виден модели, а не лежит рядом."""

    document = _override_document_with(_entry())
    pdb = _physical(_write(tmp_path, document))
    parameters = {
        tuple(parameter.constituent_array): parameter
        for parameter in pdb.parameters_by_phase["HCP_A3"]
    }
    assert (("FE",), ("C",)) in parameters
    assert pdb.parameter_value(parameters[(("FE",), ("C",))], 298.15) == (
        pytest.approx(7086.6, rel=1e-6)
    )
    assert pdb.estimated_phases == {"HCP_A3"}
