# Отчёт — волна 36-Х: hotfix 0.7.0 (медленный старт и таймаут оболочки)

Исполнитель: lead. Ветка `wave36-hotfix` от `main` `31b59993` (тег `v0.7.0`). В `main` не слито.

## Задание

После выпуска 0.7.0 установка запускается, но через ~260 с окно показывает «ThermoGar не
запустился. Расчётное ядро не ответило за отведённое время» (error.html), хотя launcher/python
ещё работают (script-health-check >511 с). Первый прогон script-health-check ~546 с в 0.7.0
против ~20–70 с в 0.6.0. Нужно: найти корень, починить, согласовать таймаут Tauri, пересобрать
установщик 0.7.0, принять по реальному пути, тесты, отчёты.

## 1. Корень медленного старта

### Как искали

`results/wave36_x/profile_first_run.py` — `AppTest.from_file("app/ThermoGar_app.py").run()` под
cProfile. Первая попытка поймала только поток обвязки (Streamlit исполняет скрипт в отдельном
потоке ScriptRunner), поэтому `cProfile` заменили на прямые тайминги по секциям
(`profile_sections.py`): импорт pycalphad + `Database.from_file` по каждой базе + `catalog.overview()`.

### Найденное (доказано числами)

Раздел «Базы» вызывается на каждом рендере (Streamlit рендерит все 9 вкладок), и
`catalog.overview()` разбирает **все 14 баз** полным `pycalphad.Database.from_file` **без
дискового кэша** только ради `len(database.phases)`:

| база | файл | разбор, с |
|---|---|---|
| ni | mc_ni_v2036_with_mobility.garcalc.tdb | 12.12 |
| al | mc_al_v2037_with_mobility.thermogar.tdb | 7.75 |
| fe | mc_fe_v2062_with_mobility.thermogar.tdb | 15.28 |
| jm_fe | Fe.tdb | 34.34 |
| jm_ss | ss.tdb | 29.97 |
| jm_gs | gs.tdb | 19.23 |
| jm_ci | ci.tdb | 11.95 |
| **jm_ni** | **Ni.tdb** | **65.12** |
| jm_al | Al.tdb | 6.75 |
| jm_mg | Mg.tdb | 4.17 |
| jm_ti | Ti.tdb | 15.25 |
| jm_zr | Zr.tdb | 2.12 |
| **jm_co** | **Co.tdb** | **45.92** |
| jm_solder | Solder.tdb | 5.88 |
| **Σ 14 баз** | | **275.88** |

Полный первый прогон (до правки) — **335,30 с**; обзор баз = 82 %. Раздел «Базы» и 11 баз
`jm_*` — новые в 0.7.0 (24-А/28-А), база по умолчанию `jm_ni` — 30-Е; в 0.6.0 (commit
`6c4da541`) раздела не было, баз было 3 (`mc_*`, разбор ~12–15 с).

### Правка

`app/thermogar_database_catalog.py`: в `_overview_for_root` вместо `Database.from_file(...)` →
`len(database.phases)` — считать канонические объявления `PHASE <ИМЯ>` по тексту файла
(`_TDB_PHASE_DECLARATION`, тот же разбор, что в `thermogar_app_common._verified_tdb_declared_phases`
и `tools/test_ui_databases_jm.py`). Убран `from pycalphad import Database` из функции. Число фаз
не меняется: `test_database_catalog.test_011` (числа pycalphad) и
`test_ui_databases_jm.test_008` (числа регекса) сверяют одни и те же 14 значений.

Результат: `catalog.overview()` **276 с → 0,219 с**; первый прогон ядра **335,30 с → 67,56 с**.

## 2. Оболочка Tauri

`desktop/src-tauri/src/main.rs`:

- `PORT_WAIT_SECONDS` 260 → **1260** (launcher `UI_DISCOVERY_SECONDS=1200` + запас); обновлён
  комментарий.
- `open_splash()` — окно открывается сразу на `index.html` (заставка «Запускаем расчётное
  ядро…»), а не после ожидания.
- `show_page()` — по готовности порта `window.navigate("http://127.0.0.1:<port>/")`; при
  истечении полного бюджета — `window.navigate` на `error.html` (рядом с index.html).
- `use tauri::{Manager, ...}` для `get_webview_window`.

