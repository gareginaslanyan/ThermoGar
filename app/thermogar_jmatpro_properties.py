# -*- coding: utf-8 -*-
"""JMatPro 7 physical properties for ThermoGar: loading CDB tables and
calculating phase / alloy properties from an equilibrium phase constitution.

The module is deliberately free of pycalphad at import time: the tables in
``configs/jmatpro_properties/`` are JSON produced by
``tools/jmatpro_property_export.py`` from the decrypted JMatPro 7
``dbs/property/*.CDB`` files (the right holder allowed use of the data with
attribution; see ``tasks/WAVE27_B_REPORT.md``).

Properties implemented
----------------------
====================================  =========================================
key                                   model
====================================  =========================================
``thermal_conductivity``              PAR base CEF; optional XPR excess layer
``viscosity``                         A*exp(Q/(R*T)) with CEF-mixture A and Q
``surface_tension``                   pure sigma_i(T) summed with x_i (ideal)
``youngs_modulus``                    CEF (FUN/PAR + pair interactions)
``bulk_modulus``                      CEF; JMatPro has data only for LIQUID
``poissons_ratio``                    CEF (FUN/PAR)
``molar_volume``                      CEF (FUN/PAR + Redlich-Kister pairs)
``hall_petch``                        CEF-averaged k, MPa*m^(1/2)
====================================  =========================================

What "CEF" means here
---------------------
Every PAR key is a compact phase constellation, e.g.
``PAR YOUNGS_MODULUS(FCC_A1,AL:VA;0)`` -> ``[['AL'], ['VA']]`` (end member),
``PAR TH_COND(FCC_A1,AL,NI:VA;0)`` -> ``[['AL','NI'], ['VA']]`` (interaction
on sublattice 1), ``...;1`` gives the Redlich-Kister factor
``(y_AL - y_NI)**1``.  The property of a phase is the compound-energy-like
sum over all records of ``weight * value(T)`` where the weight is the product
of sublattice site fractions; for a multi-constituent sublattice the weight is
the product of the participating site fractions and, for a binary group, the
Redlich-Kister power.  For end members the weights sum to 1 when the property
database covers all constituents of the phase.

The thermal-conductivity database additionally has an ``XPR`` layer for the
three substitutional solid solutions FCC_A1, BCC_A2, HCP_A3: single-constituent
XPR entries reference the XFN excess functions of the pure elements, and pair
entries are written in directed form ``i|j``.  The layer is parsed and kept in
the tables.  Role clarified in wave 28-Z: XFN/XPR is the ELECTRONIC (excess)
contribution to thermal conductivity — SVODKA documents the model as
"a+b*T+c*T^2+d*T^-1 + XFN", and the JOM-0312-60 paper states JMatPro computes
thermal conductivity via the thermal/electrical-conductivity relationship
(Wiedemann–Franz).  For pure single-element phases the additive interpretation
matches experiment: FCC-Al 237.8 (vs ~237), BCC-Fe 80.8 (vs ~80), HCP-Ti 24.0
(vs ~22) W/(m*K) at 300 K; PAR alone is the lattice (phonon) part and gives
76.3 / 17.5 / 11.3.  For concentrated alloys the additive interpretation
(weight y_i for the pure XFN term, y_i**2*y_j for a directed pair) OVER-
predicts: 316L gives 34.3 / 38.3 / 39.7 W/(m*K) at 100 / 900 / 1100 C against
measured 15.5 / 25.5 / ~30 (Kim 1975, ANL-75-55) — the correct alloy excess
must come from the alloy electrical resistivity (Wiedemann–Franz), which the
CDB does not encode, so ``thermal_excess`` remains an experimental hypothesis
and is OFF by default (PAR base matches 316L within ~5 %).  Pass
``thermal_excess=True`` to get the full FUN+XFN+XPR variant (valid for pure
metals).  All numeric coefficients are JMatPro 7 data (or, for the
Redlich-Kister combination, direct arithmetic on them); nothing was fitted.
"""
from __future__ import annotations

from dataclasses import dataclass, field
from functools import lru_cache
import json
import math
import os
from pathlib import Path
from typing import Any, Iterable, Mapping, Sequence

SCHEMA = "thermogar-jmatpro-property-1"
DATA_DIR_ENV = "THERMOGAR_JMAPPRO_PROPERTIES_DIR"
R_GAS = 8.31446261815324  # J/(mol*K)

TABLE_NAMES: tuple[str, ...] = (
    "Youngs_Modulus",
    "Bulk_Modulus",
    "Poissons_Ratio",
    "Molar_Volume",
    "Thermal_Conductivity",
    "Viscosity",
    "Surface_Tension",
    "Hall_Petch",
)

#: public property key -> table name
PROPERTY_TABLES: dict[str, str] = {
    "youngs_modulus": "Youngs_Modulus",
    "bulk_modulus": "Bulk_Modulus",
    "poissons_ratio": "Poissons_Ratio",
    "molar_volume": "Molar_Volume",
    "thermal_conductivity": "Thermal_Conductivity",
    "viscosity": "Viscosity",
    "surface_tension": "Surface_Tension",
    "hall_petch": "Hall_Petch",
}

