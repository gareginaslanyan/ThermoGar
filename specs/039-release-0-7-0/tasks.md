# Tasks: Выпуск 0.7.0 — CHANGELOG и релизный коммит

**Input**: `specs/039-release-0-7-0/spec.md`, `plan.md`.

## Format: `[ID] [P?] Описание`; выполнение помечается `[x]`.

## Phase 1: Спецификация

- [x] T001 `specs/039-release-0-7-0/spec.md` — требования и измеримые критерии (SC-001…SC-005).
- [x] T002 `specs/039-release-0-7-0/plan.md` — как, файлы, риски.
- [x] T003 `specs/039-release-0-7-0/tasks.md` — этот файл.

## Phase 2: CHANGELOG

- [x] T004 Секция `## 0.7.0 — 2026-12-24` первой в `CHANGELOG.md`, в стиле 0.6.0; каждая позиция
  сверена с отчётами волн 27–32 и дорожной картой.

## Phase 3: Проверка неизменности

- [x] T005 `git diff main...HEAD --stat` — только CHANGELOG + `specs/039-*` + `tasks/WAVE33_R_*` +
  `results/wave33_r/` + REGISTER.
- [x] T006 `git grep -n "0\.6\.0"` — только исторические tasks/CHANGELOG/сторонние пакеты.

## Phase 4: Тесты

- [x] T007 `test_version_consistency.py` — 190 passed (нагрузка не изменилась).

## Phase 5: Оформление и пуш

- [x] T008 `results/wave33_r/`, `tasks/WAVE33_R_REPORT.md`, `tasks/WAVE33_R_OTCHET_RUKOVODITELU.md`,
  строка REGISTER («Выпуск 0.7.0»).
- [x] T009 Commit + push `wave33-release`; `git log --oneline` и `git status --short` в отчёте.

## Notes

- Тег v0.7.0 и push тега НЕ делать (ставит мастер после слияния). В `main` не сливать.
- Код/версию/базы не менять; ничего не удалять.
