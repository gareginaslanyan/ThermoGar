# -*- coding: utf-8 -*-
"""Display-ready report of JMatPro 7 properties for one equilibrium.

Pure layer between the calculation module (``thermogar_jmatpro_properties``)
and the Streamlit block in the «Свойства» tab.  It keeps the honest-numbers
rules of wave 27-B in one place so the renderer only formats:

* thermal conductivity uses the PAR base by default (``thermal_excess=False``)
  and this is written into the note shown to the user;
* viscosity, surface tension and bulk modulus are liquid-only: for the alloy
  they are mixed over ``LIQUID`` phases only, for solid phases the per-phase
  cell is a dash with the reason;
* the molar volume of the mixture is per mole of CDB formula units (M23C6 is
  29 atoms), not per mole of atoms;
* every property carries ``covered_fraction`` and ``missing_phases``; an
  undefined property is ``None`` with a reason, never a substituted number;
* a base with no JMatPro phase data is reported as ``has_any_data == False``
  and the renderer writes «для этой базы данных нет» instead of crashing.

There is no Streamlit/pycalphad import here: the module can be tested with a
plain fixture of :class:`~thermogar_jmatpro_properties.EquilibriumPhase`.
"""
from __future__ import annotations

import math
from typing import Any, Mapping, Sequence

import pandas as pd

from thermogar_jmatpro_properties import (
    AlloyPropertyValue,
    EquilibriumPhase,
    PhasePropertyValue,
    PROPERTY_DISPLAY_NAMES,
    calculate_equilibrium_properties,
    alloy_mixture,
    hall_petch_strengthening,
    load_property_table,
    _phase_from_dict,
)

#: Properties in the order they appear on screen.
PROPERTY_ORDER: tuple[str, ...] = (
    "thermal_conductivity",
    "molar_volume",
    "youngs_modulus",
    "bulk_modulus",
    "poissons_ratio",
    "hall_petch",
    "viscosity",
    "surface_tension",
)

#: Properties whose alloy value is meaningful only for the liquid phase.
#: bulk_modulus and surface_tension are already ``None`` for solids inside the
#: calculation module; viscosity is not (solid A/Q give huge numbers), so the
#: liquid-only rule must be applied explicitly here for all three.
LIQUID_ONLY_PROPERTIES: tuple[str, ...] = (
    "bulk_modulus",
    "viscosity",
    "surface_tension",
)

LIQUID_PHASE = "LIQUID"

#: Short screen column labels (no JMatPro mention; interface stays clean).
#: Draft labels, to be confirmed with the owner.
PROPERTY_COLUMN_LABELS: Mapping[str, str] = {
    "thermal_conductivity": "λ, Вт/(м·К)",
    "molar_volume": "Vm, м³/моль",
    "youngs_modulus": "E, ГПа",
    "bulk_modulus": "K, ГПа",
    "poissons_ratio": "ν",
    "hall_petch": "k, МПа·м¹ᐟ²",
    "viscosity": "η, мПа·с",
    "surface_tension": "σ, мН/м",
}

#: Display units for the alloy summary values (consistent with the column
#: labels; the raw CDB ``units`` fields are English and, for viscosity,
#: describe A/Q rather than η).
PROPERTY_UNITS: Mapping[str, str] = {
    "thermal_conductivity": "Вт/(м·К)",
    "molar_volume": "м³/моль",
    "youngs_modulus": "ГПа",
    "bulk_modulus": "ГПа",
    "poissons_ratio": "",
    "hall_petch": "МПа·м¹ᐟ²",
    "viscosity": "мПа·с",
    "surface_tension": "мН/м",
}

#: Reason shown next to a dash for a solid phase where the property is
#: liquid-only.  Draft text, to be confirmed with the owner.
LIQUID_ONLY_REASONS: Mapping[str, str] = {
    "bulk_modulus": "объёмный модуль K в таблицах есть только для LIQUID",
    "viscosity": "вязкость считается только для жидкой фазы (LIQUID)",
    "surface_tension": "поверхностное натяжение считается только для жидкой фазы (LIQUID)",
}


def is_jmatpro_database(database_key: str) -> bool:
    """Whether the selected database carries JMatPro 7 phase-property data.

    The property tables are keyed by the phase names and sublattices of the
    ``jm_*`` thermodynamic databases produced in wave 27-A.  The three legacy
    bases (``ni``/``al``/``fe``, MatCalc-derived) have their own sublattice
    models, so JMatPro phase properties must not be mixed into them.
    """
    return str(database_key).startswith("jm_")


