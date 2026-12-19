# results/wave28_b — свойства JMatPro 7 в разделе «Свойства» (волна 28-Б)

Дата: 2026-12-19. Ветка `wave28-b`, рабочее дерево `D:\Pets\ThermoGar-w28b`.
Основной каталог и `main` не менялись.

## Что здесь лежит

| Файл | Что |
|---|---|
| `jmatpro_properties_demo.json` | равновесие + отчёт блока «Свойства» для jm_al (Al–4Cu, 500 °C) и jm_ni (Ni–15Al–10Cr, 700 °C) |
| `scripts/run_jmatpro_properties_demo.py` | воспроизводит этот JSON (pycalphad, pdens=500) |
| `test_tab_props_jmatpro.txt` | лог `pytest tools/test_tab_props_jmatpro.py -v` |
| `test_props_cdb.txt` | лог `pytest tools/test_props_cdb.py -q` (31 тест волны 27-Б) |
| `test_version_consistency.txt` | лог `pytest tools/test_version_consistency.py -q` (счётчик 159 → 160) |

## Как воспроизвести

Из корня рабочего дерева, `PYTHONHASHSEED=0`:

```powershell
$env:PYTHONHASHSEED = '0'
$py = 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe'

& $py -B -X utf8 -m pytest tools/test_tab_props_jmatpro.py -v
& $py -B -X utf8 -m pytest tools/test_props_cdb.py -q
& $py -B -X utf8 -m pytest tools/test_version_consistency.py -q

# тяжёлый расчёт (jm_ni ~74 с на загрузку TDB; jm_al ~9 с)
& $py -B -X utf8 results/wave28_b/scripts/run_jmatpro_properties_demo.py
```

## Ключевые числа (по умолчанию: теплопроводность — PAR-база, без XFN/XPR)

### jm_ni — Ni–15Al–10Cr ат.%, 700 °C (973,15 K), `databases/jmatpro/Ni.tdb`

Фазы: `GAMMA_PRIME` 0,880296 + `FCC_A1` 0,119704 (NP).

| Свойство | Сплав | FCC_A1 | GAMMA_PRIME |
|---|---:|---:|---:|
| λ, Вт/(м·К) | 18,6522 | 23,7155 | 17,9637 |
| Vm, м³/моль форм. ед. | 7,00723e-6 | 6,97267e-6 | 7,01193e-6 |
| E, ГПа | 129,076 | 163,601 | 124,381 |
| ν | 0,325792 | 0,340542 | 0,323786 |
| k, МПа·м^½ | 0,212560 (покрытие 0,1197) | 0,212560 | — (нет в базе) |

K, η, σ — прочерк (в равновесии нет жидкой фазы; в CDB они только для LIQUID).
σ_y = k/√d = 67,217 МПа при d = 10 мкм.

### jm_al — Al–4Cu ат.%, 500 °C (773,15 K), `databases/jmatpro/Al.tdb`

Фазы: `FCC_A1` 0,921997 + `AL2CU` 0,078003 (NP).

| Свойство | Сплав | FCC_A1 | AL2CU |
|---|---:|---:|---:|
| λ, Вт/(м·К) | 109,751 | 110,660 | 98,9997 |
| Vm, м³/моль форм. ед. | 1,02606e-5 | 1,03386e-5 | 9,33863e-6 |
| E, ГПа | 56,7215 | 48,0470 | 159,254 |
| ν | 0,352651 | 0,367258 | 0,18 |
| k, МПа·м^½ | 0,060973 (покрытие 0,9220) | 0,060973 | — (нет в базе) |

K, η, σ — прочерк (нет жидкой фазы). σ_y = 19,281 МПа при d = 10 мкм.

## Оговорки

* Теплопроводность — PAR-база (совпадает с формулой SVODKA); слой XFN/XPR в
  таблицах есть, но по умолчанию не прибавляется (`thermal_excess=False`),
  см. `tasks/WAVE27_B_REPORT.md` §4.2.
* Вязкость, поверхностное натяжение и объёмный модуль K считаются только для
  LIQUID; у твёрдых фаз — прочерк с причиной, в смеси покрытие = доле жидкости.
* Vm смеси — на моль формульных единиц CDB (M23C6 = 29 атомов), не на моль атомов.
* Значения — воспроизведение коэффициентов JMatPro 7 и принятых моделей, не
  новая экспериментальная валидация. Атрибуция данных — в шапке каждого JSON
  `configs/jmatpro_properties/` и в руководстве пользователя (не в интерфейсе).
