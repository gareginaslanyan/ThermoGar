#!/usr/bin/env python3
"""Покрытие плотности из литературы (волна 25-В, `BL-50`). Состояние: ждёт сверки.

Решением мастера 11.12.2026 поправка по азоту **снята с ветки** до сверки
таблицы 3 статьи по PDF: число 5,12 см³/моль сессия видела в поисковой выдаче,
а не в тексте статьи. Значение и запись целиком лежат готовыми в
`results/wave25_v/popravka_n_gotovaya.json`; вернуть — одна вставка в файл
поправок, после неё проверки этого файла снова станут зелёными без правок
(кроме одной строки в `tools/test_physical_overrides_toggle.py`, см. отчёт).

Что проверяется сейчас:

* механизм `adds_new_function` работает: запись без функции в базе заводит её,
  величина входит в правило смеси и называется пользователю как поправка
  проекта, а не как данные базы (проверка идёт на временном файле поправок,
  собранном из готовой записи);
* **с этой записью** 316L закрывается: покрытие 100 %, ρ = 7925,31 кг/м³, и
  плотности фаз с моделью не меняются ни на бит;
* **без неё** поведение прежнее: плотности азота нет, `BCC_DISL` выпадает,
  плотность 316L не выводится;
* у 18Ni300 дыра осталась (эндмемберы `LAVES_PHASE` `NI:MO`, `SI:MO`);
* у 316L при 400 °C вторая дыра — `HCP_A3` с углеродом и азотом.

Запуск:
    <root>/.venv-windows/Scripts/python.exe -B -X utf8 -m pytest \
        tools/test_density_bl50.py -v
"""

from __future__ import annotations

import json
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
    PhysicalDensityDatabase,
    calculate_physical_properties,
    default_overrides_path,
)

PDB_PATH = ROOT / "databases/physical/original/physical_data_v103.pdb"
FE_TDB = ROOT / "databases/converted/fe/mc_fe_v2062_with_mobility.thermogar.tdb"
READY = ROOT / "results/wave25_v/popravka_n_gotovaya.json"

NITROGEN_DENSITY = 2735.7
CR_OVERRIDE_PREFIX = "Плотность хрома посчитана по поправке проекта ThermoGar"

# Составы — те же, что у марок «Лилит» (`tasks/lilith_16A/marki_16A.csv`),
# мольные доли, баланс — FE.
ALLOYS: dict[str, dict[str, Any]] = {
    "316L": {
        "elements": ["C", "CR", "FE", "MO", "N", "NI"],
        "X": {"C": 0.0006991009416078069, "CR": 0.19378955480386265,
              "FE": 0.6546711207381514, "MO": 0.015314828000927457,
              "N": 0.001998263108838764, "NI": 0.13352713240661201},
    },
    "18Ni300": {
        "elements": ["AL", "C", "CO", "FE", "MN", "MO", "NI", "SI", "TI"],
        "X": {"AL": 0.0021365435823375097, "C": 0.0007199427891761388,
              "CO": 0.08803793637650825, "FE": 0.6882791651415885,
              "MN": 0.0005246661594764159, "MO": 0.02974035265724042,
              "NI": 0.1817068560756253, "SI": 0.0010263168762440925,
              "TI": 0.007828220341803319},
    },
}

_MASTER: dict[str, Any] = {}


def _database() -> Any:
    if "fe" not in _MASTER:
        if not FE_TDB.is_file():
            pytest.skip(f"Нет базы: {FE_TDB}")
        database = Database(str(FE_TDB))
        repair.repair_database(database, database_label=FE_TDB.name)
        _MASTER["fe"] = database
    return _MASTER["fe"]


def _equilibrium(marka: str, temperature_k: float) -> tuple[Any, list[str]]:
    """Одно равновесие на марку и температуру; от поправок оно не зависит."""

    database = _database()
    spec = ALLOYS[marka]
    components = list(spec["elements"]) + ["VA"]
    phases = sorted(filter_phases(database, unpack_species(database, components)))
    phases, _removed = repair.drop_broken_order_disorder(
        database, components, phases)
    conditions: dict[Any, float] = {
        v.N: 1.0, v.P: 101325.0, v.T: float(temperature_k)}
    conditions.update({
        v.X(element): value
        for element, value in spec["X"].items()
        if element != "FE"
    })
    result = equilibrium(
        database, components, phases, conditions, calc_opts={"pdens": 50})
    return result, list(spec["elements"])


