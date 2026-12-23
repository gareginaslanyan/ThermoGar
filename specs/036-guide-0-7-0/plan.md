# Implementation Plan: Руководство 0.7.0

**Branch**: `wave31-guide` | **Date**: 2026-12-23 | **Spec**: [spec.md](./spec.md)

## Summary

Пишем/обновляем markdown руководства (USER_GUIDE + docs/guide/01-08 + новые 09-modeli, 10-mcp),
добавляем сценарии снимков новых экранов в `tools/make_guide_screens.py`, снимаем кадры и
пересобираем HTML (`--html`). Расчётов/кода приложения не меняем.

## Technical Context

**Language/Version**: Markdown + Python (генератор снимков на Playwright/Streamlit).

**Primary Dependencies**: `tools/make_guide_screens.py` (съёмка + `--html`), `.venv-windows`.

**Testing**: `test_version_consistency`, проверка HTML не пуст.

## Constitution Check

- Данные/версия/установщик/расчёты не меняются.
- Числа — только из тестов/отчётов (правило III).
- Поставка: новых файлов в нагрузку нет (только `docs/`).

## Project Structure

```text
specs/036-guide-0-7-0/{spec,plan,tasks}.md
USER_GUIDE_THERMOGAR.md                  # §2 14 баз, §4 9 разделов + Модели/Настройки, §10 MCP HTTP
docs/guide/README.md                     # оглавление: 14 баз, 9 вкладок, новые главы
docs/guide/09-modeli.md                  # НОВАЯ: Модели 7 подвкладок
docs/guide/10-mcp.md                     # НОВАЯ: MCP по шагам
docs/guide/05-svoystva.md                # + jm-плотность/jm-упругость/Термофизические
docs/guide/08-ogranicheniya.md           # + ограничения 30-х (кратко)
tools/make_guide_screens.py              # + scenario_modeli, scenario_jm_svoystva, scenario_mcp
docs/guide/img/                          # новые кадры
tasks/WAVE31_G_REPORT.md, tasks/WAVE31_G_OTCHET_RUKOVODITELU.md, tasks/REGISTER.md
results/wave31_g/
```

## Риски

1. Съёмка новых сценариев — тяжёлый прогон приложения (в фон, «машина засыпает»).
2. Числа для части экранов «Моделей» — только оценки (pycalphad-замена) — помечаются.
3. HTML_NAME 0.6.0 не переименовывать (волна версии).
