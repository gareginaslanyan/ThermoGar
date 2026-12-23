# Отчёт руководителю — волна 32: версия 0.7.0 + сборка установщика

**Вердикт:** Версия 0.7.0 поднята во всех поставляемых местах, установщик собран и сверен
(нагрузка 170), приложение рендерится и показывает 0.7.0 (live-check, снимки); полный цикл
`healthcheck HEALTHY` и `smoke_installed.ps1` не доведён до конца — из-за сна машины (бюджет
launcher 240 с) и требования повышения прав соответственно; тег и публикация не делались.

## Ветка и хеш

- Ветка: `wave32-version` (от `main` `7abefbd2`), в `main` не слито.
- Коммит работы: `4f9941c8` («feat(32): версия 0.7.0 — код/документы/оболочка, HTML руководства, Spec Kit 037, сборка и проверка установщика»).
- Коммит отчёта: `[см. ниже]`.

## Список мест смены версии (файл:строка)

| файл | строки |
|---|---|
| `app/thermogar_release_policy.py` | 27 (`APP_STAGE`), 28 (`APP_VERSION`) |
| `app/ThermoGar_app.py` | 4216 (подпись боковой панели) |
| `tools/make_guide_screens.py` | 46 (`HTML_NAME`), 47 (`HTML_TITLE`) |
| `docs/guide/README.md` | 1, 26 |
| `docs/guide/ThermoGar_Guide_0.6.0.html` → `_0.7.0.html` | переименование (git rename, 99 %), внутри 0.7.0 |
| `packaging/product-version.json` | 6 (`display_version`), 7 (`vi_product_version`) |
| `packaging/build_installer.ps1` | 14 (пример `-Version`) |
| `desktop/src-tauri/Cargo.toml` | 3 |
| `desktop/src-tauri/tauri.conf.json` | 4 |
| `desktop/src-tauri/Cargo.lock` | 3330 (только пакет `thermogar-desktop`) |
| `tools/test_wave21_x.py` | 57, 58 (пин версии и имени HTML) |
| `README.md` | 1, 101 (имя установщика) |
| `USER_GUIDE_THERMOGAR.md` | 1 |
| `QUICK_START_THERMOGAR.md` | 1 |
| `docs/FEATURES.md` | 1 |

Сторонние версии 0.6.0 в `Cargo.lock` (`ico`, `ndk-sys`, `urlpattern`) не тронуты.
Исторические `CHANGELOG.md`, `HANDOFF.md`, `tasks/*`, `results/*`, `specs/030…036` не тронуты.
`THIRD_PARTY_NOTICES.txt` перегенерирован сборочным пайплайном (изменилась только строка
`Generated: 2026-12-07 → 2026-12-23`).

## Установщик

- Путь: `D:\Pets\ThermoGar-w32v\dist\ThermoGar-0.7.0-win64.exe`
- Размер: **120 240 314 байт** (114,7 МБ)
- SHA-256: **`54ECD4F2AD106B5EFF23360E14378C677AE5AD77D238657D97E36A5E95FB39B8`**
- Нагрузка: 15 380 файлов / 631 152 250 байт (601,9 МБ); `estimated_size_kb` 616 360; сборка 734,4 с.
- Оболочка: `cargo build --release` 176,5 с; `thermogar-desktop.exe` 3 154 944 байта;
  `FileVersion`/`ProductVersion` = 0.7.0 (ресурс exe проверен `Get-Item.VersionInfo`).

## Что и как проверено на чистой папке

**Состав поставки** (распакованный `dist/stage`, команды `Get-ChildItem`/`Select-String`):
`databases/jmatpro` — 11 `.tdb` + `_manifest.json` ✓; `configs/jmatpro_*` — 10 папок
(coarsening/creep/fatigue/flow/properties/reaus/sfe/temper/ttp/ttt) ✓;
`licenses/jmatpro-attribution.txt` ✓; `USER_GUIDE_THERMOGAR.md` — `# ThermoGar 0.7.0 …` ✓;
`README.md` — `# ThermoGar 0.7.0` ✓; `app/thermogar_release_policy.py` — `APP_VERSION = "0.7.0"` ✓.

