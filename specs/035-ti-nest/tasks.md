# Tasks: 30-К

**Input**: `specs/035-ti-nest/spec.md`, `plan.md`.

## Format: `[ID] [P?] Описание`; выполнение помечается `[x]`.

## Phase 1: Структура вкладки

- [ ] T001 Убрать 8-ю подвкладку из `st.tabs`; вложить оба блока в «Кривую течению» двумя `st.expander`.
- [ ] T002 Убрать внутренние `st.markdown("**…**")` из обоих блоков (заголовок — `st.expander`).

## Phase 2: Тесты

- [ ] T003 Обновить `test_ti_and_precip_blocks_wired_in_models_tab` (7 подвкладок, вложенность, expander-заголовки).
- [ ] T004 Прогнать `test_tab_models`, `test_jmatpro_flow`, `test_jmatpro_creep`, `test_version_consistency`.

## Phase 3: Снимки

- [ ] T005 Написать скрипт снимков (запуск приложения + Playwright, раскрыть два expander'а, кадр результата Ti).
- [ ] T006 Снять светлую/тёмную тему в `results/wave30_k/snimki/`.

## Phase 4: Отчёт и сдача

- [ ] T007 `tasks/WAVE30_K_REPORT.md` + `tasks/WAVE30_K_OTCHET_RUKOVODITELU.md` + строка REGISTER (30-К).
- [ ] T008 Commit + push `wave30-ti-nest`; проверить `git log --oneline` и `git status --short`.

## Notes

- Без правок `databases/`, версии/установщика, расчётов.
