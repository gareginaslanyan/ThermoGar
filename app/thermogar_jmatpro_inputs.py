# -*- coding: utf-8 -*-
"""Единый слой «входы моделей от равновесия» (волна 28-Г).

По составу (масс.%) и температуре считает равновесие pycalphad на базах
JMatPro (``databases/jmatpro/*.tdb``; свои ``ni``/``al``/``fe`` передаются
тем же способом — через ``tdb_path``/``database``) и отдаёт фазовые доли, а
из них — входы уже написанных моделей:

====================================  ==========================================
вход                                   откуда
====================================  ==========================================
фазовые доли (NP, мольные)             pycalphad ``equilibrium`` (TDB JMatPro)
E, ν, G (и B для жидкости)             27-Б ``thermogar_jmatpro_properties``
σ_y (высокотемпературная прочность)    27-Д ``dHTSol`` + ``F_S`` (flow stress)
σp (back stress выделений)             27-В ``precipitate_back_stress``
SFE γ и ΔG = G_HCP − G_FCC             27-Е [В]-реконструкция (``sfe_from_gibbs``)
Ae1 / TMs / Aeq(T) (равновесная доля    27-З ``ReaustenitisationInputs``
  аустенита)
ΔG_PA(T), ΔG_FAA(T), f_P/f_F при Ae1    createIN 0x426f9e: определение
  (движущие силы реаустенитизации)      восстановлено статически [Н], числа —
                                        pycalphad equilibrium (``оценка``)
====================================  ==========================================

**Правило качества.**  Числа, которых нет в базе/конфиге и которые даёт
некалиброванная модель, помечаются ``quality == "оценка"`` (константа
:data:`QUALITY_ESTIMATE`); то, что прямо транскрибировано из данных JMatPro
7 или посчитано из TDB равновесием, — ``"данные"`` (:data:`QUALITY_DATA`).
Каждый вход сопровождается полем ``source`` (откуда он берётся).  Ничего не
подставляется «по памяти» и не выдумывается: SFE — [В]-модель 27-Е с
``coefficient=2.0`` (множитель 2 формы γ=2ρΔG+2σ по Olson–Cohen 1976,
Miodownik 1978, Allain 2004; сверка на чистых Ag/Cu — 28-З), σp без данных о
пределе текучести выделений — 0 (нижняя оценка), ΔG(T) — разность энергий
Гиббса фаз из TDB.

**Граница применимости.**  Модуль — тонкая обёртка над 27-Б…27-З: он не
добавляет новых физических формул, а связывает равновесие с их входами.
Равновесие и ΔG считаются pycalphad на выбранной базе; точность зависит от
набора фаз, ``pdens`` и самой TDB (все ограничения 27-А остаются: ``FE4N``
исключён в pycalphad 0.11.2 и т.п.).
"""
from __future__ import annotations

from dataclasses import dataclass, field
from functools import lru_cache
import math
from pathlib import Path
from typing import Any, Iterable, Mapping, Sequence

ROOT = Path(__file__).resolve().parent.parent
JMATPRO_DB_DIR = ROOT / "databases" / "jmatpro"

QUALITY_DATA = "данные"
QUALITY_ESTIMATE = "оценка"

ATTRIBUTION = (
    "JMatPro 7, Sente Software Ltd. (databases/jmatpro/*.tdb; "
    "configs/jmatpro_properties, configs/jmatpro_flow, configs/jmatpro_creep, "
    "configs/jmatpro_sfe, configs/jmatpro_reaus). The right holder allowed use "
    "of the data in ThermoGar with attribution in the user guide (JMatPro "
    "Reverse, PERENOS_FUNKCIONALA.md, section 3)."
)

#: имя семейства JMatPro -> файл в databases/jmatpro/
FAMILY_TDB: dict[str, str] = {
    "fe": "Fe.tdb",
    "ni": "Ni.tdb",
    "al": "Al.tdb",
    "co": "Co.tdb",
    "mg": "Mg.tdb",
    "ti": "Ti.tdb",
    "zr": "Zr.tdb",
    "solder": "Solder.tdb",
    "ci": "ci.tdb",
    "gs": "gs.tdb",
    "ss": "ss.tdb",
}

#: pycalphad-фаза -> область str_comp.def (для dHTSol 27-Д)
PHASE_TO_AREA: dict[str, str] = {
    "FCC_A1": "FCC",
    "BCC_A2": "BCC-FE",
    "HCP_A3": "HCP-TI",
}

#: элементы, которые исключаются из «подстановочного» состава для SFE/ΔG
INTERSTITIAL_ELEMENTS: frozenset[str] = frozenset(
    {"C", "N", "B", "O", "H", "S", "P"}
)

#: фазы, достаточные для аустенитной стали (316L при 900 °C даёт
#: FCC_A1 + CHI_A12 + M23C6 — те же доли, что полный набор 27-Б из 19 фаз).
STEEL_PHASES_DEFAULT: tuple[str, ...] = ("FCC_A1", "BCC_A2", "M23C6", "CHI_A12")

MATRIX_PHASES: tuple[str, ...] = ("FCC_A1", "BCC_A2", "HCP_A3")


class InputsModelError(ValueError):
    """Ошибка входов/моделей слоя «входы от равновесия»."""


class InputsDataError(InputsModelError):
    """Недоступны таблицы/базы, нужные для расчёта входа."""


def _finite(value: Any, name: str) -> float:
    try:
        number = float(value)
    except (TypeError, ValueError) as error:
        raise InputsModelError(f"{name} не число: {value!r}") from error
    if not math.isfinite(number):
        raise InputsModelError(f"{name} не конечно: {value!r}")
    return number


# ---------------------------------------------------------------------------
# базы и состав
# ---------------------------------------------------------------------------
def resolve_tdb_path(
    *,
    family: str | None = None,
    tdb_path: str | Path | None = None,
) -> Path:
    """Путь к TDB: ``tdb_path`` > ``family`` (имя в databases/jmatpro)."""
    if tdb_path is not None:
        path = Path(tdb_path).resolve()
        if not path.is_file():
            raise InputsDataError(f"Нет TDB: {path}")
        return path
    if family is None:
        family = "fe"
    key = str(family).strip().lower()
    if key not in FAMILY_TDB:
        raise InputsDataError(
            f"Неизвестное семейство JMatPro {family!r}; есть {sorted(FAMILY_TDB)}"
        )
    path = JMATPRO_DB_DIR / FAMILY_TDB[key]
    if not path.is_file():
        raise InputsDataError(f"Нет TDB JMatPro: {path}")
    return path


@lru_cache(maxsize=16)
def _database_from_path(tdb_path: str):
    from pycalphad import Database  # лениво: модуль импортируется без pycalphad

    return Database(tdb_path)


def jmatpro_database(
    *,
    family: str | None = None,
    tdb_path: str | Path | None = None,
):
    """pycalphad ``Database`` для базы JMatPro (ленивый импорт pycalphad).

    Свои базы ``ni``/``al``/``fe`` передаются тем же способом, что и в
    приложении: ``tdb_path=databases/converted/fe/…thermogar.tdb`` или уже
    загруженным ``database=...`` в расчётные функции.
    """
    return _database_from_path(str(resolve_tdb_path(family=family, tdb_path=tdb_path)))


def mass_to_mole(composition_wt: Mapping[str, float], database) -> dict[str, float]:
    """Массовые проценты → мольные доли (масса элемента из ``refstates`` TDB)."""
    moles: dict[str, float] = {}
    for element, raw in composition_wt.items():
        value = _finite(raw, f"composition_wt[{element!r}]")
        if value < 0.0:
            raise InputsModelError(f"composition_wt[{element!r}] < 0")
        if value == 0.0:
            continue
        element = str(element).strip().upper()
        if element == "VA":
            continue
        try:
            mass = float(database.refstates[element]["mass"])
        except KeyError as error:
            raise InputsDataError(f"В TDB нет элемента {element!r}") from error
        moles[element] = value / mass
    total = math.fsum(moles.values())
    if total <= 0.0:
        raise InputsModelError("пустой состав (все доли <= 0)")
    return {element: number / total for element, number in sorted(moles.items())}