Сборка: `cargo build --release` (2 мин 00 с), `thermogar-desktop.exe` 3 155 968 байт, версия
0.7.0, sha256 `56337D8ADC88A9373CC90D3CF07846F02436AEBD360AC9247510AD210C50595B`.

## 3. Установщик и window-path

- `packaging/build_installer.ps1 -Version 0.7.0 -RuntimeSource …runtime-clean-3119 -KeepStage`:
  24 392 файла / 826 780 767 байт, сборка 1049,1 с. Установщик **158 392 051 байт**,
  SHA-256 **`9A7F06CBD8E923F81542166CEA41FA770133C71B73F2BA0F5985FB532B03B9F7`**; скопирован в
  `D:\Pets\ThermoGar\dist\ThermoGar-0.7.0-win64.exe` (было `4BE28443…C669E`, 158 407 641).
- Новый window-path-ворота `packaging/smoke_window.ps1` (+ `packaging/capture_window.ps1`,
  best-effort снимок PrintWindow): запуск `ThermoGar.exe` → healthcheck HEALTHY с замером →
  проверка окна → снимок; ссылка на него добавлена в `.NOTES` `packaging/smoke_installed.ps1`.
- Приёмка на распакованном stage (эквивалент установки минус NSIS/UAC), изолированное
  состояние: `smoke_window.ps1` → HEALTHY через **166,4 с**, окно существует (`hwnd`, title
  `ThermoGar`). Окно **с приложением, не error.html** — доказано деревом доступности (UIA):
  Streamlit UI на `http://127.0.0.1:61945/`, «База материалов = Никелевые сплавы — база Ni»,
  «Элементов: 23 · Фаз: 56», 9 вкладок. Выполнен расчёт: «Модели → Рассчитать ЭДУ» (jm_ni,
  AL=15, 700 °C) → **ЭДУ γ = 175,579 мДж/м², ΔG = 2937,27 Дж/моль**; закрыто `stop.pyw` STOPPED.
  Подробно — `results/wave36_x/WINDOW_PATH.md`.

## 4. Тесты

| тест | результат |
|---|---|
| `tools/test_version_consistency.py` | **190 passed in 2.54s** |
| `tools/test_wave21_x.py` | **6 passed, 1 warning in 50.96s** |
| `tools/test_ui_databases_jm.py` | **11 passed, 182 subtests in 4.64s** |
| `tools/test_database_catalog.py` | **14 OK in 0.48s** |
| `tools/test_ui_h.py` | **26 passed in 1829.86s (0:30:29)**; было 1:50:55, ускорение ~3,6×; --durations 87–172 с/тест (было 278–607 с) |

## 5. RULES

- 0 удалений; `git diff HEAD -- databases/` пуст (байты баз не тронуты).
- Версия 0.7.0, `CHANGELOG.md`, тег `v0.7.0` не менялись.
- Spec Kit: `specs/042-hotfix-startup/{spec,plan,tasks}.md` + `checklists/requirements.md`.
- Оформление: `results/wave36_x/`, `tasks/WAVE36_X_REPORT.md`,
  `tasks/WAVE36_X_OTCHET_RUKOVODITELU.md`, REGISTER (36-Х); коммит в `wave36-hotfix`, push.

## 6. Файлы волны

- `app/thermogar_database_catalog.py` (правка), `desktop/src-tauri/src/main.rs` (правка).
- `packaging/smoke_window.ps1` (новый), `packaging/capture_window.ps1` (новый),
  `packaging/smoke_installed.ps1` (`.NOTES`).
- `THIRD_PARTY_NOTICES.txt` (дата генерации — пересборка).
- `specs/042-hotfix-startup/`, `results/wave36_x/`, `tasks/WAVE36_X_REPORT.md`,
  `tasks/WAVE36_X_OTCHET_RUKOVODITELU.md`, `tasks/REGISTER.md`.

## git log --oneline (на момент отчёта)

```
6e0f1bfc feat(36-X): обзор «Базы» без полного разбора 14 баз (первый прогон 335->67 с), Tauri PORT_WAIT 1260+заставка, window-path smoke, Spec Kit 042
31b59993 docs(25): test_ui_h --durations (равномерно 4-5 мин/тест); финальный тег v0.7.0 — на актуальный main
```

## git status --short (на момент отчёта, до коммита отчёта)

```
 M tasks/REGISTER.md
?? tasks/WAVE36_X_OTCHET_RUKOVODITELU.md
?? tasks/WAVE36_X_REPORT.md
```
