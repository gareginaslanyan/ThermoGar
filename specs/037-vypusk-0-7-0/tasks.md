# Tasks: Версия 0.7.0 + сборка + проверка на чистой папке

**Input**: `specs/037-vypusk-0-7-0/spec.md`, `plan.md`.

## Format: `[ID] [P?] Описание`; выполнение помечается `[x]`.

## Phase 1: Версия в коде и документах

- [x] T001 `app/thermogar_release_policy.py` — `APP_STAGE`/`APP_VERSION` = «0.7.0».
- [x] T002 `app/ThermoGar_app.py` — подпись боковой панели «ThermoGar 0.7.0 …».
- [x] T003 `packaging/product-version.json` — `display_version` 0.7.0, `vi_product_version` 0.7.0.0.
- [x] T004 `packaging/build_installer.ps1` — пример `-Version 0.7.0`.
- [x] T005 `desktop/src-tauri/Cargo.toml` + `tauri.conf.json` + `Cargo.lock` (`thermogar-desktop`) = 0.7.0.
- [x] T006 `tools/make_guide_screens.py` — `HTML_NAME`/`HTML_TITLE` = 0.7.0; `tools/test_wave21_x.py` — пин 0.7.0.
- [x] T007 Первые строки `README.md` (+имя установщика), `USER_GUIDE_THERMOGAR.md`,
  `QUICK_START_THERMOGAR.md`, `docs/FEATURES.md`, `docs/guide/README.md` = 0.7.0.
- [x] T008 `git grep "0\.6\.0"` — в поставляемых файлах пусто (история исключена).

## Phase 2: Руководство и оболочка

- [x] T009 Пересобрать HTML: `make_guide_screens.py --html` → `ThermoGar_Guide_0.7.0.html` (не пуст,
  внутри 0.7.0, якорь `thermogar-070`); git mv старого файла.
- [ ] T010 Пересобрать оболочку: `cargo build --release` в `desktop/src-tauri` (ресурс exe = 0.7.0).

## Phase 3: Сборка установщика

- [ ] T011 `packaging/build_installer.ps1 -Version 0.7.0 -RuntimeSource …runtime-clean-3119`;
  зафиксировать путь/размер/SHA-256.
- [ ] T012 Сверить состав поставки: `databases/jmatpro`, `configs/jmatpro_*`,
  `licenses/jmatpro-attribution.txt`, руководство 0.7.0; нагрузка = 170.

## Phase 4: Проверка на чистой папке

- [ ] T013 Установка/распаковка в новый пустой каталог (не рабочее дерево).
- [ ] T014 `healthcheck.py --json` → HEALTHY; `smoke_installed.ps1` → все шаги PASS.
- [ ] T015 Версия 0.7.0 в приложении/файлах; 14 баз в списке; «Модели» (7 подвкладок, Ti/γ′γ″ в
  «Кривой течения») и блок «Термофизические свойства»; снимки в `results/wave32_v/`.

## Phase 5: Тесты

- [ ] T016 `test_version_consistency.py` — зелёный (нагрузка 170).
- [ ] T017 `test_wave21_x.py` — зелёный.
- [ ] T018 `test_ui_databases_jm.py` — зелёный; упавшие из-за версии — обновить осознанно.

## Phase 6: Отчёт и пуш

- [ ] T019 `results/wave32_v/`, `tasks/WAVE32_V_REPORT.md`, `tasks/WAVE32_V_OTCHET_RUKOVODITELU.md`,
  строка REGISTER («Версия 0.7.0»).
- [ ] T020 Commit + push `wave32-version`; `git log --oneline` и `git status --short` в отчёте.

## Notes

- Ничего не удалять; байты `databases/` не менять; тексты экрана — только номер версии.
- Тег и публикацию НЕ делать; в `main` не сливать.
