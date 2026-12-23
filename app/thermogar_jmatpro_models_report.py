# -*- coding: utf-8 -*-
"""Слой «экраны моделей» — честные числа шести блоков (волна 28-В).

Чистый слой между расчётными модулями 27-В…27-З (и слоем входов 28-Г) и
вкладкой Streamlit ``app/thermogar_tab_models.py``.  Повторяет устройство
``app/thermogar_jmatpro_report.py`` (волна 28-Б): рендер вкладки только
форматирует, а правило честности чисел живёт здесь, чтобы его можно было
проверить обычным pytest без Streamlit и без pycalphad.

Шесть блоков и их источники:

===================  =======================================================
блок                 модель / откуда
===================  =======================================================
TTT/CCT              ``thermogar_jmatpro_ttt`` (Kirkaldy, ``hslattt.exe``);
                     TFs/TPs/VeqF — pycalphad-адаптер (оценка)
Ползучесть           ``thermogar_jmatpro_creep`` (структуры ``creep.def``)
Кривая течения       ``thermogar_jmatpro_flow`` (DDG ``ttpcn.exe``, DDC —
                     обращение вторичной ползучести 27-В)
Отпуск               ``thermogar_jmatpro_temper`` (``temper.exe``)
Реаустенитизация     ``thermogar_jmatpro_reaus`` (``reaus.exe``); ΔG_PA/ΔG_FAA —
                     определение createIN восстановлено, числа — pycalphad (оценка)
SFE / LSW / усталость ``thermogar_jmatpro_sfe`` [В], ``..._coarsen``
                     (``coarse.exe``), ``..._fatigue`` (Coffin–Manson, PDF)
===================  =======================================================

**Правило качества.**  Числа, прямо транскрибированные из конфигов JMatPro 7
или из TDB равновесием, — ``"данные"``; то, что даёт некалиброванная модель
или эвристика, — ``"оценка"``.  Ничего не подставляется «по памяти»:
SFE — [В]-реконструкция 27-Е с ``coefficient=1.0``, σp — 0 (нижняя оценка),
TFs/TPs — эвристика pycalphad-адаптера; движущие силы реаустенитизации —
определение createIN (0x426f9e) восстановлено статически, численно — замена
pycalphad (``оценка``).

Модуль не импортирует Streamlit и pycalphad на верхнем уровне: расчётные
модули делают это лениво внутри функций.
"""
from __future__ import annotations

import math
from typing import Any, Mapping, Sequence

from thermogar_jmatpro_coarsen import coarsening_assessment
from thermogar_jmatpro_creep import (
    creep_assessment,
    creep_curve,
    resolve_structure,
)
from thermogar_jmatpro_fatigue import (
    CoffinMansonParameters,
    from_tensile,
    life_from_strain_range,
    strain_amplitude,
    strain_range,
)
from thermogar_jmatpro_flow import (
    GAMMA_DOUBLE_PRIME,
    GAMMA_PRIME,
    controlling_strength,
    ddc_stress_from_rate,
    flow_stress_ddg,
    high_temperature_precipitate_strength,
    ti_strength,
)
from thermogar_jmatpro_reaus import (
    ReaustenitisationInputs,
    calculate_reaustenitisation,
)
from thermogar_jmatpro_temper import MatrixProperties, tempering_point
from thermogar_jmatpro_ttt import (
    bainite_start_K,
    calculate_cct,
    calculate_ttt,
    martensite_start_C,
)
from thermogar_jmatpro_ttp import (
    DEFAULT_DIFFUSION_STRUCTURE,
    ttp_curve,
    ttp_models,
)

QUALITY_DATA = "данные"
QUALITY_ESTIMATE = "оценка"

#: Атрибуция — в руководстве пользователя, интерфейс чистый (решение 16.12.2026).
ATTRIBUTION = (
    "Данные и модели JMatPro 7, Sente Software Ltd. Источник и атрибуция — "
    "в руководстве пользователя ThermoGar."
)

#: Сплав (имя семейства) → структура creep.def через ``resolve_structure``.
#: Все имена есть и в creep.def, и в srs.def/sh.cfg (общее ядро), поэтому
#: один селектор обслуживает ползучесть, кривую течения и LSW.
ALLOY_PRESETS: tuple[str, ...] = (
    "General Steel",
    "Ferritic Stainless Steel",
    "Duplex Stainless Steel",
    "Austenitic Stainless Steel",
    "Cobalt Alloy",
    "Nickel Based Superalloy",
    "NiFe Based Superalloy",
    "Single Crystal",
    "Titanium Alloy",
)

DEFAULT_ALLOY = "General Steel"

#: Имена сплавов для ``diffusion.def`` (coarse_effective_diffusivity):
#: там нет «General Steel», зато есть «Austenitic Stainless Steel» (FCC-FE —
#: тот же структура, что у «General Steel» в creep.def).
_DIFFUSION_ALLOY_FALLBACK = {
    "General Steel": "Austenitic Stainless Steel",
}


def coarsen_alloy_name(alloy: str) -> str:
    """Имя сплава для diffusion.def по имени из ``ALLOY_PRESETS``."""
    return _DIFFUSION_ALLOY_FALLBACK.get(str(alloy), str(alloy))

#: Структуры, которые creep.def не поддерживает (нет ARupture/BRupture).
#: Их ползучесть не считается — прочерк с причиной, а не число.
UNSUPPORTED_CREEP_STRUCTURES = ("HCP-ZR", "BCC-ZR")

#: Источники входов, общие для блоков. Интерфейс чистый: без имён волн,
#: exe и файлов — полные сведения в руководстве пользователя.
SOURCES = {
    "E": "Модуль Юнга (таблица свойств)",
    "nu": "Коэффициент Пуассона (таблица свойств)",
    "G": "Модуль сдвига: G = E/(2(1+ν))",
    "sigma_y": "Предел текучести (модель производителя)",
    "sigma_p": "Обратное напряжение выделений (оценка)",
    "sfe": "Энергия дефектов упаковки из разности энергий ГЦК/ГПУ (оценка)",
    "phase_fractions": "Равновесие по термодинамической базе",
}

