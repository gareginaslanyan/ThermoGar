# Tasks: Design research — layout/spacing

**Input**: `specs/032-design-research/spec.md`, `plan.md`.

**Prerequisites**: spec.md (есть), plan.md (есть).

**Tests**: нет (кода нет).

## Формат: `[ID] [P?] Описание`

- `[P]` — можно параллельно (разные файлы).
- Выполнение помечается `[x]`; коммит после логической группы.

## Phase 1: Подготовка

- [x] T001 Прочитать контекст проекта: `tasks/RULES.md`, `tasks/DESIGN_AUDIT_21_A.md`, `tasks/WAVE29_DESIGN_REPORT.md`, `app/style.css`, `.streamlit/config.toml`, `app/thermogar_palette.py`.
- [x] T002 Создать worktree `D:\Pets\ThermoGar-wdres`, ветку `wave30-design-research` от `main`.
- [x] T003 [P] Извлечь текст источников (Apple `.md`, Fluent SSR, Material headless-рендер; пометить Carbon/Atlassian/X).

## Phase 2: Тезисы и сравнение

- [x] T004 [P] Собрать 5–10 тезисов по Apple HIG Layout (с ссылками на разделы).
- [x] T005 [P] Собрать 5–10 тезисов по Fluent 2 Layout (с ссылками на разделы).
- [x] T006 [P] Собрать 5–10 тезисов по Material 3 canonical examples overview.
- [x] T007 [P] Зафиксировать Atlassian: шкала токенов из официального CSS + пометка «проза не извлечена».
- [x] T008 [P] Зафиксировать Carbon и X-пост как «не извлечено/недоступно» с причиной.
- [x] T009 Сравнение систем: общее / расхождения / закономерность vs вкус.

## Phase 3: Перенос и чек-лист

- [x] T010 Перенос на ThermoGar: что уже соответствует + предложения P1/P2/P3.
- [x] T011 Чек-лист для Дизайн-30: 10–15 проверяемых правил.

## Phase 4: Документы и отчёт

- [x] T012 [P] `tasks/DESIGN_RESEARCH_LAYOUT.md` (основной документ).
- [x] T013 [P] `results/wave30_design_research/` (выдержки, цитаты, ссылки).
- [x] T014 `tasks/WAVE30_DESIGN_RESEARCH_OTCHET_RUKOVODITELU.md`.
- [x] T015 Commit + push `wave30-design-research`; проверить `git log --oneline` и `git status --short`.

## Dependencies & Execution Order

- Phase 1 → Phase 2 → Phase 3 → Phase 4 (последовательно).
- Внутри Phase 2 и Phase 4 задачи с `[P]` параллельны по файлам.

## Notes

- Числа из недоступных источников не подставляются (RULES «Источники»); вместо них — список «что нужно» владельцу.
- `app/` не меняется, `databases/` не трогается, версия/установщик не трогается, в `main` не сливается.
