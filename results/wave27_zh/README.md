# Результаты волны 27-Ж — отпуск JMatPro 7 (`temper.exe`)

Ветка `wave27-temper`, worktree `D:\Pets\ThermoGar-w27zh`, база `main`
`ab534d1`.  В `main` не сливалось; основной каталог не менялся.

## Что смотреть

| Файл | Что |
|---|---|
| `../../tasks/WAVE27_ZH_REPORT.md` | полный отчёт волны (модель, числа, тесты) |
| `reverse_temper.md` | восстановленная модель `temper.exe`: адреса, формулы, расхождения, неизвестное |
| `evidence/ghidra/*.c`, `*.asm` | псевдокод и листинг Ghidra 12.2 ключевых функций (12 функций) |
| `evidence/ghidra/README.md` | что за функции и где Ghidra теряла x87-порядок |
| `examples.json`, `examples.txt` | контрольная сетка 4×5 для C=0.42 масс.%: R, FerStr, CohStr, TotYS, TS, Hv, HRc; тестовые входы матрицы |
| `scripts/demo_temper.py` | воспроизводимый расчёт `examples.json/.txt` |
| `test_jmatpro_temper.txt` | лог `pytest tools/test_jmatpro_temper.py -q` |
| `test_version_consistency.txt` | лог `pytest tools/test_version_consistency.py -q` |
| `hashes.sha256` | sha256 кода, JSON, тестов и основных результатов |

Временные журналы REA (полные JSON-ответы) и черновые скрипты волны
сложены в `_to_delete/wave27_zh/` (там же `inventar_sha256.txt`); они не
входят в нагрузку установщика.

## Объекты поставки (добавлены)

* `app/thermogar_jmatpro_temper.py` — модель отпуска: `equilibrium_m3c_fraction`,
  `initial_radius_m`, `carbon_diffusivity`, `growth_temperature_factor`,
  `d_orowan`, `d_cem_strength`, `ferrite_strength_pa`, `ys_to_ts`, `ys_to_h`,
  `get_sh_value`, `hardness_from_yield_strength`,
  `tensile_strength_from_yield_strength`, `hrc_from_hv`, `tempering_point`,
  `calculate_tempering`, `MatrixProperties`, загрузчики JSON.
* `configs/jmatpro_temper/`:
  * `sh_cfg.json` — `configs/sh.cfg` дословно: 100 записей, 8 групп
    (`CoefA..E` 50, `FStrA/B` 20, `maxValue-*` 30), комментарии, строки,
    sha256; атрибуция JMatPro 7 в каждом JSON;
  * `temper_model.json` — 10 глобалов-умолчаний из `.data` с адресами,
    литералы x87 7 функций с адресами и hex, таблица глобалов, формулы,
    открытые вопросы;
  * `_manifest.json` — счётчики, sha256 файлов и сырых `sh.cfg`/`temper.exe`.
* `tools/jmatpro_temper_export.py` — детерминированный экспортёр (читает
  `D:\JMatPro7\configs\sh.cfg` и PE-байты `D:\JMatPro7\temper.exe`).
* `tools/test_jmatpro_temper.py` — 16 тестов.
* `tools/test_version_consistency.py` — счётчик нагрузки 127 → 131
  (+`app/thermogar_jmatpro_temper.py` и 3 JSON `configs/jmatpro_temper/`),
  комментарий обновлён осознанно.

## Ключевые числа (расчёт ThermoGar, не выгрузка JMatPro)

Сталь 5140: C=0.42 масс.% (x_C=0.0042).  Матрица — **тестовый** вход:
G=80 ГПа, B=170 ГПа, E=210 ГПа, ν=0.3 (в exe эти четыре величины берутся
из `temp/coldfire.out` для FERRITE при RT; `getYS` 0x4280ee умножает
SM/BM/YM из ГПа на 1e9).

* `f_M3C = (0.0042·0.15575)·100 − 0.0025 = 0.062915`; порог f>0 —
  x_C>0.00016051364 (0.01605 масс.%).
* `r0 = pow(0.2387318563789152·f/5e21, 1/3) = 1.4428843532e-08 м = 14.42884353 нм`.
* `D(773.15 K)=7.6887909229e-14 м²/с`; `g(773.15 K)=1.0370888791e-03`.
* Контроль: T=500°C (773.15 K), t=3600 с → R=69.22223555 нм,
  FerStr=555.000 МПа, CohStr=297.2071234 МПа,
  **YS=852.2071234 МПа, TS=1111.417172 МПа, Hv=354.403229 Hv, HRc=36.251023**.
* При t=1 с: R=15.1505 нм, YS=1729.641 МПа; при 450°C/3600 с:
  R=49.2511 нм, YS=967.591 МПа; при 600°C/3600 с: R=133.1036 нм,
  YS=703.544 МПа.  Время↑ и температура↑ → радиус↑, прочность/твёрдость↓.
* `ys_to_ts(500 МПа, General Steel)=724.2661538 МПа`;
  `ys_to_h(500 МПа, General Steel)=228.6870047 Hv`;
  `HRc(600 Hv)=55.36492447`.
* `sh.cfg` НЕ содержит физических констант: M=3.1, b=2.51e-10, N=5e21,
  D0=4.25e-8, Q=-85000, R=8.3145, Vm=7.16e-6, sigma=1.0, dG=0.03096,
  coherency=0.89 — значения `.data` 0x4e8010..0x4e8058.

## Команды

```powershell
$py = 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe'
cd D:\Pets\ThermoGar-w27zh
$env:PYTHONHASHSEED='0'
& $py -B -X utf8 tools\jmatpro_temper_export.py
& $py -B -X utf8 -m pytest tools\test_jmatpro_temper.py -q
& $py -B -X utf8 -m pytest tools\test_version_consistency.py -q
& $py -B -X utf8 results\wave27_zh\scripts\demo_temper.py
```

## Неизвестно/осталось

* `sigma` (1.0) складывается с `5*(r0/r)^3` — размерность/смысл места в
  коде не подписаны [?]; `g(T)=5e-6·exp(0.0069T)` без имени [?];
  `DeltaCementite=0.03096`, `CoherencyCementite=0.89` — смысл [В]/[?].
* `dCemStrength = dOrowan + второй член` — разложение на физические
  механизмы [В], в exe подписано только `CohStr`.
* При t<1 с в exe `local_9c` не инициализирован (цикл k=1..floor(t));
  модуль отказывает `TemperModelError`.
* Обратные переходы `getSHValue` (TS→YS, Hv→YS) идут через `Newton`, в
  модуле не реализованы; прямые YS→TS и YS→HV — реализованы.
* `iniCoarsenParams` (0x42577a) не вызывается из `_main`/`calcTemper`;
  в численном расчёте отпуска не участвует.
* Запуска JMatPro для сверки не было.
