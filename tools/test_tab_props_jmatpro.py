# -*- coding: utf-8 -*-
"""Тесты блока «Термофизические свойства по равновесию» (волна 28-Б).

Проверяет чистый слой ``app/thermogar_jmatpro_report.py``, который готовит
данные блока для экрана «Свойства» из набора фаз равновесия.  Тесты не
запускают pycalphad и не импортируют Streamlit: рендер блока проверяется на
фикстуре :class:`~thermogar_jmatpro_properties.EquilibriumPhase`.

Проверяется честность чисел из волны 27-Б:

* теплопроводность по умолчанию — PAR-база (``thermal_excess=False``);
* вязкость, поверхностное натяжение и объёмный модуль K — только для LIQUID
  (у твёрдой фазы — прочерк с причиной, у смеси покрытие = доле жидкости);
* прочерки с причиной вместо подстановки чисел;
* ``covered_fraction`` и ``missing_phases``;
* база/фазы без данных JMatPro — ``has_any_data is False``, а не падение.

Запуск из корня рабочего дерева::

    $env:PYTHONHASHSEED = '0'
    & 'D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe' -B -X utf8 -m pytest tools/test_tab_props_jmatpro.py -v
"""
from __future__ import annotations

import math
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

import thermogar_jmatpro_properties as jp  # noqa: E402
import thermogar_jmatpro_report as report  # noqa: E402


def fcc_al(fraction: float = 1.0) -> jp.EquilibriumPhase:
    return jp.EquilibriumPhase("FCC_A1", fraction, ({"AL": 1.0}, {"VA": 1.0}))


def liquid_al(fraction: float = 1.0) -> jp.EquilibriumPhase:
    return jp.EquilibriumPhase("LIQUID", fraction, ({"AL": 1.0}, {"VA": 1.0}))


def unknown_phase(name: str = "FOO_BAR", fraction: float = 1.0) -> jp.EquilibriumPhase:
    return jp.EquilibriumPhase(name, fraction, ({"AL": 1.0}, {"VA": 1.0}))


# ---------------------------------------------------------------------------
# выбор базы
# ---------------------------------------------------------------------------
def test_is_jmatpro_database():
    assert report.is_jmatpro_database("jm_ni") is True
    assert report.is_jmatpro_database("jm_al") is True
    assert report.is_jmatpro_database("ni") is False
    assert report.is_jmatpro_database("al") is False
    assert report.is_jmatpro_database("fe") is False
    assert report.is_jmatpro_database("") is False


# ---------------------------------------------------------------------------
# рендер блока на фикстуре (твёрдая фаза)
# ---------------------------------------------------------------------------
def test_solid_fcc_alloy_properties_and_coverage():
    r = report.build_jmatpro_report([fcc_al()], 300.0, grain_size_um=10.0)
    assert r["has_any_data"] is True
    assert r["phase_count"] == 1
    alloy = r["alloy"]
    # λ, Vm, E, ν, k есть у чистой FCC-Al; покрытие полное.
    assert alloy["thermal_conductivity"]["value"] == pytest.approx(76.27)
    assert alloy["molar_volume"]["value"] == pytest.approx(9.99935576e-6)
    assert alloy["youngs_modulus"]["value"] == pytest.approx(67.32)
    assert alloy["poissons_ratio"]["value"] == pytest.approx(0.340137)
    assert alloy["hall_petch"]["value"] == pytest.approx(0.06)
    for name in ("thermal_conductivity", "molar_volume", "youngs_modulus",
                 "poissons_ratio", "hall_petch"):
        assert alloy[name]["covered_fraction"] == pytest.approx(1.0)
        assert alloy[name]["missing_phases"] == []
    # K, η, σ — только жидкие; у твёрдой фазы значения нет.
    for name in ("bulk_modulus", "viscosity", "surface_tension"):
        assert alloy[name]["value"] is None
        assert alloy[name]["covered_fraction"] == 0.0
        assert "нет жидкой фазы" in alloy[name]["note"]


def test_thermal_conductivity_is_par_base_by_default():
    r = report.build_jmatpro_report([fcc_al()], 300.0)
    phase_note = r["phases"][0]["properties"]["thermal_conductivity"]["note"]
    assert "PAR" in phase_note
    # 76.27 — PAR-база; полный вариант давал бы 237.83.
    assert r["alloy"]["thermal_conductivity"]["value"] == pytest.approx(76.27)


# ---------------------------------------------------------------------------
# жидкая фаза
# ---------------------------------------------------------------------------
def test_liquid_alloy_properties():
    r = report.build_jmatpro_report([liquid_al()], 1000.0)
    alloy = r["alloy"]
    assert alloy["thermal_conductivity"]["value"] == pytest.approx(92.4)
    assert alloy["molar_volume"]["value"] == pytest.approx(1.1396e-5)
    assert alloy["bulk_modulus"]["value"] == pytest.approx(50.0)
    assert alloy["viscosity"]["value"] == pytest.approx(1.1276814335714647)
    assert alloy["surface_tension"]["value"] == pytest.approx(890.55)
    # Hall–Petch в CDB только для FCC_A1/BCC_A2/HCP_A3, не для LIQUID.
    assert alloy["hall_petch"]["value"] is None
    assert "LIQUID" in alloy["hall_petch"]["missing_phases"]


