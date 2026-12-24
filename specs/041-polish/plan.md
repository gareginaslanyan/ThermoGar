# Plan: 35-П — полировка после BL-81: README «Первый запуск» и подписи баз в сайдбаре

**Input**: `specs/041-polish/spec.md`.

## Что делается

1. **README** (`docs/guide/README.md`, раздел «Первый запуск»):
   - `jm_fe` → собственная `mc_fe` (подпись «Стали и Fe-сплавы — mc_fe 2.062»);
   - «открывает окно браузера» → «запускает `ThermoGar.exe` — своё окно (Tauri, WebView2)»;
   - описание «трёх собственных / одиннадцати JMatPro» переписано так, чтобы подписи не путались
     (номер версии у `mc_*` против «… — база …» у `jm_*`).
   - Проверка остальных фактов (время первого запуска ~70 с/~24 с — совпадает с `README.md`
     «Производительность» и `docs/FEATURES.md`, не правится; 9 вкладок; 14 баз).
2. **HTML**: `python -B -X utf8 tools/make_guide_screens.py --html`; проверить размер, отсутствие
   «jm_fe» в README-части, ровно 70 встроенных картинок.
3. **Сайдбар** (`app/style.css`): CSS-правило через `data-testid` (ширина сайдбара/перенос/шрифт),
   чтобы 14 подписей читались целиком; подписи в `app/thermogar_app_texts.py` не трогаются.
4. **Замер**: headless-прогон Streamlit (Playwright) — для всех 14 баз в светлой и тёмной темах
   `scrollWidth ≤ clientWidth` у выбранного значения selectbox; вывод в `results/wave35_p/`.
5. **Снимки** (светлая/тёмная): сайдбар с раскрытым списком баз и с выбранными длинными подписями —
   `results/wave35_p/snimki/`.
6. **Тесты**: `test_version_consistency` (190), `test_ui_databases_jm` (11+182), `test_wave21_m`.
7. **Установщик**: `packaging\build_installer.ps1 -Version 0.7.0`; новый размер/SHA-256; копия в
   `D:\Pets\ThermoGar\dist\ThermoGar-0.7.0-win64.exe` (перезаписать); «до» = `CE3D00F0…8032C`.
8. **Оформление**: `specs/041-polish/`, `results/wave35_p/`, `tasks/WAVE35_P_REPORT.md`,
   `tasks/WAVE35_P_OTCHET_RUKOVODITELU.md`, REGISTER (35-П); коммит в `wave35-polish`, push.

## Файлы

- Правки: `docs/guide/README.md`, `app/style.css`.
- Пересборка: `docs/guide/ThermoGar_Guide_0.7.0.html`, `dist/ThermoGar-0.7.0-win64.exe`.
- Новые: `specs/041-polish/*`, `results/wave35_p/` (замеры, снимки, логи), `tasks/WAVE35_P_REPORT.md`,
  `tasks/WAVE35_P_OTCHET_RUKOVODITELU.md`, `tasks/REGISTER.md` (строка 35-П).
- Не трогаются: `app/thermogar_app_texts.py`, `databases/`, `CHANGELOG.md`, `tools/make_guide_screens.py`.

## Замер подписи (метод)

Headless Streamlit на отдельном порту (`THERMOGAR_STATE_ROOT`, `PYTHONHASHSEED=0`); Playwright
chromium. Для каждой из 14 подписей: выбрать в selectbox `База материалов`, прочитать у
`input[role="combobox"]` (или элемента, показывающего значение) `scrollWidth` и `clientWidth`;
условие отсутствия обрезания — `scrollWidth ≤ clientWidth`. Замер повторяется для `color_scheme`
light и dark. Если условие не выполняется — итерация CSS (ширина сайдбара → перенос → шрифт), пока
не пройдёт; подписи при этом не меняются.

## Риски

1. **Ширина сайдбара vs ограничение 1150 px**: правка ширины сайдбара меняет место под основной
   контент; `stMainBlockContainer` (1150 px) не трогается, `test_wave21_m` прогоняется. Если расширение
   сайдбара визуально мешает на 1440 px — вернуться к переносу/шрифту в самом selectbox.
2. **CSS-тесты `test_wave21_m` точные**: добавляются только новые правила; существующие селекторы и
   значения не меняются (тесты сверяют их дословно).
3. **Установщик долгий** (~20 мин): запускается в фоне с журналом; версия/тег/CHANGELOG не меняются.
4. **Снимки не видны исполнителю**: снимки снимаются скриптом; глазами проверяет мастер/владелец, в
   отчёте перечисляются только пути.