def balance_element(mole_fractions: Mapping[str, float]) -> str:
    """Элемент-баланс для условий pycalphad: FE, если есть, иначе максимум."""
    mole = {str(k).upper(): float(v) for k, v in mole_fractions.items()}
    if "FE" in mole:
        return "FE"
    return max(mole, key=lambda key: mole[key])


def substitutional_composition(
    composition_wt: Mapping[str, float],
    *,
    drop: Iterable[str] = INTERSTITIAL_ELEMENTS,
) -> dict[str, float]:
    """Состав без межфазных/лёгких элементов (для SFE/ΔG по подрешётке замещения)."""
    excluded = {str(x).strip().upper() for x in drop}
    result = {
        str(k).strip().upper(): _finite(v, f"composition_wt[{k!r}]")
        for k, v in composition_wt.items()
        if str(k).strip().upper() not in excluded and _finite(v, f"composition_wt[{k!r}]") > 0.0
    }
    if not result:
        raise InputsModelError("после исключения межфазных элементов состав пуст")
    return result


# ---------------------------------------------------------------------------
# равновесие
# ---------------------------------------------------------------------------
@dataclass(frozen=True)
class EquilibriumRun:
    """Результат равновесия: доли фаз и фазы с подрешёточными составами."""

    temperature_k: float
    composition_wt: dict[str, float]
    mole_fractions: dict[str, float]
    phase_fractions: dict[str, float]
    phases: tuple[Any, ...]  # EquilibriumPhase из 27-Б (мольные доли NP + Y)
    tdb: str
    database: Any = field(repr=False, compare=False)
    equilibrium_result: Any = field(repr=False, compare=False)

    def dominant_phase(self) -> str:
        return max(self.phase_fractions, key=lambda key: self.phase_fractions[key])


def run_equilibrium(
    composition_wt: Mapping[str, float],
    temperature_k: float,
    *,
    database=None,
    family: str | None = "fe",
    tdb_path: str | Path | None = None,
    phases: Sequence[str] = STEEL_PHASES_DEFAULT,
    pdens: int = 150,
) -> EquilibriumRun:
    """Равновесие pycalphad по составу (масс.%) и T; фазы и доли NP.

    Параметры
    ----------
    composition_wt:
        Состав в масс.%.  Если ``FE`` не задан, он дополняется до 100 %.
    database:
        Уже загруженная ``pycalphad.Database`` (например, своя ``ni``/``fe``);
        если ``None`` — база по ``family``/``tdb_path``.
    phases:
        Список фаз для ``equilibrium``.  По умолчанию достаточный для
        аустенитной стали набор (FCC_A1, BCC_A2, M23C6, CHI_A12).
    pdens:
        Плотность сетки ``equilibrium`` (150 — быстрый и точный вариант для
        набора по умолчанию; полный набор 27-Б из 19 фаз использовал 500).
    """
    from pycalphad import equilibrium, variables as v  # ленивый импорт
    import numpy as np

    t = _finite(temperature_k, "temperature_k")
    if t <= 0.0:
        raise InputsModelError("temperature_k должно быть > 0 K")
    if database is None:
        database = jmatpro_database(family=family, tdb_path=tdb_path)
        resolved_tdb = str(resolve_tdb_path(family=family, tdb_path=tdb_path))
    else:
        resolved_tdb = str(tdb_path) if tdb_path is not None else (
            f"переданная база ({family or 'database'})"
        )
    comp = {
        str(k).strip().upper(): _finite(v_, f"composition_wt[{k!r}]")
        for k, v_ in composition_wt.items()
        if _finite(v_, f"composition_wt[{k!r}]") > 0.0
    }
    comp.pop("VA", None)
    if "FE" not in comp:
        known = math.fsum(comp.values())
        if known > 100.0 + 1e-9:
            raise InputsModelError("сумма состава > 100 %")
        comp["FE"] = 100.0 - known
    mole = mass_to_mole(comp, database)
    # 30-Ж: компоненты — только элементы с ненулевой долей. Заполнитель
    # баланса стали `FE` с долей 0.0 (для чистого Ni) не должен попадать в
    # компоненты: иначе у pycalphad появляется лишняя степень свободы и
    # равновесие чистого элемента падает «Number of degrees of freedom is
    # not zero» (pycalphad/core/starting_point.py).
    components = sorted(mole) + ["VA"]
    balance = balance_element(mole)
    conditions = {v.N: 1.0, v.P: 101325.0, v.T: t}
    for element, value in mole.items():
        if element != balance:
            conditions[v.X(element)] = value
    phase_list = [str(p) for p in phases]
    result = equilibrium(database, components, phase_list, conditions,
                         calc_opts={"pdens": int(pdens)})
    phase_names = np.asarray(result.Phase.values, dtype=str).ravel()
    amounts = np.asarray(result.NP.values, dtype=float).ravel()
    fractions: dict[str, float] = {}
    for name, amount in zip(phase_names, amounts):
        key = str(name).strip().upper()
        if not key or key == "NAN" or not np.isfinite(amount):
            continue
        value = float(amount)
        if value <= 0.0:
            continue
        # N=1 → доли в [0,1]; крошечный вылет за 1 — шум pycalphad
        value = min(max(value, 0.0), 1.0)
        fractions[key] = fractions.get(key, 0.0) + value
    if not fractions:
        raise InputsDataError("равновесие не дало ни одной фазы с положительной долей")
    # доли фаз с подрешёточными составами — через 27-Б
    from thermogar_jmatpro_properties import phases_from_pycalphad

    phase_items = phases_from_pycalphad(database, result, components)
    return EquilibriumRun(
        t, dict(sorted(comp.items())), mole, dict(sorted(fractions.items())),
        tuple(phase_items), resolved_tdb, database, result,
    )


# ---------------------------------------------------------------------------
# входы 27-Б: E, ν, G, B
# ---------------------------------------------------------------------------
@dataclass(frozen=True)
class Moduli:
    """E, ν, G (и B) матричной фазы и смеси по фазам (27-Б)."""

    phase: str
    youngs_modulus_gpa: float | None
    poissons_ratio: float | None
    shear_modulus_gpa: float | None
    bulk_modulus_gpa: float | None
    alloy_youngs_modulus_gpa: float | None
    alloy_poissons_ratio: float | None
    note: str = ""


def _matrix_phase(run: EquilibriumRun) -> Any:
    """Матричная фаза: с наибольшей долей среди FCC_A1/BCC_A2/HCP_A3."""
    best = None
    best_fraction = -1.0
    for item in run.phases:
        name = getattr(item, "phase", None) or str(item)
        if name.upper() not in MATRIX_PHASES:
            continue
        fraction = float(getattr(item, "phase_fraction", 0.0))
        if fraction > best_fraction:
            best = item
            best_fraction = fraction
    if best is None:
        raise InputsDataError("среди фаз нет матричной (FCC_A1/BCC_A2/HCP_A3)")
    return best


def moduli(run: EquilibriumRun, *, data_dir: str | Path | None = None) -> Moduli:
    """E, ν, G матричной фазы из 27-Б (G = E/(2(1+ν)), как в 27-В).

    ``bulk_modulus`` в CDB 27-Б задан только для LIQUID, поэтому для твёрдой
    матрицы ``bulk_modulus_gpa is None`` (не выдумывается).
    """
    from thermogar_jmatpro_creep import elastic_moduli_from_27b
    from thermogar_jmatpro_properties import (
        alloy_mixture, phase_property, PropertyDataNotFound,
    )

    matrix = _matrix_phase(run)
    t = run.temperature_k
    try:
        em = elastic_moduli_from_27b(
            matrix.phase, matrix.site_fractions, t, props_data_dir=data_dir)
    except PropertyDataNotFound as error:
        raise InputsDataError(f"Таблицы 27-Б недоступны: {error}") from error
    b_value = phase_property("bulk_modulus", matrix.phase, matrix.site_fractions, t,
                             data_dir=data_dir)
    try:
        alloy_e = alloy_mixture("youngs_modulus", run.phases, t, data_dir=data_dir)
        alloy_nu = alloy_mixture("poissons_ratio", run.phases, t, data_dir=data_dir)
    except PropertyDataNotFound as error:
        raise InputsDataError(f"Таблицы 27-Б недоступны: {error}") from error
    bulk = float(b_value.value) if b_value.value is not None else None
    note = "E, ν — CEF-сумма 27-Б по матричной фазе; G = E/(2(1+ν)); B — только LIQUID"
    return Moduli(
        matrix.phase, float(em.E_GPa), float(em.nu), float(em.G_GPa), bulk,
        (float(alloy_e.value) if alloy_e.value is not None else None),
        (float(alloy_nu.value) if alloy_nu.value is not None else None),
        note,
    )


