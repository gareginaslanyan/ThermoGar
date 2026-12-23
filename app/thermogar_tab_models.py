# -*- coding: utf-8 -*-
"""Вкладка «Модели» головного сценария ThermoGar (волна 28-В).

Шесть блоков расчётных моделей JMatPro 7 (интерфейс без слова «JMatPro» —
атрибуция в руководстве пользователя, решение владельца 16.12.2026):

* TTT/CCT — стальная модель Kirkaldy (``hslattt.exe``);
* Ползучесть — ε̇, t_r по структурам ``creep.def``;
* Кривая течения — DDG (σ(ε)) и DDC (обращение ε̇ ползучести) + что управляет;
* Отпуск — YS/TS/Hv/HRc и радиус цементита (``temper.exe``);
* Реаустенитизация — Aeq(T) и кинетика f_A(T,t) PTOA/FATOA при движущих
  силах ΔG_PA/ΔG_FAA (createIN-определение, pycalphad-замена — оценка);
* SFE / LSW-укрупнение / усталость Coffin–Manson.

Входы моделей считает ``app/thermogar_jmatpro_inputs.py`` (равновесие
pycalphad по составу и T), числа и честность — ``app/thermogar_jmatpro_models_report.py``.
Вкладка только форматирует и показывает ``quality`` («данные»/«оценка») и
``sources``.  Подписи — черновики на согласование владельцу; дизайн — отдельная
задача.
"""
from __future__ import annotations

import math
from typing import Any

import matplotlib.pyplot as plt
import pandas as pd
import streamlit as st

from thermogar_palette import ThemedFigure
from thermogar_app_common import (
    build_input,
    chart_figure,
    parse_composition,
    style_chart_axes,
)
from thermogar_app_context import RunServices, SidebarContext
from thermogar_user_errors import EMPTY_CELL_TEXT
from thermogar_jmatpro_report import is_jmatpro_database
import thermogar_jmatpro_models_report as mr
import thermogar_jmatpro_inputs as ji
import thermogar_jmatpro_creep as jcreep
import thermogar_jmatpro_ttt as jttt
import thermogar_jmatpro_ttp as jttp
import thermogar_jmatpro_temper as jtemper
import thermogar_jmatpro_coarsen as jcoarsen

#: Кандидаты фаз для равновесия входов (матрица + обычные выделения).
#: Пересекаются с фазами выбранной базы; FE4N намеренно не входит (обход 28-Ж).
_MODEL_PHASE_CANDIDATES = (
    "FCC_A1", "BCC_A2", "HCP_A3", "GAMMA_PRIME", "M23C6", "CHI_A12", "CEMENTITE",
)


def _family(database_key: str) -> str:
    """Семейство JMatPro по ключу базы: ``jm_fe`` → ``fe``."""
    key = str(database_key).strip().lower()
    return key[3:] if key.startswith("jm_") else key


def _composition_wt(sidebar: SidebarContext) -> dict[str, float]:
    """Состав текущей боковой панели в масс.% (сумма 100, включая основу)."""
    entered = parse_composition(sidebar.composition_text)
    _components, _conditions, _overall_x, overall_w = build_input(
        sidebar.db, sidebar.available_elements, entered, sidebar.units, sidebar.balance)
    return {el: 100.0 * frac for el, frac in overall_w.items() if el != "VA"}


def _model_phases(db: Any) -> tuple[str, ...]:
    known = {str(p).upper() for p in db.phases}
    return tuple(p for p in _MODEL_PHASE_CANDIDATES if p in known)


def _equilibrium(
    composition_wt: dict[str, float],
    temperature_k: float,
    *,
    sidebar: SidebarContext,
    compute_sfe: bool,
):
    """Входы моделей из 28-Г для одного (состав, T) на выбранной базе."""
    return ji.equilibrium_inputs(
        composition_wt, temperature_k, database=sidebar.db,
        phases=_model_phases(sidebar.db), compute_sfe=compute_sfe,
    )


def _render_quality(block: dict[str, Any]) -> None:
    quality = block.get("quality") or {}
    if quality:
        st.markdown("**Качество входов**")
        st.dataframe(
            pd.DataFrame(
                [{"Вход": mr.QUALITY_LABELS.get(key, key), "Качество": value}
                 for key, value in quality.items()],
                columns=["Вход", "Качество"],
            ),
            width="stretch", hide_index=True, placeholder=EMPTY_CELL_TEXT,
        )
    with st.expander("Источники и ограничения", expanded=False):
        for key, value in (block.get("sources") or {}).items():
            st.caption(f"• {key}: {value}")
        note = block.get("note")
        if note:
            st.caption(str(note))


def _show_unavailable(block: dict[str, Any]) -> None:
    st.info(block.get("reason") or "Блок недоступен для выбранного состава.")


