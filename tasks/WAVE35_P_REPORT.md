# 35-П — отчёт: README «Первый запуск» и обрезанные подписи баз в сайдбаре

Волна 35-П — две правки после BL-81 (риск 2 отчёта `tasks/WAVE34_BL81_OTCHET_RUKOVODITELU.md`):
текст README «Первый запуск» и обрезанные подписи 14 баз в сайдбаре. Без изменения утверждённых
подписей баз, без смены версии 0.7.0, без правки баз. Постоянные правила — `tasks/RULES.md`.

## Итог

- **README** (`docs/guide/README.md`): база стального примера — `mc_fe` («Стали и Fe-сплавы —
  mc_fe 2.062»), запуск — своё окно (`ThermoGar.exe`, WebView2, Tauri), описание собственных/JMatPro
  переписано без путаницы подписей (номер версии vs «… — база …»). Проверены и оставлены: 9 вкладок,
  14 баз, время первого запуска ~70 с/~24 с.
- **HTML** пересобран `--html`: `ThermoGar_Guide_0.7.0.html` 6 643 041 байт, 70 встроенных картинок,
  «jm_fe» в README-части = 0 (в HTML осталось 3 упоминания — все в разделе MCP, `10-mcp.md`).
- **Сайдбар** (`app/style.css`): `[data-testid="stSidebar"] { width: 22rem; min-width: 22rem; }`;
  программный замер — scrollWidth ≤ clientWidth для всех 14 баз в светлой и тёмной темах.
- **Установщик** пересобран 0.7.0; новый SHA-256 `4BE28443FE73B651930A462DA92F8435B291D9A23B8CA0E6B00CA10A7F8C669E`.
- **Тесты**: 224 passed (190 + 11 + 23), 182 subtests.

## 1. README «Первый запуск»

Правки — только доказанно неверное, список «было → стало» — в отчёте руководителю
(`tasks/WAVE35_P_OTCHET_RUKOVODITELU.md`). Файл — `docs/guide/README.md`, раздел «Первый запуск».

Проверка остальных фактов:

| факт | вердикт | основание |
|---|---|---|
| «девять вкладок» | верно | 9 рабочих вкладок: Расчёты, Диаграммы, Затвердевание, Энергии, Свойства, Кинетика, Проекты и данные, Модели, Настройки (`app/ThermoGar_app.py`, вкладки 1–9) |
| «четырнадцать баз» | верно | `DATABASE_DEFINITIONS` — 14 ключей (3 `mc_*` + 11 `jm_*`) |
| «первый запуск ~70 с / последующие ~24 с» | верно, не правилось | совпадает с `README.md` «Производительность» и `docs/FEATURES.md:178` |

## 2. HTML

Команда: `python -B -X utf8 tools/make_guide_screens.py --html`.

| критерий | значение |
|---|---|
| размер | 6 643 041 байт (было 6 642 808) |
| встроенных картинок (`data:image/png;base64`) | 70 |
| «jm_fe» в README-части (`<section id="README">`) | 0 |
| «jm_fe» всего в HTML | 3 (все в разделе MCP, `10-mcp.md`) |

## 3. Сайдбар: CSS и замер

### Правка

`app/style.css` — после правила 1150 px добавлено:

```css
[data-testid="stSidebar"] {
    width: 22rem;
    min-width: 22rem;
}
```

Штатная ширина сайдбара — 300 px (замер: `sidebarWidth=300`, `rootFontSize=18px`). Подписи собственных
баз (до 32 символов, напр. «Алюминиевые сплавы — mc_al 2.037») в selectbox не влезали.

### Замер (до → после)

Скрипт `results/wave35_p/scripts/zamer_podpisey.py` (Playwright, headless Streamlit, порт 8611,
`THERMOGAR_STATE_ROOT`, `PYTHONHASHSEED=0`): для каждой из 14 подписей выбирает базу и меряет
`scrollWidth`/`clientWidth` у `input[role="combobox"]`; обрезание = `scrollWidth > clientWidth`.

| | clientWidth | max scrollWidth | баз с обрезанием |
|---|---|---|---|
| до (штатные 300 px) | 197 px | 269 px (`al`) | 13 из 14 |
| после (22rem) | 293 px | ≤ 293 px | **0 из 14** |

Полные построчные данные — `results/wave35_p/zamer_podpisey.json` (28 строк, `overflow=0`).

Подписи в `app/thermogar_app_texts.py` не менялись (проверено: `git diff -- app/thermogar_app_texts.py`
пусто). Варианты слов владельцу не понадобились.

