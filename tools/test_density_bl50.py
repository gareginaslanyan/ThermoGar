#!/usr/bin/env python3
"""Покрытие плотности из литературы (волна 25-В, `BL-50`).

Проверяется поведение, а не факт вызова:

* азот заведён проектной поправкой `n-solid-solution` (`D0BCC_N`), которой в
  физической базе нет вовсе: 2735,7 кг/м³ из парциального молярного объёма
  азота в феррите 5,12 см³/моль. Значение сверено по PDF 11.12.2026 —
  Akhlaghi et al., Philosophical Magazine 95 (2015), с. 4155 (подпись таблицы 3);
  первоисточник — Ferguson, Jack, Heat Treatment '81 (1983), с. 158;
* до поправки у 316L плотность сплава не выводилась: `BCC_DISL` (0,573 мол.%)
  выпадала целиком из-за 0,019 доли азота в межузельной подрешётке; после —
  покрытие 100 % и закреплённое число;
* плотности фаз, у которых модель была и до, и после, не меняются ни на бит;
* у 18Ni300 `LAVES_PHASE` достроена **оценкой** (решение владельца 11.12.2026):
  покрытие 100 %, статус фазы — «оценка эндмемберов модели»; с выключенными
  поправками плотности нет. Волна 27 (BL-85) заменила запись базы `FE:MO`
  молярным объёмом JMatPro 7 (8231,96 кг/м³ при 25 °C), волна 28-Д (BL-85) —
  и остальные девять конечных членов `LAVES_PHASE` по M_V JMatPro 7: плотность
  сплава при 25 °C стала **8240,10 кг/м³**;
* у 316L при 400 °C остаётся вторая дыра — `HCP_A3` с углеродом и азотом
  (`BL-82`).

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
    load_physical_overrides,
)

PDB_PATH = ROOT / "databases/physical/original/physical_data_v103.pdb"
FE_TDB = ROOT / "databases/converted/fe/mc_fe_v2062_with_mobility.thermogar.tdb"

NITROGEN_DENSITY = 2735.7

# Записи, которые волна 25-В добавила в файл поправок; «до волны» — файл без них.
# Волна 28-Д (BL-85) заменила оба члена NI:MO/SI:MO JMatPro-записями; их тоже
# снимаем, иначе «до волны 25-В» NI:MO и SI:MO остались бы покрыты.
WAVE_RECORDS = {
    "n-solid-solution",
    "laves-nimo-endmember",
    "laves-simo-endmember",
    "laves-nimo-jmatpro-molar-volume",
    "laves-simo-jmatpro-molar-volume",
}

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
def before_overrides(tmp_path_factory) -> Path:
    """Файл поправок «до волны»: штатный файл без записей волны 25-В (и их
    JMatPro-замен 28-Д для NI:MO/SI:MO).

    Убираются и азот, и оба конечных члена `LAVES_PHASE`: «до волны» — это
    состояние `main`, где была только хромовая поправка.
    """

    document = json.loads(default_overrides_path().read_text(encoding="utf-8"))
    document["overrides"] = [
        item for item in document["overrides"]
        if item.get("id") not in WAVE_RECORDS
    ]
    path = tmp_path_factory.mktemp("wave25v") / "overrides_before.json"
    path.write_text(json.dumps(document, ensure_ascii=False, indent=1), "utf-8")
    return path


def _physical(overrides: Any = None) -> PhysicalDensityDatabase:
    if overrides is None:
        return PhysicalDensityDatabase(PDB_PATH)
    return PhysicalDensityDatabase(PDB_PATH, overrides=overrides)


# --------------------------------------------------------------------------- #
# 1. Величина и её источник
# --------------------------------------------------------------------------- #


def test_nitrogen_density_is_a_project_correction() -> None:
    """Азот заведён как наша поправка, а не как «данные базы»."""

    corrected = _physical()
    names = [entry.name for entry in corrected.applied_overrides]
    assert names[:2] == ["DTCRBCC", "D0BCC_N"], names
    assert [entry.identifier for entry in corrected.applied_overrides][:2] == [
        "cr-thermal-expansion", "n-solid-solution"]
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
    # Пользователю сказано, что это поправка проекта, и назван источник.
    note = corrected.element_density_note("N", 298.15)
    assert note is not None and "поправке проекта ThermoGar" in note
    assert entry.user_message in corrected.override_notes
    assert "с. 4155" in entry.user_message
    assert "5,12" in entry.user_message
    assert "1983" in entry.user_message


def test_override_file_names_the_source() -> None:
    """У записи есть DOI, страница и первоисточник — без них число не наше."""

    overrides = load_physical_overrides(default_overrides_path())
    entry = next(item for item in overrides.entries
                 if item.identifier == "n-solid-solution")
    assert entry.is_filled
    document = json.loads(default_overrides_path().read_text(encoding="utf-8"))
    raw = next(item for item in document["overrides"]
               if item["id"] == "n-solid-solution")
    source = raw["source"]
    assert source["оценка"]["doi"] == "10.1080/14786435.2015.1115906"
    assert "4155" in source["оценка"]["страница"]
    assert "5.12 cm3/mol" in source["оценка"]["что взято"]
    assert "не ячейка таблицы" in source["оценка"]["что взято"]
    assert "Ferguson" in source["первоисточник"] and "1983" in source["первоисточник"]
    assert "с. 4155" in source["проверка"]
    assert "2735,7" in source["пересчёт"]
    assert raw["adds_new_function"] is True


def test_plain_database_still_has_no_nitrogen() -> None:
    """Без поправок плотности азота нет ни в каком виде — база его не знает."""

    plain = PhysicalDensityDatabase(PDB_PATH, overrides=None)
    assert "D0BCC_N" not in plain.functions
    assert plain.element_density("N", 298.15) is None
    assert plain.applied_overrides == ()
    assert not plain.override_notes


# --------------------------------------------------------------------------- #
# 2. 316L: плотность появляется
# --------------------------------------------------------------------------- #


def test_316l_density_appears_and_is_pinned(before_overrides: Path) -> None:
    """До волны — отказ с причиной, после — число; покрытие 100 %."""

    equilibrium_result, elements = _equilibrium("316L", 298.15)
    database = _database()

    before = calculate_physical_properties(
        database, equilibrium_result, elements, 298.15, _physical(before_overrides))
    assert before.alloy_density_kg_m3 is None, (
        "до волны у 316L плотности быть не должно")
    assert before.mole_coverage_pct == pytest.approx(99.427, abs=0.01)
    assert list(before.missing_table["Фаза"]) == ["BCC_DISL"]
    assert any("нет плотности элемента N" in note for note in before.warnings)

    after = calculate_physical_properties(
        database, equilibrium_result, elements, 298.15, _physical())
    assert after.mole_coverage_pct == pytest.approx(100.0, abs=0.01)
    assert after.mass_coverage_pct == pytest.approx(100.0, abs=0.01)
    assert after.missing_table.empty
    assert after.alloy_density_kg_m3 is not None
    # Закреплённое число полного пути (полный набор фаз базы, pdens 50);
    # results/wave25_v/densities.json, точка 298,15 K, состояние «после».
    assert after.alloy_density_kg_m3 == pytest.approx(7925.31, rel=5.0e-5)
    assert "правилу смеси" in after.quality_label
    row = after.phase_table.set_index("Фаза").loc["BCC_DISL"]
    assert row["Статус данных"] == "оценка по правилу смеси"
    assert row["Плотность фазы, кг/м³"] > 0.0


def test_phase_densities_with_models_do_not_change(before_overrides: Path) -> None:
    """У фаз, у которых модель была, плотность не сдвигается ни на бит."""

    equilibrium_result, elements = _equilibrium("316L", 298.15)
    database = _database()
    before = calculate_physical_properties(
        database, equilibrium_result, elements, 298.15, _physical(before_overrides))
    after = calculate_physical_properties(
        database, equilibrium_result, elements, 298.15, _physical())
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


def test_18ni300_is_covered_by_an_estimated_endmember(before_overrides: Path) -> None:
    """Фаза Лавеса достроена оценкой: покрытие 100 %, число закреплено.

    До волны `LAVES_PHASE` выпадала целиком (эндмемберы `NI:MO` и `SI:MO` в
    базе не покрыты), покрытие 95,743 мол.% / 94,900 масс.%. Решением владельца
    11.12.2026 конечные члены достроены формулой самой базы как **оценка**:
    статус фазы обязан говорить «оценка эндмемберов модели», а не «прямая
    модель», и в предупреждениях это названо.
    """

    equilibrium_result, elements = _equilibrium("18Ni300", 298.15)
    database = _database()

    before = calculate_physical_properties(
        database, equilibrium_result, elements, 298.15, _physical(before_overrides))
    assert before.alloy_density_kg_m3 is None, (
        "без поправок у 18Ni300 плотности быть не должно")
    assert before.mole_coverage_pct == pytest.approx(95.743, abs=0.01)
    assert before.mass_coverage_pct == pytest.approx(94.900, abs=0.01)
    assert list(before.missing_table["Фаза"]) == ["LAVES_PHASE"]

    after = calculate_physical_properties(
        database, equilibrium_result, elements, 298.15, _physical())
    assert after.mole_coverage_pct == pytest.approx(100.0, abs=0.01)
    assert after.mass_coverage_pct == pytest.approx(100.0, abs=0.01)
    assert after.missing_table.empty
    # 25-В: 8213,57; волна 27 (BL-85, FE:MO по JMatPro 7): 8231,96;
    # волна 28-Д (BL-85, остальные девять LAVES-эндмемберов по JMatPro 7): 8240,10.
    assert after.alloy_density_kg_m3 == pytest.approx(8240.10, rel=5.0e-5)
    row = after.phase_table.set_index("Фаза").loc["LAVES_PHASE"]
    assert row["Статус данных"] == "оценка эндмемберов модели"
    assert "оценка по формуле физической базы" in row["Примечание"]
    assert any(
        "LAVES_PHASE" in note and "оценкой по формуле физической базы" in note
        for note in after.warnings
    ), after.warnings
    # Оценка названа оценкой и в тексте поправки.
    message = next(
        entry.user_message for entry in _physical().applied_overrides
        if entry.identifier == "laves-nimo-endmember")
    assert "ОЦЕНКА модели JMatPro 7, не измерение" in message
    assert "9799,4" in message and "+2*MVLAVNI+MVLAVMO" in message


def test_18ni300_endmember_values_follow_jmatpro_molar_volume() -> None:
    """После волны 28-Д NI:MO и SI:MO — молярный объём JMatPro 7, не формула базы."""

    pdb = _physical()
    parameters = {
        tuple(parameter.constituent_array): parameter
        for parameter in pdb.parameters_by_phase["LAVES_PHASE"]
    }
    # В разборе остаются обе записи: прежняя оценка 25-В и JMatPro-запись позже.
    assert len(list(pdb.parameters_by_phase["LAVES_PHASE"])) >= 10
    ni_mo = [p for p in pdb.parameters_by_phase["LAVES_PHASE"]
             if p.constituent_array == (("NI",), ("MO",))]
    si_mo = [p for p in pdb.parameters_by_phase["LAVES_PHASE"]
             if p.constituent_array == (("SI",), ("MO",))]
    assert len(ni_mo) == 2 and len(si_mo) == 2
    assert ni_mo[0].expression == "0.66*D0FCC_NI+0.34*D0BCC_MO+DTFEBCC"
    assert si_mo[0].expression == "0.66*D0DIAM_SI+0.34*D0BCC_MO+DTFEBCC"
    assert ni_mo[-1].expression == (
        "0.213336/(2.16016e-05+4.995507e-10*T+2.3289e-13*T**2"
        "-3.92582e-17*T**3)")
    assert si_mo[-1].expression == (
        "0.15212/(2.47762e-05+9.110815e-10*T+4.7867e-13*T**2"
        "+4.00858e-17*T**3)")
    assert pdb.parameter_value(ni_mo[-1], 298.15) == pytest.approx(9799.45, rel=1.0e-5)
    assert pdb.parameter_value(si_mo[-1], 298.15) == pytest.approx(6062.62, rel=1.0e-5)


def test_316l_second_hole_is_hcp_a3_with_interstitials() -> None:
    """При 400 °C у 316L не хватает не азота, а `HCP_A3` с C и N (`BL-82`).

    У `HCP_A3` прямая модель, но эндмемберы `CR:C`, `FE:C`, `FE:N`, `MO:N`,
    `NI:C`, `NI:N` в базе не покрыты (98,79 %), и фаза выпадает целиком.
    Плотность азота эту дыру не закрывает: здесь модель фазы, а не правило
    смеси. Тест закрепляет, что после волны 26-А (BL-82) дыра закрыта: отказа нет.
    """

    equilibrium_result, elements = _equilibrium("316L", 673.15)
    result = calculate_physical_properties(
        _database(), equilibrium_result, elements, 673.15, _physical())
    assert result.alloy_density_kg_m3 is not None
    assert result.mole_coverage_pct == pytest.approx(100.0, abs=0.01)
    assert result.missing_table.empty