@pytest.fixture(scope="module")
def ready_entry() -> dict[str, Any]:
    """Готовая запись поправки, которую вернут после сверки PDF."""

    if not READY.is_file():
        pytest.skip(f"Нет готовой записи: {READY}")
    entry = json.loads(READY.read_text(encoding="utf-8"))
    assert entry["id"] == "n-solid-solution"
    return entry


@pytest.fixture(scope="module")
def ready_overrides(tmp_path_factory, ready_entry: dict[str, Any]) -> Path:
    """Файл поправок с возвращённой записью: штатный файл + одна запись."""

    document = json.loads(default_overrides_path().read_text(encoding="utf-8"))
    assert "n-solid-solution" not in [item["id"] for item in document["overrides"]], (
        "поправка по азоту уже в файле — тест надо переписать под новое состояние")
    document["overrides"].append(ready_entry)
    path = tmp_path_factory.mktemp("wave25v") / "overrides_with_nitrogen.json"
    path.write_text(json.dumps(document, ensure_ascii=False, indent=1), "utf-8")
    return path


def _physical(overrides: Any = None) -> PhysicalDensityDatabase:
    if overrides is None:
        return PhysicalDensityDatabase(PDB_PATH)
    return PhysicalDensityDatabase(PDB_PATH, overrides=overrides)


# --------------------------------------------------------------------------- #
# 1. Механизм и готовая запись
# --------------------------------------------------------------------------- #


def test_ready_correction_declares_itself_as_project_correction(ready_overrides) -> None:
    """Запись заводит функцию, которой в базе нет, и называет себя поправкой."""

    corrected = _physical(ready_overrides)
    names = [entry.name for entry in corrected.applied_overrides]
    assert names == ["DTCRBCC", "D0BCC_N"], names
    entry = corrected.applied_overrides[1]
    assert entry.identifier == "n-solid-solution"
    assert entry.adds_new_function is True
    # Число из источника: M(N)/V̄(N) = 14,0067 / 5,12.
    assert corrected.function_value("D0BCC_N", 298.15) == pytest.approx(
        NITROGEN_DENSITY, rel=1.0e-6)
    assert corrected.element_density("N", 298.15) == pytest.approx(
        NITROGEN_DENSITY, rel=1.0e-6)
    # Величина не зависит от температуры: источник её не даёт.
    assert corrected.element_density("N", 1073.15) == pytest.approx(
        NITROGEN_DENSITY, rel=1.0e-6)
    note = corrected.element_density_note("N", 298.15)
    assert note is not None and "поправке проекта ThermoGar" in note
    assert entry.user_message in corrected.override_notes


def test_ready_entry_names_the_source(ready_entry: dict[str, Any]) -> None:
    """У готовой записи есть DOI, таблица и пересчёт — без них число не наше."""

    assert ready_entry["source"]["оценка"]["doi"] == (
        "10.1080/14786435.2015.1115906")
    assert "таблица 3" in ready_entry["source"]["оценка"]["что взято"]
    assert "5,12" in ready_entry["source"]["оценка"]["что взято"]
    assert "2735,7" in ready_entry["source"]["пересчёт"]
    assert ready_entry["adds_new_function"] is True


def test_without_the_correction_nitrogen_still_has_no_density() -> None:
    """В ветке сейчас поправки нет: поведение прежнее, это и есть состояние выпуска."""

    plain = PhysicalDensityDatabase(PDB_PATH, overrides=None)
    current = PhysicalDensityDatabase(PDB_PATH)
    assert "D0BCC_N" not in plain.functions
    assert "D0BCC_N" not in current.functions
    assert plain.element_density("N", 298.15) is None
    assert current.element_density("N", 298.15) is None
    assert [entry.name for entry in current.applied_overrides] == ["DTCRBCC"]
    assert current.override_notes and current.override_notes[0].startswith(
        CR_OVERRIDE_PREFIX)


# --------------------------------------------------------------------------- #
# 2. 316L: что даёт возвращённая поправка
# --------------------------------------------------------------------------- #


