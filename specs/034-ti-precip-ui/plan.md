# Implementation Plan: 30-И

**Branch**: `wave30-ti-ui` | **Date**: 2026-12-23 | **Spec**: [spec.md](./spec.md)

## Summary

Рендер двух блоков в `app/thermogar_tab_models.py` (новые подвкладка/подблоки «Прочность Ti и γ′/γ″»)
поверх чистого слоя 30-В; применение утверждённых слов Дизайн-30 в 4 файлах; тесты.

## Technical Context

**Language/Version**: Python 3 (`.venv-windows`), Streamlit 1.62.0.

**Primary Dependencies**: `thermogar_jmatpro_flow` (ti_strength, high_temperature_precipitate_strength),
`thermogar_jmatpro_models_report` (build_*_report), Streamlit виджеты.

**Testing**: `pytest`, `PYTHONHASHSEED=0`, `python -B -X utf8`.

## Constitution Check

- Данные неизменны — `databases/` не трогаем.
- Слова экрана — применяем только утверждённое (список из задания), ничего сверх.
- Поставка: новых файлов в нагрузку нет → `test_version_consistency` без изменения счётчика (170).

## Project Structure

```text
specs/034-ti-precip-ui/{spec,plan,tasks}.md
app/thermogar_tab_models.py         # +_render_ti_strength_block, +_render_precipitate_strength_block, +подвкладка
app/thermogar_jmatpro_models_report.py  # QUALITY_LABELS: «Входы dTiStrength» → «Входы прочности Ti»
app/thermogar_tab_properties.py     # «физической PDB» → «физической базы» (2 места)
app/ThermoGar_app.py                # MCP: кнопка, success→info, предупреждения при включённом
tools/test_tab_models.py            # +тесты блоков, ошибок входа, quality
tasks/WAVE30_I_REPORT.md, tasks/WAVE30_I_OTCHET_RUKOVODITELU.md, tasks/REGISTER.md
results/wave30_i/
```

## Риски

1. Блоки вызывают `ti_strength`/`high_temperature_precipitate_strength` с ручными входами — ошибки
   (деление на ноль, разная длина elements/fractions) должны давать понятный отказ, а не traceback.
2. `st.segmented_control` для γ′/γ″ — проверить наличие в 1.62 (использовался в 21-И).
3. Применение слов: проверить, что нет тестов, завязанных на старые подстроки.
