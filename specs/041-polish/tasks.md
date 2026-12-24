# Tasks: 35-П — полировка после BL-81: README «Первый запуск» и подписи баз в сайдбаре

**Input**: `specs/041-polish/spec.md`, `plan.md`.

## Format: `[ID] [P?] Описание`; выполнение помечается `[x]`.

## Phase 1: Спецификация

- [ ] T001 `specs/041-polish/spec.md` — требования и измеримые критерии (SC-001…SC-010).
- [ ] T002 `specs/041-polish/plan.md` — как, файлы, риски.
- [ ] T003 `specs/041-polish/tasks.md` — этот файл.

## Phase 2: README

- [ ] T004 `docs/guide/README.md` «Первый запуск»: `jm_fe` → `mc_fe` («Стали и Fe-сплавы —
  mc_fe 2.062»); «открывает окно браузера» → своё окно (`ThermoGar.exe`, Tauri, WebView2);
  описание собственных/JMatPro без путаницы подписей.
- [ ] T005 Проверка остальных фактов README (время первого запуска, 9 вкладок, 14 баз) — править
  только доказанно неверное; список правок «было → стало» в отчёты.

## Phase 3: HTML

- [ ] T006 `python -B -X utf8 tools/make_guide_screens.py --html`.
- [ ] T007 Проверка HTML: размер; «jm_fe» в README-части = 0; встроенных картинок = 70.

## Phase 4: Сайдбар

- [ ] T008 CSS в `app/style.css` (через `data-testid`): подписи 14 баз читаются целиком; подписи в
  `app/thermogar_app_texts.py` не менять.
- [ ] T009 Замер (Playwright, headless Streamlit): scrollWidth ≤ clientWidth для всех 14 баз, светлая
  и тёмная темы; вывод в `results/wave35_p/`.
- [ ] T010 Снимки (светлая/тёмная): сайдбар с раскрытым списком и выбранными длинными подписями —
  `results/wave35_p/snimki/`.

## Phase 5: Тесты

- [ ] T011 `test_version_consistency` (190 passed).
- [ ] T012 `test_ui_databases_jm` (11 + 182 subtests).
- [ ] T013 `test_wave21_m`.

## Phase 6: Установщик

- [ ] T014 `packaging\build_installer.ps1 -Version 0.7.0`; новый размер/SHA-256; копия в
  `D:\Pets\ThermoGar\dist\ThermoGar-0.7.0-win64.exe` (перезаписать); «до» = `CE3D00F0…8032C`.

## Phase 7: Оформление и пуш

- [ ] T015 `results/wave35_p/`, `tasks/WAVE35_P_REPORT.md`, `tasks/WAVE35_P_OTCHET_RUKOVODITELU.md`,
  строка REGISTER (35-П).
- [ ] T016 Проверка RULES.md: `_to_delete/` (sha256), базы/версия/тег/CHANGELOG не тронуты.
- [ ] T017 Commit + push `wave35-polish`; `git log --oneline` и `git status --short` в отчёте.

## Notes

- В `main` не сливать; версию 0.7.0 не менять; тег `v0.7.0` не двигать; `CHANGELOG.md` не менять;
  подписи 14 баз и байты `databases/` не трогать.
- Если CSS-средствами подписи не умещаются — варианты слов в
  `tasks/DESIGN_TEKSTY_35_NA_SOGLASOVANIE.md`, без «да» не применять.
