# Tasks: BL-81 — полная пересъёмка кадров руководства 0.7.0 и пересборка установщика

**Input**: `specs/040-bl81-kadry/spec.md`, `plan.md`.

## Format: `[ID] [P?] Описание`; выполнение помечается `[x]`.

## Phase 1: Спецификация

- [ ] T001 `specs/040-bl81-kadry/spec.md` — требования и измеримые критерии (SC-001…SC-009).
- [ ] T002 `specs/040-bl81-kadry/plan.md` — как, файлы, риски.
- [ ] T003 `specs/040-bl81-kadry/tasks.md` — этот файл.

## Phase 2: Съёмка

- [ ] T004 Пересъёмка 70 кадров `tools/make_guide_screens.py` из нейтрального пути
  (`D:\Pets\ThermoGar`), в фоне с журналом `results/wave34_bl81/scenarios.log`.
- [ ] T005 Проверка кадров: 0.7.0 в шапке/сайдбаре, 9 вкладок, «Модели» — 7 подвкладок, вложенные
  «Прочность Ti (dTiStrength)» и «Прочность γ′/γ″», в `mcp-*` нет пути worktree (`_manifest.json` +
  живой UI).
- [ ] T006 Перенос кадров в ветку; `main` возвращается чистым (`git checkout -- docs/guide/img`).

## Phase 3: HTML

- [ ] T007 `python -B -X utf8 tools/make_guide_screens.py --html` — пересборка
  `docs/guide/ThermoGar_Guide_0.7.0.html`.
- [ ] T008 Проверка HTML: размер, картинки встроены (base64), заголовок «0.7.0», нет «0.6.0»
  (кроме исторических) и путей worktree.

## Phase 4: Установщик

- [ ] T009 `packaging\build_installer.ps1 -Version 0.7.0`; новый размер и SHA-256; копия в
  `D:\Pets\ThermoGar\dist\ThermoGar-0.7.0-win64.exe` (перезаписать); «до» = `979F9200…F07411`.

## Phase 5: Проверка

- [ ] T010 `test_version_consistency` (190 passed).
- [ ] T011 `test_wave21_x` (6 passed).
- [ ] T012 `test_ui_databases_jm` (11 + 182 subtests).
- [ ] T013 healthcheck HEALTHY на распакованном `dist/stage` (образец `results/wave32_b/clean_install_check.py`).
- [ ] T014 `smoke_installed.ps1` — при доступном UAC; иначе честно зафиксировать.

## Phase 6: Оформление и пуш

- [ ] T015 `results/wave34_bl81/`, `tasks/WAVE34_BL81_REPORT.md`, `tasks/WAVE34_BL81_OTCHET_RUKOVODITELU.md`,
  строка REGISTER (BL-81).
- [ ] T016 Проверка RULES.md: `_to_delete/wave34_bl81/` (sha256), базы/версия/тег/CHANGELOG не тронуты.
- [ ] T017 Commit + push `wave34-bl81`; `git log --oneline` и `git status --short` в отчёте.

## Notes

- В `main` не сливать; версию не менять; тег `v0.7.0` не двигать; `CHANGELOG.md` не менять; базы не трогать.
- Генератор — из нейтрального пути; после переноса кадров `main` чистый.
