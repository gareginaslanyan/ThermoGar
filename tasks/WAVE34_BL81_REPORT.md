# Волна 34-БЛ-81 — отчёт: пересъёмка кадров руководства 0.7.0 и пересборка установщика

**Ветка:** `wave34-bl81` (от `main` `ffa6beb8`, тег `v0.7.0` = `c3ef2053`). **Spec Kit:**
`specs/040-bl81-kadry/` (spec.md → plan.md → tasks.md → implement). В `main` не сливалось.

## Итог

Кадры руководства, снятые под 0.5.0/0.6.0, заменены кадрами под выпущенную 0.7.0: все 70 кадров
(12 сценариев) пересняты из нейтрального пути (основной `D:\Pets\ThermoGar`), HTML пересобран,
установщик пересобран тем же номером 0.7.0 (новый sha256). Генератор потребовал правки — его
сценарии были заморожены под 0.5.0 (неполные подписи баз и отсутствие переключения базы в
`start` при новом дефолте `jm_ni`).

## Правка генератора (обязательная, часть BL-81)

Первый прогон упал на `scenario_start` (`Locator.click: Timeout` на поле «Температура, °C»):
новый сеанс 0.7.0 открывается на `jm_ni`, а сценарий задаёт стальной состав `C=0.2, Cr=11.5,
Ni=0.7` без переключения базы — состав не принят, вкладки скрыты. Лог первого прогона —
`results/wave34_bl81/scenarios_first_failed.log`.

Исправлено в `tools/make_guide_screens.py`:

1. `DB_NI/DB_FE/DB_AL` → полные подписи собственных баз («Никелевые сплавы — mc_ni 2.036»,
   «Стали и Fe-сплавы — mc_fe 2.062», «Алюминиевые сплавы — mc_al 2.037»). Прежние «Никелевые
   сплавы»/«Алюминиевые сплавы» неоднозначны: совпадают и с `mc_*`, и с `jm_*`.
2. `scenario_start`: добавлен `set_database(page, DB_FE)` перед кадром «Элемент-основа», подпись
   кадра «семь вкладок» → «девять вкладок».

## Съёмка

`python -B -X utf8 tools/make_guide_screens.py --no-html` из `D:\Pets\ThermoGar`,
`PYTHONHASHSEED=0`. Итог: **70 кадров за 1605 с**, папка `docs/guide/img` 4,8 МБ. Кадры перенесены
в ветку, `main` возвращён чистым (`git checkout -- docs/guide/img tools/make_guide_screens.py`).

Сценарии (кадров): start 7, raschety 7, svoystva 5, zatverdevanie 6, diagrammy 5, energii 5,
kinetika 8, proekty 8, soobshcheniya 5, modeli 10, jm_svoystva 2, mcp 2.

## HTML

`python -B -X utf8 tools/make_guide_screens.py --html` (в worktree): `ThermoGar_Guide_0.7.0.html`
— **6 642 808 байт**, заголовок «ThermoGar 0.7.0 — иллюстрированное руководство», **70 встроенных**
`data:image/png;base64`, 0 совпадений «0.6.0», «0.5.0», `w34b`/worktree.

## Проверка кадров (headless)

`results/wave34_bl81/verify_frames.py` (приложение из `D:\Pets\ThermoGar`, свежий state) →
`evidence/verify_frames.json`: `sidebar_has_0_7_0` true; все 9 верхних вкладок; «Модели» — 7
подвкладок; в «Кривой течения» оба раскрытия «Прочность Ti (dTiStrength)» и
«Прочность γ′/γ″ (dHTSol-overload)»; `mcp_config_neutral_path` true, путь
`D:\Pets\ThermoGar\app\thermogar_mcp_server.py`; `exception_count` 0; `ok` true.

## Установщик

`packaging\build_installer.ps1 -Version 0.7.0 -KeepStage` (из основного дерева, там
runtime-источник). Сборка 1092,6 с.

