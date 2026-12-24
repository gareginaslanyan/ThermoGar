# Отчёт руководителю — волна 34-БЛ-81: пересъёмка кадров руководства 0.7.0 и пересборка установщика

**Вердикт одной строкой**: все 70 кадров руководства пересняты по коду 0.7.0 (12 сценариев, 1605 с), HTML пересобран (0.7.0, без «0.6.0» и путей worktree), установщик пересобран тем же номером 0.7.0 (sha256 `979F92…` → `CE3D00F0…`), тесты 207 passed и healthcheck HEALTHY; `smoke_installed.ps1` не прогнан (UAC недоступен); кадры глазами не смотрел.

**Ветка**: `wave34-bl81` (base `main` = `ffa6beb8`; тег `v0.7.0` = `c3ef2053`). В `main` не сливалось.

## Что переснято

- **70 кадров, 12 сценариев** (`start`, `raschety`, `svoystva`, `zatverdevanie`, `diagrammy`,
  `energii`, `kinetika`, `proekty`, `soobshcheniya`, `modeli`, `jm_svoystva`, `mcp`) за 1605 с
  на свежем state, `PYTHONHASHSEED=0`. Лог — `results/wave34_bl81/scenarios.log`.
- Съёмка из **нейтрального пути** (основной `D:\Pets\ThermoGar`): на кадрах `mcp-*` готовый
  stdio-конфиг показывает `D:\Pets\ThermoGar\app\thermogar_mcp_server.py` — имени worktree нет.
- **Понадобилась правка генератора** (он был заморожен под 0.5.0 и не перезапускался с тех пор):
  полные подписи баз (`DB_NI/DB_FE/DB_AL` → «… — mc_ni 2.036 / mc_fe 2.062 / mc_al 2.037»,
  иначе «Никелевые/Алюминиевые сплавы» неоднозначны с `jm_*`) и переключение на базу `fe` в
  `scenario_start` (новый сеанс 0.7.0 открывается на `jm_ni`, поэтому стальной состав без
  переключения базы не принимался и вкладки скрывались). Это часть BL-81, а не отступление.

## Установщик (до → после)

| | байт | SHA-256 |
|---|---|---|
| **до** | 158 395 589 | `979F9200732B7D1C3DD8598A7E3306556F4BA0575F38740790D791E090F07411` |
| **после** | 158 393 735 | `CE3D00F08BB9424D3EF1A635F1C01C4B5547027B4ED5B3333372D0CA5BB8032C` |

Файл записан в `D:\Pets\ThermoGar\dist\ThermoGar-0.7.0-win64.exe` (перезаписан); версия 0.7.0,
нагрузка 24 392 файла / 826 777 166 байт, сборка 1092,6 с, `estimated_size_kb` 807 400.

## Что проверено и чем

| критерий | да/нет | доказательство |
|---|---|---|
| SC-001 70 кадров, свежий state, лог сохранён | да | `scenarios.log` (70 кадров, 12 сценариев), `img/_manifest.json` (70 frames) |
| SC-002 0.7.0 в сайдбаре, 9 вкладок, «Модели» 7 подвкладок, вложенные Ti/γ′γ″ | да | `evidence/verify_frames.json`: `sidebar_has_0_7_0` true, все 9 вкладок, 7 подвкладок, оба раскрытия |
| SC-003 нет пути worktree в mcp-* | да | `mcp_server_path_line` = `D:\Pets\ThermoGar\app\thermogar_mcp_server.py` |
| SC-004 HTML: встроенные картинки, 0.7.0, без 0.6.0/worktree | да | `ThermoGar_Guide_0.7.0.html` 6 642 808 байт, 70 `data:image/png;base64`, 0 совпадений «0.6.0»/«0.5.0»/worktree |
| SC-005 установщик пересобран 0.7.0 | да | таблица выше |
| SC-006 тесты | да | 207 passed (190 + 6 + 11), 182 subtests, 1 warning |
| SC-007 healthcheck HEALTHY на stage | да | `evidence/clean_install_check.json`: `HEALTHY`, `stop STOPPED`, launcher rc 0 |
| SC-008 RULES | да | ниже |
| SC-009 оформление/коммит/пуш | да | `specs/040-bl81-kadry/`, `results/wave34_bl81/`, отчёты, REGISTER, `wave34-bl81` запушена |

## RULES

- **Ничего не удалено**: `git status` — 0 удалений; неотслеживаемого лишнего в дереве нет
  (`dist/` и временные папки — вне репозитория), поэтому `_to_delete/wave34_bl81/` не потребовался.
- **Байты `databases/` не менялись**: `git diff --stat HEAD -- databases/` — 0 строк.
- **Версия 0.7.0** (0.7.1/0.8 не вводились); **тег `v0.7.0` не двигался**; **`CHANGELOG.md` не менялся**.

## Что не проверено

- **Кадры глазами не смотрел** (модель изображений не видит) — визуальную проверку делает
  мастер/владелец. Признаки UI (вкладки/подвкладки/раскрытия/путь) проверены headless-прогоном.
- **`packaging\smoke_installed.ps1` не прогнан** — сессия не elevated
  (`IsInRole(Administrator)=False`, UAC `EnableLUA=1`, `ConsentPromptBehaviorAdmin=5`), UAC-окно
  принять некому. Эквивалент шагов 3–6 (launcher → health → stop) покрыт `healthcheck HEALTHY`
  на распакованном stage; остались NSIS-установка/удаление (шаги 1–2, 7–8). Команда владельцу:
  `cd D:\Pets\ThermoGar; .\packaging\smoke_installed.ps1 -InstallerPath D:\Pets\ThermoGar\dist\ThermoGar-0.7.0-win64.exe`

## Риски и остаток

1. Правка `tools/make_guide_screens.py` (полные подписи баз + переключение базы в `start`) —
   обязательна, иначе генератор не переснимает кадры под 0.7.0; зафиксирована в ветке.
2. В руководстве осталась несостыковка текста (не трогал): README «Первый запуск» говорит брать
   `jm_fe` для стали, а разделы 1–7 и сценарии используют собственную `mc_fe` (числа разделов —
   mc_fe). Это текстовая правка вне BL-81; назван отдельным пунктом.
3. `verify_frames` флаг «KeyError/Traceback» в тексте страницы — это свёрнутые «Технические
   сведения» (штатные отказы); `stException` = 0, приложение рендерится.

## Файлы

- `specs/040-bl81-kadry/{spec,plan,tasks}.md`
- `docs/guide/img/*.png` (70), `docs/guide/ThermoGar_Guide_0.7.0.html`, `tools/make_guide_screens.py`
- `results/wave34_bl81/` (логи съёмки/сборки/тестов, evidence), `tasks/REGISTER.md`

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
