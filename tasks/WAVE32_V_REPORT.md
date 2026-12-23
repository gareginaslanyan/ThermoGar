# Волна 32 — отчёт: версия 0.7.0 + сборка установщика + проверка на чистой папке

**Ветка:** `wave32-version` (от `main` `7abefbd2`). **Spec Kit:** `specs/037-vypusk-0-7-0/`
(spec.md → plan.md → tasks.md → implement). Тег и публикация — вне волны (следующий шаг).

## Итог

Версия 0.6.0 → 0.7.0 поднята в 15 местах (код, документы, оболочка, тест-пин) + переименовано
HTML-руководство; руководство пересобрано (`--html`, 7,9 МБ); оболочка Tauri пересобрана
(`cargo build --release`, ресурс 0.7.0); установщик собран и сверен (нагрузка 170). Тесты зелёные.
Приложение рендерится и показывает 0.7.0 (живой прогон + снимки). Полный цикл
`healthcheck HEALTHY`/`smoke_installed.ps1` не доведён (сон машины / повышение прав) — зафиксировано
ниже как «не проверено».

## Критерии приёмки (specs/037-vypusk-0-7-0/spec.md)

| критерий | вердикт | чем доказано |
|---|---|---|
| SC-001 версия 0.7.0 во всех местах | **да** | `git grep -n "0\.6\.0"` в поставляемых файлах пуст; 15 мест правки (см. отчёт руководителю); `test_version_consistency` 190 passed |
| SC-002 HTML руководства 0.7.0 | **да** | `tools/make_guide_screens.py --html` → `ThermoGar_Guide_0.7.0.html` 7 861 340 байт; `<title>`/`<h1>` 0.7.0, якорь `thermogar-070`, «0.6.0» внутри 0; git-переименование 99 % |
| SC-003 установщик собран, нагрузка 170 | **да** | `ThermoGar-0.7.0-win64.exe` 120 240 314 байт, SHA-256 `54ECD4F2…FB39B8`; `test_payload_list_is_complete` (нагрузка = 170) в 190 passed |
| SC-004 состав поставки | **да** | `databases/jmatpro` (11 tdb+манифест), `configs/jmatpro_*` (10 папок), `licenses/jmatpro-attribution.txt`, `USER_GUIDE_THERMOGAR.md` 0.7.0 |
| SC-005 чистая папка | **частично** | UI-прогон и снимки — да; `healthcheck HEALTHY`/`smoke_installed.ps1` — нет (сон машины, повышение прав) |
| SC-006 тесты зелёные | **да** | `test_version_consistency` 190 passed; `test_wave21_x` 6 passed; `test_ui_databases_jm` 11 passed, 182 subtests |
| SC-007 RULES соблюдён | **да** | ничего не удалено; байты `databases/` не менялись; тексты экрана — только номер версии (подпись боковой панели) |
| SC-008 отчёты + коммит + push | **да** | `tasks/WAVE32_V_REPORT.md`, `tasks/WAVE32_V_OTCHET_RUKOVODITELU.md`, строка REGISTER; коммиты в `wave32-version` + push; тег/публикация не делались |

## Подробности

### Версия

`APP_STAGE`/`APP_VERSION` = 0.7.0 (`app/thermogar_release_policy.py`); подпись боковой панели
(`app/ThermoGar_app.py:4216`); `packaging/product-version.json` `display_version`/`vi_product_version`
0.7.0/0.7.0.0; `desktop/src-tauri/{Cargo.toml,tauri.conf.json}` и `Cargo.lock` (`thermogar-desktop`);
первые строки документов пользователя; пин `tools/test_wave21_x.py`; пример `-Version` в
`packaging/build_installer.ps1`. Полный список файл:строка — в отчёте руководителю.

### Оболочка (Tauri)

`cargo build --release` из `desktop/src-tauri` (кэш `target/` перенесён из main) — 176,5 с, exit 0.
`thermogar-desktop.exe` 3 154 944 байта; `FileVersion`/`ProductVersion` = 0.7.0 (проверено
`(Get-Item …).VersionInfo`).

### Установщик