SFE_NOTE = (
    "Энергия дефектов упаковки считается из разности энергий ГЦК и ГПУ по "
    "термодинамической базе; численной формулы производителя нет, модель "
    "не калибрована."
)

#: Русские подписи семейств сплавов (ключ конфига остаётся английским).
ALLOY_LABELS: dict[str, str] = {
    "General Steel": "Сталь общего назначения",
    "Ferritic Stainless Steel": "Ферритная нержавеющая сталь",
    "Duplex Stainless Steel": "Дуплексная нержавеющая сталь",
    "Austenitic Stainless Steel": "Аустенитная нержавеющая сталь",
    "Cobalt Alloy": "Кобальтовый сплав",
    "Nickel Based Superalloy": "Никелевый суперсплав",
    "NiFe Based Superalloy": "Железо-никелевый суперсплав",
    "Single Crystal": "Монокристалл",
    "Titanium Alloy": "Титановый сплав",
}

#: Русские подписи ключей таблицы «Качество входов» (ключи кода не меняются).
QUALITY_LABELS: dict[str, str] = {
    "Ms": "Ms", "Bs": "Bs",
    "TFs": "Начало феррита", "TPs": "Начало перлита",
    "times": "Времена превращений",
    "ttp_times": "Времена TTP M(C,N)",
    "ttp_veq": "Равновесная доля M(C,N)",
    "ttp_dg": "Движущая сила ΔGm",
    "ttp_hm": "Энтальпия ΔHm",
    "ttp_diff": "Диффузия в аустените",
    "ttp_tst": "Температура растворения",
    "rate": "Скорость ε̇", "rupture": "Время t_r",
    "E": "Модуль Юнга E", "G": "Модуль сдвига G", "nu": "Коэффициент Пуассона ν",
    "sfe": "Энергия дефектов упаковки",
    "sigma_p": "Обратное напряжение выделений",
    "sigma_y": "Предел текучести",
    "ddg": "Напряжение по деформации", "ddc": "Напряжение по ползучести",
    "sigma_ti": "Прочность Ti", "ti_inputs": "Входы прочности Ti",
    "gamma_precip": "Прочность γ′/γ″", "precip_rt": "Прочность выделения (эталон)",
    "curve": "Кривая ползучести",
    "ys": "Предел текучести", "ts": "Предел прочности",
    "hv": "Твёрдость HV", "hrc": "Твёрдость HRC",
    "radius": "Радиус частиц",
    "m3c": "Доля цементита",
    "matrix": "Свойства матрицы",
    "ae1": "Температура Ae1", "full_austenite": "Полный аустенит",
    "a_eq": "Доля аустенита",
    "pearlite_fraction": "Доля перлита", "ferrite_fraction": "Доля феррита",
    "dG": "Движущая сила ΔG",
    "sigma": "Межфазная энергия", "d_eff": "Эффективная диффузия",
    "k": "Коэффициент укрупнения",
    "n": "Число циклов", "b": "Показатель b", "c": "Показатель c",
    "tensile": "Прочность",
    "delta_g": "Разность энергий ΔG",
}

#: Русские подписи типов решётки (значение метрики «Тип решётки»).
STRUCTURE_LABELS: dict[str, str] = {
    "FCC-FE": "ГЦК (Fe)",
    "BCC-FE": "ОЦК (Fe)",
    "FCC-FE-GS": "ГЦК (сталь)",
    "BCC-FE-GS": "ОЦК (сталь)",
    "FCC-NI": "ГЦК (Ni)",
    "FCC-CO": "ГЦК (Co)",
    "BCC-TI": "ОЦК (Ti)",
    "HCP-TI": "ГПУ (Ti)",
    "HCP-ZR": "ГПУ (Zr)",
    "BCC-ZR": "ОЦК (Zr)",
    "single_crystal": "Монокристалл",
}


def format_number(value: float | None, *, digits: int = 6) -> str:
    """Число для ячейки экрана; ``None``/не-конечное → прочерк."""
    if value is None:
        return "—"
    try:
        number = float(value)
    except (TypeError, ValueError):
        return "—"
    if not math.isfinite(number):
        return "—"
    return f"{number:.{digits}g}"


def is_steel_composition(composition: Mapping[str, float]) -> bool:
    """Сталь ли это для стальных моделей (hslattt/temper/reaus): FE и C > 0."""
    comp = {str(k).strip().upper(): float(v) for k, v in composition.items()}
    return comp.get("FE", 0.0) > 0.0 and comp.get("C", 0.0) > 0.0


def _quality(values: Mapping[str, str]) -> dict[str, str]:
    return {key: str(value) for key, value in values.items()}


