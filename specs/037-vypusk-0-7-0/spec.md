# Feature Specification: Версия 0.7.0 + сборка установщика + проверка на чистой папке

**Feature Branch**: `wave32-version`

**Created**: 2026-12-23

**Status**: Draft

**Input**: Поднять версию 0.6.0 → 0.7.0 во всех местах, собрать установщик, проверить его на чистой
папке, прогнать затронутые тесты, оформить отчёты и запушь ветку. Тег и публикация — отдельная волна.

## Цель

Выпуск-кандидат 0.7.0: единый номер версии 0.7.0 в коде, документах и оболочке; собранный
установщик `ThermoGar-0.7.0-win64.exe`, проверенный на чистой папке (установка → healthcheck →
приложение); зелёные тесты; отчёты для мастера. Ничего не удаляется, байты баз не меняются.

## Критерии готовности (приёмка)

- **SC-001**: версия 0.7.0 во всех поставляемых местах: `APP_STAGE`/`APP_VERSION` = «0.7.0»
  (`app/thermogar_release_policy.py`), подпись боковой панели (`app/ThermoGar_app.py`), первые
  строки `README.md`, `USER_GUIDE_THERMOGAR.md`, `QUICK_START_THERMOGAR.md`, `docs/FEATURES.md`,
  `docs/guide/README.md`; `packaging/product-version.json` (`display_version` = 0.7.0,
  `vi_product_version` = 0.7.0.0); `desktop/src-tauri/{Cargo.toml,tauri.conf.json}`; в
  `desktop/src-tauri/Cargo.lock` — только пакет `thermogar-desktop` (сторонние `ico`/`ndk-sys`/
  `urlpattern` 0.6.0 не трогать). Доказательство: `git grep -n "0\.6\.0"` в поставляемых файлах
  пуст (исторические `tasks/`, `results/`, `specs/0xx/`, `CHANGELOG.md`, `HANDOFF.md` — исключены).
- **SC-002**: HTML руководства переименован `ThermoGar_Guide_0.6.0.html` →
  `ThermoGar_Guide_0.7.0.html`; `tools/make_guide_screens.py` `HTML_NAME`/`HTML_TITLE` = 0.7.0;
  внутри HTML заголовок/имя/якорь 0.7.0, «0.6.0» в HTML нет; файл не пуст (≈7,9 МБ).
- **SC-003**: установщик собран `ThermoGar-0.7.0-win64.exe`; зафиксированы путь, размер и SHA-256;
  нагрузка = 170 файлов (`tools/test_version_consistency.py::test_payload_list_is_complete`).
- **SC-004**: в поставке есть `databases/jmatpro`, `configs/jmatpro_*`,
  `licenses/jmatpro-attribution.txt`, руководство 0.7.0 (`USER_GUIDE_THERMOGAR.md`).
- **SC-005**: на чистой папке (не в рабочем дереве): установка/распаковка успешна;
  `healthcheck.py --json` → HEALTHY; `smoke_installed.ps1` — все шаги PASS; в приложении и файлах
  версия 0.7.0; в списке 14 баз; вкладка «Модели» (7 подвкладок, Ti/γ′γ″ внутри «Кривой течения»)
  и блок «Термофизические свойства»; скриншоты стартового экрана и «Моделей» в `results/wave32_v/`.
- **SC-006**: тесты зелёные: `test_version_consistency.py` (после смены версии), `test_wave21_x.py`,
  `test_ui_databases_jm.py` и все, что упали из-за смены версии (обновления осознанные, не
  ослабляющие проверку).
- **SC-007**: `tasks/RULES.md` соблюдён: ничего не удалено (`_to_delete/wave32_v/` с sha256 при
  необходимости), байты `databases/` не менялись, тексты экрана не менялись (кроме номера версии).
- **SC-008**: оформлены `results/wave32_v/`, `tasks/WAVE32_V_REPORT.md`,
  `tasks/WAVE32_V_OTCHET_RUKOVODITELU.md`, строка REGISTER («Версия 0.7.0»); коммит в
  `wave32-version` и push. Тег и публикация НЕ делаются; в `main` не сливается.

## Требования

### Функциональные

- **FR-001**: `app/thermogar_release_policy.py` — `APP_STAGE` и `APP_VERSION` = «0.7.0».
- **FR-002**: `app/ThermoGar_app.py` — подпись боковой панели «ThermoGar 0.7.0 — исследовательское
  ПО. …».
- **FR-003**: `packaging/product-version.json` — `display_version` = «0.7.0», `vi_product_version`
  = «0.7.0.0»; пример `-Version` в `packaging/build_installer.ps1` = 0.7.0.
- **FR-004**: `desktop/src-tauri/Cargo.toml` и `tauri.conf.json` — версия 0.7.0; `Cargo.lock` —
  версия пакета `thermogar-desktop` = 0.7.0; оболочка пересобрана (`cargo build --release`).
- **FR-005**: `tools/make_guide_screens.py` — `HTML_NAME`/`HTML_TITLE` = 0.7.0; HTML пересобран
  (`--html`), старый `ThermoGar_Guide_0.6.0.html` переименован (git mv) в `_0.7.0.html`.
- **FR-006**: первые строки `README.md`, `USER_GUIDE_THERMOGAR.md`, `QUICK_START_THERMOGAR.md`,
  `docs/FEATURES.md`, `docs/guide/README.md` = 0.7.0; в `README.md` имя установщика
  `ThermoGar-0.7.0-win64.exe`.
- **FR-007**: `tools/test_wave21_x.py` — пин версии и имя HTML руководства = 0.7.0.
- **FR-008**: собрать установщик `build_installer.ps1 -Version 0.7.0` (рантайм из
  `ThermoGar-Installer-Assets/runtime-clean-3119`), зафиксировать размер/SHA-256, сверить состав
  поставки.

### Ограничения

- Исторические файлы (`CHANGELOG.md`, `HANDOFF.md`, `tasks/*`, `results/*`, `specs/030…036`,
  старые `docs/guide/ThermoGar_Guide_0.4.x.html`) не трогать.
- В `desktop/src-tauri/Cargo.lock` менять только запись `thermogar-desktop`; сторонние зависимости
  с версией 0.6.0 (`ico`, `ndk-sys`, `urlpattern`) не трогать.
- Байты `databases/` не менять; тексты экрана не менять (кроме номера версии); ничего не удалять.
- Тег и публикацию не делать; в `main` не сливать.

## Предположения

- Оболочка Tauri пересобирается из worktree (зависимости — кэш `target/` из main); рантайм
  установщика — `D:\Pets\ThermoGar\ThermoGar-Installer-Assets\runtime-clean-3119`.
- Машина засыпает: длинные прогоны (сборка, установка/healthcheck) — в фон с журналом; предел по
  процессорному времени. Снимки — для мастера, глазами модель не проверяет.