def _phase_items(
    phases: Sequence[EquilibriumPhase | Mapping[str, Any]],
) -> list[EquilibriumPhase]:
    return [
        item if isinstance(item, EquilibriumPhase) else _phase_from_dict(item)
        for item in phases
    ]


def _value_record(value: PhasePropertyValue) -> dict[str, Any]:
    return {
        "value": value.value,
        "unit": value.unit,
        "coverage": value.coverage,
        "note": value.note,
        "components": dict(value.components),
    }


def _alloy_record(value: AlloyPropertyValue) -> dict[str, Any]:
    return {
        "value": value.value,
        "unit": value.unit,
        "covered_fraction": value.covered_fraction,
        "missing_phases": list(value.missing_phases),
        "note": value.note,
    }


def _liquid_only_phase_record(
    property_name: str,
    phase: str,
    temperature_k: float,
    unit: str,
) -> PhasePropertyValue:
    return PhasePropertyValue(
        property_name,
        phase,
        float(temperature_k),
        None,
        unit,
        0.0,
        {},
        LIQUID_ONLY_REASONS[property_name],
    )


def build_jmatpro_report(
    phases: Sequence[EquilibriumPhase | Mapping[str, Any]],
    temperature_k: float,
    *,
    grain_size_um: float | None = None,
    data_dir: str | None = None,
) -> dict[str, Any]:
    """Compute the JMatPro 7 property report for an equilibrium phase set.

    Parameters
    ----------
    phases:
        Equilibrium phases (names, NP fractions and site fractions), e.g. the
        output of ``thermogar_jmatpro_properties.phases_from_pycalphad``.
    temperature_k:
        Temperature in kelvin.
    grain_size_um:
        Optional Hall-Petch grain size in micrometres; when given (and the
        alloy Hall-Petch coefficient is available) the report adds
        ``sigma_y_MPa = k / sqrt(d)``.

    Returns
    -------
    dict
        ``temperature_k``, ``has_any_data``, ``phase_count``, ``phases``
        (per-phase property records ordered by fraction), ``alloy`` (mixture
        per property) and ``hall_petch``.
    """
    items = _phase_items(phases)
    items = [item for item in items if item.phase_fraction > 0.0]
    items.sort(key=lambda item: item.phase_fraction, reverse=True)
    if not items:
        return {
            "temperature_k": float(temperature_k),
            "phase_count": 0,
            "has_any_data": False,
            "phases": [],
            "alloy": {},
            "hall_petch": {
                "k_alloy": None,
                "k_covered_fraction": 0.0,
                "grain_size_um": None if grain_size_um is None else float(grain_size_um),
                "sigma_y_MPa": None,
            },
        }

    result = calculate_equilibrium_properties(items, float(temperature_k), data_dir=data_dir)
    liquid = [item for item in items if item.phase == LIQUID_PHASE]
    total_fraction = math.fsum(item.phase_fraction for item in items)
    liquid_fraction = math.fsum(item.phase_fraction for item in liquid)

    alloy: dict[str, dict[str, Any]] = {}
    for name in PROPERTY_ORDER:
        base = result.alloy[name]
        if name in LIQUID_ONLY_PROPERTIES:
            if liquid:
                mixed = alloy_mixture(name, liquid, float(temperature_k), data_dir=data_dir)
                # Покрытие считаем по доле жидкости во всём сплаве: значение
                # относится только к жидкой части, и это должно быть видно.
                share = liquid_fraction / total_fraction if total_fraction > 0.0 else 0.0
                base = AlloyPropertyValue(
                    name,
                    mixed.value,
                    mixed.unit,
                    share,
                    mixed.missing_phases,
                    mixed.note + f"; только жидкая фаза (доля LIQUID {100.0 * share:.2f} % от сплава)",
                )
            else:
                base = AlloyPropertyValue(
                    name,
                    None,
                    base.unit,
                    0.0,
                    (),
                    "нет жидкой фазы в равновесии",
                )
        alloy[name] = _alloy_record(base)

    phase_rows: list[dict[str, Any]] = []
    has_any_data = False
    for row in result.phases:
        properties: dict[str, dict[str, Any]] = {}
        for name in PROPERTY_ORDER:
            value = row.properties[name]
            if name in LIQUID_ONLY_PROPERTIES and row.phase != LIQUID_PHASE:
                value = _liquid_only_phase_record(name, row.phase, temperature_k, value.unit)
            if value.value is not None:
                has_any_data = True
            properties[name] = _value_record(value)
        fraction = float(row.phase_fraction)
        phase_rows.append(
            {
                "phase": row.phase,
                "fraction": fraction,
                "fraction_pct": 100.0 * fraction,
                "properties": properties,
            }
        )

    k_alloy = alloy["hall_petch"]["value"]
    k_covered = alloy["hall_petch"]["covered_fraction"]
    sigma_y = None
    if k_alloy is not None and grain_size_um is not None:
        sigma_y = hall_petch_strengthening(k_alloy, float(grain_size_um), grain_size_unit="um")

    return {
        "temperature_k": float(temperature_k),
        "phase_count": len(phase_rows),
        "has_any_data": has_any_data,
        "phases": phase_rows,
        "alloy": alloy,
        "hall_petch": {
            "k_alloy": k_alloy,
            "k_covered_fraction": k_covered,
            "grain_size_um": None if grain_size_um is None else float(grain_size_um),
            "sigma_y_MPa": sigma_y,
        },
    }