# ---------------------------------------------------------------------------
# 1. TTT/CCT
# ---------------------------------------------------------------------------
def build_ttt_report(
    composition: Mapping[str, float],
    *,
    TFs_K: float,
    TPs_K: float,
    veq_T: Sequence[float] | None = None,
    veq_F: Sequence[float] | None = None,
    start_temp_K: float = 1123.15,
    grain: float = 8.0,
    fractions: Sequence[float] = (0.001, 0.999),
    cct_cooling_params: Sequence[float] = (0.1, 1.0, 10.0, 100.0, 1000.0, 1.0e6),
) -> dict[str, Any]:
    """TTT/CCT по Kirkaldy (``hslattt.exe``) для стального состава.

    ``TFs_K``/``TPs_K``/``veq_*`` — из pycalphad-адаптера (в тестах —
    фикстура; в вкладке — ``thermo_inputs_pycalphad``).  Возвращает словарь с
    ``Ms``/``Bs``, носами TTT и выбранными кривыми CCT, ``quality`` и
    ``sources``.  Нестальной состав → ``available=False`` с причиной.
    """
    if not is_steel_composition(composition):
        return {
            "available": False,
            "reason": (
                "Модель стальная: нужен состав с Fe и C (мас.%)."
            ),
            "quality": {}, "sources": {}, "values": {}, "note": "",
        }
    if not veq_T or not veq_F:
        raise ValueError(
            "для TTT/CCT нужна таблица VeqF(T) (из thermo_inputs_pycalphad)")
    ms_k = martensite_start_C(composition)
    bs_k = bainite_start_K(composition)
    ttt = calculate_ttt(
        composition, TFs=TFs_K, TPs=TPs_K, start_temp_K=start_temp_K,
        grain=grain, fractions=fractions, veq_T=veq_T, veq_F=veq_F,
    )
    cct = calculate_cct(
        composition, TFs=TFs_K, TPs=TPs_K, start_temp_K=start_temp_K,
        grain=grain, fractions=fractions, veq_T=veq_T, veq_F=veq_F,
    )
    wanted = {float(v) for v in cct_cooling_params}
    cct_rows: list[dict[str, Any]] = []
    for curve in cct.curves:
        if curve.cooling_param not in wanted:
            continue
        row: dict[str, Any] = {
            "cooling_param": curve.cooling_param,
            "cooling_rate_K_s": curve.cooling_rate_K_per_s,
        }
        for phase in ("ferrite", "pearlite", "bainite"):
            crossing = curve.crossings.get(phase, [None])[0]
            row[f"{phase}_start_K"] = (
                None if crossing is None else crossing.temperature_K)
            row[f"{phase}_start_s"] = None if crossing is None else crossing.time_s
        cct_rows.append(row)

    def _nose(phase: str) -> list[float] | None:
        found = ttt.nose(phase, 0)
        return None if found is None else list(found)

    return {
        "available": True,
        "reason": None,
        "quality": _quality({
            "Ms": QUALITY_DATA, "Bs": QUALITY_DATA,
            "TFs": QUALITY_ESTIMATE, "TPs": QUALITY_ESTIMATE,
            "times": QUALITY_DATA,
        }),
        "sources": {
            "Ms": "Температура мартенситного старта (модель производителя)",
            "Bs": "Температура бейнитного старта (модель производителя)",
            "TFs": "Начало феррита (оценка по термодинамической базе)",
            "TPs": "Начало перлита (оценка по термодинамической базе)",
            "times": "Диаграммы TTT/CCT (модель Киркалди)",
        },
        "values": {
            "Ms_C": ms_k, "Bs_C": bs_k - 273.15,
            "TFs_C": TFs_K - 273.15, "TPs_C": TPs_K - 273.15,
            "austenitisation_C": start_temp_K - 273.15, "grain": grain,
        },
        "ttt_nose": {
            "ferrite": _nose("ferrite"), "pearlite": _nose("pearlite"),
            "bainite": _nose("bainite"),
        },
        "cct": cct_rows,
        "note": (
            "Начало феррита и перлита — оценка по термодинамической базе; "
            "размер зерна — параметр модели, не номер ASTM."
        ),
    }


# ---------------------------------------------------------------------------
# 1б. TTP M(C,N)
# ---------------------------------------------------------------------------
def build_ttp_report(
    composition: Mapping[str, float],
    *,
    temperatures_K: Sequence[float],
    veq: Sequence[float],
    delta_gm_j_mol: Sequence[float],
    delta_hm_j_mol: Sequence[float],
    solution_temperature_k: float | None = None,
    structure: str = DEFAULT_DIFFUSION_STRUCTURE,
    fractions: Sequence[float] = (0.001, 0.999),
    dnr_ratio: float | None = None,
    data_dir: str | None = None,
) -> dict[str, Any]:
    """TTP M(C,N) в аустените по ``ttpcn.exe`` (две модели: GB и Matrix).

    ``temperatures_K/veq/delta_gm_j_mol/delta_hm_j_mol`` — таблицы «T Veq DG
    HM» (у JMatPro их считает закрытый ``createIN``; здесь — pycalphad-адаптер
    ``ttp_thermo_inputs_pycalphad``, качество «оценка»).  ``fractions`` — X,
    доли от равновесного количества; по умолчанию 0.001/0.999 (0.1 %/99 %).
    Нестальной состав (нет Fe и C или N) → ``available=False``.
    """
    comp = {str(k).strip().upper(): float(v) for k, v in composition.items()}
    if comp.get("FE", 0.0) <= 0.0 or not (
            comp.get("C", 0.0) > 0.0 or comp.get("N", 0.0) > 0.0):
        return {
            "available": False,
            "reason": (
                "Модель для аустенита с M(C,N): нужен состав с Fe и C или N "
                "(мас.%)."
            ),
            "quality": {}, "sources": {}, "values": {}, "note": "",
        }
    models = ttp_models(data_dir=data_dir)
    curves: dict[str, Any] = {}
    for name, model in models.items():
        curves[name] = ttp_curve(
            model, temperatures_K=temperatures_K, veq=veq,
            delta_gm_j_mol=delta_gm_j_mol, delta_hm_j_mol=delta_hm_j_mol,
            structure=structure, composition=comp, fractions=fractions,
            solution_temperature_k=solution_temperature_k,
            dnr_ratio=dnr_ratio, data_dir=data_dir,
        )
    if not any(
            any(t >= 0.0 for t in point.times.values())
            for curve in curves.values() for point in curve.points):
        return {
            "available": False,
            "reason": (
                "Термодинамическая база не дала физичного M(C,N) "
                "(все точки пустые) — кривые TTP не построены. "
                "Проверьте состав (C/N и Nb/Ti/V) или базу."
            ),
            "quality": {}, "sources": {}, "values": {}, "note": "",
        }
    # Носы по доле 0 (первой доле X).
    first_fraction = f"{float(fractions[0]):g}"
    noses = {}
    for name, curve in curves.items():
        nose = curve.nose(first_fraction)
        noses[name] = None if nose is None else list(nose)
    rows: list[dict[str, Any]] = []
    for index, t_k in enumerate(temperatures_K):
        row: dict[str, Any] = {"T_K": float(t_k)}
        for name, curve in curves.items():
            point = curve.points[index]
            row[f"{name};t0"] = point.time(first_fraction)
            row[f"{name};t1"] = point.time(f"{float(fractions[-1]):g}")
        rows.append(row)
    return {
        "available": True,
        "reason": None,
        "quality": _quality({
            "ttp_times": QUALITY_DATA,
            "ttp_veq": QUALITY_ESTIMATE,
            "ttp_dg": QUALITY_ESTIMATE,
            "ttp_hm": QUALITY_ESTIMATE,
            "ttp_diff": QUALITY_DATA,
            "ttp_tst": QUALITY_ESTIMATE,
        }),
        "sources": {
            "ttp_times": "Кинетика TTP M(C,N) (модель производителя)",
            "ttp_veq": "Равновесная доля M(C,N) (оценка по термодинамической базе)",
            "ttp_dg": "Движущая сила ΔGm (оценка по термодинамической базе)",
            "ttp_hm": "Энтальпия выделения ΔHm (оценка по термодинамической базе)",
            "ttp_diff": "Диффузия в аустените (данные производителя)",
            "ttp_tst": "Температура растворения (оценка по термодинамической базе)",
        },
        "values": {
            "structure": structure,
            "fractions": tuple(float(f) for f in fractions),
            "solution_temperature_k": solution_temperature_k,
            "dnr_ratio": curves["M(C,N) GB"].diagnostics["dnr_ratio"],
        },
        "noses": noses,
        "curves": {name: curve for name, curve in curves.items()},
        "rows": rows,
        "note": (
            "Равновесная доля, движущая сила и энтальпия M(C,N) — оценка по "
            "термодинамической базе (закрытый расчёт производителя не "
            "восстановлен). Время — до доли от равновесного количества "
            "M(C,N): 0.1 % и 99 %."
        ),
    }