# ---------------------------------------------------------------------------
# вход 27-Д: σ_y (dHTSol) и вход 27-В: σp (back stress)
# ---------------------------------------------------------------------------
def yield_strength_mpa(run: EquilibriumRun, *, data_dir: str | Path | None = None) -> float:
    """σ_y(T) по 27-Д: ``F_S`` (CEF, RT) → ``dHTSol`` (высокотемпературная).

    ``reference_strength_mpa`` = :func:`thermogar_jmatpro_flow.solid_solution_flow_stress`
    по матричной фазе; затем
    :func:`thermogar_jmatpro_flow.high_temperature_solid_solution_strength`
    по области str_comp.def (FCC_A1 → ``FCC``, BCC_A2 → ``BCC-FE``,
    HCP_A3 → ``HCP-TI``).
    """
    from thermogar_jmatpro_flow import (
        solid_solution_flow_stress, high_temperature_solid_solution_strength,
        FlowModelError,
    )

    matrix = _matrix_phase(run)
    area = PHASE_TO_AREA.get(matrix.phase.upper())
    if area is None:
        raise InputsDataError(
            f"для фазы {matrix.phase} нет области str_comp.def (dHTSol)")
    try:
        fs = solid_solution_flow_stress(matrix.phase, matrix.site_fractions,
                                        data_dir=data_dir)
    except FlowModelError as error:
        raise InputsDataError(f"F_S 27-Д недоступно: {error}") from error
    first = dict(matrix.site_fractions[0])
    elements = [key for key in first if key != "VA"]
    fractions = [first[key] for key in elements]
    try:
        return float(high_temperature_solid_solution_strength(
            run.temperature_k, fs.sigma_mpa, area, elements, fractions,
            data_dir=data_dir))
    except FlowModelError as error:
        raise InputsDataError(f"dHTSol 27-Д недоступно: {error}") from error


def back_stress_mpa(run: EquilibriumRun, *, data_dir: str | Path | None = None) -> float:
    """σp по 27-В: Σ (0.33 + 2·f⁴)·YS выделений.

    Без данных о пределе текучести выделений (в 27-Б/27-Д их нет) список
    выделений пуст → σp = 0 (нижняя оценка, ``quality == "оценка"``).
    """
    from thermogar_jmatpro_creep import precipitate_back_stress

    return float(precipitate_back_stress((), data_dir=data_dir))


# ---------------------------------------------------------------------------
# ΔG и SFE (27-Е, [В])
# ---------------------------------------------------------------------------
def phase_gibbs_molar(
    database,
    components: Sequence[str],
    phase: str,
    temperature_k: float,
    mole_fractions: Mapping[str, float],
    *,
    pdens: int = 100,
) -> float:
    """Энергия Гиббса одной фазы (Дж/моль атомов) при заданном составе и T.

    ``equilibrium`` с единственной фазой возвращает GM фазы при её внутреннем
    равновесии подрешёток при заданном валовом составе — это и есть Gibbs
    фазы для сравнения FCC/HCP (SFE) и FCC/BCC (движущая сила).
    """
    from pycalphad import equilibrium, variables as v
    import numpy as np

    t = _finite(temperature_k, "temperature_k")
    comps = [str(c) for c in components]
    mole = {str(k).upper(): float(val) for k, val in mole_fractions.items()}
    balance = balance_element(mole)
    conditions = {v.N: 1.0, v.P: 101325.0, v.T: t}
    for element, value in mole.items():
        if element != balance:
            conditions[v.X(element)] = value
    result = equilibrium(database, comps, [str(phase)], conditions,
                         calc_opts={"pdens": int(pdens)})
    gm = np.asarray(result.GM.values, dtype=float).ravel()
    finite = gm[np.isfinite(gm)]
    if finite.size == 0:
        raise InputsDataError(f"pycalphad: нет конечных GM для {phase} при {t} K")
    if finite.size > 1 and float(finite.max() - finite.min()) > 1e-6 * max(
            1.0, abs(float(finite[0]))):
        raise InputsDataError(
            f"pycalphad: для {phase} при {t} K получено {finite.size} разных GM")
    return float(finite.mean())


@dataclass(frozen=True)
class SfeValue:
    """[В] SFE сплава: ΔG = G_HCP − G_FCC и γ по 27-Е."""

    temperature_k: float
    g_fcc_j_mol: float
    g_hcp_j_mol: float
    delta_g_j_mol: float
    molar_volume_m3_mol: float
    sfe_j_m2: float
    coefficient: float
    quality: str = QUALITY_ESTIMATE
    note: str = (
        "[В] 27-Е: γ = coefficient·(G_HCP − G_FCC)/A_111 + 2σ, coefficient=2.0 "
        "(Olson–Cohen 1976 / Miodownik 1978 / Allain 2004; сверка на чистых "
        "Ag/Cu — 28-З); сверки с JMatPro FaultBox нет"
    )


def alloy_sfe(
    composition_wt: Mapping[str, float],
    temperature_k: float,
    *,
    database=None,
    family: str | None = "fe",
    tdb_path: str | Path | None = None,
    molar_volume_m3_mol: float | None = None,
    coefficient: float = 2.0,
) -> SfeValue:
    """[В] SFE сплава по 27-Е: разность Гиббса HCP−FCC на подстановочном составе.

    Состав берётся без межфазных элементов (``INTERSTITIAL_ELEMENTS``), так
    как в простой модели ρ·ΔG межфазный углерод в (111) не входит.  ``Vm`` —
    молярный объём FCC_A1 из 27-Б (можно передать готовым или он берётся из
    равновесия в :func:`equilibrium_inputs`).  ``coefficient`` по умолчанию
    2.0 (множитель 2 формы γ=2ρΔG+2σ, 28-З).  Результат помечен
    ``quality == "оценка"``.
    """
    from thermogar_jmatpro_sfe import sfe_from_gibbs

    t = _finite(temperature_k, "temperature_k")
    if database is None:
        database = jmatpro_database(family=family, tdb_path=tdb_path)
    sub = substitutional_composition(composition_wt)
    mole = mass_to_mole(sub, database)
    components = sorted(sub) + ["VA"]
    g_fcc = phase_gibbs_molar(database, components, "FCC_A1", t, mole)
    g_hcp = phase_gibbs_molar(database, components, "HCP_A3", t, mole)
    if molar_volume_m3_mol is None:
        raise InputsDataError(
            "нужен molar_volume_m3_mol (Vm FCC_A1 из 27-Б) — передайте его "
            "явно или используйте equilibrium_inputs()")
    vm = _finite(molar_volume_m3_mol, "molar_volume_m3_mol")
    if vm <= 0.0:
        raise InputsModelError("molar_volume_m3_mol должно быть > 0")
    gamma = float(sfe_from_gibbs(g_fcc, g_hcp, vm, coefficient=coefficient))
    return SfeValue(t, g_fcc, g_hcp, g_hcp - g_fcc, vm, gamma, float(coefficient))


