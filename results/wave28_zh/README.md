# results/wave28_zh — FE4N / pycalphad ``pdens>=100`` на JMatPro Fe-базе

Диагностика и обход волны 28-Ж.  Все файлы получены в worktree
`D:\Pets\ThermoGar-w28zh`, ветка `wave28-zh`, база `main` = `f63bfa67`.
Python: `D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe`, `-B -X utf8`,
`PYTHONHASHSEED=0`, pycalphad 0.11.2.

## Итог одной строкой

Причина NaN — **баг минимизатора pycalphad 0.11.2**
(`hyperplane`/`lower_convex_hull`), а **не** дефект конвертера `hser_to_tdb.py`
и не дефект модели `FE4N`: модель воспроизводит HSER побайтово верно, сетка
`calculate()` конечна, а `equilibrium` с `FE4N` при `pdens>=100` возвращает
`GM=NaN` и пустой список фаз.  Обход — явное исключение `FE4N` из рабочего
набора равновесия в `app/thermogar_jmatpro_fe_equilibrium.py`; фаза остаётся в
TDB.

## Воспроизведение (`reproduce.py` → `reproduce.txt`)

316L (Fe 64.447 баланс; Cr 17.3, Ni 13.1, Mo 2.66, Mn 1.74, Si 0.73, C 0.023
масс.%), T = 1373.15 K.  27 активных фаз (20 канонических + 7 дублей-алиасов
имён), из канонических `FE4N` — 20-я.  Итог:

| Набор фаз | `pdens` | GM, Дж/моль | Фазы |
|---|---:|---:|---|
| 27 активных | 60 | −80 787.991748 | `FCC_A1` 1.0 |
| 27 активных | 100 / 200 / 500 | `nan` | — (пусто) |
| 19 канонических без `FE4N` | 500 | −80 787.991749 | `FCC_A1` 1.0 |
| `FCC_A1` + `FE4N` (пара) | 500 | −80 787.991748 | `FCC_A1` 1.0 |
| только `FCC_A1` | 500 | −80 787.991748 | `FCC_A1` 1.0 |
| **только `FE4N`** | 500 | **`nan`** | — (пусто) |

`calculate(dbf, components, "FE4N", pdens=500)` → **16 008 точек, все конечны**
(`nan=0`).  То есть сетка GM фазы не содержит NaN; ломается именно
`equilibrium` → `hyperplane` на почти вырожденной геометрии точек линейной
нитридной фазы.  Минимальный пример — одна фаза `FE4N` при `pdens=500`.

## Диагностика модели (`diag_fe4n_model.py`)

FE4N в HSER `Fe.json`: 2 подрешётки, стехиометрия `4 1`, конституенты
`(Cr,Fe,Mn,Ni):(C,N,Va)`, 24 записи (12 `G`-конечных членов + 12 `L`
взаимодействий).  Конвертер пишет 12 конечных членов и 11 взаимодействий;
12-е взаимодействие `CR,MN:N;0` — нулевое (`coeffs=[0,0,0]`) и корректно не
пишется.  Ни один ненулевой параметр не потерян, лишних конституентов нет —
модель в TDB верна.

## Файлы

| Файл | Что |
|---|---|
| `reproduce.py` | минимальный воспроизводимый прогон (27 фаз при 60/100/200/500, наборы без FE4N, пара, одиночные фазы, `calculate` FE4N) |
| `reproduce.txt` | вывод `reproduce.py` (PYTHONHASHSEED=0) |
| `diag_fe4n_model.py` | сверка модели FE4N в HSER против TDB-вывода конвертера |
| `test_jmatpro_fe4n.txt` | финальный прогон `tools/test_jmatpro_fe4n.py` |
| `test_density_bl82_bl86.txt` | прогон плотностных тестов `bl82`/`bl86` |
| `test_version_consistency.txt` | прогон стража версии |

## Воспроизвести

```powershell
cd D:\Pets\ThermoGar-w28zh
$env:PYTHONHASHSEED = '0'
$py = 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe'
& $py -B -X utf8 results\wave28_zh\reproduce.py
& $py -B -X utf8 results\wave28_zh\diag_fe4n_model.py
& $py -B -X utf8 -m pytest tools\test_jmatpro_fe4n.py -v
& $py -B -X utf8 -m pytest tools\test_density_bl82.py tools\test_density_bl86.py -q
& $py -B -X utf8 -m pytest tools\test_version_consistency.py -q
```
