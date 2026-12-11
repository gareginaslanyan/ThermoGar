#!/usr/bin/env python3
"""Волна 25-А (BL-5): цена исключения ``C15_LAVES`` для дуплексной стали.

Тесты держат три вещи:

1. замер ``results/wave25_a/zamer.json`` воспроизводится пересчётом — тем же
   кодом (``results/wave25_a/zamer.py``) и на той же сетке;
2. исключение ``C15_LAVES`` на дуплексном бенчмарке SEW 410 Nb ничего не
   стоит: в патченной базе фаза не устойчива ни при одной сошедшейся
   температуре 600–900 K, поэтому списки фаз «как выпускается» и «C15_LAVES
   разрешена» дают одинаковые доли и одинаковую мольную энергию. Точка 725 K
   у решателя не выходит (переход γ′); она помечена в замере как несшедшаяся
   и в сравнение не идёт — чисел по ней нет;
3. фаза при этом жива: в непатченном двойнике (параметр ``-9e6`` включён) она
   устойчива и забирает проценты — то есть исключение не «мёртвый код», а
   страховка, которая на дуплексе срабатывает вхолостую.

Числа из ``zamer.json`` не переписываются в тест: тест читает замер и
сравнивает с пересчётом. Допуски — как у числовых тестов проекта
(``tools/test_backend_calculations.py``: 1e-5 на сумму долей, 1e-4 на
сравнение долей между режимами); по мольной энергии запас 1 Дж/моль.

Запуск:
    <root>/.venv-windows/Scripts/python.exe -X utf8 -m pytest \\
        tools/test_wave25_a_c15_duplex.py -v
    # медленная проверка пересчёта:
    <root>/.venv-windows/Scripts/python.exe -X utf8 -m pytest \\
        tools/test_wave25_a_c15_duplex.py -v -m slow
"""

from __future__ import annotations

import json
import sys
from pathlib import Path
from typing import Any

import pytest

ROOT = Path(__file__).resolve().parent.parent
ZAMER_DIR = ROOT / "results" / "wave25_a"
for _entry in (ROOT / "app", ROOT / "tools", ZAMER_DIR):
    if str(_entry) not in sys.path:
        sys.path.insert(0, str(_entry))

import zamer  # noqa: E402  (результат волны 25-А; импорт тянет app-модули)
from thermogar_release_policy import effective_release_phases  # noqa: E402

MEASUREMENT_PATH = ZAMER_DIR / "zamer.json"

# Доли фаз между конфигурациями одного и того же расчёта: 1e-4 — как в
# числовых тестах проекта, где сравниваются два прогона одного кода.
FRACTION_TOLERANCE = 1e-4
# Мольная энергия Гиббса, Дж/моль: пересчёт того же равновесия не должен
# сдвигаться больше чем на 1 Дж/моль.
GM_TOLERANCE_J_PER_MOL = 1.0
# Пересчёт идёт только в медленной метке: два равновесия по ~40–60 с.
REPRODUCE_TEMPERATURE_K = 700.0


@pytest.fixture(scope="module")
def measurement() -> dict[str, Any]:
    if not MEASUREMENT_PATH.is_file():
        pytest.skip(f"Нет замера: {MEASUREMENT_PATH}")
    return json.loads(MEASUREMENT_PATH.read_text(encoding="utf-8"))


def _points(measurement: dict[str, Any]) -> dict[tuple[str, float], dict[str, Any]]:
    return {
        (point["config"], float(point["temperature_k"])): point
        for point in measurement["points"]
    }


def _phase_delta(
    left: dict[str, float],
    right: dict[str, float],
) -> float:
    names = set(left) | set(right)
    return max(
        (abs(left.get(name, 0.0) - right.get(name, 0.0)) for name in names),
        default=0.0,
    )


def test_measurement_covers_the_whole_grid(measurement: dict[str, Any]) -> None:
    """Замер полон и честен: все точки есть, несшедшиеся помечены явно."""

    temperatures = [float(value) for value in measurement["temperatures_k"]]
    assert len(temperatures) == 13
    assert temperatures[0] == 600.0 and temperatures[-1] == 900.0
    assert all(
        later - earlier == 25.0
        for earlier, later in zip(temperatures, temperatures[1:])
    )
    names = {config["name"] for config in measurement["configs"]}
    assert names == {"release", "exclusion_lifted", "as_database"}
    points = _points(measurement)
    assert len(points) == len(names) * len(temperatures)
    converged = 0
    for point in points.values():
        assert point["temperature_k"] in temperatures
        if point["ok"]:
            converged += 1
            assert abs(point["phase_sum"] - 1.0) < 1e-5, point
            assert point["gm_j_per_mol"] is not None, point
            assert point["phases"], point
        else:
            # Нерешённая точка не выдумывает числа.
            assert point["phases"] == {}, point
            assert point["gm_j_per_mol"] is None, point
    # 725 K у решателя не выходит (переход γ′), но всё остальное должно сойтись.
    assert converged >= 36, converged