def sfe_delta_g_table(
    composition_wt: Mapping[str, float],
    temperatures_k: Iterable[float],
    *,
    database=None,
    family: str | None = "fe",
    tdb_path: str | Path | None = None,
    molar_volume_m3_mol: float | None = None,
    coefficient: float = 2.0,
) -> list[SfeValue]:
    """Таблица ΔG(T) = G_HCP − G_FCC и γ(T) по 27-Е ([В], ``оценка``).

    Если ``molar_volume_m3_mol`` не задан, он подставляется один раз — из
    ``equilibrium_inputs`` при первой температуре (Vm FCC_A1, слабо зависит
    от T).  Каждая строка — :class:`SfeValue` с ``quality == "оценка"``.
    """
    temps = [_finite(v, "temperatures_k") for v in temperatures_k]
    if not temps:
        raise InputsModelError("temperatures_k пуст")
    if database is None:
        database = jmatpro_database(family=family, tdb_path=tdb_path)
    if molar_volume_m3_mol is None:
        first = equilibrium_inputs(composition_wt, temps[0], database=database,
                                   family=family, tdb_path=tdb_path)
        vm = first.sfe.molar_volume_m3_mol
    else:
        vm = float(molar_volume_m3_mol)
    rows: list[SfeValue] = []
    for t in temps:
        rows.append(alloy_sfe(composition_wt, t, database=database,
                              molar_volume_m3_mol=vm, coefficient=coefficient))
    return rows


# ---------------------------------------------------------------------------
# сводный результат
# ---------------------------------------------------------------------------
@dataclass(frozen=True)
class EquilibriumInputs:
    """Все входы моделей при одной (состав, T)."""

    temperature_k: float
    composition_wt: dict[str, float]
    phase_fractions: dict[str, float]
    matrix_phase: str
    youngs_modulus_gpa: float | None
    poissons_ratio: float | None
    shear_modulus_gpa: float | None
    bulk_modulus_gpa: float | None
    sigma_y_mpa: float | None
    sigma_p_mpa: float | None
    sfe: SfeValue | None
    quality: dict[str, str]
    sources: dict[str, str]

    def as_dict(self) -> dict[str, Any]:
        return {
            "temperature_k": self.temperature_k,
            "composition_wt": dict(self.composition_wt),
            "phase_fractions": dict(self.phase_fractions),
            "matrix_phase": self.matrix_phase,
            "youngs_modulus_gpa": self.youngs_modulus_gpa,
            "poissons_ratio": self.poissons_ratio,
            "shear_modulus_gpa": self.shear_modulus_gpa,
            "bulk_modulus_gpa": self.bulk_modulus_gpa,
            "sigma_y_mpa": self.sigma_y_mpa,
            "sigma_p_mpa": self.sigma_p_mpa,
            "sfe_j_m2": self.sfe.sfe_j_m2 if self.sfe else None,
            "sfe_delta_g_j_mol": self.sfe.delta_g_j_mol if self.sfe else None,
            "quality": dict(self.quality),
            "sources": dict(self.sources),
        }


def equilibrium_inputs(
    composition_wt: Mapping[str, float],
    temperature_k: float,
    *,
    database=None,
    family: str | None = "fe",
    tdb_path: str | Path | None = None,
    phases: Sequence[str] = STEEL_PHASES_DEFAULT,
    pdens: int = 150,
    compute_sfe: bool = True,
    sfe_coefficient: float = 2.0,
    data_dir: str | Path | None = None,
) -> EquilibriumInputs:
    """Все входы моделей для одного (состав, T).

    Считает равновесие, затем E/ν/G/B (27-Б), σ_y (27-Д), σp (27-В) и, при
    ``compute_sfe=True``, SFE/ΔG (27-Е [В]).  Поля ``quality``/``sources``
    документируют, что откуда и что помечено ``оценка``.
    """
    run = run_equilibrium(composition_wt, temperature_k, database=database,
                          family=family, tdb_path=tdb_path, phases=phases,
                          pdens=pdens)
    mod = moduli(run, data_dir=data_dir)
    sigma_y = yield_strength_mpa(run, data_dir=data_dir)
    sigma_p = back_stress_mpa(run, data_dir=data_dir)
    quality: dict[str, str] = {
        "phase_fractions": QUALITY_DATA,
        "youngs_modulus": QUALITY_DATA,
        "poissons_ratio": QUALITY_DATA,
        "shear_modulus": QUALITY_DATA,
        "bulk_modulus": QUALITY_DATA,
        "sigma_y": QUALITY_DATA,
        "sigma_p": QUALITY_ESTIMATE,
    }
    sources: dict[str, str] = {
        "phase_fractions": "pycalphad equilibrium на " + run.tdb,
        "youngs_modulus": "27-Б phase_property YOUNGS_MODULUS (CDB JMatPro)",
        "poissons_ratio": "27-Б phase_property POISSONS_RATIO (CDB JMatPro)",
        "shear_modulus": "G = E/(2(1+nu)) из E, nu (27-Б; как в 27-В)",
        "bulk_modulus": "27-Б BULK_MODULUS (в CDB только LIQUID)",
        "sigma_y": "27-Д dHTSol на F_S (Flow_Stress.CDB, CEF)",
        "sigma_p": "27-В precipitate_back_stress; без YS выделений = 0 (нижняя оценка)",
    }
    sfe_value: SfeValue | None = None
    if compute_sfe:
        matrix = _matrix_phase(run)
        from thermogar_jmatpro_properties import phase_property

        vm = phase_property("molar_volume", matrix.phase, matrix.site_fractions,
                            run.temperature_k, data_dir=data_dir)
        if vm.value is None:
            raise InputsDataError(
                f"27-Б: нет молярного объёма {matrix.phase} при {run.temperature_k} K")
        sfe_value = alloy_sfe(composition_wt, run.temperature_k, database=run.database,
                              family=family, tdb_path=tdb_path,
                              molar_volume_m3_mol=float(vm.value),
                              coefficient=sfe_coefficient)
        quality["sfe"] = QUALITY_ESTIMATE
        quality["sfe_delta_g"] = QUALITY_ESTIMATE
        sources["sfe"] = "27-Е [В] sfe_from_gibbs: γ = coefficient·(G_HCP−G_FCC)/A_111"
        sources["sfe_delta_g"] = "27-Е [В]: ΔG = G_HCP − G_FCC из TDB (pycalphad)"
    return EquilibriumInputs(
        run.temperature_k, run.composition_wt, run.phase_fractions,
        mod.phase, mod.youngs_modulus_gpa, mod.poissons_ratio,
        mod.shear_modulus_gpa, mod.bulk_modulus_gpa, sigma_y, sigma_p,
        sfe_value, quality, sources,
    )


def equilibrium_inputs_table(
    composition_wt: Mapping[str, float],
    temperatures_k: Iterable[float],
    *,
    database=None,
    family: str | None = "fe",
    tdb_path: str | Path | None = None,
    phases: Sequence[str] = STEEL_PHASES_DEFAULT,
    pdens: int = 150,
    compute_sfe: bool = True,
    sfe_coefficient: float = 2.0,
    data_dir: str | Path | None = None,
) -> list[EquilibriumInputs]:
    """Сводная таблица входов по сетке температур."""
    if database is None:
        database = jmatpro_database(family=family, tdb_path=tdb_path)
    return [
        equilibrium_inputs(composition_wt, t, database=database, family=family,
                           tdb_path=tdb_path, phases=phases, pdens=pdens,
                           compute_sfe=compute_sfe, sfe_coefficient=sfe_coefficient,
                           data_dir=data_dir)
        for t in temperatures_k
    ]


# ---------------------------------------------------------------------------
# входы 27-З: Ae1 / TMs / Aeq(T)
# ---------------------------------------------------------------------------
@dataclass(frozen=True)
class ReaustenitisationEquilibriumInputs:
    """Равновесная часть ``ReaustenitisationInputs`` (27-З) из pycalphad.

    ``ae1_k`` (TPs) и ``full_austenite_k`` (TMs) — эвристики по доле FCC
    (помечены ``оценка``, как TPs в 27-Г); ``a_eq`` и доли — равновесие
    (``данные``).  Движущие силы ``dG_PA``/``dG_FAA`` здесь НЕ вычисляются:
    в 27-З это значения ``createIN`` (закрытая термобиблиотека JMatPro, [ ? ]),
    их нужно подавать отдельно.
    """

    ae1_k: float | None
    full_austenite_k: float | None
    a_eq_temperature_k: tuple[float, ...]
    a_eq_fraction: tuple[float, ...]
    pearlite_fraction: float | None
    ferrite_fraction: float | None
    quality: dict[str, str]
    sources: dict[str, str]

    def as_dict(self) -> dict[str, Any]:
        return {
            "ae1_k": self.ae1_k,
            "full_austenite_k": self.full_austenite_k,
            "a_eq_temperature_k": list(self.a_eq_temperature_k),
            "a_eq_fraction": list(self.a_eq_fraction),
            "pearlite_fraction": self.pearlite_fraction,
            "ferrite_fraction": self.ferrite_fraction,
            "quality": dict(self.quality),
            "sources": dict(self.sources),
        }