### Снимки

`results/wave35_p/snimki/` — 6 PNG (светлая/тёмная × {раскрытый список, выбрано fe, выбрано ni}).
Пути перечислены в отчёте руководителю. Глазами не смотрел.

### Ограничения

`div[data-testid="stMainBlockContainer"] { max-width: 1150px }` и CSS-сторож `tools/test_wave21_m.py`
не тронуты; тест зелёный (23 passed).

## 4. Тесты

Команды (venv `D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe`, `PYTHONHASHSEED=0`,
`THERMOGAR_STATE_ROOT` в TEMP):

- `pytest tools/test_version_consistency.py tools/test_ui_databases_jm.py` — **201 passed, 182 subtests**
  (190 + 11).
- `pytest tools/test_wave21_m.py` — **23 passed** (660,8 с).

Итого **224 passed, 182 subtests**.

## 5. Установщик

- `cargo build --release` в `desktop/src-tauri` (worktree) — 5 мин 01 с; `thermogar-desktop.exe`
  3 154 944 байта, `FileVersion=0.7.0`, `ProductVersion=0.7.0` (в `main` target лежал exe 0.6.0 —
  target не переносится между worktree).
- `packaging\build_installer.ps1 -Version 0.7.0 -RuntimeSource D:\Pets\ThermoGar\ThermoGar-Installer-Assets\runtime-clean-3119`
  (рантайм — в `main`, в worktree его нет). Вывод — `dist/ThermoGar-0.7.0-win64.exe` в worktree.
- Копия перезаписана в `D:\Pets\ThermoGar\dist\ThermoGar-0.7.0-win64.exe`.

| | байт | SHA-256 |
|---|---|---|
| до | 158 393 735 | `CE3D00F08BB9424D3EF1A635F1C01C4B5547027B4ED5B3333372D0CA5BB8032C` |
| после | 158 407 641 | `4BE28443FE73B651930A462DA92F8435B291D9A23B8CA0E6B00CA10A7F8C669E` |

## 6. RULES

- **Ничего не удалено**: правки только в `docs/guide/README.md`, `app/style.css`, HTML; новых
  отслеживаемых файлов — `specs/041-polish/`, `results/wave35_p/`, отчёты, REGISTER. `_to_delete/` не
  потребовался (временные `_debug_dom.py`/`_probe_width.py` удалены до коммита, это мой скретч, не
  проектное лишнее).
- **Байты `databases/` не менялись**: `git diff --stat HEAD -- databases/` — 0.
- **Версия 0.7.0** (0.7.1/0.8 не вводились); **тег `v0.7.0` не двигался**; **`CHANGELOG.md` не менялся**.
- **Подписи 14 баз** (`app/thermogar_app_texts.py`) не менялись.

## 7. Отступление от задания (названо по правилу)

- Сборка установщика запущена с явным `-RuntimeSource <main>\ThermoGar-Installer-Assets\runtime-clean-3119`,
  а не `-Version 0.7.0` в чистом виде: рантайм лежит в основном дереве `main`, в worktree его нет, и
  штатный кандидат `$RepoRoot\ThermoGar-Installer-Assets` не находит рантайм. Параметр штатный, результат
  тот же.
- Оболочка Tauri пересобрана (`cargo build --release`) сверх явного пункта задания: без неё сборщик не
  имеет `ThermoGar.exe` в worktree (target gitignored), а прежний exe в `main` — 0.6.0. Сборка дала 0.7.0.

## 8. Файлы

- `docs/guide/README.md`, `app/style.css`, `docs/guide/ThermoGar_Guide_0.7.0.html`.
- `specs/041-polish/{spec,plan,tasks}.md`, `results/wave35_p/` (zamer_podpisey.json, scripts, snimki).
- `tasks/WAVE35_P_REPORT.md`, `tasks/WAVE35_P_OTCHET_RUKOVODITELU.md`, `tasks/REGISTER.md` (35-П).
- Установщик (вне репозитория): `D:\Pets\ThermoGar\dist\ThermoGar-0.7.0-win64.exe`.

## git log --oneline (ветка, на момент отчёта)

```
32c9a84b feat(35-П): README «Первый запуск» и сайдбар 22rem — подписи 14 баз не обрезаются
```

## git status --short (на момент отчёта, до коммита отчёта)

```
 M tasks/REGISTER.md
?? tasks/WAVE35_P_OTCHET_RUKOVODITELU.md
?? tasks/WAVE35_P_REPORT.md
```