# ---------------------------------------------------------------------------
# 1. TTT/CCT
# ---------------------------------------------------------------------------
def _render_ttt_block(
    composition_wt: dict[str, float], *, sidebar: SidebarContext, services: RunServices
) -> None:
    st.markdown("### Диаграммы TTT и CCT (сталь)")
    st.caption(
        "Время до 0.1 % и 99.9 % превращения аустенита в феррит, перлит и "
        "бейнит; температуры Ms и Bs."
    )
    if not mr.is_steel_composition(composition_wt):
        st.info(
            "Модель стальная: нужен состав с Fe и C. "
            "Для текущего состава блок недоступен."
        )
        return
    austenitisation_c = st.number_input(
        "Температура аустенитизации, °C", value=850.0, step=10.0,
        format="%.0f", key="models_ttt_aust",
    )
    grain = st.number_input(
        "Размер зерна (параметр модели), усл. ед.", min_value=0.5, value=8.0, step=0.5,
        format="%.1f", key="models_ttt_grain",
    )
    state_key = "_thermogar_models_ttt"
    if st.button("Рассчитать TTT/CCT", type="primary", key="models_ttt_calc"):
        try:
            with st.spinner("Равновесие и кривые TTT/CCT…"):
                thermo = jttt.thermo_inputs_pycalphad(
                    composition_wt, tdb_path=str(ji.JMATPRO_DB_DIR / "Fe.tdb"),
                    start_temp_K=float(austenitisation_c) + 273.15,
                    stop_temp_K=float(austenitisation_c) - 300.0, step_K=25.0,
                )
                block = mr.build_ttt_report(
                    composition_wt, TFs_K=thermo["TFs"], TPs_K=thermo["TPs"],
                    veq_T=thermo["veq_T"], veq_F=thermo["veq_F"],
                    start_temp_K=float(austenitisation_c) + 273.15,
                    grain=float(grain),
                )
            st.session_state[state_key] = block
        except Exception as error:  # noqa: BLE001
            services.render_friendly_error(error, context="TTT/CCT")
    block = st.session_state.get(state_key)
    if isinstance(block, dict) and block.get("available"):
        values = block["values"]
        metric_columns = st.columns(4)
        metric_columns[0].metric("Ms, °C", f'{values["Ms_C"]:.2f}')
        metric_columns[1].metric("Bs, °C", f'{values["Bs_C"]:.2f}')
        metric_columns[2].metric("Начало феррита, °C", f'{values["TFs_C"]:.1f}')
        metric_columns[3].metric("Начало перлита, °C", f'{values["TPs_C"]:.1f}')
        nose = block["ttt_nose"]
        nose_rows = [
            {"Фаза": "Феррит", "Температура носа, °C": mr.format_number(nose["ferrite"][0] - 273.15 if nose["ferrite"] else None),
             "Время носа, с": mr.format_number(nose["ferrite"][1] if nose["ferrite"] else None)},
            {"Фаза": "Перлит", "Температура носа, °C": mr.format_number(nose["pearlite"][0] - 273.15 if nose["pearlite"] else None),
             "Время носа, с": mr.format_number(nose["pearlite"][1] if nose["pearlite"] else None)},
            {"Фаза": "Бейнит", "Температура носа, °C": mr.format_number(nose["bainite"][0] - 273.15 if nose["bainite"] else None),
             "Время носа, с": mr.format_number(nose["bainite"][1] if nose["bainite"] else None)},
        ]
        st.markdown("**Носы TTT (доля 0.1 %)**")
        st.dataframe(pd.DataFrame(nose_rows), width="stretch", hide_index=True,
                     placeholder=EMPTY_CELL_TEXT)
        cct_rows = []
        for row in block["cct"]:
            cct_rows.append({
                "Параметр охлаждения": f'{row["cooling_param"]:.5g}',
                "Скорость охлаждения, К/с": f'{row["cooling_rate_K_s"]:.6g}',
                "Феррит, °C": mr.format_number(row["ferrite_start_K"] - 273.15 if row["ferrite_start_K"] is not None else None),
                "Перлит, °C": mr.format_number(row["pearlite_start_K"] - 273.15 if row["pearlite_start_K"] is not None else None),
                "Бейнит, °C": mr.format_number(row["bainite_start_K"] - 273.15 if row["bainite_start_K"] is not None else None),
            })
        st.markdown("**CCT: начало превращений**")
        st.dataframe(pd.DataFrame(cct_rows), width="stretch", hide_index=True,
                     placeholder=EMPTY_CELL_TEXT)
        _render_quality(block)
    elif isinstance(block, dict):
        _show_unavailable(block)


# ---------------------------------------------------------------------------
# 1б. TTP M(C,N)
# ---------------------------------------------------------------------------
def _render_ttp_block(
    composition_wt: dict[str, float], *, sidebar: SidebarContext, services: RunServices
) -> None:
    st.markdown("### Диаграмма TTP M(C,N) (аустенит)")
    st.caption(
        "Время до 0.1 % и 99 % выделения карбонитридов M(C,N) в аустените; "
        "две модели — по границам зёрен и в матрице."
    )
    has_mcn = any(
        str(p).upper() == "FCC_A1__M_C_N" for p in sidebar.db.phases)
    if not mr.is_steel_composition(composition_wt):
        st.info(
            "Модель для аустенита с M(C,N): нужен состав с Fe и C или N. "
            "Для текущего состава блок недоступен."
        )
        return
    if not has_mcn:
        st.info(
            "В выбранной базе нет фазы M(C,N) — блок недоступен. "
            "Выберите базу стали/нержавеющей стали."
        )
        return
    austenitisation_c = st.number_input(
        "Температура аустенитизации, °C", value=1100.0, step=10.0,
        format="%.0f", key="models_ttp_aust",
    )
    state_key = "_thermogar_models_ttp"
    if st.button("Рассчитать TTP M(C,N)", type="primary", key="models_ttp_calc"):
        try:
            with st.spinner("Равновесие и кривые TTP M(C,N)…"):
                thermo = jttp.ttp_thermo_inputs_pycalphad(
                    composition_wt, database=sidebar.db,
                    start_temp_K=float(austenitisation_c) + 273.15,
                    stop_temp_K=float(austenitisation_c) - 500.0, step_K=25.0,
                )
                block = mr.build_ttp_report(
                    composition_wt,
                    temperatures_K=thermo["temperatures_K"],
                    veq=thermo["veq"],
                    delta_gm_j_mol=thermo["delta_gm_j_mol"],
                    delta_hm_j_mol=thermo["delta_hm_j_mol"],
                    solution_temperature_k=float(austenitisation_c) + 273.15,
                )
            st.session_state[state_key] = block
        except Exception as error:  # noqa: BLE001
            services.render_friendly_error(error, context="TTP M(C,N)")
    block = st.session_state.get(state_key)
    if isinstance(block, dict) and block.get("available"):
        for name, nose in block["noses"].items():
            metric_columns = st.columns(2)
            label = "по границам зёрен" if name == "M(C,N) GB" else "в матрице"
            if nose is not None:
                metric_columns[0].metric(
                    f"Нос TTP ({label}), °C", f"{nose[0] - 273.15:.1f}")
                metric_columns[1].metric(
                    f"Время носа ({label}), с", f"{nose[1]:.4g}")
            else:
                metric_columns[0].metric(f"Нос TTP ({label}), °C", "—")
                metric_columns[1].metric(f"Время носа ({label}), с", "—")
        st.markdown("**Кривые TTP M(C,N) (доля от равновесного количества)**")
        st.dataframe(
            pd.DataFrame(
                [{
                    "T, °C": f'{row["T_K"] - 273.15:.1f}',
                    "GB 0.1 %, с": mr.format_number(row["M(C,N) GB;t0"]),
                    "GB 99 %, с": mr.format_number(row["M(C,N) GB;t1"]),
                    "Матрица 0.1 %, с": mr.format_number(row["M(C,N) Matrix;t0"]),
                    "Матрица 99 %, с": mr.format_number(row["M(C,N) Matrix;t1"]),
                } for row in block["rows"]],
                columns=["T, °C", "GB 0.1 %, с", "GB 99 %, с",
                         "Матрица 0.1 %, с", "Матрица 99 %, с"],
            ),
            width="stretch", hide_index=True, placeholder=EMPTY_CELL_TEXT,
        )
        _render_quality(block)
    elif isinstance(block, dict):
        _show_unavailable(block)