# ---------------------------------------------------------------------------
# 2. Ползучесть
# ---------------------------------------------------------------------------
def build_creep_report(
    composition: Mapping[str, float],
    *,
    structure: str,
    temperature_k: float,
    sigma_mpa: float,
    E_GPa: float,
    G_GPa: float,
    sfe_J_m2: float | None = None,
    sigma_p_mpa: float = 0.0,
    data_dir: str | None = None,
) -> dict[str, Any]:
    """ε̇, t_r и полная кривая ε(t) (30-Г, fcreep.exe) для ``creep.def``.

    Для FCC-структур без ``sfe_J_m2`` creep-модуль поднимает ошибку (SFE в
    27-Б отсутствует) — вкладка передаёт SFE из 28-Г.  Неподдерживаемые
    структуры (HCP-ZR/BCC-ZR) — ``available=False``.  Кривая ε(t) строится
    поверх установившейся скорости и времени до разрушения по полной модели
    ``fcreep.exe`` (первичная/вторичная/третичная стадии).
    """
    if structure in UNSUPPORTED_CREEP_STRUCTURES:
        return {
            "available": False,
            "reason": (
                f"Структура {structure} не поддержана моделью ползучести."
            ),
            "quality": {}, "sources": {}, "values": {}, "note": "",
        }
    curve = creep_curve(
        structure, temperature_k, sigma_mpa, composition,
        sfe_J_m2=sfe_J_m2, E_GPa=E_GPa, G_GPa=G_GPa,
        sigma_p_mpa=sigma_p_mpa, data_dir=data_dir,
    )
    rate = curve.rate
    rupture = curve.rupture
    return {
        "available": True,
        "reason": None,
        "quality": _quality({
            "rate": QUALITY_DATA, "rupture": QUALITY_DATA, "curve": QUALITY_DATA,
            "E": QUALITY_DATA, "G": QUALITY_DATA,
            "sfe": QUALITY_ESTIMATE, "sigma_p": QUALITY_ESTIMATE,
        }),
        "sources": {
            "rate": "Скорость ползучести (модель производителя)",
            "rupture": "Время до разрушения (пересчёт модели)",
            "curve": "Полная кривая ε(t) (модель производителя, первичная/вторичная/третичная стадии)",
            "E": SOURCES["E"], "G": SOURCES["G"],
            "sfe": SOURCES["sfe"],
            "sigma_p": SOURCES["sigma_p"],
        },
        "values": {
            "temperature_k": temperature_k, "sigma_mpa": sigma_mpa,
            "structure": structure, "rate_per_s": rate.rate_per_s,
            "rupture_hours": rupture.rupture_hours,
            "rupture_seconds": rupture.rupture_seconds,
            "initial_strain": curve.initial_strain,
            "is_ratio": curve.is_ratio,
            "strain_at_rupture": curve.strain_at_rupture,
            "E_GPa": E_GPa, "G_GPa": G_GPa,
            "sfe_J_m2": sfe_J_m2, "sigma_p_mpa": sigma_p_mpa,
        },
        "curve": {
            "time_h": [t / 3600.0 for t in curve.time_s],
            "strain": list(curve.strain),
            "strain_rate_per_s": list(curve.strain_rate_per_s),
            "strain_primary": list(curve.strain_primary),
            "strain_secondary": list(curve.strain_secondary),
            "strain_tertiary": list(curve.strain_tertiary),
        },
        "note": (
            "ε̇ — установившаяся скорость; t_r — время до разрушения; кривая ε(t) "
            "складывает первичную, вторичную и третичную стадии ползучести. "
            "Энергия дефектов упаковки для ГЦК — оценка; обратное напряжение "
            "выделений без данных = 0 (нижняя оценка)."
        ),
    }