#: accepted aliases (CDB keywords, Russian transliteration, short names)
PROPERTY_ALIASES: dict[str, str] = {
    "youngs_modulus": "youngs_modulus", "youngs": "youngs_modulus", "e": "youngs_modulus",
    "модуль_юнга": "youngs_modulus",
    "bulk_modulus": "bulk_modulus", "bulk": "bulk_modulus", "k": "bulk_modulus",
    "объёмный_модуль": "bulk_modulus",
    "poissons_ratio": "poissons_ratio", "poisson": "poissons_ratio",
    "poissons": "poissons_ratio", "nu": "poissons_ratio", "ν": "poissons_ratio",
    "коэффициент_пуассона": "poissons_ratio",
    "molar_volume": "molar_volume", "molarvolume": "molar_volume", "vm": "molar_volume",
    "молярный_объём": "molar_volume",
    "thermal_conductivity": "thermal_conductivity", "thermal": "thermal_conductivity",
    "conductivity": "thermal_conductivity", "th_cond": "thermal_conductivity",
    "lambda": "thermal_conductivity", "теплопроводность": "thermal_conductivity",
    "viscosity": "viscosity", "eta": "viscosity", "вязкость": "viscosity",
    "surface_tension": "surface_tension", "surface": "surface_tension",
    "st": "surface_tension", "поверхностное_натяжение": "surface_tension",
    "hall_petch": "hall_petch", "hall_petch_k": "hall_petch", "hall-petch": "hall_petch",
    "h_p_k": "hall_petch", "hp": "hall_petch", "холл_петч": "hall_petch",
}

PROPERTY_DISPLAY_NAMES: dict[str, str] = {
    "thermal_conductivity": "Теплопроводность λ",
    "viscosity": "Вязкость η",
    "surface_tension": "Поверхностное натяжение σ",
    "youngs_modulus": "Модуль Юнга E",
    "bulk_modulus": "Объёмный модуль K",
    "poissons_ratio": "Коэффициент Пуассона ν",
    "molar_volume": "Молярный объём Vm",
    "hall_petch": "Коэффициент Холла–Петча k",
}


class JMatProPropertyError(ValueError):
    """Base error of the JMatPro property loader/evaluator."""


class PropertyDataNotFound(JMatProPropertyError):
    """Property tables are absent or incomplete."""


class PropertyTemperatureError(JMatProPropertyError):
    """Temperature lies outside the valid range of a record."""


@dataclass(frozen=True)
class PropertyFunction:
    name: str
    kind: str
    tlow: float
    thigh: float
    expression: str
    polynomial: tuple[tuple[int, float], ...]

    def evaluate(self, temperature_k: float) -> float:
        return _evaluate_record("function " + self.name, self.tlow, self.thigh,
                                self.polynomial, temperature_k)


@dataclass(frozen=True)
class PropertyParameter:
    kind: str  # PAR or XPR
    property: str
    phase: str
    constituents: tuple[tuple[str, ...], ...]
    degree: int
    tlow: float
    thigh: float
    expression: str
    polynomial: tuple[tuple[int, float], ...]

    def evaluate(self, temperature_k: float) -> float:
        label = f"{self.kind} {self.property}({self.phase})"
        return _evaluate_record(label, self.tlow, self.thigh,
                                self.polynomial, temperature_k)


def _evaluate_record(label: str, tlow: float, thigh: float,
                     polynomial: Sequence[Sequence[Any]], temperature_k: float) -> float:
    try:
        temperature = float(temperature_k)
    except (TypeError, ValueError) as error:
        raise JMatProPropertyError(f"{label}: температура не число: {temperature_k!r}") from error
    if not math.isfinite(temperature) or temperature <= 0.0:
        raise PropertyTemperatureError(f"{label}: температура должна быть > 0 K, получено {temperature_k!r}")
    if temperature < tlow - 1e-9 or temperature > thigh + 1e-9:
        raise PropertyTemperatureError(
            f"{label}: T={temperature} K вне диапазона записи [{tlow}, {thigh}] K"
        )
    total = 0.0
    for power, coeff in polynomial:
        total += float(coeff) * temperature ** int(power)
    if not math.isfinite(total):
        raise JMatProPropertyError(f"{label}: нечисловое значение при T={temperature}")
    return total


# ---------------------------------------------------------------------------
# locating and reading tables
# ---------------------------------------------------------------------------
def properties_data_dir(data_dir: str | Path | None = None) -> Path:
    """Directory with ``*_properties`` JSON tables (``configs/jmatpro_properties``)."""
    if data_dir is not None:
        path = Path(data_dir)
        if (path / "_manifest.json").is_file():
            return path
        raise PropertyDataNotFound(f"Нет manifest.json в каталоге данных свойств: {path}")
    override = os.environ.get(DATA_DIR_ENV)
    candidates: list[Path] = []
    if override:
        candidates.append(Path(override))
    here = Path(__file__).resolve()
    candidates.extend([
        here.parent.parent / "configs" / "jmatpro_properties",
        here.parent / "configs" / "jmatpro_properties",
        Path.cwd() / "configs" / "jmatpro_properties",
        Path.cwd().parent / "configs" / "jmatpro_properties",
    ])
    for candidate in candidates:
        if (candidate / "_manifest.json").is_file():
            return candidate
    raise PropertyDataNotFound(
        "Таблицы свойств JMatPro не найдены; ожидался configs/jmatpro_properties/_manifest.json "
        f"(или переменная {DATA_DIR_ENV})"
    )