def reaustenitisation_equilibrium_inputs(
    composition_wt: Mapping[str, float],
    *,
    database=None,
    family: str | None = "fe",
    tdb_path: str | Path | None = None,
    phases: Sequence[str] = ("FCC_A1", "BCC_A2", "CEMENTITE", "M23C6", "CHI_A12"),
    pdens: int = 150,
    start_temp_k: float = 1200.0,
    stop_temp_k: float = 700.0,
    step_k: float = 25.0,
    fcc_threshold: float = 0.01,
    full_austenite_threshold: float = 0.999,
) -> ReaustenitisationEquilibriumInputs:
    """Ae1, TMs (полный аустенит) и таблица Aeq(T) из равновесия (27-З).

    Сканирует T сверху вниз и считает равновесную мольную долю FCC_A1:

    * ``full_austenite_k`` (TMs) — нижняя T, где доля FCC ещё >=
      ``full_austenite_threshold`` (полный аустенит), при условии, что ниже
      доля действительно опускается ниже порога;
    * ``ae1_k`` (TPs/Ae1) — нижняя T, где доля FCC ещё >= ``fcc_threshold``,
      при условии, что ниже доля опускается ниже порога (аустенит распадается);
      если аустенит в интервале не распадается — ``None``;
    * ``a_eq`` — таблица (T, доля FCC) — оценка ``Aeq(T)``.

    Движущие силы ``_dGPA``/``_dGFAA`` не восстанавливаются: в 27-З это
    выход ``createIN`` ([ ? ]), их нужно подавать в
    ``ReaustenitisationInputs`` явно (см. docstring 27-З).
    """
    if database is None:
        database = jmatpro_database(family=family, tdb_path=tdb_path)
    start = _finite(start_temp_k, "start_temp_k")
    stop = _finite(stop_temp_k, "stop_temp_k")
    step = _finite(step_k, "step_k")
    if start <= stop or step <= 0.0:
        raise InputsModelError("нужно start_temp_k > stop_temp_k и step_k > 0")
    temps: list[float] = []
    fcc: list[float] = []
    t = start
    while t >= stop - 1e-9:
        run = run_equilibrium(composition_wt, t, database=database, family=family,
                              tdb_path=tdb_path, phases=phases, pdens=pdens)
        fcc_fraction = run.phase_fractions.get("FCC_A1", 0.0)
        temps.append(t)
        fcc.append(fcc_fraction)
        t -= step
    ascending = sorted(zip(temps, fcc))

    def _lower_boundary(threshold: float) -> float | None:
        """Минимальная T, где доля >= порога, если ниже доля < порога (граница поля)."""
        above = [(temp, fraction) for temp, fraction in ascending
                 if fraction >= threshold]
        if not above:
            return None
        lowest = min(temp for temp, _ in above)
        if any(temp < lowest and fraction < threshold
               for temp, fraction in ascending):
            return lowest
        return None

    full_austenite = _lower_boundary(full_austenite_threshold)
    ae1 = _lower_boundary(fcc_threshold)
    # доли перлита/феррита чуть ниже Ae1 (если Ae1 найдено)
    pearlite = None
    ferrite = None
    if ae1 is not None:
        below = ae1 - step
        run_below = run_equilibrium(composition_wt, below, database=database,
                                    family=family, tdb_path=tdb_path,
                                    phases=phases, pdens=pdens)
        pearlite = run_below.phase_fractions.get("CEMENTITE")
        ferrite = run_below.phase_fractions.get("BCC_A2")
    quality = {
        "ae1": QUALITY_ESTIMATE,
        "full_austenite": QUALITY_ESTIMATE,
        "a_eq": QUALITY_DATA,
        "pearlite_fraction": QUALITY_DATA,
        "ferrite_fraction": QUALITY_DATA,
    }
    sources = {
        "ae1": "эвристика по доле FCC_A1 (порог), как TPs в 27-Г",
        "full_austenite": "эвристика по доле FCC_A1 >= порога",
        "a_eq": "равновесная мольная доля FCC_A1 (pycalphad)",
        "pearlite_fraction": "равновесная доля CEMENTITE ниже Ae1 (pycalphad)",
        "ferrite_fraction": "равновесная доля BCC_A2 ниже Ae1 (pycalphad)",
    }
    return ReaustenitisationEquilibriumInputs(
        ae1, full_austenite, tuple(temps), tuple(fcc), pearlite, ferrite,
        quality, sources,
    )


# ---------------------------------------------------------------------------
# входы 27-З / 30-А: движущие силы ΔG_PA и ΔG_FAA (createIN -> pycalphad)
# ---------------------------------------------------------------------------
CREATEIN_DRIVING_DEFINITION_PATH = (
    ROOT / "configs" / "jmatpro_reaus" / "createin_driving.json"
)

#: родная сетка _dGTemp в createIN: 1373.15 -> 873.15 K шагом -2.0 K, 251 точка
REAUS_NATIVE_GRID_START_K = 1373.15
REAUS_NATIVE_GRID_STOP_K = 873.15
REAUS_NATIVE_GRID_STEP_K = -2.0
REAUS_NATIVE_GRID_COUNT = 251

#: сетка pycalphad-замены (осознанно грубее: 21 точка вместо 251)
REAUS_DRIVING_GRID_START_K = 873.15
REAUS_DRIVING_GRID_STOP_K = 1373.15
REAUS_DRIVING_GRID_STEP_K = 25.0

#: фазы pycalphad для входа реаустенитизации (как в 28-Г)
REAUS_KINETIC_PHASES: tuple[str, ...] = (
    "FCC_A1", "BCC_A2", "CEMENTITE", "M23C6", "CHI_A12",
)


@lru_cache(maxsize=1)
def createin_driving_definition() -> dict[str, Any]:
    """Прочитать ``configs/jmatpro_reaus/createin_driving.json`` (статика 30-А).

    В JSON — адреса/константы/формулы восстановленного из ``createIN``
    определения ``_dGPA``/``_dGFAA`` (REA 6.9.0 + Ghidra 12.2 + capstone).
    Числа сюда не подставляются: определения величин — из PE, значения —
    расчёт pycalphad в :func:`reaustenitisation_driving_forces`.
    """
    import json

    try:
        return json.loads(CREATEIN_DRIVING_DEFINITION_PATH.read_text(encoding="utf-8"))
    except FileNotFoundError as error:
        raise InputsDataError(
            f"нет определения createIN: {CREATEIN_DRIVING_DEFINITION_PATH}") from error
    except (OSError, ValueError) as error:
        raise InputsDataError(
            f"не читается определение createIN: {CREATEIN_DRIVING_DEFINITION_PATH}: {error}"
        ) from error


def _temperature_grid(start: float, stop: float, step: float) -> tuple[float, ...]:
    """Включительная равномерная сетка T (по возрастанию)."""
    start = _finite(start, "start")
    stop = _finite(stop, "stop")
    step = _finite(step, "step")
    if step <= 0.0:
        raise InputsModelError("шаг сетки T должен быть > 0")
    if stop < start:
        start, stop = stop, start
    if stop - start < 1e-9:
        raise InputsModelError("нужен диапазон T ненулевой длины")
    count = int(math.floor((stop - start) / step + 1e-9))
    values = [start + i * step for i in range(count + 1)]
    if stop - values[-1] > 1e-6 * max(1.0, abs(stop)):
        values.append(stop)
    return tuple(float(v) for v in values)