# ---------------------------------------------------------------------------
# 3. Кривая течения (DDG/DDC)
# ---------------------------------------------------------------------------
def build_flow_report(
    composition: Mapping[str, float],
    *,
    material: str,
    structure: str,
    temperature_k: float,
    strain: float,
    strain_rate_per_s: float,
    sigma02_mpa: float,
    E_GPa: float,
    G_GPa: float | None = None,
    sfe_J_m2: float | None = None,
    sigma_p_mpa: float = 0.0,
    data_dir: str | None = None,
) -> dict[str, Any]:
    """DDG (σ(ε)) и DDC (обращение ε̇ ползучести 27-В) + что управляет.

    ``sigma02_mpa`` = σ_y из 28-Г (27-Д), ``E_GPa`` из 27-Б.  DDC для FCC
    требует SFE (передаётся из 28-Г, оценка).
    """
    ddg = flow_stress_ddg(
        material, sigma02_mpa, E_GPa, temperature_k, strain, strain_rate_per_s,
        structure=structure, data_dir=data_dir,
    )
    ddc = ddc_stress_from_rate(
        structure, temperature_k, strain_rate_per_s, composition,
        sfe_J_m2=sfe_J_m2, E_GPa=E_GPa, G_GPa=G_GPa,
        sigma_p_mpa=sigma_p_mpa, data_dir=data_dir,
    )
    ctrl = controlling_strength(ddg.sigma_mpa, ddc.sigma_mpa)
    return {
        "available": True,
        "reason": None,
        "quality": _quality({
            "ddg": QUALITY_DATA, "ddc": QUALITY_DATA,
            "sigma_y": QUALITY_DATA, "E": QUALITY_DATA,
            "sfe": QUALITY_ESTIMATE, "sigma_p": QUALITY_ESTIMATE,
        }),
        "sources": {
            "ddg": "Напряжение по деформации (модель производителя)",
            "ddc": "Напряжение по ползучести (обращение модели)",
            "sigma_y": SOURCES["sigma_y"], "E": SOURCES["E"],
            "sfe": SOURCES["sfe"], "sigma_p": SOURCES["sigma_p"],
        },
        "values": {
            "temperature_k": temperature_k, "strain": strain,
            "strain_rate_per_s": strain_rate_per_s,
            "sigma02_mpa": sigma02_mpa, "E_GPa": E_GPa,
            "ddg_mpa": ddg.sigma_mpa, "ddc_mpa": ddc.sigma_mpa,
            "controlling_mpa": ctrl.sigma_mpa, "mechanism": ctrl.mechanism,
            "deform_mpa": ctrl.deform_mpa, "creep_mpa": ctrl.creep_mpa,
        },
        "note": (
            "Одна кривая — по деформации, другая — по ползучести; управляет "
            "меньшая из двух. σ0.2 — предел текучести."
        ),
    }


def build_ti_strength_report(
    a: float, b: float, c: float, d: float, e: float, f: float,
) -> dict[str, Any]:
    """Прочность HCP-Ti по ``dTiStrength`` (heist.exe 0x41f0fa).

    Формула восстановлена побайтово из exe; в ``runHighTemp`` шесть скаляров —
    элементы массивов прочностей фаз и их отношения.  Полная цепочка их
    вычисления (массивы runHighTemp) не портирована — входы ручные (оценка).
    """
    result = ti_strength(a, b, c, d, e, f)
    return {
        "available": True,
        "reason": None,
        "quality": _quality({
            "sigma_ti": QUALITY_DATA, "ti_inputs": QUALITY_ESTIMATE,
        }),
        "sources": {
            "sigma_ti": "Прочность титанового сплава (модель производителя)",
            "ti_inputs": (
                "Шесть входов dTiStrength из массивов фаз runHighTemp "
                "(не портированы — ручной ввод)"),
        },
        "values": {
            "sigma_mpa": result.sigma_mpa,
            "w1": result.w1, "w2": result.w2,
            "cross_term_mpa": result.cross_term, "ratio": result.ratio,
        },
        "note": (
            "Формула dTiStrength восстановлена; цепочка вычисления её шести "
            "входов (массивы фаз в runHighTemp) не портирована — входы ручные."
        ),
    }


def build_precipitate_strength_report(
    temperature_k: float,
    solid_solution_rt_mpa: float,
    precipitate_rt_mpa: float,
    phase: str,
    elements: Sequence[str],
    fractions: Sequence[float],
    *,
    gamma_kind: str = GAMMA_PRIME,
    data_dir: str | None = None,
) -> dict[str, Any]:
    """Высокотемпературная прочность γ′/γ″-выделения (dHTSol-overload 0x42bb94).

    ``solid_solution_rt_mpa`` — эталонная RT-прочность твёрдого раствора;
    ``precipitate_rt_mpa`` — эталонная RT-прочность выделения.  В JMatPro
    последнюю даёт расчёт выделений/tttconfig, в ThermoGar не портирован —
    помечается оценкой.  ``gamma_kind`` — ``gamma_prime`` (γ′) или
    ``gamma_double_prime`` (γ″).
    """
    result = high_temperature_precipitate_strength(
        temperature_k, solid_solution_rt_mpa, precipitate_rt_mpa, phase,
        elements, fractions, gamma_kind=gamma_kind, data_dir=data_dir,
    )
    return {
        "available": True,
        "reason": None,
        "quality": _quality({
            "gamma_precip": QUALITY_DATA, "precip_rt": QUALITY_ESTIMATE,
        }),
        "sources": {
            "gamma_precip": "Прочность выделения γ′/γ″ (модель производителя)",
            "precip_rt": (
                "Эталонная прочность выделения (оценка: расчёт выделений "
                "не портирован)"),
        },
        "values": {
            "temperature_k": temperature_k,
            "solid_solution_rt_mpa": solid_solution_rt_mpa,
            "precipitate_rt_mpa": precipitate_rt_mpa,
            "gamma_kind": gamma_kind,
            "precipitate_high_t_mpa": result.precipitate_high_t_mpa,
            "gamma_term_mpa": result.gamma_term_mpa,
            "sigma_mpa": result.sigma_mpa,
        },
        "note": (
            "Прочность выделения γ′/γ″ на высокой температуре: эталонная "
            "прочность выделения ослабляется по dHTSol-формуле и добавляется "
            "γ′/γ″-член. Эталонная прочность выделения — оценка (расчёт "
            "выделений производителя не портирован)."
        ),
    }