# ---------------------------------------------------------------------------
# 2. Ползучесть
# ---------------------------------------------------------------------------
def _plot_creep_curve(frame: pd.DataFrame, theme_type: str | None = None) -> plt.Figure:
    """Кривая ползучести ε(t) в теме ThermoGar (норма: без st.line_chart)."""
    figure, axes = plt.subplots(figsize=(8.0, 4.0))
    axes.plot(frame.index.to_numpy(), frame["Деформация ε"].to_numpy())
    style_chart_axes(
        figure, axes, "Кривая ползучести ε(t)", "Время, ч", "Деформация ε", theme_type
    )
    return figure


def _render_creep_curve(block: dict[str, Any]) -> None:
    """Кривая ε(t) (30-Г) и выбор времени/деформации для блока ползучести."""
    curve = block["curve"]
    values = block["values"]
    st.markdown("**Кривая ползучести ε(t)**")
    frame = pd.DataFrame({
        "Деформация ε": curve["strain"],
        "Первичная": curve["strain_primary"],
        "Вторичная": curve["strain_secondary"],
        "Третичная": curve["strain_tertiary"],
        "Скорость ε̇, 1/с": curve["strain_rate_per_s"],
    }, index=pd.Index(curve["time_h"], name="Время, ч"))
    if not frame.empty:
        figure = ThemedFigure(_plot_creep_curve, frame[["Деформация ε"]])
        st.pyplot(chart_figure(figure))
    with st.expander("Таблица кривой", expanded=False):
        st.dataframe(frame, width="stretch", hide_index=False, placeholder=EMPTY_CELL_TEXT)
    col_time, col_strain = st.columns(2)
    with col_time:
        time_h = st.number_input(
            "Время на кривой, ч", min_value=0.0, value=float(values["rupture_hours"]),
            step=1.0, format="%.4g", key="models_creep_time",
        )
        try:
            point = jcreep.creep_strain_point(
                values["rate_per_s"], float(time_h) * 3600.0,
                values["rupture_seconds"], initial_strain=values["initial_strain"],
                is_ratio=values["is_ratio"])
            st.metric("ε(t)", f'{point.strain_total:.6g}')
            st.caption(
                f'первичная {point.strain_primary:.4g} · вторичная '
                f'{point.strain_secondary:.4g} · третичная {point.strain_tertiary:.4g}'
            )
        except Exception as error:  # noqa: BLE001
            st.info(str(error))
    with col_strain:
        target = st.number_input(
            "Целевая деформация ε", min_value=float(values["initial_strain"]),
            value=float(values["strain_at_rupture"]), step=0.001,
            format="%.5g", key="models_creep_target",
        )
        try:
            t_s = jcreep.time_to_strain(
                float(target), values["rate_per_s"], values["rupture_seconds"],
                initial_strain=values["initial_strain"], is_ratio=values["is_ratio"])
            st.metric("Время до ε", f'{t_s / 3600.0:.6g} ч')
        except Exception as error:  # noqa: BLE001
            st.info(str(error))


def _render_creep_block(
    composition_wt: dict[str, float], *, sidebar: SidebarContext, services: RunServices
) -> None:
    st.markdown("### Ползучесть")
    st.caption(
        "Установившаяся скорость ползучести ε̇, время до разрушения t_r и "
        "полная кривая ε(t) с выбором времени или деформации."
    )
    alloy = st.selectbox(
        "Семейство сплава", mr.ALLOY_PRESETS,
        index=list(mr.ALLOY_PRESETS).index(mr.DEFAULT_ALLOY),
        format_func=lambda key: mr.ALLOY_LABELS.get(key, key),
        key="models_creep_alloy",
    )
    temperature_c = st.number_input(
        "Температура, °C", value=float(sidebar.definition["default_temperature"]),
        step=10.0, format="%.0f", key="models_creep_T",
    )
    sigma_mpa = st.number_input(
        "Напряжение σ, МПа", min_value=0.1, value=100.0, step=10.0,
        format="%.1f", key="models_creep_sigma",
    )
    if st.button("Рассчитать ползучесть", type="primary", key="models_creep_calc"):
        try:
            structure = jcreep.resolve_structure(alloy)
            temperature_k = float(temperature_c) + 273.15
            with st.spinner("Входы равновесия и ползучесть…"):
                inputs = _equilibrium(composition_wt, temperature_k, sidebar=sidebar, compute_sfe=True)
                block = mr.build_creep_report(
                    composition_wt, structure=structure, temperature_k=temperature_k,
                    sigma_mpa=float(sigma_mpa),
                    E_GPa=inputs.youngs_modulus_gpa, G_GPa=inputs.shear_modulus_gpa,
                    sfe_J_m2=inputs.sfe.sfe_j_m2 if inputs.sfe else None,
                    sigma_p_mpa=inputs.sigma_p_mpa,
                )
            st.session_state["_thermogar_models_creep"] = block
        except Exception as error:  # noqa: BLE001
            services.render_friendly_error(error, context="ползучесть")
    block = st.session_state.get("_thermogar_models_creep")
    if isinstance(block, dict) and block.get("available"):
        values = block["values"]
        metric_columns = st.columns(4)
        metric_columns[0].metric("ε̇, 1/с", f'{values["rate_per_s"]:.6g}')
        metric_columns[1].metric("t_r, ч", f'{values["rupture_hours"]:.6g}')
        metric_columns[2].metric("ε при разрушении", f'{values["strain_at_rupture"]:.4g}')
        metric_columns[3].metric(
            "Тип решётки",
            mr.STRUCTURE_LABELS.get(values["structure"], values["structure"]),
        )
        _render_quality(block)
        _render_creep_curve(block)
    elif isinstance(block, dict):
        _show_unavailable(block)