def _reaustenitisation_composition(
    composition_wt: Mapping[str, float], database
) -> tuple[dict[str, float], dict[str, float], list[str], str]:
    """Состав (масс.%), мольные доли, компоненты и баланс для pycalphad."""
    comp = {
        str(k).strip().upper(): _finite(v, f"composition_wt[{k!r}]")
        for k, v in composition_wt.items()
        if _finite(v, f"composition_wt[{k!r}]") > 0.0
    }
    comp.pop("VA", None)
    if "FE" not in comp:
        known = math.fsum(comp.values())
        if known > 100.0 + 1e-9:
            raise InputsModelError("сумма состава > 100 %")
        comp["FE"] = 100.0 - known
    mole = mass_to_mole(comp, database)
    components = sorted(comp) + ["VA"]
    return comp, mole, components, balance_element(mole)


def _conditions_pycalphad(mole: Mapping[str, float], temperature_k: float, balance: str):
    from pycalphad import variables as v

    conditions = {v.N: 1.0, v.P: 101325.0, v.T: float(temperature_k)}
    for element, value in mole.items():
        if element != balance:
            conditions[v.X(element)] = value
    return conditions


def _equilibrium_gibbs_and_fractions(
    database,
    components: Sequence[str],
    mole: Mapping[str, float],
    phases: Sequence[str],
    temperature_k: float,
    *,
    pdens: int = 150,
) -> tuple[float, dict[str, float]]:
    """GM равновесного набора фаз (Дж/моль) и мольные доли фаз (NP)."""
    from pycalphad import equilibrium
    import numpy as np

    t = _finite(temperature_k, "temperature_k")
    conditions = _conditions_pycalphad(mole, t, balance_element(mole))
    result = equilibrium(
        database, [str(c) for c in components], [str(p) for p in phases],
        conditions, calc_opts={"pdens": int(pdens)},
    )
    gm = np.asarray(result.GM.values, dtype=float).ravel()
    finite = gm[np.isfinite(gm)]
    if finite.size == 0:
        raise InputsDataError(
            f"pycalphad: нет конечных GM для {tuple(phases)} при {t} K")
    mean = float(finite.mean())
    if finite.size > 1 and float(finite.max() - finite.min()) > 1e-6 * max(
            1.0, abs(mean)):
        raise InputsDataError(
            f"pycalphad: для {tuple(phases)} при {t} K получено "
            f"{finite.size} разных GM")
    phase_names = np.asarray(result.Phase.values, dtype=str).ravel()
    amounts = np.asarray(result.NP.values, dtype=float).ravel()
    fractions: dict[str, float] = {}
    for name, amount in zip(phase_names, amounts):
        key = str(name).strip().upper()
        if not key or key == "NAN" or not np.isfinite(amount):
            continue
        value = min(max(float(amount), 0.0), 1.0)
        if value <= 0.0:
            continue
        fractions[key] = fractions.get(key, 0.0) + value
    return mean, dict(sorted(fractions.items()))


# Кэш GM: TDB JMatPro читается один раз (lru_cache _database_from_path), а
# equilibrium для одного (база, состав, T, фазы, pdens) не повторяется.
_GM_CACHE: dict[tuple[Any, ...], tuple[Any, float, dict[str, float]]] = {}
_GM_CACHE_MAX = 4096


def _gm_single_phase(
    database, components: Sequence[str], phase: str, temperature_k: float,
    mole: Mapping[str, float], *, pdens: int,
) -> float:
    key = ("single", id(database), phase, round(float(temperature_k), 6), int(pdens),
           tuple((str(k), float(v)) for k, v in sorted(mole.items())))
    hit = _GM_CACHE.get(key)
    if hit is not None and hit[0] is database:
        return hit[1]
    value = phase_gibbs_molar(database, components, phase, temperature_k, mole,
                              pdens=pdens)
    if len(_GM_CACHE) >= _GM_CACHE_MAX:
        _GM_CACHE.clear()
    _GM_CACHE[key] = (database, float(value), {})
    return float(value)


def _gm_phase_set(
    database, components: Sequence[str], phases: Sequence[str],
    temperature_k: float, mole: Mapping[str, float], *, pdens: int,
) -> tuple[float, dict[str, float]]:
    phase_key = tuple(str(p) for p in phases)
    key = ("set", id(database), phase_key, round(float(temperature_k), 6),
           int(pdens), tuple((str(k), float(v)) for k, v in sorted(mole.items())))
    hit = _GM_CACHE.get(key)
    if hit is not None and hit[0] is database:
        return hit[1], dict(hit[2])
    value, fractions = _equilibrium_gibbs_and_fractions(
        database, components, mole, phase_key, temperature_k, pdens=pdens)
    if len(_GM_CACHE) >= _GM_CACHE_MAX:
        _GM_CACHE.clear()
    _GM_CACHE[key] = (database, float(value), dict(fractions))
    return float(value), fractions


@dataclass(frozen=True)
class ReaustenitisationDrivingForces:
    """Таблица ΔG_PA(T), ΔG_FAA(T) по определению createIN (30-А).

    Определение (какие GM, каких наборов фаз, вычитание/нормировка) —
    статически из ``createIN`` reaus.exe [Н]; численные значения GM —
    pycalphad equilibrium на TDB JMatPro (замена, ``quality == "оценка"``).
    """

    temperature_k: tuple[float, ...]
    dG_pearlite_to_austenite_J_per_mol: tuple[float, ...]
    dG_ferrite_plus_austenite_to_austenite_J_per_mol: tuple[float, ...]
    g_austenite_j_mol: tuple[float, ...]
    g_ferrite_j_mol: tuple[float, ...]
    g_ferrite_cementite_equilibrium_j_mol: tuple[float, ...]
    g_ferrite_austenite_equilibrium_j_mol: tuple[float, ...]
    pearlite_fraction: float
    ferrite_fraction: float
    pdens: int
    quality: str = QUALITY_ESTIMATE
    sources: dict[str, str] = field(default_factory=dict)
    method: str = ""

    def as_dict(self) -> dict[str, Any]:
        return {
            "temperature_k": list(self.temperature_k),
            "dG_pearlite_to_austenite_J_per_mol": list(
                self.dG_pearlite_to_austenite_J_per_mol),
            "dG_ferrite_plus_austenite_to_austenite_J_per_mol": list(
                self.dG_ferrite_plus_austenite_to_austenite_J_per_mol),
            "g_austenite_j_mol": list(self.g_austenite_j_mol),
            "g_ferrite_j_mol": list(self.g_ferrite_j_mol),
            "g_ferrite_cementite_equilibrium_j_mol": list(
                self.g_ferrite_cementite_equilibrium_j_mol),
            "g_ferrite_austenite_equilibrium_j_mol": list(
                self.g_ferrite_austenite_equilibrium_j_mol),
            "pearlite_fraction": self.pearlite_fraction,
            "ferrite_fraction": self.ferrite_fraction,
            "pdens": self.pdens,
            "quality": self.quality,
            "sources": dict(self.sources),
            "method": self.method,
        }


