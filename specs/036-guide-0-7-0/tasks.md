# Tasks: Руководство 0.7.0

**Input**: `specs/036-guide-0-7-0/spec.md`, `plan.md`.

## Format: `[ID] [P?] Описание`; выполнение помечается `[x]`.

## Phase 1: Содержание

- [ ] T001 `docs/guide/09-modeli.md` — Модели: 7 подвкладок с примерами (числа из отчётов 30-х).
- [ ] T002 `docs/guide/10-mcp.md` — MCP: stdio + HTTP + 9 инструментов + предупреждения.
- [ ] T003 `docs/guide/05-svoystva.md` — добавить jm-плотность/jm-упругость/Термофизические.
- [ ] T004 `docs/guide/08-ogranicheniya.md` — кратко ограничения 30-х.
- [ ] T005 `docs/guide/README.md` — оглавление: 14 баз, 9 вкладок, новые главы.
- [ ] T006 `USER_GUIDE_THERMOGAR.md` — §2 14 баз + jm_ni; §4 9 разделов + Модели/Настройки; §10 MCP HTTP.

## Phase 2: Снимки

- [ ] T007 `tools/make_guide_screens.py` — `scenario_modeli`, `scenario_jm_svoystva`, `scenario_mcp` + регистрация.
- [ ] T008 Снять новые кадры (`--only modeli,jm_svoystva,mcp`) + программная проверка (bbox/непусто/один элемент/размер).
- [ ] T009 Пересобрать HTML (`--html`), проверить не пуст.

## Phase 3: Тесты и отчёт

- [ ] T010 `test_version_consistency` (упоминания версии) + проверка HTML.
- [ ] T011 `tasks/WAVE31_G_REPORT.md` + `tasks/WAVE31_G_OTCHET_RUKOVODITELU.md` + строка REGISTER (Руководство 0.7.0).
- [ ] T012 Commit + push `wave31-guide`; `git log --oneline` и `git status --short`.

## Notes

- Числа только из тестов/отчётов; оценки помечать. Базы/версию/установщик не трогать.