# ---------------------------------------------------------------------------
# 3. Кривая течения (DDG/DDC)
# ---------------------------------------------------------------------------
def _render_flow_block(
    composition_wt: dict[str, float], *, sidebar: SidebarContext, services: RunServices
) -> None:
    st.markdown("### Кривая течения")
    st.caption(
        "Напряжение σ(ε) при заданных деформации ε, скорости ε̇ и температуре T; "
        "сравнение моделей деформации и ползучести."
    )
    alloy = st.selectbox(
        "Семейство сплава", mr.ALLOY_PRESETS,
        index=list(mr.ALLOY_PRESETS).index(mr.DEFAULT_ALLOY),
        format_func=lambda key: mr.ALLOY_LABELS.get(key, key),
        key="models_flow_alloy",
    )
    temperature_c = st.number_input(
        "Температура, °C", value=float(sidebar.definition["default_temperature"]),
        step=10.0, format="%.0f", key="models_flow_T",
    )
    strain = st.number_input("Деформация ε", min_value=0.0, value=0.1, step=0.01,
                             format="%.4f", key="models_flow_eps")
    strain_rate = st.number_input(
        "Скорость деформации ε̇, 1/с", min_value=1e-10, value=3.33e-5,
        step=1e-4, format="%.5e", key="models_flow_rate",
    )
    if st.button("Рассчитать кривую течения", type="primary", key="models_flow_calc"):
        try:
            structure = jcreep.resolve_structure(alloy)
            temperature_k = float(temperature_c) + 273.15
            with st.spinner("Входы равновесия и кривая течения…"):
                inputs = _equilibrium(composition_wt, temperature_k, sidebar=sidebar, compute_sfe=True)
                block = mr.build_flow_report(
                    composition_wt, material=alloy, structure=structure,
                    temperature_k=temperature_k, strain=float(strain),
                    strain_rate_per_s=float(strain_rate),
                    sigma02_mpa=inputs.sigma_y_mpa, E_GPa=inputs.youngs_modulus_gpa,
                    G_GPa=inputs.shear_modulus_gpa,
                    sfe_J_m2=inputs.sfe.sfe_j_m2 if inputs.sfe else None,
                    sigma_p_mpa=inputs.sigma_p_mpa,
                )
            st.session_state["_thermogar_models_flow"] = block
        except Exception as error:  # noqa: BLE001
            services.render_friendly_error(error, context="кривая течения")
    block = st.session_state.get("_thermogar_models_flow")
    if isinstance(block, dict) and block.get("available"):
        values = block["values"]
        metric_columns = st.columns(4)
        metric_columns[0].metric("σ по деформации, МПа", f'{values["ddg_mpa"]:.4f}')
        metric_columns[1].metric("σ по ползучести, МПа", f'{values["ddc_mpa"]:.4f}')
        metric_columns[2].metric(
            "Определяет",
            {"DDG/deform": "деформация", "DDC/creep": "ползучесть"}.get(
                values["mechanism"], values["mechanism"]),
        )
        metric_columns[3].metric("σ, МПа", f'{values["controlling_mpa"]:.4f}')
        _render_quality(block)
    elif isinstance(block, dict):
        _show_unavailable(block)


# ---------------------------------------------------------------------------
# 4. Отпуск
# ---------------------------------------------------------------------------
def _render_temper_block(
    composition_wt: dict[str, float], *, sidebar: SidebarContext, services: RunServices
) -> None:
    st.markdown("### Отпуск")
    st.caption(
        "Упрочнение цементитом по мере отпуска: предел текучести и прочности, "
        "твёрдость и радиус частиц."
    )
    carbon_wt = float(composition_wt.get("C", 0.0))
    temperature_c = st.number_input(
        "Температура отпуска, °C", value=500.0, step=10.0,
        format="%.0f", key="models_temper_T",
    )
    time_h = st.number_input(
        "Время отпуска, ч", min_value=0.001, value=1.0, step=0.5,
        format="%.1f", key="models_temper_t",
    )
    bulk_gpa = st.number_input(
        "Объёмный модуль матрицы B, ГПа", min_value=1.0,
        value=170.0, step=10.0, format="%.1f", key="models_temper_B",
    )
    if st.button("Рассчитать отпуск", type="primary", key="models_temper_calc"):
        try:
            temperature_k = float(temperature_c) + 273.15
            with st.spinner("Входы равновесия и отпуск…"):
                inputs = _equilibrium(composition_wt, temperature_k, sidebar=sidebar, compute_sfe=False)
                E_gpa = inputs.youngs_modulus_gpa
                nu = inputs.poissons_ratio
                G_gpa = E_gpa / (2.0 * (1.0 + nu))
                matrix = jtemper.MatrixProperties(
                    G_gpa * 1e9, float(bulk_gpa) * 1e9, E_gpa * 1e9, nu)
                block = mr.build_temper_report(
                    carbon_wt_percent=carbon_wt, temperature_k=temperature_k,
                    time_s=float(time_h) * 3600.0, matrix=matrix,
                )
            st.session_state["_thermogar_models_temper"] = block
        except Exception as error:  # noqa: BLE001
            services.render_friendly_error(error, context="отпуск")
    block = st.session_state.get("_thermogar_models_temper")
    if isinstance(block, dict) and block.get("available"):
        values = block["values"]
        metric_columns = st.columns(5)
        metric_columns[0].metric("Предел текучести, МПа", f'{values["yield_strength_mpa"]:.3f}')
        metric_columns[1].metric("Предел прочности, МПа", f'{values["tensile_strength_mpa"]:.3f}')
        metric_columns[2].metric("Твёрдость HV", f'{values["hardness_hv"]:.3f}')
        metric_columns[3].metric("Твёрдость HRC", f'{values["hardness_hrc"]:.3f}')
        metric_columns[4].metric("Радиус цементита, нм", f'{values["radius_nm"]:.4f}')
        st.caption(
            f'C = {values["carbon_wt_percent"]:.3f} мас.%; '
            f'доля цементита = {values["m3c_fraction"]:.5f}; '
            f'начальный радиус = {values["initial_radius_nm"]:.4f} нм.'
        )
        _render_quality(block)
    elif isinstance(block, dict):
        _show_unavailable(block)