# ---------------------------------------------------------------------------
# 4. Отпуск
# ---------------------------------------------------------------------------
def build_temper_report(
    *,
    carbon_wt_percent: float,
    temperature_k: float,
    time_s: float,
    matrix: MatrixProperties,
    alloy: str = "General Steel",
    data_dir: str | None = None,
) -> dict[str, Any]:
    """YS/TS/Hv/HRc и радиус цементита по ``temper.exe`` (одна точка T, t).

    ``matrix`` — свойства матрицы (феррита) при RT в Па: G, B, E, ν.  В
    вкладке E/ν из 27-Б, G = E/(2(1+ν)), B — ручной ввод (в CDB 27-Б
    объёмный модуль только для LIQUID).
    """
    point = tempering_point(
        temperature_k, time_s, carbon_wt_percent, matrix,
        alloy=alloy, data_dir=data_dir,
    )
    return {
        "available": True,
        "reason": None,
        "quality": _quality({
            "ys": QUALITY_DATA, "ts": QUALITY_DATA,
            "hv": QUALITY_DATA, "hrc": QUALITY_DATA,
            "radius": QUALITY_DATA, "m3c": QUALITY_DATA,
            "matrix": QUALITY_DATA,
        }),
        "sources": {
            "ys": "Упрочнение цементитом (модель производителя)",
            "ts": "Пересчёт предела текучести в предел прочности",
            "hv": "Пересчёт предела текучести в твёрдость HV",
            "hrc": "Пересчёт твёрдости HV в HRC",
            "radius": "Рост частиц цементита (модель)",
            "m3c": "Доля цементита по углероду",
            "matrix": "Модули матрицы: E и ν — таблица, G = E/(2(1+ν)), B — ручной ввод",
        },
        "values": {
            "carbon_wt_percent": carbon_wt_percent,
            "temperature_k": temperature_k, "time_s": time_s,
            "m3c_fraction": point["mole_fraction_m3c"],
            "initial_radius_nm": point["initial_radius_nm"],
            "radius_nm": point["radius_nm"],
            "ferrite_strength_mpa": point["ferrite_strength_mpa"],
            "cementite_strength_mpa": point["cementite_strength_mpa"],
            "yield_strength_mpa": point["yield_strength_mpa"],
            "tensile_strength_mpa": point["tensile_strength_mpa"],
            "hardness_hv": point["hardness_hv"],
            "hardness_hrc": point["hardness_hrc"],
        },
        "note": (
            "Модель упрочнения цементитом: доля цементита по углероду, укрупнение "
            "частиц, прочность феррита 630 − 0.15·(T−273.15) МПа. Модули матрицы — "
            "входы."
        ),
    }


