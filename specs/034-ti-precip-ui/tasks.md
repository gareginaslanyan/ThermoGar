# Tasks: 30-И

**Input**: `specs/034-ti-precip-ui/spec.md`, `plan.md`.

## Format: `[ID] [P?] Описание`; выполнение помечается `[x]`.

## Phase 1: Рендер блоков

- [ ] T001 `app/thermogar_tab_models.py`: `_render_ti_strength_block` (6 полей a..f, кнопка, σ, quality).
- [ ] T002 `app/thermogar_tab_models.py`: `_render_precipitate_strength_block` (T, X, X2, phase, elements, fractions, γ′/γ″, σ, quality).
- [ ] T003 Подключить оба блока в `render_models_tab` (новая подвкладка «Прочность Ti и γ′/γ″»).

## Phase 2: Утверждённые слова Дизайн-30

- [ ] T004 Реаустенитизация: убрать f_P/f_F/f_A из подписей метрик; caption без «createIN».
- [ ] T005 «физической PDB» → «физической базы» (2 места, `thermogar_tab_properties.py`).
- [ ] T006 MCP: «Сгенерировать новый токен»; success→info; предупреждения только при включённом.
- [ ] T007 «Входы dTiStrength» → «Входы прочности Ti» (`models_report.py` QUALITY_LABELS).

## Phase 3: Тесты

- [ ] T008 `tools/test_tab_models.py`: тесты обоих блоков (фикстура/рендер), ошибки входа, quality.
- [ ] T009 Обновить ожидания, где были черновики/старые подстроки.
- [ ] T010 Прогнать `test_tab_models`, `test_version_consistency`, `test_jmatpro_flow`, `test_jmatpro_creep`.

## Phase 4: Отчёт и сдача

- [ ] T011 `tasks/WAVE30_I_REPORT.md` + `tasks/WAVE30_I_OTCHET_RUKOVODITELU.md` + строка REGISTER (30-И).
- [ ] T012 Commit + push `wave30-ti-ui`; проверить `git log --oneline` и `git status --short`.

## Notes

- Без правок `databases/`, версии/установщика, расчётных чисел.