# ---------------------------------------------------------------------------
# 5. Реаустенитизация
# ---------------------------------------------------------------------------
def _render_reaus_block(
    composition_wt: dict[str, float], *, sidebar: SidebarContext, services: RunServices
) -> None:
    st.markdown("### Реаустенитизация")
    st.caption(
        "Доля аустенита f_A(T,t) при нагреве (CHT) и "
        "изотермической выдержке; движущие силы ΔG_PA и ΔG_FAA — оценка "
        "по равновесной базе; Aeq(T) — равновесный потолок."
    )
    if not mr.is_steel_composition(composition_wt):
        st.info(
            "Модель стальная: нужен состав с Fe и C. "
            "Для текущего состава блок недоступен."
        )
        return
    rate_columns = st.columns(3)
    with rate_columns[0]:
        rates_text = st.text_input(
            "Скорости нагрева, К/с (через запятую)", value="1, 10, 100",
            key="models_reaus_rates",
        )
    with rate_columns[1]:
        final_temperature_c = st.number_input(
            "Конечная температура нагрева, °C", min_value=300.0, max_value=1300.0,
            value=900.0, step=10.0, format="%.1f", key="models_reaus_Tfinal",
        )
    with rate_columns[2]:
        isothermal_s = st.number_input(
            "Изотермическая выдержка, с", min_value=0, max_value=200000,
            value=0, step=60, key="models_reaus_iso",
        )
    if st.button("Рассчитать кинетику реаустенитизации (CHT)", type="primary",
                 key="models_reaus_calc"):
        try:
            parts = [part.strip() for part in str(rates_text).replace(";", ",").split(",")
                     if part.strip()]
            if not parts:
                raise ji.InputsModelError("укажите хотя бы одну скорость нагрева, К/с")
            try:
                rates = tuple(float(part) for part in parts)
            except ValueError as error:
                raise ji.InputsModelError(
                    "скорости нагрева: нужны числа через запятую, например 1, 10, 100"
                ) from error
            if any((not math.isfinite(r)) or r <= 0.0 for r in rates):
                raise ji.InputsModelError("скорости нагрева должны быть > 0 К/с")
            with st.spinner("Равновесие, ΔG(T) и кинетика PTOA/FATOA…"):
                kinetic = ji.reaustenitisation_kinetic_inputs(
                    composition_wt, database=sidebar.db, phases=_model_phases(sidebar.db),
                    heating_rates_K_per_s=rates,
                    final_temperature_K=float(final_temperature_c) + 273.15,
                    isothermal_stop_time_s=int(isothermal_s),
                )
                d = kinetic.driving_forces
                block = mr.build_reaus_report(
                    ae1_K=kinetic.inputs.ae1_K,
                    full_austenite_K=kinetic.inputs.full_austenite_K,
                    pearlite_fraction=kinetic.inputs.pearlite_fraction,
                    ferrite_fraction=kinetic.inputs.ferrite_fraction,
                    a_eq_T=kinetic.equilibrium.a_eq_temperature_k,
                    a_eq_F=kinetic.equilibrium.a_eq_fraction,
                    driving_T=d.temperature_k,
                    dG_PTOA=d.dG_pearlite_to_austenite_J_per_mol,
                    dG_FATOA=d.dG_ferrite_plus_austenite_to_austenite_J_per_mol,
                    heating_rates_K_per_s=rates,
                    final_temperature_K=float(final_temperature_c) + 273.15,
                    isothermal_stop_time_s=int(isothermal_s),
                    driving_meta=d.as_dict(),
                )
            st.session_state["_thermogar_models_reaus"] = block
        except Exception as error:  # noqa: BLE001
            services.render_friendly_error(error, context="реаустенитизация")
    block = st.session_state.get("_thermogar_models_reaus")
    if isinstance(block, dict) and block.get("available"):
        values = block["values"]
        metric_columns = st.columns(5)
        metric_columns[0].metric("Ae1, °C", f'{values["ae1_K"] - 273.15:.1f}')
        metric_columns[1].metric("Полный аустенит, °C", f'{values["full_austenite_K"] - 273.15:.1f}')
        metric_columns[2].metric(
            "Перлит при Ae1, %", f'{100.0 * values["pearlite_fraction"]:.3f}')
        metric_columns[3].metric(
            "Феррит при Ae1, %", f'{100.0 * values["ferrite_fraction"]:.3f}')
        kinetic = block.get("kinetic") or {}
        active_curve = kinetic.get("curve") or []
        if active_curve:
            metric_columns[4].metric(
                "Аустенит в конце нагрева", f'{float(active_curve[-1]["austenite"]):.4f}')
        else:
            metric_columns[4].metric("Аустенит в конце нагрева", "—")

        driving = block.get("driving_forces")
        if isinstance(driving, dict) and driving.get("T_K"):
            st.markdown("**Движущие силы реаустенитизации ΔG(T), Дж/моль**")
            driving_frame = pd.DataFrame({
                "T, °C": [f'{float(v) - 273.15:.1f}' for v in driving["T_K"]],
                "ΔG_PA": [f'{float(v):.4g}' for v in driving["dG_PTOA_J_per_mol"]],
                "ΔG_FAA": [f'{float(v):.4g}' for v in driving["dG_FATOA_J_per_mol"]],
            })
            st.dataframe(driving_frame, width="stretch", hide_index=True,
                         placeholder=EMPTY_CELL_TEXT)
            st.caption(
                "Движущие силы: ΔG_PA = max(0, GM(феррит+цементит) − GM(аустенит)); "
                "ΔG_FAA = (f_P·GM(аустенит) + f_F·GM(феррит) − GM(феррит+аустенит))/(1−f_P). "
                "Числа — pycalphad-замена, качество «оценка»."
            )

        if kinetic.get("tta_curves"):
            st.markdown("**TTA по скоростям нагрева (f_A > 0.01 / > 0.99 / гомогенизация)**")
            tta_rows = kinetic["tta_curves"]
            tta_frame = pd.DataFrame({
                "Скорость, К/с": [f'{float(r["rate_K_s"]):g}' for r in tta_rows],
                "Старт, °C": [
                    mr.format_number(None if r["start_K"] is None else r["start_K"] - 273.15)
                    for r in tta_rows],
                "Конец, °C": [
                    mr.format_number(None if r["end_K"] is None else r["end_K"] - 273.15)
                    for r in tta_rows],
                "Гомогенизация, °C": [
                    mr.format_number(None if r["homog_K"] is None else r["homog_K"] - 273.15)
                    for r in tta_rows],
            })
            st.dataframe(tta_frame, width="stretch", hide_index=True,
                         placeholder=EMPTY_CELL_TEXT)

        def _thin(rows: list[dict[str, Any]], limit: int = 80) -> list[dict[str, Any]]:
            if len(rows) <= limit:
                return rows
            step = max(1, int(math.ceil(len(rows) / float(limit))))
            indices = sorted(set(list(range(0, len(rows), step)) + [len(rows) - 1]))
            return [rows[i] for i in indices]

        for curve_item in kinetic.get("curves") or []:
            curve_rows = curve_item["curve"]
            relevant = [row for row in curve_rows
                        if float(row["T_K"]) >= float(values["ae1_K"]) - 1.0]
            if not relevant:
                relevant = curve_rows[-1:]
            relevant = _thin(relevant)
            cht_frame = pd.DataFrame({
                "T, °C": [f'{float(row["T_K"]) - 273.15:.2f}' for row in relevant],
                "t, с": [f'{float(row["t_s"]):.4g}' for row in relevant],
                "f_A": [f'{float(row["austenite"]):.6g}' for row in relevant],
                "перлит": [f'{float(row["pearlite"]):.6g}' for row in relevant],
                "феррит": [f'{float(row["ferrite"]):.6g}' for row in relevant],
            })
            st.markdown(
                f'**CHT: скорость нагрева {float(curve_item["rate_K_s"]):g} К/с — f_A(T)**')
            st.dataframe(cht_frame, width="stretch", hide_index=True,
                         placeholder=EMPTY_CELL_TEXT)

        isothermal = kinetic.get("isothermal")
        if isothermal:
            isothermal = _thin(isothermal)
            iso_frame = pd.DataFrame({
                "t, с": [f'{float(row["t_s"]):.5g}' for row in isothermal],
                "T, °C": [f'{float(row["T_K"]) - 273.15:.2f}' for row in isothermal],
                "f_A": [f'{float(row["austenite"]):.6g}' for row in isothermal],
                "перлит": [f'{float(row["pearlite"]):.6g}' for row in isothermal],
                "феррит": [f'{float(row["ferrite"]):.6g}' for row in isothermal],
            })
            st.markdown("**Изотермическая выдержка после нагрева — f_A(t)**")
            st.dataframe(iso_frame, width="stretch", hide_index=True,
                         placeholder=EMPTY_CELL_TEXT)

        if block.get("kinetic_error"):
            st.warning(f'Кинетика не рассчитана: {block["kinetic_error"]}')

        a_eq = block["a_eq"]
        frame = pd.DataFrame({
            "T, °C": [f'{v - 273.15:.1f}' for v in a_eq["T_K"]],
            "Доля аустенита Aeq": [f'{v:.6g}' for v in a_eq["a_eq"]],
        })
        st.markdown("**Равновесная доля аустенита Aeq(T)**")
        st.dataframe(frame, width="stretch", hide_index=True, placeholder=EMPTY_CELL_TEXT)
        _render_quality(block)
    elif isinstance(block, dict):
        _show_unavailable(block)


