# results/wave27_b — физические свойства JMatPro 7 (волна 27-Б)

Дата: 2026-12-17. Ветка `wave27-props`, рабочее дерево `D:\Pets\ThermoGar-w27b`.
Основной каталог и `main` не менялись.

## Что здесь лежит

| Файл | Что |
|---|---|
| `cdb_export_log.txt` | вывод `tools/jmatpro_property_export.py` (8 таблиц + манифест) |
| `test_props_cdb.txt` | итоговый лог `pytest tools/test_props_cdb.py -v` |
| `test_version_consistency.txt` | итоговый лог `pytest tools/test_version_consistency.py -q` |
| `property_examples.txt` / `.json` | контрольные значения чистых фаз и бинарных примеров, вариант с XFN/XPR |
| `equilibrium_316l_properties.json` | 316L на `databases/jmatpro/Fe.tdb`: равновесие + свойства фаз и смеси |
| `equilibrium_316l_run.log` | журнал этого расчёта (время, CPU, RSS, фазы, числа) |
| `equilibrium_316l_run.exit.txt` | код выхода процесса (`exit=0`) |
| `hashes.sha256` | sha256 девяти JSON в `configs/jmatpro_properties/` |
| `scripts/collect_property_examples.py` | воспроизводит `property_examples.*` |
| `scripts/run_equilibrium_properties_316l.py` | воспроизводит 316L (pycalphad, pdens=500, 19 фаз) |

## Как воспроизвести

Из корня рабочего дерева, `PYTHONHASHSEED=0`:

```powershell
$env:PYTHONHASHSEED = '0'
$py = 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe'

# таблицы уже закоммичены; пересборка из расшифрованных CDB детерминирована
& $py -B -X utf8 tools/jmatpro_property_export.py
& $py -B -X utf8 results/wave27_b/scripts/collect_property_examples.py
& $py -B -X utf8 -m pytest tools/test_props_cdb.py -v
& $py -B -X utf8 -m pytest tools/test_version_consistency.py -q

# тяжёлый расчёт (≈70 с wall, ≈67 с CPU, пик RSS ≈1.34 ГБ, 19 фаз, pdens=500)
& $py -B -X utf8 results/wave27_b/scripts/run_equilibrium_properties_316l.py
```

Расшифрованные `.CDB` берутся из `D:\Pets\JMatPro Reverse\extract\decrypted\property`
(скрипт экспорта; путь переопределяется `--src`). Для тестов и работы модуля
исходный каталог реверса не нужен — только закоммиченные JSON в
`configs/jmatpro_properties/`.

## Ключевые числа

Чистые фазы, по умолчанию (теплопроводность — PAR-база, т.е. FUN-часть из
SVODKA; в скобках — вариант `thermal_excess=True`, FUN+XFN+XPR):

| Состояние | T, K | E, ГПа | ν | λ, Вт/(м·К) | Vm, м³/моль | k, МПа·м^½ |
|---|---:|---:|---:|---:|---:|---:|
| FCC_A1 Al | 300 | 67.32 | 0.340137 | 76.27 (237.83) | 9.99935576e-6 | 0.06 |
| FCC_A1 Al | 600 | 55.68 | 0.355128 | 103.08 (231.17) | 1.022948522e-5 | 0.06 |
| FCC_A1 Al | 900 | 40.08 | 0.377373 | 117.096667 (208.94) | 1.051877168e-5 | 0.06 |
| FCC_A1 Ni | 300 | 208.7 | 0.32 | 18.42 (56.82) | 6.588900167e-6 | 0.22 |
| BCC_A2 Fe | 300 | 211.2512 | 0.29 | 17.5 (80.763) | 7.0966398e-6 | 0.6 |
| BCC_A2 Fe | 900 | 154.5371 | 0.314 | 24.7 (37.971) | 7.2807444e-6 | 0.6 |
| LIQUID Al | 1000 | — | — | 92.4 | 1.1396e-5 | — |
| LIQUID Ni | 1800 | — | — | 48.52 | 7.4924e-6 | — |
| LIQUID Al | 1000 | η = 1.1276814 мПа·с (A=0.155, Q=16500 Дж/моль) | | | | |
| LIQUID Ni | 1800 | η = 4.7602513 мПа·с (A=0.1663, Q=50200) | | | | |
| LIQUID Ag | 1000 | σ = 1010.46 мН/м | | | | |
| LIQUID Ag | 1235 | σ = 965.81 мН/м | | | | |

E/ν/K/Vm/k для 316L и фаз — смотри `equilibrium_316l_properties.json`.
316L (Fe-баланс, Cr 17.3, Ni 13.1, Mo 2.66, Mn 1.74, Si 0.73, C 0.023 мас.%),
1100 °C: только `FCC_A1`; λ = 27.7945 Вт/(м·К) (с XPR: 39.6642), E = 111.6618 ГПа,
ν = 0.345948, Vm = 7.4723e-6, k = 0.219989.
900 °C: `FCC_A1` 0.979769 + `CHI_A12` 0.018869 + `M23C6` 0.001362;
λ = 25.1199 Вт/(м·К) (с XPR: 37.922), E = 128.3165 ГПа, ν = 0.336658.
`Bulk_Modulus` в CDB есть только для `LIQUID`; у твёрдого 316L K = `null`.
`SURFACE_TENSION` в CDB есть только для `LIQUID`; у твёрдого 316L σ = `null`.
Вязкость и k Холла–Петча есть не у всех фаз (CHI_A12, M23C6 → `null`);
покрытие смеси указано в `covered_fraction`.

## Оговорки

* Подробный разбор формата, модели, допущений и открытых вопросов — в
  `tasks/WAVE27_B_REPORT.md`.
* Для `thermal_conductivity` по умолчанию используется PAR-база (она совпадает
  с формулой из SVODKA и с опубликованными значениями для аустенитной стали);
  слой `XFN`/`XPR` разобран, сохранён в таблицах и включается ключом
  `thermal_excess=True`. Его точная роль в JMatPro — открытый вопрос.
* Значения — воспроизведение коэффициентов JMatPro 7 и принятых моделей, не
  новая экспериментальная валидация. Атрибуция данных JMatPro 7 — в шапке
  каждого JSON и в `_manifest.json`.