# ---------------------------------------------------------------------------
# 5. Реаустенитизация
# ---------------------------------------------------------------------------
def build_reaus_report(
    *,
    ae1_K: float,
    full_austenite_K: float,
    pearlite_fraction: float,
    ferrite_fraction: float,
    a_eq_T: Sequence[float],
    a_eq_F: Sequence[float],
    driving_T: Sequence[float] | None = None,
    dG_PTOA: Sequence[float] | None = None,
    dG_FATOA: Sequence[float] | None = None,
    heating_rates_K_per_s: Sequence[float] = (1.0,),
    final_temperature_K: float = 1150.0,
    isothermal_stop_time_s: int = 0,
    microstructure_type: int = 0,
    driving_meta: Mapping[str, Any] | None = None,
) -> dict[str, Any]:
    """Равновесная Aeq(T) и кинетика f_A(T,t) PTOA/FATOA при таблицах ΔG.

    ``dG_PTOA``/``dG_FATOA`` — движущие силы ΔG(P→A) и ΔG(F+A→A), Дж/моль.
    В 30-А их даёт ``reaustenitisation_driving_forces`` (определение createIN
    восстановлено статически, числа — pycalphad-замена, ``quality="оценка"``);
    сюда передаётся ``driving_meta = driving.as_dict()``.  Без таблиц ΔG
    показывается только равновесная доля Aeq(T).  С таблицами (в т.ч. ручными
    синтетическими, как в 27-З) считается ``calculate_reaustenitisation``:
    CHT-кривые по каждой скорости нагрева, TTA-сводка по ним (``tta_curves``)
    и изотермическая выдержка, если задана.
    """
    from thermogar_jmatpro_reaus import tta_from_curve

    a_eq = {
        "T_K": [float(v) for v in a_eq_T],
        "a_eq": [float(v) for v in a_eq_F],
    }
    kinetic: dict[str, Any] | None = None
    kinetic_error: str | None = None
    driving_block: dict[str, Any] | None = None
    driving_quality = QUALITY_ESTIMATE
    driving_source = "Движущие силы: ручные таблицы ΔG (тест/ввод)"
    if driving_meta:
        driving_quality = str(driving_meta.get("quality") or QUALITY_ESTIMATE)
        meta_sources = driving_meta.get("sources") or {}
        driving_source = str(
            meta_sources.get("dG_PTOA")
            or meta_sources.get("dG_FATOA")
            or driving_source
        )
    if driving_T is not None or dG_PTOA is not None or dG_FATOA is not None:
        if driving_T is None or dG_PTOA is None or dG_FATOA is None:
            raise ValueError(
                "для кинетики реаустенитизации нужны все три таблицы: "
                "driving_T, dG_PTOA, dG_FATOA")
        driving_block = {
            "T_K": [float(v) for v in driving_T],
            "dG_PTOA_J_per_mol": [float(v) for v in dG_PTOA],
            "dG_FATOA_J_per_mol": [float(v) for v in dG_FATOA],
            "quality": driving_quality,
            "source": driving_source,
        }
        if driving_meta:
            for key in (
                "g_austenite_j_mol", "g_ferrite_j_mol",
                "g_ferrite_cementite_equilibrium_j_mol",
                "g_ferrite_austenite_equilibrium_j_mol",
                "pearlite_fraction", "ferrite_fraction", "pdens",
                "method", "sources",
            ):
                if key in driving_meta:
                    value = driving_meta[key]
                    driving_block[key] = (
                        dict(value) if isinstance(value, Mapping) else value)
        try:
            inputs = ReaustenitisationInputs(
                ae1_K=ae1_K, full_austenite_K=full_austenite_K,
                pearlite_fraction=pearlite_fraction,
                ferrite_fraction=ferrite_fraction,
                driving_force_temperature_K=list(driving_T),
                dG_pearlite_to_austenite_J_per_mol=list(dG_PTOA),
                dG_ferrite_plus_austenite_to_austenite_J_per_mol=list(dG_FATOA),
                equilibrium_austenite_temperature_K=list(a_eq_T),
                equilibrium_austenite_fraction=list(a_eq_F),
                heating_rates_K_per_s=list(heating_rates_K_per_s),
                final_temperature_K=final_temperature_K,
                isothermal_stop_time_s=isothermal_stop_time_s,
                microstructure_type=microstructure_type,
            )
            result = calculate_reaustenitisation(inputs)
            active = result.active_curve
            if active is not None:
                tta_list = None
                if result.tta is not None:
                    tta_list = [
                        {"rate_K_s": r.heating_rate_K_per_s,
                         "start_K": r.start_temperature_K,
                         "end_K": r.end_temperature_K,
                         "homog_K": r.homogenisation_temperature_K}
                        for r in result.tta
                    ]
                tta_curves = []
                for curve in result.continuous:
                    tta = tta_from_curve(curve, microstructure_type)
                    tta_curves.append({
                        "rate_K_s": tta.heating_rate_K_per_s,
                        "start_K": tta.start_temperature_K,
                        "end_K": tta.end_temperature_K,
                        "homog_K": tta.homogenisation_temperature_K,
                    })
                iso_rows = (
                    result.isothermal.as_dicts()
                    if result.isothermal is not None else None
                )
                if iso_rows is not None and len(iso_rows) <= 1:
                    iso_rows = None  # выдержка 0 с — не показываем пустую «кривую»
                kinetic = {
                    "curve": active.as_dicts(),
                    "curves": [
                        {"rate_K_s": float(c.heating_rate_K_per_s),
                         "curve": c.as_dicts()}
                        for c in result.continuous
                    ],
                    "tta": tta_list,
                    "tta_curves": tta_curves,
                    "isothermal": iso_rows,
                }
        except Exception as error:  # noqa: BLE001 — честный прочерк с причиной
            kinetic_error = str(error)

    return {
        "available": True,
        "reason": None,
        "kinetic_computed": kinetic is not None,
        "kinetic_error": kinetic_error,
        "quality": _quality({
            "ae1": QUALITY_ESTIMATE, "full_austenite": QUALITY_ESTIMATE,
            "a_eq": QUALITY_DATA,
            "pearlite_fraction": QUALITY_ESTIMATE,
            "ferrite_fraction": QUALITY_ESTIMATE,
            "dG": driving_quality,
        }),
        "sources": {
            "ae1": "Температура Ae1 (оценка по доле аустенита)",
            "full_austenite": "Температура полного аустенита (оценка по доле аустенита)",
            "a_eq": "Равновесная доля аустенита (термодинамическая база)",
            "pearlite_fraction": (
                "Доля аустенита при Ae1 (нормировано на FCC+BCC) — как __dPeaFraTPs createIN"
            ),
            "ferrite_fraction": (
                "Доля феррита при Ae1 (нормировано на FCC+BCC) — как __dFerFraTPs createIN"
            ),
            "dG": driving_source,
        },
        "values": {
            "ae1_K": ae1_K, "full_austenite_K": full_austenite_K,
            "pearlite_fraction": pearlite_fraction,
            "ferrite_fraction": ferrite_fraction,
        },
        "a_eq": a_eq,
        "driving_forces": driving_block,
        "kinetic": kinetic,
        "note": (
            "Движущие силы ΔG_PA и ΔG_FAA — разности/нормировка энергий Гиббса "
            "фаз по восстановленному определению createIN; численно это "
            "pycalphad-замена по термодинамической базе, качество «оценка». "
            "С таблицами ΔG считается кинетика PTOA/FATOA: f_A(T,t) на "
            "CHT-нагреве и изотермической выдержке; Aeq(T) — равновесный потолок. "
            "Без таблиц ΔG показывается только Aeq(T)."
        ),
    }


# ---------------------------------------------------------------------------
# 6a. SFE (оценка)
# ---------------------------------------------------------------------------
def sfe_summary(
    *,
    sfe_j_m2: float,
    delta_g_j_mol: float,
    temperature_k: float,
    g_fcc_j_mol: float | None = None,
    g_hcp_j_mol: float | None = None,
) -> dict[str, Any]:
    """[В] SFE: γ (мДж/м²) и ΔG = G_HCP − G_FCC (Дж/моль) — помечено оценкой."""
    return {
        "quality": _quality({"sfe": QUALITY_ESTIMATE, "delta_g": QUALITY_ESTIMATE}),
        "sources": {
            "sfe": SOURCES["sfe"],
            "delta_g": "Разность энергий ГЦК и ГПУ из термодинамической базы",
        },
        "values": {
            "temperature_k": temperature_k,
            "sfe_mJ_m2": sfe_j_m2 * 1000.0,
            "delta_g_j_mol": delta_g_j_mol,
            "g_fcc_j_mol": g_fcc_j_mol,
            "g_hcp_j_mol": g_hcp_j_mol,
        },
        "note": SFE_NOTE,
    }