# ---------------------------------------------------------------------------
# 6. SFE / LSW / усталость
# ---------------------------------------------------------------------------
def _render_sfe_lsw_fatigue_block(
    composition_wt: dict[str, float], *, sidebar: SidebarContext, services: RunServices
) -> None:
    st.markdown("### Энергия дефектов упаковки, укрупнение и усталость")

    # ---- SFE ----
    st.markdown("**Энергия дефектов упаковки (оценка)**")
    temperature_c = st.number_input(
        "Температура, °C", value=float(sidebar.definition["default_temperature"]),
        step=10.0, format="%.0f", key="models_sfe_T",
    )
    if st.button("Рассчитать ЭДУ", type="primary", key="models_sfe_calc"):
        try:
            with st.spinner("SFE из равновесия…"):
                inputs = _equilibrium(composition_wt, float(temperature_c) + 273.15,
                                      sidebar=sidebar, compute_sfe=True)
                sfe = inputs.sfe
                if sfe is None:
                    raise ji.InputsDataError("SFE не посчитана (нет FCC/HCP в базе)")
                block = mr.sfe_summary(
                    sfe_j_m2=sfe.sfe_j_m2, delta_g_j_mol=sfe.delta_g_j_mol,
                    temperature_k=sfe.temperature_k, g_fcc_j_mol=sfe.g_fcc_j_mol,
                    g_hcp_j_mol=sfe.g_hcp_j_mol,
                )
            st.session_state["_thermogar_models_sfe"] = block
        except Exception as error:  # noqa: BLE001
            services.render_friendly_error(error, context="SFE")
    block = st.session_state.get("_thermogar_models_sfe")
    if isinstance(block, dict):
        values = block["values"]
        metric_columns = st.columns(2)
        metric_columns[0].metric("ЭДУ γ, мДж/м²", f'{values["sfe_mJ_m2"]:.3f}')
        metric_columns[1].metric("ΔG = G(ГПУ)−G(ГЦК), Дж/моль", f'{values["delta_g_j_mol"]:.2f}')
        with st.expander("Источники и ограничения", expanded=False):
            st.caption(block["note"])
            for key, value in block["sources"].items():
                st.caption(f"• {mr.QUALITY_LABELS.get(key, key)}: {value}")

    st.divider()

    # ---- LSW ----
    st.markdown("**Укрупнение частиц r(t)**")
    alloy = st.selectbox(
        "Семейство сплава", mr.ALLOY_PRESETS,
        index=list(mr.ALLOY_PRESETS).index(mr.DEFAULT_ALLOY),
        format_func=lambda key: mr.ALLOY_LABELS.get(key, key),
        key="models_coarsen_alloy",
    )
    sigma_j_m2 = st.number_input(
        "Межфазная энергия σ, Дж/м²", min_value=0.01, value=0.3, step=0.05,
        format="%.2f", key="models_coarsen_sigma",
    )
    r0_nm = st.number_input("Начальный радиус, нм", min_value=0.1, value=10.0,
                            step=1.0, format="%.1f", key="models_coarsen_r0")
    time_h = st.number_input("Время, ч", min_value=0.1, value=100.0, step=10.0,
                             format="%.1f", key="models_coarsen_t")
    n_alpha = st.number_input("Растворимость в матрице Nα", min_value=1e-4, value=0.05, step=0.01,
                              format="%.4f", key="models_coarsen_na")
    n_beta = st.number_input("Растворимость в частице Nβ", min_value=1e-4, value=0.18, step=0.01,
                             format="%.4f", key="models_coarsen_nb")
    v_molar = st.number_input("Молярный объём Vm, м³/моль", min_value=1e-9,
                              value=7.0e-6, step=1e-6, format="%.2e", key="models_coarsen_vm")
    if st.button("Рассчитать укрупнение", type="primary", key="models_coarsen_calc"):
        try:
            temperature_k = float(temperature_c) + 273.15
            with st.spinner("Укрупнение…"):
                d_eff = jcoarsen.coarse_effective_diffusivity(
                    mr.coarsen_alloy_name(alloy), composition_wt, temperature_k)
                block = mr.build_coarsen_report(
                    sigma_j_m2=float(sigma_j_m2), d_eff_m2_s=d_eff,
                    v_molar_m3_mol=float(v_molar), n_alpha=float(n_alpha),
                    n_beta=float(n_beta), temperature_k=temperature_k,
                    r0_m=float(r0_nm) * 1e-9, time_s=float(time_h) * 3600.0,
                )
            st.session_state["_thermogar_models_coarsen"] = block
        except Exception as error:  # noqa: BLE001
            services.render_friendly_error(error, context="LSW-укрупнение")
    block = st.session_state.get("_thermogar_models_coarsen")
    if isinstance(block, dict) and block.get("available"):
        values = block["values"]
        metric_columns = st.columns(3)
        metric_columns[0].metric("Радиус r(t), нм", f'{values["radius_nm"]:.4f}')
        metric_columns[1].metric("Коэффициент k, м³/с", f'{values["k_m3_s"]:.4g}')
        metric_columns[2].metric("Показатель модели, нм·ч⁻¹ᐟ³", f'{values["code_rate_nm_h_minus_one_third"]:.4g}')
        _render_quality(block)

    st.divider()

    # ---- усталость ----
    st.markdown("**Усталость (Coffin–Manson)**")
    sigma_u_mpa = st.number_input("Предел прочности σu, МПа", min_value=1.0, value=1000.0,
                                  step=10.0, format="%.1f", key="models_fatigue_su")
    epsilon_f = st.number_input("Пластичность разрушения εf′", min_value=0.0, value=0.2,
                                step=0.01, format="%.4f", key="models_fatigue_ef")
    E_gpa = st.number_input("Модуль Юнга E, ГПа", min_value=1.0, value=200.0,
                            step=1.0, format="%.1f", key="models_fatigue_E")
    b = st.number_input("Показатель b", value=-0.07, step=0.005,
                        format="%.4f", key="models_fatigue_b")
    c = st.number_input("Показатель c", value=-0.75, step=0.005,
                        format="%.4f", key="models_fatigue_c")
    strain_range_input = st.number_input(
        "Размах деформации Δε", min_value=0.0001, value=0.02,
        step=0.005, format="%.5f", key="models_fatigue_de",
    )
    if st.button("Рассчитать усталость", type="primary", key="models_fatigue_calc"):
        try:
            block = mr.build_fatigue_report(
                sigma_u_mpa=float(sigma_u_mpa), epsilon_f_prime=float(epsilon_f),
                E_GPa=float(E_gpa), b=float(b), c=float(c),
                total_strain_range=float(strain_range_input),
            )
            st.session_state["_thermogar_models_fatigue"] = block
        except Exception as error:  # noqa: BLE001
            services.render_friendly_error(error, context="усталость")
    block = st.session_state.get("_thermogar_models_fatigue")
    if isinstance(block, dict) and block.get("available"):
        values = block["values"]
        metric_columns = st.columns(3)
        metric_columns[0].metric("Число циклов N", f'{values["cycles_N"]:.4g}')
        metric_columns[1].metric("Число обращений 2N", f'{values["reversals_2n"]:.4g}')
        metric_columns[2].metric("Размах Δε", f'{values["total_strain_range"]:.5g}')
        _render_quality(block)