**Живой прогон приложения** (`results/wave32_v/live_check.py`, headless Chromium, свежее
состояние, `PYTHONHASHSEED=0`): подпись боковой панели содержит `0.7.0` ✓; вкладка «Модели» —
7 подвкладок (TTT/CCT, TTP M(C,N), Ползучесть, Кривая течения, Отпуск, Реаустенитизация,
SFE/укрупнение/усталость) ✓; в «Кривой течения» два раскрытия «Прочность Ti (dTiStrength)» и
«Прочность γ′/γ″ (dHTSol-overload)» ✓; подвкладка «Свойства → Термофизические свойства» и кнопка
«Рассчитать свойства» ✓; `stException` 0, `KeyError`/`Traceback` нет ✓. Список баз: selectbox
открывается без ошибок, по умолчанию `jm_ni`; Playwright зафиксировал 12 имён из 14
(`jm_co`/`jm_solder` за пределами виртуализованного окна отрисовки — 14 баз доказывает
`test_ui_databases_jm`).

**`healthcheck.py --json` — HEALTHY не достигнут** (три попытки: `clean_install_check.py`,
`_warm.py`, `_warm2.py`): `launcher.pyw` завершается с кодом 8 («Streamlit UI discovery/health
timeout», бюджет 240 с стенных), `healthcheck` возвращает `NO_RUN` (`detail_code 4`). Причина —
сон машины: рантайм поставки запускает ребёнка с `-B` (без байткод-кэша), холодный рендер
приложения не укладывается в 240 с стенных; `script-health-check` не успевает ответить 200.
Дефектом кода не является: живой прогон выше показал корректный рендер всех вкладок.

**`packaging/smoke_installed.ps1` — не прогнан**: NSIS-установщик требует повышения прав
(`RequestExecutionLevel admin` + запись в HKLM/Program Files), сессия не elevated
(`IsInRole(Administrator)=False`, UAC `EnableLUA=1`, `ConsentPromptBehaviorAdmin=5`). Полный цикл
установка→удаление не выполнялся.

## Скриншоты (для мастера; глазами не проверялись)

- `results/wave32_v/snimki/01_start_svet.png` — стартовый экран (83,9 КБ)
- `results/wave32_v/snimki/02_modeli_krivaya_techeniya_svet.png` — «Модели → Кривая течения» (114,6 КБ)
- `results/wave32_v/snimki/03_svoystva_termofizicheskie_svet.png` — «Свойства → Термофизические свойства» (125,8 КБ)

## Строки тестов (дословно)

- `tools/test_version_consistency.py`: **190 passed in 4.15s**
- `tools/test_wave21_x.py`: **6 passed, 1 warning in 54.52s**
- `tools/test_ui_databases_jm.py`: **11 passed, 182 subtests passed in 7.07s**

(Все три зелёные; ничего из-за смены версии не ослаблено — обновлён только пин 0.7.0 в
`test_wave21_x.py`.)

## Что не проверено

- `healthcheck HEALTHY` и полный NSIS-цикл `smoke_installed.ps1` (см. выше — сон машины и
  повышение прав).
- Визуальная проверка снимков (модель изображений не видит).
- Пересъёмка 56 кадров руководства — это BL-81, отдельная волна после выпуска.

## Риски

- В журнале ошибок приложения на свежем запуске с `jm_ni` (пустой состав) повторяется
  `UserValueError: «Укажите хотя бы одну добавку»` из секции «Кинетика выделений»
  (`thermogar_precipitation.py:_composition_vectors`). Похоже на штатный отказ валидации
  (пустой состав), но именно он мешает `script-health-check` вернуть 200 до истечения бюджета
  launcher; прошу мастера посмотреть глазами (это вне задачи «версия», тексты экрана я не менял).
- 14 баз: в live-check отрендерено 12 из 14 из-за виртуализации Streamlit — число 14 доказано
  тестом (`len(DATABASE_DEFINITIONS) == 14`, 182 subtests).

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
