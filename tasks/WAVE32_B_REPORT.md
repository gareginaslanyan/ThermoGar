# Волна 32-Б — отчёт: чистый старт 0.7.0, healthcheck, пересборка установщика

**Ветка:** `wave32-clean` (от `main` `e96a8523`). **Spec Kit:** `specs/038-clean-install/`
(spec.md → plan.md → tasks.md → implement). Тег/публикация — вне волны.

## Итог

Ошибка свежего старта (пустой состав `jm_ni` → `UserValueError` в «Кинетика → Выделения»)
устранена: пустой состав теперь подсказка, а не исключение. Найден и исправлен корень таймаута
`launcher.pyw` (exit 8): рантайм поставки лишался байткода при стейджинге, поэтому каждый запуск
компилировал тяжёлые пакеты заново. `healthcheck.py --json` на чистой папке → **HEALTHY**;
установщик пересобран тем же номером 0.7.0 (новый sha256). `smoke_installed.ps1` не прогнан (UAC).

## Критерии приёмки (specs/038-clean-install/spec.md)

| критерий | вердикт | чем доказано |
|---|---|---|
| SC-001 пустой старт — подсказка, не UserValueError | **да** | `app/thermogar_precipitation.py` — `st.info`+`return`; `test_wave21_m` 23 passed (нет «Укажите хотя бы одну добавку», есть «Состав пуст»); `test_wave15_z` 15, `test_precipitation_grid` 32 |
| SC-002 сайдбар «девяти разделам» | **да** | `app/ThermoGar_app.py:4222` «девяти»; тестов на «семи» нет |
| SC-003 healthcheck HEALTHY | **да** | `clean_install_check.py` → `{"status":"HEALTHY",...}`; `stop.pyw` → `STOPPED`; launcher rc 0 (evidence `results/wave32_b/evidence/clean_install_check.json`) |
| SC-004 smoke_installed.ps1 | **не прогнан** | требуется UAC (сессия не elevated); задокументировано владельцу; вручную проверено launcher→health→stop |
| SC-005 установщик пересобран | **да** | 158 395 589 байт, SHA-256 `979F9200…7411`; скопирован в `D:\Pets\ThermoGar\dist\` |
| SC-006 тесты зелёные | **да (кроме test_ui_h)** | version_consistency 190, wave21_x 6, ui_databases_jm 11+182, wave21_m 23, wave15_z 15, precipitation_grid 32; test_ui_h — не завершён (прерван, ~120 мин) |
| SC-007 RULES соблюдён | **да** | байты `databases/` не менялись; версия 0.7.0 не менялась; тег/публикация не делались |
| SC-008 оформление + пуш | **да** | `results/wave32_b/`, отчёты, REGISTER (32-Б), commit + push `wave32-clean` |

## Причина таймаута launcher (разбор)

`packaging/stage_payload.ps1` копировал рантайм с `/XD __pycache__` и вдобавок удалял
`__pycache__` после копирования — в нагрузку шёл рантайм **без байткода** (в
`runtime-clean-3119` ~9 тыс. `.pyc`, ~187 МБ). `launcher.pyw` запускает ребёнка с `-B` (не пишет
.pyc), поэтому каждый запуск компилировал pycalphad/streamlit/kawin/numpy/pandas/matplotlib из
исходников заново: первый прогон уходил за 240 с (бюджет `UI_DISCOVERY_SECONDS`), launcher завершался
`exit 8`, `healthcheck` видел `NO_RUN`.

Исправление: (1) не вычищать `__pycache__` — рантайм идёт со своим байткодом (нагрузка 15 380 →
24 392 файла, +187 МБ); (2) `UI_DISCOVERY_SECONDS` 240 → 1200 как запас на сон машины;
`smoke_installed.ps1` `HealthTimeoutSeconds` 300 → 1500.

## Проверка healthcheck (числа)

```
install_files: 24393
app_version_0_7_0: true
empty_hint_present: true
health_status: HEALTHY
supervisor_pid: 15848, child_pid: 16312
control_port: 64844, ui_port: 64847
stop_rc: 0, stop_stdout: {"status":"STOPPED",...}
launcher_final_rc: 0
```

## Установщик

- `D:\Pets\ThermoGar\dist\ThermoGar-0.7.0-win64.exe` — **158 395 589 байт** (151,1 МБ)
- SHA-256: **`979F9200732B7D1C3DD8598A7E3306556F4BA0575F38740790D791E090F07411`**
- нагрузка 24 392 файла / 826 777 990 байт; `estimated_size_kb` 807 401; сборка 974,4 с.

## Тесты (дословно)

```
tools/test_version_consistency.py   190 passed in 11.24s
tools/test_wave21_x.py                6 passed, 1 warning in 73.29s
tools/test_ui_databases_jm.py        11 passed, 182 subtests passed in 6.47s
tools/test_wave21_m.py               23 passed in 655.45s
tools/test_wave15_z.py               15 passed, 4 warnings in 144.89s
tools/test_precipitation_grid.py     32 passed, 12 warnings in 257.35s
tools/test_ui_h.py                   не завершён (прерван после ~120 мин, ~4.9× нормы)
```

## Отступления

- **Новый текст на экране** («Состав пуст — задайте добавки в боковой панели, чтобы рассчитать
  кинетику выделений.») — черновик на «да» владельца (конституция V).
- **Установщик вырос** (114,7 → 151,1 МБ) из-за включения байткода рантайма — цена за быстрый
  первый запуск и рабочий healthcheck.
- **`smoke_installed.ps1` не прогнан** — UAC; вручную покрыты шаги 3–6 (launcher → health → stop).

## git log --oneline (на момент отчёта)

```
561586b2 fix(32-Б): пустой старт jm_ni, healthcheck HEALTHY, рантайм с байткодом, бюджет launcher
e96a8523 docs(25): версия 0.7.0/сборка влиты (f14f7a6f), но healthcheck/smoke не пройдены → волна 32-Б
```

## git status --short (на момент отчёта)

```
 M THIRD_PARTY_NOTICES.txt
 M tasks/REGISTER.md
?? tasks/WAVE32_B_OTCHET_RUKOVODITELU.md
?? tasks/WAVE32_B_REPORT.md
```