def reaustenitisation_driving_forces(
    composition_wt: Mapping[str, float],
    temperatures_k: Iterable[float],
    *,
    pearlite_fraction: float,
    ferrite_fraction: float,
    database=None,
    family: str | None = "fe",
    tdb_path: str | Path | None = None,
    austenite_phase: str = "FCC_A1",
    ferrite_phase: str = "BCC_A2",
    cementite_phase: str = "CEMENTITE",
    pdens: int = 150,
) -> ReaustenitisationDrivingForces:
    """ΔG_PA(T), ΔG_FAA(T) по восстановленному из createIN определению.

    Формулы (адреса и строки — ``configs/jmatpro_reaus/createin_driving.json``):

    * ``ΔG_PA  = max(0, GM_eq(FERRITE+CEMENTITE) − GM(AUSTENITE))``;
    * ``ΔG_FAA = (f_P·GM(AUSTENITE) + f_F·GM(FERRITE)
                 − GM_eq(FERRITE+AUSTENITE)) / (1 − f_P)``.

    ``GM`` — молярная энергия Гиббса равновесного набора фаз (Дж/моль),
    pycalphad ``equilibrium(...).GM``.  ``f_P``/``f_F`` — нормированные
    мольные доли (MP) AUSTENITE/FERRITE при Ae1, как их читает createIN
    (``f_P = FCC/(FCC+BCC)``, ``f_F = 1 − f_P``); см.
    :func:`reaustenitisation_kinetic_inputs`.

    **Качество — ``оценка``:** определение величин восстановлено из
    createIN статически, но численные значения — замена pycalphad на TDB
    JMatPro (закрытая термобиблиотека createIN не запускалась).
    """
    definition = createin_driving_definition()
    temps = tuple(_finite(t, "temperatures_k") for t in temperatures_k)
    if len(temps) < 2:
        raise InputsModelError("нужна таблица ΔG(T) минимум из 2 точек")
    if any(t <= 0.0 for t in temps):
        raise InputsModelError("T в таблице ΔG должна быть > 0 K")
    f_p = _finite(pearlite_fraction, "pearlite_fraction")
    f_f = _finite(ferrite_fraction, "ferrite_fraction")
    if f_p < 0.0 or f_f < 0.0:
        raise InputsModelError("доли перлита/феррита при Ae1 должны быть >= 0")
    total = f_p + f_f
    if total <= 0.0:
        raise InputsModelError("сумма долей перлита и феррита при Ae1 <= 0")
    f_p = f_p / total
    f_f = 1.0 - f_p
    if 1.0 - f_p <= 1e-12:
        raise InputsModelError(
            "f_P == 1: знаменатель ΔG_FAA (1 − f_P) равен нулю")
    if database is None:
        database = jmatpro_database(family=family, tdb_path=tdb_path)
        tdb_label = str(resolve_tdb_path(family=family, tdb_path=tdb_path))
    else:
        tdb_label = str(resolve_tdb_path(family=family, tdb_path=tdb_path)) if (
            tdb_path is not None) else "переданная термодинамическая база"
    _comp, mole, components, _balance = _reaustenitisation_composition(
        composition_wt, database)

    g_a: list[float] = []
    g_f: list[float] = []
    g_fc: list[float] = []
    g_fa: list[float] = []
    dg_pa: list[float] = []
    dg_faa: list[float] = []
    for t in temps:
        g_austenite = _gm_single_phase(
            database, components, austenite_phase, t, mole, pdens=pdens)
        g_ferrite = _gm_single_phase(
            database, components, ferrite_phase, t, mole, pdens=pdens)
        g_fc_eq, _fractions_fc = _gm_phase_set(
            database, components, (ferrite_phase, cementite_phase), t, mole,
            pdens=pdens)
        g_fa_eq, _fractions_fa = _gm_phase_set(
            database, components, (ferrite_phase, austenite_phase), t, mole,
            pdens=pdens)
        pa = max(0.0, g_fc_eq - g_austenite)
        faa = (f_p * g_austenite + f_f * g_ferrite - g_fa_eq) / (1.0 - f_p)
        if not all(math.isfinite(v) for v in (g_austenite, g_ferrite,
                                               g_fc_eq, g_fa_eq, pa, faa)):
            raise InputsDataError(
                f"неконечное значение ΔG при {t} K (проверьте TDB/фазы)")
        g_a.append(g_austenite)
        g_f.append(g_ferrite)
        g_fc.append(g_fc_eq)
        g_fa.append(g_fa_eq)
        dg_pa.append(float(pa))
        dg_faa.append(float(faa))

    formulas = definition.get("formulas", {})
    sources = {
        "dG_PTOA": (
            "createIN [Н]: max(0, GM_eq(FERRITE+CEMENTITE) − GM(AUSTENITE)), "
            "Дж/моль; числа — pycalphad equilibrium на " + tdb_label + " (оценка)"
        ),
        "dG_FATOA": (
            "createIN [Н]: (f_P·GM(AUSTENITE) + f_F·GM(FERRITE) − "
            "GM_eq(FERRITE+AUSTENITE))/(1−f_P), Дж/моль; числа — pycalphad "
            "equilibrium на " + tdb_label + " (оценка)"
        ),
        "temperature_grid": (
            "createIN: 1373.15→873.15 K шагом −2.0 K, 251 точка; здесь — "
            f"сетка {temps[0]:.2f}…{temps[-1]:.2f} K, {len(temps)} точек, "
            "линейная интерполяция dLinInter"
        ),
        "fractions_at_ae1": (
            "createIN: MP[AUSTENITE], MP[FERRITE] при T=_TPs (getOnePhaseInfo), "
            "нормировка f_P=FCC/(FCC+BCC), f_F=1−f_P; здесь — pycalphad equilibrium"
        ),
    }
    method = (
        "Определение createIN 0x426f9e восстановлено статически "
        "(REA 6.9.0 + Ghidra 12.2, сверка capstone; exe не запускался): "
        + str(formulas.get("dG_PA", "max(0, GM_eq(F+C)−GM(A))")) + "; "
        + str(formulas.get("dG_FAA",
                           "(f_P·GM(A)+f_F·GM(F)−GM_eq(F+A))/(1−f_P)"))
        + f". Числа — pycalphad equilibrium, pdens={int(pdens)}, TDB: {tdb_label}; "
        "качество «оценка» (замена закрытой термобиблиотеки createIN)."
    )
    return ReaustenitisationDrivingForces(
        tuple(temps), tuple(dg_pa), tuple(dg_faa), tuple(g_a), tuple(g_f),
        tuple(g_fc), tuple(g_fa), f_p, f_f, int(pdens), QUALITY_ESTIMATE,
        sources, method,
    )


def reaustenitisation_ae1_fractions(
    composition_wt: Mapping[str, float],
    ae1_k: float,
    *,
    database=None,
    family: str | None = "fe",
    tdb_path: str | Path | None = None,
    phases: Sequence[str] = REAUS_KINETIC_PHASES,
    pdens: int = 150,
) -> tuple[float, float]:
    """``(f_P, f_F)`` при Ae1 по createIN: MP[AUSTENITE], MP[FERRITE] → нормировка.

    В exe это ``getOnePhaseInfo`` для AUSTENITE и FERRITE при ``_TPs``:
    ``__dPeaFraTPs = MP[AUSTENITE]``, ``__dFerFraTPs = MP[FERRITE]``, затем
    деление на их сумму.  Здесь доли берутся из pycalphad
    ``run_equilibrium`` на той же сетке фаз.
    """
    run = run_equilibrium(composition_wt, ae1_k, database=database, family=family,
                          tdb_path=tdb_path, phases=phases, pdens=pdens)
    fcc = float(run.phase_fractions.get("FCC_A1", 0.0))
    bcc = float(run.phase_fractions.get("BCC_A2", 0.0))
    total = fcc + bcc
    if total <= 0.0:
        raise InputsDataError(
            f"при Ae1={ae1_k} K нет FCC_A1/BCC_A2 с положительной долей: "
            f"{run.phase_fractions}")
    f_p = fcc / total
    return float(f_p), float(1.0 - f_p)


@dataclass(frozen=True)
class ReaustenitisationKineticInputs:
    """Собранные входы ``ReaustenitisationInputs`` + диагностика (30-А)."""

    inputs: Any
    driving_forces: ReaustenitisationDrivingForces
    equilibrium: ReaustenitisationEquilibriumInputs
    quality: dict[str, str]
    sources: dict[str, str]

    def as_dict(self) -> dict[str, Any]:
        return {
            "inputs": {
                "ae1_K": self.inputs.ae1_K,
                "full_austenite_K": self.inputs.full_austenite_K,
                "pearlite_fraction": self.inputs.pearlite_fraction,
                "ferrite_fraction": self.inputs.ferrite_fraction,
                "initial_austenite_fraction": self.inputs.initial_austenite_fraction,
                "heating_rates_K_per_s": list(self.inputs.heating_rates_K_per_s),
                "final_temperature_K": self.inputs.final_temperature_K,
                "isothermal_stop_time_s": self.inputs.isothermal_stop_time_s,
                "calc_type": self.inputs.calc_type,
                "microstructure_type": self.inputs.microstructure_type,
            },
            "driving_forces": self.driving_forces.as_dict(),
            "equilibrium": self.equilibrium.as_dict(),
            "quality": dict(self.quality),
            "sources": dict(self.sources),
        }