def test_exclusion_costs_nothing_for_duplex(measurement: dict[str, Any]) -> None:
    """C15_LAVES не проявляется: снятие фазы из кода не меняет результат."""

    points = _points(measurement)
    compared = 0
    for temperature in measurement["temperatures_k"]:
        release = points[("release", float(temperature))]
        lifted = points[("exclusion_lifted", float(temperature))]
        assert release["c15_in_list"] is False
        assert lifted["c15_in_list"] is True
        if not (release["ok"] and lifted["ok"]):
            # Несшедшаяся точка (725 K) в сравнение не идёт и чисел не даёт.
            assert release["ok"] == lifted["ok"], temperature
            continue
        compared += 1
        assert release["c15_fraction"] == 0.0, release
        assert lifted["c15_fraction"] == 0.0, lifted
        delta = _phase_delta(release["phases"], lifted["phases"])
        assert delta <= FRACTION_TOLERANCE, (temperature, delta)
        energy_delta = abs(release["gm_j_per_mol"] - lifted["gm_j_per_mol"])
        assert energy_delta <= GM_TOLERANCE_J_PER_MOL, (temperature, energy_delta)
    assert compared >= 12, compared


def test_c15_phase_is_alive_in_the_unpatched_database(
    measurement: dict[str, Any],
) -> None:
    """Без патча фаза устойчива и забирает проценты — исключение не пустое."""

    points = _points(measurement)
    raw_700 = points[("as_database", 700.0)]
    assert raw_700["ok"], raw_700
    assert raw_700["c15_in_list"] is True
    # Нижняя граница намеренно грубая: замер даёт около 8,9 % на сетке 25.
    assert raw_700["c15_fraction"] > 0.05, raw_700
    # И это именно тот случай, где списки фаз расходятся:
    release_700 = points[("release", 700.0)]
    assert raw_700["c15_fraction"] > release_700["c15_fraction"] + 0.05


def test_release_policy_still_removes_c15_from_every_steel_calculation() -> None:
    """Публичное правило не сломано: у Fe фаза снимается, у Ni остаётся."""

    assert effective_release_phases("fe", ["C15_LAVES", "FCC_A1"]) == ["FCC_A1"]
    assert effective_release_phases("ni", ["C15_LAVES"]) == ["C15_LAVES"]


def test_release_phase_list_of_the_measured_duplex(measurement: dict[str, Any]) -> None:
    """В наборе «как выпускается» C15_LAVES нет, в «как в базе» — есть."""

    points = _points(measurement)
    for temperature in measurement["temperatures_k"]:
        release = points[("release", float(temperature))]
        raw = points[("as_database", float(temperature))]
        assert "C15_LAVES" not in release["phase_list"]
        assert "C15_LAVES" in raw["phase_list"]


@pytest.mark.slow
def test_measurement_reproduces(measurement: dict[str, Any]) -> None:
    """Пересчёт той же точки тем же кодом совпадает с числами замера."""

    points = _points(measurement)
    for config_name in ("release", "exclusion_lifted"):
        point = points[(config_name, REPRODUCE_TEMPERATURE_K)]
        config = next(
            config for config in measurement["configs"] if config["name"] == config_name
        )
        database_path = ROOT / str(config["database"])
        from pycalphad import Database

        db = Database(str(database_path))
        available = sorted(element for element in db.elements if element != "VA")
        components, conditions, _overall_x, _overall_w = zamer.build_input(
            db,
            available,
            dict(measurement["composition"]["wt_percent"]),
            measurement["composition"]["units"],
            measurement["composition"]["balance"],
        )
        phases = zamer.phase_set(
            db,
            components,
            allow_c15=bool(config["allow_c15"]),
        )
        assert phases == point["phase_list"]
        recomputed = zamer.solve(
            db,
            components,
            conditions,
            phases,
            REPRODUCE_TEMPERATURE_K,
            (zamer.PDENS_PRIMARY, *zamer.PDENS_FALLBACKS),
        )
        assert recomputed["ok"], recomputed
        delta = _phase_delta(point["phases"], recomputed["phases"])
        assert delta <= FRACTION_TOLERANCE, (config_name, delta)
        energy_delta = abs(point["gm_j_per_mol"] - recomputed["gm_j_per_mol"])
        assert energy_delta <= GM_TOLERANCE_J_PER_MOL, (config_name, energy_delta)
