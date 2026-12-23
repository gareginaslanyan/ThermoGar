# Implementation Plan: 30-К

**Branch**: `wave30-ti-nest` | **Date**: 2026-12-23 | **Spec**: [spec.md](./spec.md)

## Summary

Правка `app/thermogar_tab_models.py` (структура `render_models_tab`): убрать 8-ю подвкладку,
вложить оба блока в «Кривую течению» двумя `st.expander`; обновить один тест; снять снимки.

## Technical Context

**Language/Version**: Python 3 (`.venv-windows`), Streamlit 1.62.0.

**Primary Dependencies**: Streamlit (`st.expander`, `st.tabs`), Playwright (снимки).

**Testing**: `pytest`, `PYTHONHASHSEED=0`.

## Constitution Check

- Данные/версия/установщик/расчёты не меняются.
- Поставка: новых файлов нет → нагрузка не растёт (170).
- Снимки — в `results/wave30_k/snimki/`, не проверяются глазами.

## Project Structure

```text
specs/035-ti-nest/{spec,plan,tasks}.md
app/thermogar_tab_models.py     # структура вкладки + удаление внутренних заголовков
tools/test_tab_models.py        # обновлённый тест вложенности
tasks/WAVE30_K_REPORT.md, tasks/WAVE30_K_OTCHET_RUKOVODITELU.md, tasks/REGISTER.md
results/wave30_k/snimki/        # снимки + скрипт
```

## Риски

1. `st.expander` меняет видимость полей (поля по умолчанию скрыты) — проверяется снимком.
2. Снимок требует запуска приложения и раскрытия двух expander'ов Playwright'ом.