def _freeze_polynomial(value: Any) -> tuple[tuple[int, float], ...]:
    if not isinstance(value, list):
        raise JMatProPropertyError("polynomial должен быть списком пар [power, coeff]")
    return tuple((int(power), float(coeff)) for power, coeff in value)


class PropertyTable:
    """Одна таблица свойства (один исходный ``*.CDB``)."""

    def __init__(self, payload: Mapping[str, Any], path: Path | None = None) -> None:
        if payload.get("schema") != SCHEMA:
            raise JMatProPropertyError(f"Неизвестная схема таблицы свойств: {payload.get('schema')!r}")
        self.name = str(payload["name"])
        self.cdb_property = str(payload.get("cdb_property", ""))
        self.units = str(payload.get("units", ""))
        self.title_ru = str(payload.get("title_ru", ""))
        self.attribution = str(payload.get("attribution", ""))
        self.path = path
        source = payload.get("source", {}) or {}
        self.sha256 = str(source.get("sha256", ""))
        self.counts = dict(payload.get("counts", {}) or {})
        self.normalizations = tuple(payload.get("normalizations", ()) or ())
        self.header = tuple(payload.get("header", ()) or ())
        functions: dict[str, PropertyFunction] = {}
        for row in payload.get("functions", []) or []:
            item = PropertyFunction(
                name=str(row["name"]), kind=str(row["kind"]),
                tlow=float(row["tlow"]), thigh=float(row["thigh"]),
                expression=str(row["expression"]),
                polynomial=_freeze_polynomial(row["polynomial"]),
            )
            if item.name in functions:
                raise JMatProPropertyError(f"{self.name}: дубль функции {item.name}")
            functions[item.name] = item
        self.functions: Mapping[str, PropertyFunction] = functions
        parameters: list[PropertyParameter] = []
        for row in payload.get("parameters", []) or []:
            parameters.append(PropertyParameter(
                kind=str(row["kind"]), property=str(row["property"]),
                phase=str(row["phase"]).upper(),
                constituents=tuple(tuple(str(x).upper() for x in group)
                                   for group in row["constituents"]),
                degree=int(row.get("degree", 0)),
                tlow=float(row["tlow"]), thigh=float(row["thigh"]),
                expression=str(row["expression"]),
                polynomial=_freeze_polynomial(row["polynomial"]),
            ))
        self.parameters: tuple[PropertyParameter, ...] = tuple(parameters)
        self._by_phase: dict[str, dict[str, list[PropertyParameter]]] = {}
        self._by_phase_kind: dict[str, dict[str, list[PropertyParameter]]] = {}
        for parameter in self.parameters:
            self._by_phase.setdefault(parameter.phase, {}).setdefault(
                parameter.property, []).append(parameter)
            self._by_phase_kind.setdefault(parameter.phase, {}).setdefault(
                parameter.kind, []).append(parameter)

    # -- basic lookups ----------------------------------------------------
    def evaluate_function(self, name: str, temperature_k: float) -> float:
        """Полином функции FUN/XFN по имени (с проверкой диапазона)."""
        try:
            function = self.functions[str(name).upper()]
        except KeyError as error:
            raise JMatProPropertyError(f"{self.name}: нет функции {name!r}") from error
        return function.evaluate(temperature_k)

    def has_phase(self, phase: str) -> bool:
        return str(phase).upper() in self._by_phase

    def phases(self) -> tuple[str, ...]:
        return tuple(sorted(self._by_phase))

    def parameters_for(self, phase: str, *, kind: str | None = None,
                       property_name: str | None = None) -> tuple[PropertyParameter, ...]:
        phase = str(phase).upper()
        if kind is not None:
            rows = self._by_phase_kind.get(phase, {}).get(kind.upper(), [])
        else:
            rows = [p for group in self._by_phase.get(phase, {}).values() for p in group]
        if property_name is not None:
            rows = [p for p in rows if p.property == property_name.upper()]
        return tuple(rows)


@lru_cache(maxsize=32)
def _load_table_cached(name: str, directory: str) -> PropertyTable:
    path = Path(directory) / f"{name}.json"
    if not path.is_file():
        raise PropertyDataNotFound(f"Нет таблицы свойства: {path}")
    try:
        payload = json.loads(path.read_text("utf-8"))
    except (OSError, ValueError) as error:
        raise JMatProPropertyError(f"Не читается {path}: {error}") from error
    return PropertyTable(payload, path)


def resolve_property_key(name: str) -> str:
    key = str(name).strip().lower().replace(" ", "_").replace("-", "_")
    if key in PROPERTY_ALIASES:
        return PROPERTY_ALIASES[key]
    # CDB keyword directly (TH_COND, M_V, ...)
    upper = str(name).strip().upper()
    for public, table_name in PROPERTY_TABLES.items():
        if upper in (table_name.upper(), table_name.replace("_", "").upper()):
            return public
    raise JMatProPropertyError(f"Неизвестное свойство: {name!r}")