def test_316l_with_the_correction_is_covered_and_pinned(ready_overrides) -> None:
    """С записью — покрытие 100 % и закреплённое число; без неё — отказ."""

    equilibrium_result, elements = _equilibrium("316L", 298.15)
    database = _database()

    current = calculate_physical_properties(
        database, equilibrium_result, elements, 298.15, _physical())
    assert current.alloy_density_kg_m3 is None, (
        "без поправки по азоту плотности 316L быть не должно")
    assert current.mole_coverage_pct == pytest.approx(99.427, abs=0.01)
    assert list(current.missing_table["Фаза"]) == ["BCC_DISL"]
    assert any("нет плотности элемента N" in note for note in current.warnings)

    corrected = calculate_physical_properties(
        database, equilibrium_result, elements, 298.15, _physical(ready_overrides))
    assert corrected.mole_coverage_pct == pytest.approx(100.0, abs=0.01)
    assert corrected.mass_coverage_pct == pytest.approx(100.0, abs=0.01)
    assert corrected.missing_table.empty
    assert corrected.alloy_density_kg_m3 is not None
    # Закреплённое число полного пути (полный набор фаз базы, pdens 50);
    # results/wave25_v/densities.json, точка 298,15 K, состояние «после».
    assert corrected.alloy_density_kg_m3 == pytest.approx(7925.31, rel=5.0e-5)
    assert "правилу смеси" in corrected.quality_label
    row = corrected.phase_table.set_index("Фаза").loc["BCC_DISL"]
    assert row["Статус данных"] == "оценка по правилу смеси"
    assert row["Плотность фазы, кг/м³"] > 0.0


def test_phase_densities_with_models_do_not_change(ready_overrides) -> None:
    """У фаз, у которых модель была, плотность не сдвигается ни на бит."""

    equilibrium_result, elements = _equilibrium("316L", 298.15)
    database = _database()
    before = calculate_physical_properties(
        database, equilibrium_result, elements, 298.15, _physical())
    after = calculate_physical_properties(
        database, equilibrium_result, elements, 298.15, _physical(ready_overrides))
    old = before.phase_table.set_index("Фаза")["Плотность фазы, кг/м³"]
    new = after.phase_table.set_index("Фаза")["Плотность фазы, кг/м³"]
    compared = 0
    for phase in old.index:
        if phase not in new.index:
            continue
        if old[phase] != old[phase] or new[phase] != new[phase]:  # NaN
            continue
        assert new[phase] == old[phase], phase
        compared += 1
    assert compared >= 4


# --------------------------------------------------------------------------- #
# 3. Дыры, которые остаются
# --------------------------------------------------------------------------- #


def test_18ni300_hole_is_not_faked() -> None:
    """Фаза Лавеса не покрыта: литературного значения эндмемберов нет.

    Тест сторожит честность: если кто-то закроет `NI:MO` и `SI:MO` без
    источника, плотность появится и тест упадёт — тогда решение должно быть
    записано в `tasks/REGISTER.md` и `results/wave25_v/istochniki.md`.
    """

    equilibrium_result, elements = _equilibrium("18Ni300", 298.15)
    result = calculate_physical_properties(
        _database(), equilibrium_result, elements, 298.15, _physical())
    assert result.alloy_density_kg_m3 is None
    assert result.mole_coverage_pct == pytest.approx(95.743, abs=0.01)
    assert result.mass_coverage_pct == pytest.approx(94.900, abs=0.01)
    assert list(result.missing_table["Фаза"]) == ["LAVES_PHASE"]
    diagnostics = result.phase_table.set_index("Фаза").loc["LAVES_PHASE", "Диагностика"]
    assert "NI:MO" in diagnostics and "SI:MO" in diagnostics


def test_316l_second_hole_is_hcp_a3_with_interstitials() -> None:
    """При 400 °C у 316L не хватает не азота, а `HCP_A3` с C и N.

    Дыра найдена инвентарём 25-В, в `BL-50` её не было: у `HCP_A3` прямая
    модель, но эндмемберы `CR:C`, `FE:C`, `FE:N`, `MO:N`, `NI:C`, `NI:N` в
    базе не покрыты (98,79 %), и фаза выпадает целиком. Плотность азота эту
    дыру не закрывает: здесь модель фазы, а не правило смеси. Тест закрепляет
    отказ с названной причиной.
    """

    equilibrium_result, elements = _equilibrium("316L", 673.15)
    result = calculate_physical_properties(
        _database(), equilibrium_result, elements, 673.15, _physical())
    assert result.alloy_density_kg_m3 is None
    assert result.mole_coverage_pct == pytest.approx(99.397, abs=0.01)
    assert list(result.missing_table["Фаза"]) == ["HCP_A3"]
    diagnostics = result.phase_table.set_index("Фаза").loc["HCP_A3", "Диагностика"]
    assert "FE:N" in diagnostics and "NI:C" in diagnostics
