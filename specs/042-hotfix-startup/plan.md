# План: 36-Х — hotfix 0.7.0 (медленный первый запуск и таймаут оболочки)

**Ветка**: `wave36-hotfix` | **Base**: `main` = `31b59993` (тег `v0.7.0`) | **workdir**: `D:\Pets\ThermoGar-w36x`

## Технический контекст

- Расчётное ядро — Streamlit-приложение `app/ThermoGar_app.py` (+ ~70 модулей `app/thermogar_*.py`),
  Python 3.11, pycalphad 0.11.2, streamlit 1.62, kawin, numpy/pandas/matplotlib. Ядро поднимает
  `packaging/launcher.pyw` (`UI_DISCOVERY_SECONDS=1200`, `SCRIPT_HEALTH_TIMEOUT=60`).
- Оболочка — Tauri 2 (`desktop/src-tauri/src/main.rs`): читает `run.json` (`ui_port`), ждёт
  `PORT_WAIT_SECONDS=260`, открывает окно на `http://127.0.0.1:{port}/`, иначе `error.html`.
- Поставка/сборка — `packaging/build_installer.ps1`, `packaging/stage_payload.ps1`, NSIS; рантайм и
  базы в `main`-дереве (в worktree их нет — сборка с `-RuntimeSource`).
- Кэш разбора TDB — `app/thermogar_db_cache.py` (`%LOCALAPPDATA%\ThermoGar\cache\`, по SHA-256 базы),
  используется `load_database()`, НО не используется `catalog.overview()`.

## Найденное при разведке (до профилирования)

- Первый прогон разбирает базы в нескольких местах:
  1. `load_database("jm_ni")` → `db_cache.load_or_parse` (Ni.tdb, 2,3 МБ, 30 элементов) — с кэшем.
  2. `verified_loaders.bind_selected_database("jm_ni")` — привязка TDB+PDB.
  3. `catalog.overview(project_root, state_root)` в разделе «Базы» (`thermogar_tab_databases.py`) →
     `Database.from_file(...)` для **всех 14 баз** (3 `mc_*` + 11 `jm_*`, Ni/Fe/Co/ss — до 2,3 МБ)
     **без дискового кэша**, только ради `len(database.phases)`. Раздел «Базы» добавлен в 24-А
     (после 0.6.0), как и 11 баз `jm_*` и база по умолчанию `jm_ni` (30-Е).
  4. `thermogar_tab_properties.py` → `PhysicalDensityDatabase` (физическая база).
- Streamlit рендерит все 9 вкладок на каждом прогоне (`st.tabs`), поэтому раздел «Базы» и секции
  «Свойства»/«Модели» исполняются уже в первом прогоне.

Гипотеза (проверяется профилем): доминирует `catalog.overview()` (14 × `Database.from_file` без кэша),
плюс привязка/разбор `jm_ni`, плюс импорт новых модулей и физическая база.

## Подход к профилированию

1. `results/wave36_x/profile_first_run.py` — один `AppTest.from_file("app/ThermoGar_app.py").run()`
   под cProfile, холодный state + холодный db_cache (свежие temp-каталоги вне виртуализованного
   `%LOCALAPPDATA%`), `PYTHONHASHSEED=0`. Вывод: cumtime/tottime по функциям.
2. Сравнение с 0.6.0 — по `git log`/`CHANGELOG` (что добавилось в 0.7.0: раздел «Базы», 11 `jm_*`,
   `jm_ni` по умолчанию, «Модели», термофизические свойства, MCP).

## Исправление (по результату профиля)

- Кандидат А: `catalog.overview()` не разбирать все базы сырым `Database.from_file` — считать фазы
  дешевле (паспорт/отложенно/через db_cache), либо вынести обзор «Базы» из первого прогона.
- Кандидат Б: ленивая загрузка секций/моделей, которые не нужны на первом экране.
- Не менять: физику, байты `databases/`, утверждённые тексты экрана.

## Tauri

- `PORT_WAIT_SECONDS` 260 → не меньше `UI_DISCOVERY_SECONDS` (1200) + запас (напр. 1260).
- Пока ждёт порт — показывать заглушку (окно «запуск/инициализация»), а не `error.html`; `error.html`
  — только по истечении полного бюджета. Тексты заглушки — по утверждённым словам (или черновик для «да»).

## Сборка и приёмка

- `cargo build --release` в `desktop/src-tauri`; `packaging\build_installer.ps1 -Version 0.7.0`
  (с `-RuntimeSource`, рантайм из main); копия в `D:\Pets\ThermoGar\dist\ThermoGar-0.7.0-win64.exe`.
- window-path в приёмочный сценарий (`smoke_installed.ps1` или отдельный скрипт): ярлык → окно с
  приложением (не error.html), замер секунд, один расчёт, закрыть. UAC — владелец.

## Тесты и оформление

- `test_version_consistency`, `test_ui_h` (замерить ускорение), `test_wave21_x`, `test_ui_databases_jm`.
- `results/wave36_x/`, `tasks/WAVE36_X_REPORT.md`, `tasks/WAVE36_X_OTCHET_RUKOVODITELU.md`, REGISTER
  (36-Х); коммит в `wave36-hotfix`, push. RULES: ничего не удалять, базы не менять.

## Риски

- cProfile утяжеляет прогон (~2×): цифры профиля — относительные, отдельный замер стенными часами.
- Сокращение стоимости обзора «Базы» не должно сломать BL-6/24-А (паспорта, пользовательские базы,
  отказы по сорту) и `test_ui_databases_jm`.
- Приёмка по реальному пути требует UAC (владелец); window-path готовится заранее и прогоняется при
  возможности, иначе — отдельной командой владельцу (как в 32-Б/34-БЛ-81/35-П).
