# results/wave27_a — замеры и сверки волны 27-А

Конвертер HSER→TDB для 11 термобаз JMatPro 7 (`Al, ci, Co, Fe, gs, Mg, Ni,
Solder, ss, Ti, Zr`).  Все файлы получены в worktree `D:\Pets\ThermoGar-w27a`,
ветка `wave27-hser`, база `main` = `8ebbad7`.

## Итог в числах

* TDB: `databases/jmatpro/<Sys>.tdb` (11 файлов), манифест
  `databases/jmatpro/_manifest.json`, суммарно 8 820 264 байта.
* 11 систем, 459 фаз, 216 элементов по системам (44 уникальных + `VA` в каждом
  TDB), 58 238 записей `PARAMETER`: `G`-эндочлены (HSER `type=G`) — 11 907,
  `G`-взаимодействия Редлиха–Кистера (HSER `type=L`) — 45 086, `TC` — 736,
  `BMAGN` — 509.
* Все 11 TDB загружены `pycalphad 0.11.2` с 0 предупреждений; элементы (без
  `VA`), число фаз, подрешётки, стехиометрии, конституенты, магнитные hints и
  число параметров совпали с HSER/манифестом (`tdb_load.txt`, `tdb_load.json`).
* Тест конвертера: **21 passed in 254.08s (0:04:14)** —
  `test_hser_to_tdb.txt`.
* `tools/test_version_consistency.py`: **106 passed in 1.86s** —
  `test_version_consistency.txt`.  Новые TDB лежат вне нагрузки установщика
  (`databases/converted/` не менялся), поэтому счётчик поставки 89 не сдвинут.

## Равновесия 316L (`Fe`-база, `pdens=500`, `PYTHONHASHSEED=0`)

Масс.%: Fe 64.447 (баланс), Cr 17.3, Ni 13.1, Mo 2.66, Mn 1.74, Si 0.73,
C 0.023.  Мольные доли — в JSON.  Расчётный набор — 19 канонических активных
фаз без `FE4N`; причина ограничения и диагностика — в
`tasks/WAVE27_A_REPORT.md` и `diagnostics/`.  Все 52 фазы TDB загружаются и
все сеточные значения их GM конечны; проблема только в итерации hyperplane
pycalphad 0.11.2 при `pdens>=100` с `FE4N` (и с дублями имён).

| T, °C | GM, Дж/моль | Фазы (NP, нормировано на 1) |
|---:|---:|---|
| 1100 | −80 787.991749 | `FCC_A1` 1.0000000000 |
| 900 | −63 870.580480 | `FCC_A1` 0.97976929; `CHI_A12` 0.01886855; `M23C6` 0.00136216 |
| 800 | −55 870.298188 | `FCC_A1` 0.94949974; `CHI_A12` 0.04646340; `M23C6` 0.00403686 |

Замеры: `equilibrium_316L_final.txt`, `equilibrium_316L_summary.json`,
`equilibrium_316L_1373.15K.json`, `equilibrium_316L_1173.15K.json`,
`equilibrium_316L_1073.15K.json`.

## Файлы

| Файл | Что |
|---|---|
| `conversion.txt` | вывод конвертера: 14.39 с, таблица по 11 системам |
| `hashes.sha256` | SHA-256 11 TDB + манифеста + 12 входных JSON |
| `tdb_load.txt`, `tdb_load.json` | загрузка всех TDB в pycalphad и полная сверка состава |
| `test_hser_to_tdb.txt` | финальный прогон `tools/test_hser_to_tdb.py` |
| `test_version_consistency.txt` | отдельный прогон стража версии |
| `equilibrium_*` | три равновесия 316L и итоговая сводка |
| `scripts/verify_tdb_load.py` | воспроизводимая сверка загрузки TDB |
| `scripts/run_equilibrium_316l.py` | воспроизводимый расчёт 316L (3 температуры) |
| `diagnostics/` | отладочные логи: отказы pycalphad при `pdens>=100`, подбор набора фаз, сетка GM, первый неудачный прогон `pdens=500` |

## Воспроизвести

```powershell
cd D:\Pets\ThermoGar-w27a
$env:PYTHONHASHSEED = '0'
$py = 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe'
& $py -B -X utf8 tools\hser_to_tdb.py --date 2026-12-17
& $py -B -X utf8 results\wave27_a\scripts\verify_tdb_load.py
& $py -B -X utf8 results\wave27_a\scripts\run_equilibrium_316l.py --temperatures-k 1373.15 1173.15 1073.15 --pdens 500
& $py -B -X utf8 -m pytest tools\test_hser_to_tdb.py -v
& $py -B -X utf8 -m pytest tools\test_version_consistency.py -q
```