# ---------------------------------------------------------------------------
# 6b. LSW-укрупнение
# ---------------------------------------------------------------------------
def build_coarsen_report(
    *,
    sigma_j_m2: float,
    d_eff_m2_s: float,
    v_molar_m3_mol: float,
    n_alpha: float,
    n_beta: float,
    temperature_k: float,
    r0_m: float,
    time_s: float,
    phi: float = 2.0,
    data_dir: str | None = None,
) -> dict[str, Any]:
    """LSW: r(t) = (r0³ + k·t)^(1/3) по ``coarse.exe`` dCoarsenRateCal.

    Входы σ/D_eff/Vm/Nα/Nβ/r0 — модельные; в вкладке D_eff считается из
    ``diffusion.def`` (``coarse_effective_diffusivity``), σ для сталей —
    заглушка exe 0.3 Дж/м² (оценка), остальное — ручной ввод.
    """
    result = coarsening_assessment(
        sigma_j_m2, d_eff_m2_s, v_molar_m3_mol, n_alpha, n_beta, temperature_k,
        r0_m=r0_m, time_s=time_s, phi=phi, data_dir=data_dir,
    )
    return {
        "available": True,
        "reason": None,
        "quality": _quality({
            "radius": QUALITY_DATA, "k": QUALITY_DATA,
            "sigma": QUALITY_ESTIMATE, "d_eff": QUALITY_DATA,
        }),
        "sources": {
            "radius": "Укрупнение частиц (модель LSW)",
            "k": "Коэффициент укрупнения (модель LSW)",
            "sigma": "Межфазная энергия (оценка)",
            "d_eff": "Эффективная диффузия",
        },
        "values": {
            "temperature_k": temperature_k, "sigma_j_m2": sigma_j_m2,
            "d_eff_m2_s": d_eff_m2_s, "v_molar_m3_mol": v_molar_m3_mol,
            "n_alpha": n_alpha, "n_beta": n_beta, "phi": phi,
            "r0_nm": r0_m * 1e9, "time_s": time_s,
            "k_m3_s": result["k_m3_s"],
            "code_rate_nm_h_minus_one_third": result["code_rate_nm_h_minus_one_third"],
            "radius_nm": result["radius_m"] * 1e9,
        },
        "note": (
            "Межфазная энергия стали — 0.3 Дж/м² (оценка); показатель модели — "
            "диаметр частицы."
        ),
    }


# ---------------------------------------------------------------------------
# 6c. Усталость Coffin–Manson
# ---------------------------------------------------------------------------
def build_fatigue_report(
    *,
    sigma_u_mpa: float,
    epsilon_f_prime: float,
    E_GPa: float,
    b: float,
    c: float,
    total_strain_range: float | None = None,
    reversals_2n: float | None = None,
) -> dict[str, Any]:
    """N(Δε) по Coffin–Manson: Δε/2 = (σf'/E)(2N)^b + εf'(2N)^c.

    ``b``/``c`` — пользовательские фиты (JMatPro их не подбирает); σf'=σu,
    εf'=εf — подход статьи.  Даёт либо Δε по 2N, либо N по Δε (обращение).
    """
    parameters = from_tensile(sigma_u_mpa, epsilon_f_prime, E_GPa, b, c)
    values: dict[str, float | None] = {
        "sigma_u_mpa": sigma_u_mpa, "epsilon_f_prime": epsilon_f_prime,
        "E_GPa": E_GPa, "b": b, "c": c,
    }
    if total_strain_range is not None:
        cycles = life_from_strain_range(parameters, total_strain_range)
        values["total_strain_range"] = total_strain_range
        values["cycles_N"] = cycles
        values["reversals_2n"] = 2.0 * cycles
    if reversals_2n is not None:
        values["reversals_2n"] = reversals_2n
        values["amplitude"] = strain_amplitude(parameters, reversals_2n)
        values["strain_range"] = strain_range(parameters, reversals_2n)
    return {
        "available": True,
        "reason": None,
        "quality": _quality({
            "n": QUALITY_DATA, "b": QUALITY_ESTIMATE, "c": QUALITY_ESTIMATE,
            "tensile": QUALITY_ESTIMATE,
        }),
        "sources": {
            "n": "Усталость (соотношение Coffin–Manson)",
            "b": "Показатель b (пользовательский)",
            "c": "Показатель c (пользовательский)",
            "tensile": "Прочность и пластичность — ручной ввод",
        },
        "values": values,
        "note": (
            "Показатели b и c — пользовательские; прочность и пластичность — "
            "ручной ввод."
        ),
    }


__all__ = [
    "QUALITY_DATA", "QUALITY_ESTIMATE", "ATTRIBUTION",
    "ALLOY_PRESETS", "DEFAULT_ALLOY", "UNSUPPORTED_CREEP_STRUCTURES",
    "ALLOY_LABELS", "QUALITY_LABELS", "STRUCTURE_LABELS",
    "SOURCES", "SFE_NOTE",
    "format_number", "is_steel_composition", "resolve_structure",
    "coarsen_alloy_name", "MatrixProperties", "CoffinMansonParameters",
    "build_ttt_report", "build_ttp_report", "build_creep_report",
    "build_flow_report", "build_ti_strength_report",
    "build_precipitate_strength_report",
    "build_temper_report", "build_reaus_report",
    "sfe_summary", "build_coarsen_report", "build_fatigue_report",
]