def load_property_table(name: str, data_dir: str | Path | None = None) -> PropertyTable:
    """Загрузить таблицу по публичному ключу (``thermal_conductivity``) или имени CDB."""
    public = resolve_property_key(name)
    directory = properties_data_dir(data_dir)
    return _load_table_cached(PROPERTY_TABLES[public], str(directory))


@dataclass(frozen=True)
class PropertyTableManifest:
    """Сводка загруженных таблиц (для отчётов и проверки целостности)."""
    directory: str
    tables: Mapping[str, Mapping[str, Any]]


def load_manifest(data_dir: str | Path | None = None) -> dict[str, Any]:
    directory = properties_data_dir(data_dir)
    return json.loads((directory / "_manifest.json").read_text("utf-8"))


# ---------------------------------------------------------------------------
# sublattice weights
# ---------------------------------------------------------------------------
def normalize_site_fractions(
    phase: str,
    site_fractions: Sequence[Mapping[str, float]] | Mapping[str, float],
) -> tuple[dict[str, float], ...]:
    """Привести подрешёточные доли к ``tuple[dict[str,float], ...]``.

    Принимает либо отображение ``{элемент: доля}`` для одной подрешётки, либо
    последовательность таких отображений.  Имена видов — верхний регистр.
    Каждая непустая подрешётка нормируется к сумме 1 (доли pycalphad уже
    нормированы; нормировка защищает от округления в сериализованных данных).
    """
    if isinstance(site_fractions, Mapping):
        rows: Sequence[Any] = [site_fractions]
    else:
        rows = site_fractions
    result: list[dict[str, float]] = []
    for index, row in enumerate(rows):
        if not isinstance(row, Mapping):
            raise JMatProPropertyError(f"{phase}: подрешётка {index} не является отображением долей")
        cleaned: dict[str, float] = {}
        for species, raw in row.items():
            try:
                value = float(raw)
            except (TypeError, ValueError) as error:
                raise JMatProPropertyError(
                    f"{phase}: доля {species!r} не число: {raw!r}") from error
            if not math.isfinite(value) or value < -1e-12:
                raise JMatProPropertyError(f"{phase}: недопустимая доля {species!r}={raw!r}")
            if value > 0.0:
                cleaned[str(species).strip().upper()] = value
        total = math.fsum(cleaned.values())
        if total <= 0.0:
            raise JMatProPropertyError(f"{phase}: пустая подрешётка {index}")
        result.append({species: value / total for species, value in cleaned.items()})
    if not result:
        raise JMatProPropertyError(f"{phase}: нет подрешёточных долей")
    return tuple(result)


def _cef_weight(parameter: PropertyParameter, sites: Sequence[Mapping[str, float]]) -> float:
    """Вес записи PAR в CEF-подобной сумме свойства."""
    if len(parameter.constituents) != len(sites):
        return 0.0
    weight = 1.0
    for group, site in zip(parameter.constituents, sites):
        values = [site.get(name, 0.0) for name in group]
        if len(group) == 1:
            factor = values[0]
        elif len(group) == 2:
            first, second = values
            factor = first * second
            if parameter.degree:
                factor *= (first - second) ** parameter.degree
        else:
            factor = 1.0
            for value in values:
                factor *= value
            if parameter.degree:
                # Встречается только degree=0 для групп >2; на всякий случай
                # повторим формальный множитель по первым двум видам.
                factor *= (values[0] - values[1]) ** parameter.degree
        weight *= factor
        if weight == 0.0:
            return 0.0
    return weight


def _xpr_weight(parameter: PropertyParameter, sites: Sequence[Mapping[str, float]]) -> float:
    """Вес записи XPR (слой избытка теплопроводности).

    Одиночный конституент — обычный вес конечного члена (произведение долей
    подрешёток).  Пара ``i|j`` направленная: первый элемент — растворитель,
    поэтому вес ``y_i**2 * y_j`` (умноженный на доли остальных подрешёток).
    """
    if len(parameter.constituents) != len(sites):
        return 0.0
    weight = 1.0
    for group, site in zip(parameter.constituents, sites):
        values = [site.get(name, 0.0) for name in group]
        if len(group) == 1:
            factor = values[0]
        elif len(group) == 2:
            first, second = values
            factor = first * first * second
            if parameter.degree:
                factor *= (first - second) ** parameter.degree
        else:
            factor = 1.0
            for value in values:
                factor *= value
        weight *= factor
        if weight == 0.0:
            return 0.0
    return weight


# ---------------------------------------------------------------------------
# phase property values
# ---------------------------------------------------------------------------
@dataclass(frozen=True)
class PhasePropertyValue:
    """Значение свойства одной фазы при одной температуре."""
    property: str
    phase: str
    temperature_k: float
    value: float | None
    unit: str
    coverage: float
    components: Mapping[str, float] = field(default_factory=dict)
    note: str = ""

    @property
    def available(self) -> bool:
        return self.value is not None