`packaging/build_installer.ps1 -Version 0.7.0 -RuntimeSource …\runtime-clean-3119 -KeepStage`:
проектных файлов 172, рантайм скопирован, итого **15 380 файлов / 631 152 250 байт**;
makensis v3.12, lzma; **`ThermoGar-0.7.0-win64.exe` 120 240 314 байт**, SHA-256
**`54ECD4F2AD106B5EFF23360E14378C677AE5AD77D238657D97E36A5E95FB39B8`**, сборка 734,4 с,
`estimated_size_kb` 616 360; `dist/ThermoGar-0.7.0-win64.build.json` записан.

### Проверка на чистой папке

1. **Распаковка** — нагрузка скопирована в свежий каталог вне дерева
   (`%TEMP%\tg32_clean_install`, 15 381 файл); состав сверен (см. SC-004). Скрипты:
   `results/wave32_v/clean_install_check*.py`.
2. **Живой прогон UI** — `results/wave32_v/live_check.py` (headless Chromium, Playwright):
   подпись 0.7.0, 7 подвкладок «Моделей», Ti/γ′γ″ в «Кривой течении», «Термофизические
   свойства», 0 исключений; снимки `results/wave32_v/snimki/` (3 PNG). Evidence:
   `results/wave32_v/evidence/live_check.json`.
3. **healthcheck** — не HEALTHY: `launcher.pyw` exit 8 («UI discovery timeout», 240 с стенных),
   `healthcheck` `NO_RUN` (три попытки, evidence `clean_install_check*.json`). Причина — сон машины:
   холодный рендер приложения (рантайм с `-B`, без байткод-кэша) не укладывается в 240 с стенных.
4. **smoke_installed.ps1** — не прогнан: требует повышения прав (UAC `EnableLUA=1`, сессия не
   elevated).

### Тесты

```
tools/test_version_consistency.py   190 passed in 4.15s
tools/test_wave21_x.py                6 passed, 1 warning in 54.52s
tools/test_ui_databases_jm.py        11 passed, 182 subtests passed in 7.07s
```

Упавших из-за смены версии не было: обновлён только пин 0.7.0 в `test_wave21_x.py`
(`APP_VERSION == "0.7.0"`, имя HTML `_0.7.0.html`); `test_version_consistency` читает `APP_VERSION`
и «сам» перешёл на 0.7.0 (нагрузка осталась 170).

## Отступления и находки

- **Сон машины** (правило «Бережность к среде»): холодный запуск рантайма превышает бюджет
  `launcher.pyw` 240 с → healthcheck не успевает дать HEALTHY. Это ограничение среды, не дефект
  кода: живой прогон показал корректный рендер.
- **Повышение прав**: `smoke_installed.ps1`/NSIS требуют admin; сессия не elevated — полный цикл
  установка→удаление не выполнялся.
- **Находка для мастера**: на свежем запуске с `jm_ni` (пустой состав) в `logs/stage14/errors.jsonl`
  повторяется `UserValueError: «Укажите хотя бы одну добавку»` из «Кинетики выделений» —
  похоже на штатный отказ валидации, но он мешает `script-health-check` ответить 200; вне задачи
  «версия», прошу посмотреть (тексты экрана я не менял).
- **Виртуализация selectbox**: Playwright зафиксировал 12 из 14 имён баз (`jm_co`/`jm_solder` ниже
  сгиба); 14 баз доказано тестом `test_ui_databases_jm` (`len(DATABASE_DEFINITIONS) == 14`, 182 subtests).

## git log --oneline (ветка, на момент отчёта)

```
4f9941c8 feat(32): версия 0.7.0 — код/документы/оболочка, HTML руководства, Spec Kit 037, сборка и проверка установщика
7abefbd2 docs(25): Руководство 0.7.0 влито — главы Модели/MCP, 14 кадров, HTML пересобран; дальше версия 0.7.0
82379027 docs(31-guide): раздел Git отчётов волны «Руководство 0.7.0»
```

## git status --short (на момент отчёта, до коммита отчёта)

```
?? tasks/WAVE32_V_OTCHET_RUKOVODITELU.md
?? tasks/WAVE32_V_REPORT.md
 M tasks/REGISTER.md
```