# ---------------------------------------------------------------------------
# 7. Прочность Ti и γ′/γ″ (30-И: рендер чистого слоя 30-В)
# ---------------------------------------------------------------------------
def _render_ti_strength_block(*, services: RunServices) -> None:
    """Прочность Ti по dTiStrength (6 ручных входов a..f — оценка)."""
    st.caption(
        "Прочность титанового сплава по формуле модели. Входы a–f — оценка: "
        "цепочка их вычисления в JMatPro не перенесена, поэтому значения "
        "вводятся вручную."
    )
    cols = st.columns(3)
    a = cols[0].number_input("a", value=1.0, step=0.1, format="%.4g",
                             key="models_ti_a", help="Вход a — оценка.")
    b = cols[1].number_input("b", value=2.0, step=0.1, format="%.4g",
                             key="models_ti_b", help="Вход b — оценка.")
    c = cols[2].number_input("c", value=3.0, step=0.1, format="%.4g",
                             key="models_ti_c", help="Вход c — оценка.")
    d = cols[0].number_input("d", value=4.0, step=0.1, format="%.4g",
                             key="models_ti_d", help="Вход d — оценка.")
    e = cols[1].number_input("e", value=5.0, step=0.1, format="%.4g",
                             key="models_ti_e", help="Вход e — оценка; не может быть нулём.")
    f = cols[2].number_input("f", value=6.0, step=0.1, format="%.4g",
                             key="models_ti_f", help="Вход f — оценка.")
    if st.button("Рассчитать прочность Ti", type="primary", key="models_ti_calc"):
        try:
            block = mr.build_ti_strength_report(
                float(a), float(b), float(c), float(d), float(e), float(f))
            st.session_state["_thermogar_models_ti"] = block
        except Exception as error:  # noqa: BLE001
            services.render_friendly_error(error, context="прочность Ti")
    block = st.session_state.get("_thermogar_models_ti")
    if isinstance(block, dict) and block.get("available"):
        values = block["values"]
        st.metric("σ, МПа", f'{values["sigma_mpa"]:.4g}')
        _render_quality(block)
    elif isinstance(block, dict):
        _show_unavailable(block)