def _cef_sum(
    table: PropertyTable,
    phase: str,
    sites: Sequence[Mapping[str, float]],
    temperature_k: float,
    *,
    property_name: str | None = None,
    kind: str = "PAR",
    directional: bool = False,
) -> tuple[float, float, bool]:
    """Сумма CEF-записи → (value, endmember_weight, any_record_matched)."""
    records = table.parameters_for(phase, kind=kind, property_name=property_name)
    if not records:
        return 0.0, 0.0, False
    total = 0.0
    endmember_weight = 0.0
    matched = False
    for record in records:
        weight = (_xpr_weight if directional else _cef_weight)(record, sites)
        if weight == 0.0:
            continue
        matched = True
        total += weight * record.evaluate(temperature_k)
        if all(len(group) == 1 for group in record.constituents):
            endmember_weight += weight
    return total, endmember_weight, matched


def phase_property(
    property_name: str,
    phase: str,
    site_fractions: Sequence[Mapping[str, float]] | Mapping[str, float],
    temperature_k: float,
    *,
    data_dir: str | Path | None = None,
    thermal_excess: bool = False,
) -> PhasePropertyValue:
    """Рассчитать свойство одной фазы из её подрешёточного состава (мольные доли).

    Parameters
    ----------
    property_name:
        ``thermal_conductivity``, ``viscosity``, ``surface_tension``,
        ``youngs_modulus``, ``bulk_modulus``, ``poissons_ratio``,
        ``molar_volume``, ``hall_petch`` (или псевдонимы / ключи CDB).
    phase:
        Имя фазы property-базы JMatPro (FCC_A1, BCC_A2, LIQUID, ...).
    site_fractions:
        Доли видов по подрешёткам.  Для одной подрешётки можно передать
        просто ``{"AL": 1.0}``; для FCC_A1 — ``({"AL": 1.0}, {"VA": 1.0})``.
        Вакансия VA — равноправный вид подрешётки.
    temperature_k:
        Температура, K.  Должна лежать в диапазоне записей CDB (273.15–6000 K).
    thermal_excess:
        Только для ``thermal_conductivity``.  ``False`` (по умолчанию) —
        базовая PAR-модель (формула из SVODKA); ``True`` — добавить слой
        XFN/XPR (экспериментальная интерпретация, см. docstring модуля).
        Остальные свойства этот ключ не меняет.

    Returns
    -------
    PhasePropertyValue
        ``value is None`` означает «для этой фазы в CDB нет данных»
        (``coverage == 0``); при частичном покрытии ``value`` — сумма по
        покрытым конечным членам, ``coverage`` — их суммарный вес.
    """
    public = resolve_property_key(property_name)
    table = load_property_table(public, data_dir)
    phase_upper = str(phase).strip().upper()
    sites = normalize_site_fractions(phase_upper, site_fractions)
    temperature = float(temperature_k)
    if not math.isfinite(temperature) or temperature <= 0.0:
        raise PropertyTemperatureError(f"Температура должна быть > 0 K: {temperature_k!r}")

    if public in ("youngs_modulus", "bulk_modulus", "poissons_ratio",
                  "molar_volume", "hall_petch"):
        if not table.has_phase(phase_upper):
            return PhasePropertyValue(public, phase_upper, temperature, None, table.units, 0.0,
                                      note="фаза отсутствует в property-базе")
        value, coverage, matched = _cef_sum(table, phase_upper, sites, temperature)
        if not matched or coverage <= 0.0:
            return PhasePropertyValue(public, phase_upper, temperature, None, table.units, 0.0,
                                      note="ни один конечный член не имеет ненулевого веса")
        note = "" if coverage >= 1.0 - 1e-9 else "покрыты не все конфигурации подрешёток"
        if public == "hall_petch":
            components = {"k_MPa_sqrt_m": value}
            return PhasePropertyValue(public, phase_upper, temperature, value, table.units,
                                      coverage, components, note)
        return PhasePropertyValue(public, phase_upper, temperature, value, table.units,
                                  coverage, {}, note)

    if public == "thermal_conductivity":
        if not table.has_phase(phase_upper):
            return PhasePropertyValue(public, phase_upper, temperature, None, table.units, 0.0,
                                      note="фаза отсутствует в property-базе")
        base_value, coverage, matched_base = _cef_sum(table, phase_upper, sites, temperature,
                                                       kind="PAR")
        if not matched_base or coverage <= 0.0:
            return PhasePropertyValue(public, phase_upper, temperature, None, table.units, 0.0,
                                      note="нет конечных членов PAR с ненулевым весом")
        excess_value, excess_endmember_weight, _ = _cef_sum(
            table, phase_upper, sites, temperature, kind="XPR", directional=True)
        value = base_value + (excess_value if thermal_excess else 0.0)
        note = ""
        if not thermal_excess:
            note = ("базовая PAR-модель (решёточная часть); электронный избыток "
                    f"XFN/XPR (={excess_value:.6g} {table.units}) не включён — "
                    "для чистого металла включите thermal_excess=True")
        else:
            note = ("PAR-база + электронный избыток XFN/XPR (аддитивная "
                    "интерпретация; верна для чистых фаз, для концентрированных "
                    "сплавов завышает — см. docstring модуля)")
        if coverage < 1.0 - 1e-9:
            note += "; покрыты не все конфигурации PAR; отсутствующие конечные члены дают 0"
        components = {"par_part": base_value, "xpr_excess_part": excess_value,
                      "xpr_excess_included": 1.0 if thermal_excess else 0.0,
                      "xpr_endmember_weight": excess_endmember_weight}
        return PhasePropertyValue(public, phase_upper, temperature, value, table.units,
                                  coverage, components, note)

    if public == "viscosity":
        q_table = table
        if not any(p.phase == phase_upper and p.property == "Q" for p in q_table.parameters):
            return PhasePropertyValue(public, phase_upper, temperature, None, table.units, 0.0,
                                      note="фаза не описана в Viscosity.CDB")
        q_value, q_cov, q_matched = _cef_sum(q_table, phase_upper, sites, temperature,
                                             property_name="Q")
        a_value, a_cov, a_matched = _cef_sum(q_table, phase_upper, sites, temperature,
                                             property_name="A")
        if not q_matched or not a_matched:
            return PhasePropertyValue(public, phase_upper, temperature, None, table.units, 0.0,
                                      note="нет Q или A для данной фазы/состава")
        if a_value <= 0.0:
            return PhasePropertyValue(public, phase_upper, temperature, None, table.units, 0.0,
                                      note="A <= 0: вязкость не определена")
        eta = a_value * math.exp(q_value / (R_GAS * temperature))
        if not math.isfinite(eta):
            return PhasePropertyValue(public, phase_upper, temperature, None, table.units, 0.0,
                                      note="вязкость не конечна")
        coverage = min(q_cov, a_cov)
        components = {"A_mPa_s": a_value, "Q_J_mol": q_value, "eta_mPa_s": eta}
        return PhasePropertyValue(public, phase_upper, temperature, eta, "mPa*s",
                                  coverage, components,
                                  "η = A * exp(Q/(R*T)); A и Q — CEF-смесь по CDB")

    if public == "surface_tension":
        records = table.parameters_for(phase_upper, kind="PAR", property_name="SURFACE_TENSION")
        if not records:
            return PhasePropertyValue(public, phase_upper, temperature, None, table.units, 0.0,
                                      note="SURFACE_TENSION описана только для LIQUID")
        # Ключи SURFACE_TENSION(LIQUID,AG:AG;0): второй конституент — сам
        # элемент (не VA), поэтому берём первый элемент ключа и долю на первой
        # подрешётке.  Это чистые σ_i(T), которые Butler использует как вход.
        first_sublattice = sites[0]
        by_element: dict[str, PropertyParameter] = {}
        for record in records:
            element = record.constituents[0][0]
            by_element[element] = record
        total = 0.0
        covered = 0.0
        used: dict[str, float] = {}
        for element, fraction in sorted(first_sublattice.items()):
            record = by_element.get(element)
            if record is None or fraction <= 0.0:
                continue
            sigma = record.evaluate(temperature)
            if sigma == 0.0:
                # ST_UN_ASS = 0.0 — незаполненная заглушка, а не физический нуль
                continue
            if sigma < 0.0:
                continue
            total += fraction * sigma
            covered += fraction
            used[element] = fraction
        if covered <= 0.0:
            return PhasePropertyValue(public, phase_upper, temperature, None, table.units, 0.0,
                                      note="ни один элемент жидкости не имеет σ_i(T) в CDB")
        value = total / covered
        note = ("σ = Σ x_i σ_i(T) по покрытым элементам (идеальная смесь; "
                "без сегрегации и активностей Butler)")
        if covered < 1.0 - 1e-9:
            note += "; покрыты не все элементы жидкости"
        return PhasePropertyValue(public, phase_upper, temperature, value, table.units,
                                  covered, used, note)

    raise JMatProPropertyError(f"Свойство {property_name!r} не реализовано")  # pragma: no cover


