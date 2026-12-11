"""Раздел «Базы» вкладки «Проекты и данные» (BL-6, 24-А, шаг 4).

Показывает, какие базы установлены и чем они покрыты: элементы, фазы,
лицензии, происхождение — всё берётся из паспорта базы
(``configs/databases/*.json``). Своего списка баз раздел не держит: новая база
появляется в нём вместе с паспортом.

Тексты раздела утверждены владельцем 10.12.2026 (дословно — `tasks/TEKSTY_24_A.md`):
других фраз, кроме перечисленных здесь, раздел не выводит. Отсутствие паспорта —
отказ с русской строкой, а не пустая таблица: база без паспорта не
подключается.
"""

from __future__ import annotations

from pathlib import Path

import pandas as pd
import streamlit as st

import thermogar_database_catalog as catalog

SECTION_TITLE = "Базы данных"
SECTION_CAPTION = "Установленные базы"
LICENSE_CAPTION = (
    "Базы распространяются по лицензиям ODbL-1.0 и DbCL-1.0; "
    "тексты лицензий входят в поставку"
)
LICENSE_BUTTON = "Открыть текст лицензии"
LICENSE_BASE_LABEL = "База"
MISSING_PASSPORT = "Паспорт базы не найден: база не подключена"
# BL-83: причина отказа по сорту, а не одна общая фраза на всё. Полный текст
# отказа остаётся техническим и уходит в «Технические сведения» (решение 21-Ж).
FILE_MISMATCH = "Файл базы не совпадает с паспортом: база не подключена"
ID_TAKEN = "Идентификатор базы занят поставкой: у своей базы должно быть другое имя"
NO_LICENSE_TEXT = "У базы нет текста лицензии: база не подключена"
PATH_OUTSIDE = "Паспорт базы указывает путь вне папки проекта: база не подключена"
REASON_BY_KIND = {
    "passport": MISSING_PASSPORT,
    "file": FILE_MISMATCH,
    "id": ID_TAKEN,
    "license": NO_LICENSE_TEXT,
    "path": PATH_OUTSIDE,
}
TECHNICAL_TITLE = "Технические сведения"
COLUMNS = ("База", "Элементов", "Фаз", "Лицензия", "Происхождение")


def _table(items) -> pd.DataFrame:
    return pd.DataFrame(
        [
            [
                item.label,
                str(item.elements),
                str(item.phases),
                ", ".join(item.licenses),
                item.provenance,
            ]
            for item in items
        ],
        columns=list(COLUMNS),
    )


def _license_text(passport, project_root: str | Path) -> str:
    parts: list[str] = []
    for path in catalog.license_paths(passport, project_root):
        parts.append(f"{path.name}\n{path.read_text(encoding='utf-8')}")
    return "\n\n".join(parts)


def render_databases_section(
    project_root: str | Path,
    empty_cell_text: str = "—",
    state_root: str | Path | None = None,
) -> None:
    """Нарисовать раздел «Базы» целиком.

    ``state_root`` — данные пользователя; если он задан, в таблицу попадают и
    пользовательские базы (``<state_root>/databases/*.json``). Подменить
    отгружаемую базу пользовательская не может: дубль идентификатора — отказ.
    """

    st.subheader(SECTION_TITLE)
    st.caption(SECTION_CAPTION)
    try:
        items = catalog.overview(project_root, state_root)
    except catalog.DatabaseCatalogError as error:
        kind = getattr(error, "kind", "passport")
        st.error(REASON_BY_KIND.get(kind, MISSING_PASSPORT))
        with st.expander(TECHNICAL_TITLE, expanded=False):
            st.caption(str(error))
        return

    st.dataframe(
        _table(items),
        width="stretch",
        hide_index=True,
        placeholder=empty_cell_text,
    )
    st.caption(LICENSE_CAPTION)

    passports = catalog.load_catalog(project_root)
    by_label = {item.label: passports[item.id] for item in items}
    chosen = st.selectbox(
        LICENSE_BASE_LABEL,
        list(by_label),
        key="databases_license_base",
    )
    if st.button(LICENSE_BUTTON, key="databases_license_open"):
        text = _license_text(by_label[chosen], project_root)
        st.text_area(
            "",
            value=text,
            height=400,
            label_visibility="collapsed",
            disabled=True,
            key="databases_license_text",
        )
