# Tasks: Дизайн-30

**Input**: `specs/033-design-30/spec.md`, `plan.md`.

## Format: `[ID] [P?] Описание`

- `[P]` — параллельно. Выполнение помечается `[x]`.

## Phase 1: Аудит

- [ ] T001 [P] Прочитать код новых экранов (tab_models, tab_properties jm-*, mcp_access, ThermoGar_app MCP-раздел, models_report) + MCP-спецификацию.
- [ ] T002 [P] Аудит: HEX вне палитры, st.line_chart, форматы number_input, заголовки (###/####), маркеры-черновики в UI, число вкладок.
- [ ] T003 Зафиксировать список находок с числами (→ отчёт).

## Phase 2: Правки вида (без новых слов)

- [ ] T004 `app/style.css`: явная 4-px шкала отступов (CSS-токены `--tg-space-*`), выразить существующие отступы через неё.
- [ ] T005 `app/style.css`: ограничение ширины окна L-6 — селектор `[data-testid="stMainBlockContainer"]` max-width 1150 px.
- [ ] T006 Убрать маркеры-черновики из UI: `thermogar_tab_models.py` («Черновик подписи: »), `ThermoGar_app.py` («Подписи раздела — черновики.»).

## Phase 3: Тексты на согласование

- [ ] T007 Собрать все новые подписи/предупреждения 30-х волн (в т.ч. MCP) в `tasks/DESIGN_TEKSTY_30_NA_SOGLASOVANIE.md` (было → предлагается → где).

## Phase 4: Снимки

- [ ] T008 Снять светлую/тёмную тему новых экранов (в т.ч. MCP-доступ) в `results/wave30_design/` (Playwright, в фон).

## Phase 5: Тесты

- [ ] T009 Прогнать `test_tab_models`, `test_tab_props_jmatpro`, `test_wave30_zh`, `test_mcp_access`, `test_version_consistency`, `test_wave21_m`; зафиксировать строки; обновить ожидания на подстроки-черновики (перечислить).

## Phase 6: Отчёт и сдача

- [ ] T010 `tasks/WAVE30_DESIGN_REPORT.md` + `tasks/WAVE30_DESIGN_OTCHET_RUKOVODITELU.md` + строка REGISTER (Дизайн-30).
- [ ] T011 Commit + push `wave30-design`; проверить `git log --oneline` и `git status --short`.

## Notes

- Без правок `databases/`, версии/установщика, расчётных чисел.
- Числа в отчёте — только с адресом (файл:строка) или из тестов.