# ---------------------------------------------------------------------------
# equilibrium phases and alloy-level mixing
# ---------------------------------------------------------------------------
@dataclass(frozen=True)
class EquilibriumPhase:
    """Одна фаза равновесия: имя, доля (мольная, NP) и доли по подрешёткам."""
    phase: str
    phase_fraction: float
    site_fractions: tuple[Mapping[str, float], ...]

    def __post_init__(self) -> None:
        if not isinstance(self.phase, str) or not self.phase.strip():
            raise JMatProPropertyError("Имя фазы должно быть непустой строкой")
        fraction = float(self.phase_fraction)
        if not math.isfinite(fraction) or fraction < 0.0:
            raise JMatProPropertyError(f"{self.phase}: недопустимая доля фазы {self.phase_fraction!r}")
        object.__setattr__(self, "phase", self.phase.strip().upper())
        object.__setattr__(self, "phase_fraction", fraction)
        object.__setattr__(self, "site_fractions", normalize_site_fractions(self.phase,
                                                                            self.site_fractions))


def _phase_from_dict(item: Mapping[str, Any]) -> EquilibriumPhase:
    fractions = item.get("site_fractions", item.get("site_fractions_by_sublattice"))
    if fractions is None:
        raise JMatProPropertyError("В описании фазы нет site_fractions")
    return EquilibriumPhase(str(item["phase"]), float(item["phase_fraction"]), fractions)


