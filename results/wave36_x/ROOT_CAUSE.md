# 36-Х — найденная причина медленного старта (доказательство)

## Вердикт

Первый прогон `ThermoGar_app.py` утяжелил раздел «Базы»: `catalog.overview()`
разбирал **все 14 баз** полным `pycalphad.Database.from_file` на первом рендере,
**без дискового кэша**, только ради числа фаз. На это уходило ~276 с из ~335 с
первого прогона (≈82 %) на этой машине; на машине инцидента (засыпает/тормозит)
первый прогон растягивался до ~546 с. Дороже всего — базы JMatPro (Ni.tdb 65 с,
Co.tdb 46 с, Fe.tdb 34 с, ss.tdb 30 с), которых в 0.6.0 не было вовсе (там было
3 базы `mc_*`, а раздела «Базы» не было — он добавлен в 24-А, после 0.6.0).

## Доказательство (тайминги по секциям)

`results/wave36_x/profile_sections.py` — `Database.from_file` по каждой базе в
одном процессе (pycalphad уже импортирован):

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

Полный первый прогон (до правки): **335.30 с** (cProfile, `results/wave36_x/`
первый прогон). То есть `overview()` = 82 % первого прогона.

## Правка

`app/thermogar_database_catalog.py::_overview_for_root`: вместо
`Database.from_file(...)` → `len(database.phases)` считать канонические
объявления `PHASE <ИМЯ>` по тексту файла (`_TDB_PHASE_DECLARATION`). Число фаз
не меняется: тот же разбор, что в `thermogar_app_common._verified_tdb_declared_phases`
и в `tools/test_ui_databases_jm.py`, и оба теста сверяют числа с pycalphad.

- `catalog.overview()`: **276 с → 0.219 с** (14 баз, число фаз идентично).
- `tools/test_database_catalog.py`: 14 OK (числа фаз 99/195/132/52/31/35/20/56/69/45/20/17/23/91 не изменились).
- `tools/test_ui_databases_jm.py`: 11 OK (182 subtests).

## Время первого прогона до/после

| | секунды | чем измерено |
|---|---|---|
| до (эта машина) | **335.30** | `results/wave36_x/profile_first_run.py` (cProfile, холодный state/cache) |
| до (машина инцидента) | ~546 | script-health-check в смоук 0.7.0 |
| **после** | **67.56** | `results/wave36_x/measure_first_run.py` (холодный state/cache, без профилировщика) |

Цель «как в 0.6.0, ~20–70 с» — достигнута (67.56 с, в целевом диапазоне).
Остаток ~68 с — импорт pycalphad/streamlit/модулей и разбор базы по умолчанию
`jm_ni` (Ni.tdb) через `thermogar_db_cache` (холодный кэш); это разовый платёж,
дальнейшие прогоны берут базу из дискового кэша.

## Почему 0.6.0 был быстрым, а 0.7.0 нет

- 0.6.0 (commit `6c4da541`, 2026-11-10): 3 базы `mc_*`, раздела «Базы» нет
  (`app/thermogar_tab_databases.py` отсутствует), разбор базы по умолчанию ~12 с.
- 0.7.0: +11 баз `jm_*` (24-А/28-А), раздел «Базы» с `catalog.overview()` (24-А),
  база по умолчанию `jm_ni` (30-Е), вкладка «Модели» и термофизические свойства.