- **до**: 158 395 589 байт, SHA-256 `979F9200732B7D1C3DD8598A7E3306556F4BA0575F38740790D791E090F07411`
- **после**: 158 393 735 байт, SHA-256 `CE3D00F08BB9424D3EF1A635F1C01C4B5547027B4ED5B3333372D0CA5BB8032C`
- нагрузка 24 392 файла / 826 777 166 байт, `estimated_size_kb` 807 400.
- файл записан в `D:\Pets\ThermoGar\dist\ThermoGar-0.7.0-win64.exe` (перезаписан).

## Тесты (дословно)

```
207 passed, 1 warning, 182 subtests passed in 70.72s
```

- `test_version_consistency` — 190 passed
- `test_wave21_x` — 6 passed, 1 warning (kawin divide-by-zero, штатный)
- `test_ui_databases_jm` — 11 passed, 182 subtests

## healthcheck на распакованном stage

`results/wave34_bl81/clean_install_check.py` (копия `dist/stage` в свежий каталог, изолированные
LOCALAPPDATA/THERMOGAR_STATE_ROOT, PYTHONHASHSEED=0) → `evidence/clean_install_check.json`:

```
install_files 24393, app_version_0_7_0 true
health_status HEALTHY, ui_port 56376, control_port 56372
stop_rc 0, stop_stdout {"status":"STOPPED",...}, launcher_final_rc 0, ok true
```

## smoke_installed.ps1 — не прогнан (UAC)

Сессия не elevated (`IsInRole(Administrator)=False`, `EnableLUA=1`, `ConsentPromptBehaviorAdmin=5`).
Эквивалент шагов 3–6 (launcher → health → stop) покрыт `healthcheck HEALTHY`; остались
NSIS-установка/удаление (шаги 1–2, 7–8). Команда владельцу:

```
cd D:\Pets\ThermoGar
.\packaging\smoke_installed.ps1 -InstallerPath D:\Pets\ThermoGar\dist\ThermoGar-0.7.0-win64.exe
```

## Критерии приёмки (specs/040-bl81-kadry/spec.md)

| критерий | вердикт | чем доказано |
|---|---|---|
| SC-001 70 кадров, лог сохранён | **да** | `scenarios.log`, `_manifest.json` (70 frames) |
| SC-002 0.7.0 / 9 вкладок / 7 подвкладок / вложенные Ti·γ′γ″ | **да** | `verify_frames.json` |
| SC-003 нет пути worktree в mcp-* | **да** | `mcp_server_path_line` = `D:\Pets\ThermoGar\...` |
| SC-004 HTML 0.7.0, встроенные, без 0.6.0/worktree | **да** | 6 642 808 байт, 70 base64, 0 совпадений |
| SC-005 установщик 0.7.0, до→после | **да** | sha256 `979F92…` → `CE3D00F0…` |
| SC-006 тесты | **да** | 207 passed, 182 subtests |
| SC-007 healthcheck HEALTHY | **да** | `clean_install_check.json` |
| SC-008 RULES | **да** | 0 удалений, `databases/`/`CHANGELOG.md` diff пуст, тег/версия не тронуты |
| SC-009 оформление/пуш | **да** | spec/plan/tasks, results, отчёты, REGISTER, push |

## Отступления

- **Правка генератора** (полные подписи баз + переключение базы в `start`) — обязательна для
  пересъёмки; иначе генератор под 0.7.0 не запускается. Это часть задачи, а не отступление.
- **Несостыковка текста руководства** (не трогал, вне BL-81): README «Первый запуск» советует
  `jm_fe` для стали, а разделы 1–7 и сценарии используют собственную `mc_fe` (числа разделов —
  числа mc_fe). Правка текста — отдельным пунктом, если мастер решит.

## git log --oneline (ветка, на момент отчёта)

```
17265fa4 feat(34-BL81): пересъёмка 70 кадров руководства 0.7.0, HTML, правка генератора, Spec Kit 040, results
```

## git status --short (на момент отчёта, до коммита отчёта)

```
 M tasks/REGISTER.md
?? tasks/WAVE34_BL81_OTCHET_RUKOVODITELU.md
?? tasks/WAVE34_BL81_REPORT.md
```