@dataclass(frozen=True)
class PhaseProperties:
    phase: str
    phase_fraction: float
    properties: Mapping[str, PhasePropertyValue]


@dataclass(frozen=True)
class AlloyPropertyValue:
    property: str
    value: float | None
    unit: str
    covered_fraction: float
    missing_phases: tuple[str, ...]
    note: str = ""

    @property
    def available(self) -> bool:
        return self.value is not None


@dataclass(frozen=True)
class EquilibriumPropertiesResult:
    temperature_k: float
    phases: tuple[PhaseProperties, ...]
    alloy: Mapping[str, AlloyPropertyValue]


def alloy_mixture(
    property_name: str,
    phases: Sequence[EquilibriumPhase | Mapping[str, Any]],
    temperature_k: float,
    *,
    data_dir: str | Path | None = None,
    thermal_excess: bool = False,
) -> AlloyPropertyValue:
    """Свойство сплава = линейная смесь свойств фаз по их долям (NP).

    Фазы без данных в property-базе исключаются; ``covered_fraction`` —
    суммарная доля фаз с данными, ``value`` — средневзвешенное по покрытым
    фазам (делённое на ``covered_fraction``).  При ``covered_fraction == 0``
    значение ``None``.  Для полностью покрытого равновесия это обычное
    правило смеси Σ f_p P_p.
    """
    public = resolve_property_key(property_name)
    table = load_property_table(public, data_dir)
    phase_items = [item if isinstance(item, EquilibriumPhase) else _phase_from_dict(item)
                   for item in phases]
    relevant = [item for item in phase_items if item.phase_fraction > 0.0]
    if not relevant:
        raise JMatProPropertyError("Нет фаз с положительной долей для смеси свойств")
    total_fraction = math.fsum(item.phase_fraction for item in relevant)
    weighted_sum = 0.0
    covered_fraction = 0.0
    missing: list[str] = []
    for item in relevant:
        result = phase_property(public, item.phase, item.site_fractions, temperature_k,
                                data_dir=data_dir, thermal_excess=thermal_excess)
        weight = item.phase_fraction / total_fraction
        if result.value is None:
            missing.append(item.phase)
            continue
        weighted_sum += weight * result.value
        covered_fraction += weight
    if covered_fraction <= 0.0:
        return AlloyPropertyValue(public, None, table.units, 0.0, tuple(sorted(missing)),
                                  "ни одной покрытой фазы")
    value = weighted_sum / covered_fraction
    note = "Σ f_p P_p по покрытым фазам (линейное правило смеси)"
    if public == "molar_volume":
        note += ("; Vm фаз — на формульную единицу CDB (у M23C6 — 29 атомов), "
                 "поэтому смесь — объём на моль формульных единиц, а не на моль атомов")
    if missing:
        note += "; есть фазы без данных"
    return AlloyPropertyValue(public, value, table.units, covered_fraction,
                              tuple(sorted(missing)), note)


def calculate_equilibrium_properties(
    phases: Sequence[EquilibriumPhase | Mapping[str, Any]],
    temperature_k: float,
    *,
    properties: Iterable[str] | None = None,
    data_dir: str | Path | None = None,
    thermal_excess: bool = False,
) -> EquilibriumPropertiesResult:
    """Посчитать все реализованные свойства для набора фаз равновесия.

    ``phases`` — последовательность :class:`EquilibriumPhase` или словарей
    ``{"phase": ..., "phase_fraction": ..., "site_fractions": [{...}, ...]}``.
    Возвращает свойства каждой фазы и смесь по фазовым долям.
    """
    phase_items = [item if isinstance(item, EquilibriumPhase) else _phase_from_dict(item)
                   for item in phases]
    if not phase_items:
        raise JMatProPropertyError("Нет фаз равновесия")
    names = list(PROPERTY_TABLES) if properties is None else [resolve_property_key(p) for p in properties]
    phase_rows: list[PhaseProperties] = []
    for item in phase_items:
        values = {
            name: phase_property(name, item.phase, item.site_fractions, temperature_k,
                                 data_dir=data_dir, thermal_excess=thermal_excess)
            for name in names
        }
        phase_rows.append(PhaseProperties(item.phase, item.phase_fraction, values))
    alloy = {
        name: alloy_mixture(name, phase_items, temperature_k, data_dir=data_dir,
                            thermal_excess=thermal_excess)
        for name in names
    }
    return EquilibriumPropertiesResult(float(temperature_k), tuple(phase_rows), alloy)


# ---------------------------------------------------------------------------
# Hall-Petch scalar helper
# ---------------------------------------------------------------------------
def hall_petch_strengthening(
    k_mpa_sqrt_m: float,
    grain_size: float,
    *,
    grain_size_unit: str = "um",
) -> float:
    """Вклад Холла–Петча σ_y = k / sqrt(d) в МПа.

    ``k`` из CDB — в МПа·м^(1/2); ``d`` переводится из мкм (по умолчанию) или м.
    Это только зернограничный вклад, а не полный предел текучести.
    """
    k = float(k_mpa_sqrt_m)
    d = float(grain_size)
    if not (math.isfinite(k) and k >= 0.0):
        raise JMatProPropertyError("k Холла–Петча должно быть конечным и >= 0")
    if not (math.isfinite(d) and d > 0.0):
        raise JMatProPropertyError("Размер зерна должен быть положительным конечным числом")
    unit = grain_size_unit.strip().lower()
    if unit in ("um", "µm", "μm", "mkm"):
        d_m = d * 1e-6
    elif unit in ("m", "метр", "метры"):
        d_m = d
    else:
        raise JMatProPropertyError(f"Неизвестная единица размера зерна: {grain_size_unit!r}")
    return k / math.sqrt(d_m)