def test_liquid_only_properties_dash_for_solid_phase():
    r = report.build_jmatpro_report([fcc_al()], 300.0)
    props = r["phases"][0]["properties"]
    for name, reason_word in (
        ("bulk_modulus", "жидкой"),
        ("viscosity", "жидкой"),
        ("surface_tension", "жидкой"),
    ):
        assert props[name]["value"] is None
        assert reason_word in props[name]["note"]


def test_liquid_only_coverage_is_liquid_share():
    r = report.build_jmatpro_report([fcc_al(0.7), liquid_al(0.3)], 900.0)
    for name in ("bulk_modulus", "viscosity", "surface_tension"):
        record = r["alloy"][name]
        assert record["value"] is not None
        assert record["covered_fraction"] == pytest.approx(0.3)
        assert "только жидкая фаза" in record["note"]


# ---------------------------------------------------------------------------
# покрытие и пропущенные фазы
# ---------------------------------------------------------------------------
def test_missing_phases_reported_in_alloy_mixture():
    r = report.build_jmatpro_report([fcc_al(0.8), unknown_phase("M9X", 0.2)], 300.0)
    record = r["alloy"]["thermal_conductivity"]
    assert record["value"] is not None
    assert record["covered_fraction"] == pytest.approx(0.8)
    assert record["missing_phases"] == ["M9X"]


def test_partial_phase_coverage_is_reported():
    # B не входит в записи FCC_A1 таблицы Юнга: конечный член B даёт 0.
    phase = jp.EquilibriumPhase("FCC_A1", 1.0, ({"AL": 0.9, "B": 0.1}, {"VA": 1.0}))
    r = report.build_jmatpro_report([phase], 300.0)
    record = r["phases"][0]["properties"]["youngs_modulus"]
    assert record["value"] == pytest.approx(60.588)
    assert record["coverage"] == pytest.approx(0.9)
    assert record["note"]


def test_no_data_base_reports_has_any_data_false():
    r = report.build_jmatpro_report([unknown_phase("X1", 0.6), unknown_phase("X2", 0.4)], 300.0)
    assert r["has_any_data"] is False
    assert all(record["value"] is None for record in r["alloy"].values())


def test_empty_phase_set_does_not_crash():
    r = report.build_jmatpro_report([], 300.0)
    assert r["has_any_data"] is False
    assert r["phase_count"] == 0
    assert r["phases"] == []


# ---------------------------------------------------------------------------
# Hall–Petch
# ---------------------------------------------------------------------------
def test_hall_petch_sigma_y_from_grain_size():
    r = report.build_jmatpro_report([fcc_al()], 300.0, grain_size_um=10.0)
    hp = r["hall_petch"]
    assert hp["k_alloy"] == pytest.approx(0.06)
    expected = 0.06 / math.sqrt(10.0e-6)
    assert hp["sigma_y_MPa"] == pytest.approx(expected)
    # Без размера зерна σ_y не считается.
    r2 = report.build_jmatpro_report([fcc_al()], 300.0)
    assert r2["hall_petch"]["sigma_y_MPa"] is None


# ---------------------------------------------------------------------------
# форматирование и таблицы блока
# ---------------------------------------------------------------------------
def test_format_number_dash():
    assert report.format_number(None) == "—"
    assert report.format_number(float("nan")) == "—"
    assert report.format_number(float("inf")) == "—"
    assert report.format_number(1.0) == "1"
    assert report.format_number(76.27) == "76.27"


def test_alloy_dataframe_has_dash_coverage_and_reason():
    r = report.build_jmatpro_report([fcc_al()], 300.0)
    frame = report.alloy_dataframe(r)
    rows = frame.set_index("Свойство")
    assert rows.loc["Теплопроводность λ", "Значение"] == "76.27 Вт/(м·К)"
    assert rows.loc["Вязкость η", "Значение"] == "—"
    assert rows.loc["Вязкость η", "Фаз без данных"] == "—"
    assert "нет жидкой фазы" in rows.loc["Вязкость η", "Примечание"]
    assert rows.loc["Модуль Юнга E", "Покрытие фаз"] == "100.00 %"


def test_phase_dataframe_dash_for_liquid_only_on_solid():
    r = report.build_jmatpro_report([fcc_al()], 300.0)
    frame = report.phase_dataframe(r)
    assert frame.iloc[0]["Фаза"] == "FCC_A1"
    assert frame.iloc[0]["λ, Вт/(м·К)"] == "76.27"
    assert frame.iloc[0]["η, мПа·с"] == "—"
    assert frame.iloc[0]["K, ГПа"] == "—"


def test_dash_reasons_list_solid_phase():
    r = report.build_jmatpro_report([fcc_al()], 300.0)
    reasons = report.dash_reasons(r)
    joined = "\n".join(reasons)
    assert "FCC_A1" in joined
    assert "Вязкость η" in joined
    assert "жидкой" in joined