def reaustenitisation_kinetic_inputs(
    composition_wt: Mapping[str, float],
    *,
    database=None,
    family: str | None = "fe",
    tdb_path: str | Path | None = None,
    phases: Sequence[str] = REAUS_KINETIC_PHASES,
    pdens: int = 150,
    eq_start_temp_k: float = 1200.0,
    eq_stop_temp_k: float = 700.0,
    eq_step_k: float = 25.0,
    fcc_threshold: float = 0.01,
    full_austenite_threshold: float = 0.999,
    driving_temperatures_k: Iterable[float] | None = None,
    driving_start_k: float = REAUS_DRIVING_GRID_START_K,
    driving_stop_k: float = REAUS_DRIVING_GRID_STOP_K,
    driving_step_k: float = REAUS_DRIVING_GRID_STEP_K,
    heating_rates_K_per_s: Sequence[float] = (1.0, 10.0, 100.0),
    final_temperature_K: float = 1173.15,
    isothermal_stop_time_s: int = 0,
    calc_type: int = 0,
    microstructure_type: int = 0,
    initial_austenite_fraction: float = 0.0,
    b_no_cm: bool = False,
    b_no_f: bool = False,
) -> ReaustenitisationKineticInputs:
    """Полный вход reaus-кинетики (PTOA и FATOA) по составу и T (30-А).

    1. :func:`reaustenitisation_equilibrium_inputs` — Ae1/TMs/Aeq(T) (28-Г);
    2. доли при Ae1 по createIN: ``f_P = FCC/(FCC+BCC)``, ``f_F = 1−f_P``
       (:func:`reaustenitisation_ae1_fractions`);
    3. :func:`reaustenitisation_driving_forces` — ``ΔG_PA(T)`` и
       ``ΔG_FAA(T)`` (оценка pycalphad по определению createIN);
    4. ``ReaustenitisationInputs`` с обоими рядами ΔG — их использует
       ``calculate_reaustenitisation`` (PTOA: dG_PA; FATOA: fac·dG_FAA,
       гейт f_P≥0.1, потолок Aeq(T)).

    Качество: Ae1/TMs/ΔG/доли при Ae1 — ``оценка`` (эвристика границ и
    pycalphad-замена createIN); Aeq(T) — ``данные`` (равновесие по базе).
    """
    from thermogar_jmatpro_reaus import ReaustenitisationInputs

    if database is None:
        database = jmatpro_database(family=family, tdb_path=tdb_path)
    eq = reaustenitisation_equilibrium_inputs(
        composition_wt, database=database, family=family, tdb_path=tdb_path,
        phases=phases, pdens=pdens, start_temp_k=eq_start_temp_k,
        stop_temp_k=eq_stop_temp_k, step_k=eq_step_k, fcc_threshold=fcc_threshold,
        full_austenite_threshold=full_austenite_threshold,
    )
    if eq.ae1_k is None or eq.full_austenite_k is None:
        raise InputsModelError(
            "не удалось определить Ae1/полный аустенит в окне "
            f"{eq_start_temp_k}…{eq_stop_temp_k} K (шаг {eq_step_k} K): "
            "состав не превращается в этом окне или нужна другая сетка")
    if eq.ae1_k >= eq.full_austenite_k:
        raise InputsModelError(
            f"Ae1={eq.ae1_k} K не ниже полного аустенита {eq.full_austenite_k} K; "
            "увеличьте разрешение eq_step_k")
    f_pea, f_fer = reaustenitisation_ae1_fractions(
        composition_wt, eq.ae1_k, database=database, family=family,
        tdb_path=tdb_path, phases=phases, pdens=pdens)
    if driving_temperatures_k is None:
        temps = _temperature_grid(driving_start_k, driving_stop_k, driving_step_k)
    else:
        temps = tuple(_finite(t, "driving_temperatures_k")
                      for t in driving_temperatures_k)
    driving = reaustenitisation_driving_forces(
        composition_wt, temps, pearlite_fraction=f_pea, ferrite_fraction=f_fer,
        database=database, family=family, tdb_path=tdb_path, pdens=pdens)
    inputs = ReaustenitisationInputs(
        ae1_K=float(eq.ae1_k), full_austenite_K=float(eq.full_austenite_k),
        pearlite_fraction=float(f_pea), ferrite_fraction=float(f_fer),
        initial_austenite_fraction=float(initial_austenite_fraction),
        b_no_cm=bool(b_no_cm), b_no_f=bool(b_no_f),
        driving_force_temperature_K=driving.temperature_k,
        dG_pearlite_to_austenite_J_per_mol=(
            driving.dG_pearlite_to_austenite_J_per_mol),
        dG_ferrite_plus_austenite_to_austenite_J_per_mol=(
            driving.dG_ferrite_plus_austenite_to_austenite_J_per_mol),
        equilibrium_austenite_temperature_K=eq.a_eq_temperature_k,
        equilibrium_austenite_fraction=eq.a_eq_fraction,
        heating_rates_K_per_s=tuple(float(r) for r in heating_rates_K_per_s),
        final_temperature_K=float(final_temperature_K),
        isothermal_stop_time_s=int(isothermal_stop_time_s),
        calc_type=int(calc_type), microstructure_type=int(microstructure_type),
    )
    quality = dict(eq.quality)
    quality.update({
        "pearlite_fraction": QUALITY_ESTIMATE,
        "ferrite_fraction": QUALITY_ESTIMATE,
        "dG_PTOA": QUALITY_ESTIMATE,
        "dG_FATOA": QUALITY_ESTIMATE,
    })
    sources = dict(eq.sources)
    sources.update({
        "pearlite_fraction": (
            "createIN: MP[AUSTENITE] при Ae1 (нормировано на FCC+BCC); "
            "число — pycalphad equilibrium (оценка)"),
        "ferrite_fraction": (
            "createIN: MP[FERRITE] при Ae1 (нормировано на FCC+BCC); "
            "число — pycalphad equilibrium (оценка)"),
        "dG_PTOA": driving.sources.get("dG_PTOA", ""),
        "dG_FATOA": driving.sources.get("dG_FATOA", ""),
    })
    return ReaustenitisationKineticInputs(
        inputs, driving, eq, quality, sources)


__all__ = [
    "ROOT", "JMATPRO_DB_DIR", "QUALITY_DATA", "QUALITY_ESTIMATE", "ATTRIBUTION",
    "FAMILY_TDB", "PHASE_TO_AREA", "INTERSTITIAL_ELEMENTS", "STEEL_PHASES_DEFAULT",
    "MATRIX_PHASES", "InputsModelError", "InputsDataError",
    "resolve_tdb_path", "jmatpro_database", "mass_to_mole", "balance_element",
    "substitutional_composition", "EquilibriumRun", "run_equilibrium",
    "Moduli", "moduli", "yield_strength_mpa", "back_stress_mpa",
    "phase_gibbs_molar", "SfeValue", "alloy_sfe", "sfe_delta_g_table",
    "EquilibriumInputs", "equilibrium_inputs", "equilibrium_inputs_table",
    "ReaustenitisationEquilibriumInputs", "reaustenitisation_equilibrium_inputs",
    "CREATEIN_DRIVING_DEFINITION_PATH", "REAUS_NATIVE_GRID_START_K",
    "REAUS_NATIVE_GRID_STOP_K", "REAUS_NATIVE_GRID_STEP_K",
    "REAUS_NATIVE_GRID_COUNT", "REAUS_DRIVING_GRID_START_K",
    "REAUS_DRIVING_GRID_STOP_K", "REAUS_DRIVING_GRID_STEP_K",
    "REAUS_KINETIC_PHASES", "createin_driving_definition",
    "ReaustenitisationDrivingForces", "reaustenitisation_driving_forces",
    "reaustenitisation_ae1_fractions", "ReaustenitisationKineticInputs",
    "reaustenitisation_kinetic_inputs",
]
