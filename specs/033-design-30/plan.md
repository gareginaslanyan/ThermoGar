# Implementation Plan: Дизайн-30

**Branch**: `wave30-design` | **Date**: 2026-12-23 | **Spec**: [spec.md](./spec.md)

## Summary

Дизайн-волна: статический аудит новых экранов 30-х волн, правки вида без новых слов (4-px шкала отступов, ширина L-6, удаление маркеров-черновиков, форматы/заголовки), сбор текстов на согласование, снимки обеих тем, тесты, отчёт.

## Technical Context

**Language/Version**: Python 3 (`.venv-windows`), Streamlit 1.62.0.

**Primary Dependencies**: Streamlit, matplotlib (ThemedFigure), Playwright (снимки).

**Storage**: документы в `tasks/`, `results/wave30_design/`, `specs/033-design-30/`.

**Testing**: `pytest` (`tools/test_*.py`); `PYTHONHASHSEED=0`, `python -B -X utf8`.

**Target Platform**: desktop-браузер (Streamlit).

**Constraints**: не менять `databases/`, версию/установщик, расчётные числа; не сливать в `main`.

## Constitution Check

- Данные неизменны — `databases/` не трогаем (SC-008).
- Ничего не удаляем — лишнее в `_to_delete/wave30_design/` с sha256.
- Слова экрана после «да» — подписи черновики, собраны в `DESIGN_TEKSTY_30_NA_SOGLASOVANIE.md`.
- Одна волна одно дерево — worktree `D:\Pets\ThermoGar-wd30`, ветка `wave30-design`.
- Поставка: новых файлов в нагрузку нет (только CSS внутри существующего `app/style.css`) → `test_version_consistency` без изменения счётчика.

## Project Structure

```text
specs/033-design-30/
├── spec.md   # этот пакет
├── plan.md   # этот файл
└── tasks.md  # шаги

app/style.css                # правки: 4-px токены + ширина L-6
app/thermogar_tab_models.py  # правка: убрать «Черновик подписи: » из caption
app/ThermoGar_app.py         # правка: убрать «Подписи раздела — черновики.»
tasks/DESIGN_TEKSTY_30_NA_SOGLASOVANIE.md
tasks/WAVE30_DESIGN_REPORT.md
tasks/WAVE30_DESIGN_OTCHET_RUKOVODITELU.md
tasks/REGISTER.md            # строка Дизайн-30
results/wave30_design/       # снимки + журналы
```

## Ризки

1. Селектор `[data-testid="stMainBlockContainer"]` — проверить снимком, что ширина реально ограничилась (находка 38 аудита 21-А).
2. Снимки требуют запуска приложения (долгий прогон) — в фон, тема через `?embed_options=dark_theme` (опыт 21-Б).
3. Тесты на подстроки-черновики могут падать после правки текста — перечислить и обновить ожидания.