# ---------------------------------------------------------------------------
# optional: convert a pycalphad equilibrium Dataset into EquilibriumPhase list
# ---------------------------------------------------------------------------
def phases_from_pycalphad(
    thermodynamic_db: Any,
    equilibrium_result: Any,
    components: Sequence[str],
    *,
    min_fraction: float = 1e-10,
) -> tuple[EquilibriumPhase, ...]:
    """Извлечь фазы, доли NP и подрешёточные доли Y из результата pycalphad.

    Импортирует numpy/pycalphad только при вызове.  Порядок колонок ``Y``
    берётся из :class:`pycalphad.Model` (``model.site_fractions``), как в
    ``thermogar_physical._site_fractions_from_equilibrium``.  Строки одной
    фазы (если их несколько) объединяются с весами NP.
    """
    import numpy as np
    from pycalphad import Model

    model_components = [str(name).upper() for name in components]
    if "VA" not in model_components:
        model_components.append("VA")

    phase_names = np.asarray(equilibrium_result.Phase.values, dtype=str).ravel()
    amounts = np.asarray(equilibrium_result.NP.values, dtype=float).ravel()
    y_values = np.asarray(equilibrium_result.Y.values, dtype=float)
    if y_values.ndim == 0:
        y_rows = np.empty((len(phase_names), 0), dtype=float)
    else:
        y_rows = y_values.reshape((-1, y_values.shape[-1]))
    if len(phase_names) != len(amounts) or len(phase_names) != len(y_rows):
        raise JMatProPropertyError("Несогласованные длины Phase/NP/Y в результате равновесия")

    models: dict[str, Any] = {}
    accum: dict[str, dict[str, Any]] = {}
    for index, (raw_name, raw_amount) in enumerate(zip(phase_names, amounts)):
        name = str(raw_name).strip().upper()
        if not name or not np.isfinite(raw_amount) or float(raw_amount) <= min_fraction:
            continue
        amount = float(raw_amount)
        model = models.get(name)
        if model is None:
            model = Model(thermodynamic_db, model_components, name)
            models[name] = model
        symbols = list(model.site_fractions)
        if len(y_rows[index]) < len(symbols):
            raise JMatProPropertyError(f"{name}: в Y меньше долей, чем site_fractions модели")
        sublattices: dict[int, dict[str, float]] = {}
        for column, symbol in enumerate(symbols):
            value = float(y_rows[index][column])
            if not np.isfinite(value) or value <= 0.0:
                continue
            sublattice_index = int(symbol.sublattice_index)
            species = symbol.species.name.upper()
            sublattices.setdefault(sublattice_index, {})[species] = (
                sublattices.setdefault(sublattice_index, {}).get(species, 0.0) + value
            )
        n_sub = len(model.constituents)
        try:
            ordered = [sublattices[index_] for index_ in range(n_sub)]
        except KeyError as error:
            raise JMatProPropertyError(f"{name}: в Y нет всех подрешёток") from error
        if name not in accum:
            accum[name] = {"amount": 0.0, "sites": [dict() for _ in range(n_sub)]}
        entry = accum[name]
        entry["amount"] += amount
        for sub_index, row in enumerate(ordered):
            target = entry["sites"][sub_index]
            for species, value in row.items():
                target[species] = target.get(species, 0.0) + amount * value
    result: list[EquilibriumPhase] = []
    for name in sorted(accum):
        entry = accum[name]
        amount = entry["amount"]
        if amount <= 0.0:
            continue
        sites = []
        for row in entry["sites"]:
            total = math.fsum(row.values())
            if total <= 0.0:
                raise JMatProPropertyError(f"{name}: пустая подрешётка в Y")
            sites.append({species: value / total for species, value in row.items()})
        result.append(EquilibriumPhase(name, amount, tuple(sites)))
    return tuple(result)


__all__ = [
    "SCHEMA", "DATA_DIR_ENV", "R_GAS", "TABLE_NAMES", "PROPERTY_TABLES",
    "PROPERTY_ALIASES", "PROPERTY_DISPLAY_NAMES", "JMatProPropertyError",
    "PropertyDataNotFound", "PropertyTemperatureError", "PropertyFunction",
    "PropertyParameter", "PropertyTable", "PropertyTableManifest",
    "properties_data_dir", "load_property_table", "load_manifest",
    "resolve_property_key", "normalize_site_fractions", "PhasePropertyValue",
    "phase_property", "EquilibriumPhase", "PhaseProperties", "AlloyPropertyValue",
    "EquilibriumPropertiesResult", "alloy_mixture", "calculate_equilibrium_properties",
    "hall_petch_strengthening", "phases_from_pycalphad",
]
