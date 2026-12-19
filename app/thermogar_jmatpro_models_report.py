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
Реаустенитизация     ``thermogar_jmatpro_reaus`` (``reaus.exe``); движущие
                     силы ΔG не восстановлены — кинетика только при ручных ΔG
SFE / LSW / усталость ``thermogar_jmatpro_sfe`` [В], ``..._coarsen``
                     (``coarse.exe``), ``..._fatigue`` (Coffin–Manson, PDF)
===================  =======================================================

**Правило качества.**  Числа, прямо транскрибированные из конфигов JMatPro 7
или из TDB равновесием, — ``"данные"``; то, что даёт некалиброванная модель
или эвристика, — ``"оценка"``.  Ничего не подставляется «по памяти»:
SFE — [В]-реконструкция 27-Е с ``coefficient=1.0``, σp — 0 (нижняя оценка),
TFs/TPs — эвристика pycalphad-адаптера, движущие силы реаустенитизации —
не восстановлены (``createIN`` JMatPro, закрытая термобиблиотека).

Модуль не импортирует Streamlit и pycalphad на верхнем уровне: расчётные
модули делают это лениво внутри функций.
"""
from __future__ import annotations

import math
from typing import Any, Mapping, Sequence

from thermogar_jmatpro_coarsen import coarsening_assessment
from thermogar_jmatpro_creep import (
    creep_assessment,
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
    controlling_strength,
    ddc_stress_from_rate,
    flow_stress_ddg,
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

#: Источники входов, общие для блоков (совпадают с 28-Г).
SOURCES = {
    "E": "27-Б phase_property YOUNGS_MODULUS (CDB JMatPro)",
    "nu": "27-Б phase_property POISSONS_RATIO (CDB JMatPro)",
    "G": "G = E/(2(1+ν)) из E, ν (27-Б; как в 27-В)",
    "sigma_y": "27-Д dHTSol на F_S (Flow_Stress.CDB, CEF)",
    "sigma_p": "27-В precipitate_back_stress; без YS выделений = 0 (нижняя оценка)",
    "sfe": "27-Е [В] sfe_from_gibbs: γ = coefficient·(G_HCP−G_FCC)/A_111",
    "phase_fractions": "pycalphad equilibrium на выбранной TDB",
}

SFE_NOTE = (
    "[В] 27-Е: γ = coefficient·(G_HCP − G_FCC)/A_111, coefficient=1.0. "
    "Численной формулы JMatPro в PDF нет, модель не калибрована."
)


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
                "Модель TTT/CCT — стальная (hslattt.exe): нужен состав с "
                "Fe и C (мас.%)."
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
            "Ms": "hslattt.exe calculateMs(std::string) (27-Г, транскрипт)",
            "Bs": "hslattt.exe _main (27-Г, транскрипт)",
            "TFs": "pycalphad-адаптер на JMatPro Fe.tdb (эвристика, не JMatPro)",
            "TPs": "pycalphad-адаптер на JMatPro Fe.tdb (эвристика, не JMatPro)",
            "times": "hslattt.exe calculateTTT/calculateCCT (Kirkaldy, 27-Г)",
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
            "TFs/TPs/VeqF — эвристика pycalphad-адаптера (не выгрузка JMatPro); "
            "Grain — параметр hslattt.exe (2^((Grain−1)/2)), не ASTM N. "
            "Модель — стали (hslattt.exe), диффузия — его, не diffusion.def."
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
    """ε̇ и t_r по 27-В для структуры ``creep.def``.

    Для FCC-структур без ``sfe_J_m2`` creep-модуль поднимает ошибку (SFE в
    27-Б отсутствует) — вкладка передаёт SFE из 28-Г.  Неподдерживаемые
    структуры (HCP-ZR/BCC-ZR) — ``available=False``.
    """
    if structure in UNSUPPORTED_CREEP_STRUCTURES:
        return {
            "available": False,
            "reason": (
                f"Структура {structure} не поддержана ползучестью: в creep.def "
                "нет ARupture/BRupture."
            ),
            "quality": {}, "sources": {}, "values": {}, "note": "",
        }
    rate, rupture = creep_assessment(
        structure, temperature_k, sigma_mpa, composition,
        sfe_J_m2=sfe_J_m2, E_GPa=E_GPa, G_GPa=G_GPa,
        sigma_p_mpa=sigma_p_mpa, data_dir=data_dir,
    )
    return {
        "available": True,
        "reason": None,
        "quality": _quality({
            "rate": QUALITY_DATA, "rupture": QUALITY_DATA,
            "E": QUALITY_DATA, "G": QUALITY_DATA,
            "sfe": QUALITY_ESTIMATE, "sigma_p": QUALITY_ESTIMATE,
        }),
        "sources": {
            "rate": "creep.exe runCreepCalc2 (27-В, creep.def/diffusion.def)",
            "rupture": "creep.exe t_r = a·ε̇^b / 3600 (27-В)",
            "E": SOURCES["E"], "G": SOURCES["G"],
            "sfe": SOURCES["sfe"],
            "sigma_p": SOURCES["sigma_p"],
        },
        "values": {
            "temperature_k": temperature_k, "sigma_mpa": sigma_mpa,
            "structure": structure, "rate_per_s": rate.rate_per_s,
            "rupture_hours": rupture.rupture_hours,
            "E_GPa": E_GPa, "G_GPa": G_GPa,
            "sfe_J_m2": sfe_J_m2, "sigma_p_mpa": sigma_p_mpa,
        },
        "note": (
            "ε̇ — вторичная скорость; t_r — время до разрушения. SFE для FCC — "
            "оценка [В]; σp без данных о пределе текучести выделений = 0 "
            "(нижняя оценка)."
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
            "ddg": "ttpcn.exe dStressStrain (27-Д, DDG)",
            "ddc": "обращение вторичной ползучести 27-В (27-Д, DDC)",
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
            "DDG = σ(ε, ε̇, T) по ttpcn.exe; DDC = σ, при которой вторичная "
            "скорость ползучести 27-В равна ε̇; управляет меньшая из двух "
            "(min, как в runHighTemp). σ0.2 — σ_y из 27-Д."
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
            "ys": "temper.exe calcTemper TotYS = FerStr + dCemStrength (27-Ж)",
            "ts": "temper.exe getSHValue Yield→Tensile (sh.cfg General Steel)",
            "hv": "temper.exe getSHValue Yield→Hardness (sh.cfg General Steel)",
            "hrc": "temper.exe HRc = 122 − 1659.2/√(Hv+20) (27-Ж)",
            "radius": "temper.exe шаг роста r³+=B/(9RT), r0 из f_M3C (27-Ж)",
            "m3c": "temper.exe getEqMFraM3C (масс. доля M3C, 27-Ж)",
            "matrix": "E/ν из 27-Б; G = E/(2(1+ν)); B — ручной ввод (27-Б без B твёрдой фазы)",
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
            "Модель calcTemper (temper.exe): f_M3C по углероду, LSW-укрупнение "
            "цементита, FerStr = 630 − 0.15·(T−273.15) МПа. Пересчёт YS→TS/Hv — "
            "sh.cfg «General Steel». Матричные модули — входы (в JMatPro из "
            "temp/coldfire.out, феррит RT)."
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
) -> dict[str, Any]:
    """Равновесная доля аустенита Aeq(T) и, при ручных ΔG, кинетика f_A(T).

    Движущие силы ``dG_PTOA``/``dG_FATOA`` (ΔG(P→A) и ΔG(F+A→A)) в ``reaus.exe``
    считает ``createIN`` — закрытая термобиблиотека JMatPro, в ThermoGar не
    восстановлены (27-З/28-Г).  Поэтому без них кинетика KJMA/Avrami не
    считается, а возвращается только равновесная часть.  С ручными ΔG
    (тесты — синтетический набор, как в 27-З) запускается
    ``calculate_reaustenitisation``.
    """
    a_eq = {
        "T_K": [float(v) for v in a_eq_T],
        "a_eq": [float(v) for v in a_eq_F],
    }
    kinetic: dict[str, Any] | None = None
    kinetic_error: str | None = None
    if driving_T is not None or dG_PTOA is not None or dG_FATOA is not None:
        if driving_T is None or dG_PTOA is None or dG_FATOA is None:
            raise ValueError(
                "для кинетики реаустенитизации нужны все три таблицы: "
                "driving_T, dG_PTOA, dG_FATOA")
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
                kinetic = {"curve": active.as_dicts(), "tta": tta_list}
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
            "pearlite_fraction": QUALITY_DATA,
            "ferrite_fraction": QUALITY_DATA,
            "dG": QUALITY_ESTIMATE,
        }),
        "sources": {
            "ae1": "эвристика по доле FCC_A1 (порог), как TPs в 27-Г",
            "full_austenite": "эвристика по доле FCC_A1 >= порога",
            "a_eq": "равновесная мольная доля FCC_A1 (pycalphad)",
            "pearlite_fraction": "равновесная доля CEMENTITE ниже Ae1 (pycalphad)",
            "ferrite_fraction": "равновесная доля BCC_A2 ниже Ae1 (pycalphad)",
            "dG": "reaus.exe createIN (закрытая библиотека JMatPro) — НЕ восстановлены; ручной ввод",
        },
        "values": {
            "ae1_K": ae1_K, "full_austenite_K": full_austenite_K,
            "pearlite_fraction": pearlite_fraction,
            "ferrite_fraction": ferrite_fraction,
        },
        "a_eq": a_eq,
        "kinetic": kinetic,
        "note": (
            "Движущие силы ΔG(P→A) и ΔG(F+A→A) восстанавливаются только через "
            "закрытую термобиблиотеку JMatPro (createIN) и в ThermoGar не "
            "восстановлены — кинетика KJMA/Avrami считается только при ручных "
            "ΔG; здесь показана равновесная доля аустенита Aeq(T)."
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
            "delta_g": "27-Е [В]: ΔG = G_HCP − G_FCC из TDB (pycalphad)",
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
            "radius": "coarse.exe r³ = r0³ + k·t (27-Е, K_code — диаметр)",
            "k": "coarse.exe dCoarsenRateCal k = 8σD_eff·Nα(1−Nα)Vm/(9φ(Nβ−Nα)²RT)",
            "sigma": "сталь — заглушка exe 0.3 Дж/м² (IFE нет в tttconfig); Ni — 7e-6·Hm",
            "d_eff": "coarse.exe diffCalc0 по diffusion.def/creep.def (27-Е)",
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
            "σ для сталей — заглушка coarse.exe 0.3 Дж/м² (в tttconfig.def IFE "
            "есть только у Martensitic, в ветвях _main её нет); коэффициент "
            "0.3333 — литерал exe, не 1/3. K_code — диаметр (×2)."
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
            "n": "Strain_life_relationship.pdf ур.2 (Coffin–Manson, 27-Е)",
            "b": "пользовательский фит (JMatPro: b остаётся user-defined)",
            "c": "пользовательский фит (JMatPro: c остаётся user-defined)",
            "tensile": "σf'=σu, εf'=εf — подход статьи; ручной ввод",
        },
        "values": values,
        "note": (
            "b и c — пользовательские (JMatPro их не подбирает, справка "
            "fatigueplot.html); σf'=σu, εf'=εf — подход статьи. Численного "
            "кода Coffin–Manson в нативных exe нет (27-Е)."
        ),
    }


__all__ = [
    "QUALITY_DATA", "QUALITY_ESTIMATE", "ATTRIBUTION",
    "ALLOY_PRESETS", "DEFAULT_ALLOY", "UNSUPPORTED_CREEP_STRUCTURES",
    "SOURCES", "SFE_NOTE",
    "format_number", "is_steel_composition", "resolve_structure",
    "coarsen_alloy_name", "MatrixProperties", "CoffinMansonParameters",
    "build_ttt_report", "build_creep_report", "build_flow_report",
    "build_temper_report", "build_reaus_report",
    "sfe_summary", "build_coarsen_report", "build_fatigue_report",
]