def format_number(value: float | None, *, digits: int = 6) -> str:
    """Number for a screen cell; ``None``/non-finite becomes a dash."""
    if value is None:
        return "—"
    try:
        number = float(value)
    except (TypeError, ValueError):
        return "—"
    if not math.isfinite(number):
        return "—"
    return f"{number:.{digits}g}"


def alloy_dataframe(report: Mapping[str, Any]) -> pd.DataFrame:
    """Alloy-level summary table (property, value, coverage, missing, note)."""
    rows = []
    for name in PROPERTY_ORDER:
        record = report["alloy"][name]
        value = record["value"]
        missing = record["missing_phases"]
        unit = PROPERTY_UNITS[name]
        value_text = (
            f'{value:.6g} {unit}'.rstrip() if value is not None else "—"
        )
        rows.append(
            {
                "Свойство": PROPERTY_DISPLAY_NAMES[name],
                "Значение": value_text,
                "Покрытие фаз": (
                    f'{100.0 * record["covered_fraction"]:.2f} %'
                    if record["covered_fraction"] > 0.0
                    else "—"
                ),
                "Фаз без данных": ", ".join(missing) if missing else "—",
                "Примечание": record["note"],
            }
        )
    return pd.DataFrame(rows)


def phase_dataframe(report: Mapping[str, Any]) -> pd.DataFrame:
    """Per-phase table: phase, fraction and one column per property (dash = no data)."""
    rows = []
    for phase in report["phases"]:
        row: dict[str, Any] = {
            "Фаза": phase["phase"],
            "Доля, %": f'{phase["fraction_pct"]:.4f}',
        }
        for name in PROPERTY_ORDER:
            record = phase["properties"][name]
            row[PROPERTY_COLUMN_LABELS[name]] = format_number(record["value"])
        rows.append(row)
    return pd.DataFrame(rows)


def dash_reasons(report: Mapping[str, Any]) -> list[str]:
    """Human-readable reasons behind every per-phase dash."""
    reasons = []
    for phase in report["phases"]:
        for name in PROPERTY_ORDER:
            record = phase["properties"][name]
            if record["value"] is None and record["note"]:
                reasons.append(
                    f"{phase['phase']} — {PROPERTY_DISPLAY_NAMES[name]}: {record['note']}"
                )
    return reasons


def property_units(data_dir: str | None = None) -> dict[str, str]:
    """Unit per public property key (from the loaded tables)."""
    return {
        name: load_property_table(name, data_dir).units
        for name in PROPERTY_ORDER
    }


__all__ = [
    "PROPERTY_ORDER",
    "PROPERTY_COLUMN_LABELS",
    "PROPERTY_UNITS",
    "LIQUID_ONLY_PROPERTIES",
    "LIQUID_PHASE",
    "LIQUID_ONLY_REASONS",
    "is_jmatpro_database",
    "build_jmatpro_report",
    "format_number",
    "alloy_dataframe",
    "phase_dataframe",
    "dash_reasons",
    "property_units",
]