def _render_precipitate_strength_block(*, services: RunServices) -> None:
    """Прочность γ′/γ″ по dHTSol-overload (ручные входы; X2 — оценка)."""
    st.caption(
        "Прочность выделения γ′/γ″ при высокой температуре. Эталонная "
        "прочность выделения X2 — оценка (расчёт выделений в JMatPro не "
        "перенесён)."
    )
    gamma_kind = st.radio(
        "Тип фазы",
        options=[mr.GAMMA_PRIME, mr.GAMMA_DOUBLE_PRIME],
        format_func=lambda kind: "γ′" if kind == mr.GAMMA_PRIME else "γ″",
        index=0,
        horizontal=True,
        key="models_precip_gamma_kind",
    )
    temperature_c = st.number_input(
        "Температура, °C", value=727.0, step=10.0, format="%.0f",
        key="models_precip_T", help="Температура расчёта прочности выделения.")
    x_mpa = st.number_input(
        "Прочность твёрдого раствора X, МПа", min_value=0.0, value=300.0,
        step=10.0, format="%.1f", key="models_precip_X",
        help="Эталонная прочность твёрдого раствора при комнатной температуре.")
    x2_mpa = st.number_input(
        "Прочность выделения X2, МПа", min_value=0.0, value=200.0,
        step=10.0, format="%.1f", key="models_precip_X2",
        help="Эталонная прочность выделения — оценка.")
    phase = st.text_input(
        "Фаза", value="BCC-FE", key="models_precip_phase",
        help="Область фазы в таблице прочности (например, BCC-FE).")
    elements_text = st.text_input(
        "Элементы (через запятую)", value="Fe", key="models_precip_elements",
        help="Состав фазы: символы элементов через запятую.")
    fractions_text = st.text_input(
        "Доли (через запятую, мольн.)", value="1.0",
        key="models_precip_fractions",
        help="Мольные доли элементов, в том же порядке, что и элементы.")
    if st.button("Рассчитать прочность γ′/γ″", type="primary",
                 key="models_precip_calc"):
        try:
            elements = [item.strip() for item in str(elements_text).split(",")
                        if item.strip()]
            fractions = [float(item) for item in str(fractions_text).split(",")
                         if item.strip()]
            block = mr.build_precipitate_strength_report(
                float(temperature_c) + 273.15, float(x_mpa), float(x2_mpa),
                str(phase), elements, fractions,
                gamma_kind=str(gamma_kind or mr.GAMMA_PRIME),
            )
            st.session_state["_thermogar_models_precip"] = block
        except Exception as error:  # noqa: BLE001
            services.render_friendly_error(error, context="прочность γ′/γ″")
    block = st.session_state.get("_thermogar_models_precip")
    if isinstance(block, dict) and block.get("available"):
        values = block["values"]
        st.metric("σ, МПа", f'{values["sigma_mpa"]:.4g}')
        st.caption(
            f'вклад выделения {values["precipitate_high_t_mpa"]:.4g} МПа · '
            f'член γ′/γ″ {values["gamma_term_mpa"]:.4g} МПа'
        )
        _render_quality(block)
    elif isinstance(block, dict):
        _show_unavailable(block)


# ---------------------------------------------------------------------------
# Точка входа вкладки
# ---------------------------------------------------------------------------
def render_models_tab(*, sidebar: SidebarContext, services: RunServices) -> None:
    """Вкладка «Модели»; головной сценарий вызывает её в ``with models_tab:``."""
    database_key = sidebar.database_key
    st.subheader("Расчётные модели по равновесию")
    st.caption(
        "Здесь модели по текущему составу и температуре: превращения стали, "
        "ползучесть, кривая течения, отпуск, реаустенитизация и энергия дефектов "
        "упаковки. Источник данных и атрибуция — в руководстве пользователя."
    )
    if not is_jmatpro_database(database_key):
        st.info(
            "Для этой базы данных моделей нет — выберите базу в списке "
            "«База материалов» (имена новых баз начинаются с «Железо…», "
            "«Никель…», «Алюминий…»)."
        )
        return
    try:
        composition_wt = _composition_wt(sidebar)
    except Exception as error:  # noqa: BLE001
        services.render_friendly_error(
            error, context="модели", title="Состав для моделей не принят.")
        return

    (ttt_tab, ttp_tab, creep_tab, flow_tab, temper_tab, reaus_tab,
     sfe_tab) = st.tabs(
        ["TTT/CCT", "TTP M(C,N)", "Ползучесть", "Кривая течения", "Отпуск",
         "Реаустенитизация", "SFE, укрупнение и усталость"]
    )
    with ttt_tab:
        _render_ttt_block(composition_wt, sidebar=sidebar, services=services)
    with ttp_tab:
        _render_ttp_block(composition_wt, sidebar=sidebar, services=services)
    with creep_tab:
        _render_creep_block(composition_wt, sidebar=sidebar, services=services)
    with flow_tab:
        _render_flow_block(composition_wt, sidebar=sidebar, services=services)
        st.divider()
        with st.expander("Прочность Ti (dTiStrength)", expanded=False):
            _render_ti_strength_block(services=services)
        with st.expander("Прочность γ′/γ″ (dHTSol-overload)", expanded=False):
            _render_precipitate_strength_block(services=services)
    with temper_tab:
        _render_temper_block(composition_wt, sidebar=sidebar, services=services)
    with reaus_tab:
        _render_reaus_block(composition_wt, sidebar=sidebar, services=services)
    with sfe_tab:
        _render_sfe_lsw_fatigue_block(composition_wt, sidebar=sidebar, services=services)
