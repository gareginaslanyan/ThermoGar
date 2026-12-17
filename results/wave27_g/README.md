# Результаты волны 27-Г — TTT/CCT JMatPro 7 (Киркалди F/P/B, Ms, Bs, CCT)

Ветка `wave27-ttt`, worktree `D:\Pets\ThermoGar-w27g`, база `main`
`1f18da7`. В `main` не сливалось.

## Что смотреть

| Файл | Что |
|---|---|
| `../../tasks/WAVE27_G_REPORT.md` | полный отчёт волны (модель, числа, тесты) |
| `reverse_hslattt.md` | восстановленная модель `hslattt.exe`, адреса, формулы, расхождения, неизвестное |
| `evidence/ghidra/*.c` | псевдокод Ghidra 12.2 ключевых функций (18 файлов, 198 620 байт) |
| `examples.json`, `examples.txt` | контрольный расчёт 5140: TTT/CCT, D(T), Ms/Bs, CCT 55 кривых |
| `thermo_5140_pycalphad.json` | TFs/TPs/VeqF(T) для 5140 из pycalphad-адаптера (Fe.tdb, FCC+BCC+CEMENTITE, шаг 25 K) |
| `scripts/thermo_5140_pycalphad.py` | воспроизводимый расчёт thermo JSON (~45 s) |
| `scripts/demo_ttt.py` | воспроизводимый расчёт `examples.json/.txt` (~4.5 s) |
| `test_jmatpro_ttt.txt` | лог `pytest tools/test_jmatpro_ttt.py -v`: **29 passed in 7.02s** |
| `test_version_consistency.txt` | лог `pytest tools/test_version_consistency.py -q`: **127 passed in 0.66s** |
| `hashes.sha256` | sha256 кода, JSON, тестов и основных результатов |

## Объекты поставки (добавлены)

* `app/thermogar_jmatpro_ttt.py` — модель (`calculate_ttt`, `calculate_cct`,
  `diffusion_ferrite/pearlite/bainite`, `martensite_start_*`,
  `bainite_start_K`, интегралы, timeCalc, загрузчики конфигов,
  pycalphad-адаптер, JMA-ядро).
* `configs/jmatpro_ttt/`:
  `tttconfig.json` (843 записи, 10 сплавов, 86 моделей),
  `ttpconfig.json` (18 записей, 2 модели M(C,N) GB/Matrix),
  `tcconfig.json` (2 записи, дословно; в hslattt не используется),
  `steel_model.json` (константы `hslattt.exe` с адресами),
  `_manifest.json` (атрибуция JMatPro 7, sha256).
* `tools/jmatpro_ttt_export.py` — детерминированный экспортёр (читает
  `D:\JMatPro7\configs\tttconfig.def`, `ttpconfig.def`, `tcconfig.def`).
* `tools/test_jmatpro_ttt.py` — 29 тестов.
* `tools/test_version_consistency.py` — счётчик нагрузки 104 → 110
  (+`app/thermogar_jmatpro_ttt.py` и 5 JSON `configs/jmatpro_ttt/`).

## Ключевые числа 5140 (расчёт ThermoGar, не выгрузка JMatPro)

Состав 5140 из `TTT_CCT_Steels.pdf` (Fig.1): Fe–0.42C–0.68Mn–0.16Si–0.93Cr
(масс.%). `TFs=1023.15 K`, `TPs=998.15 K`, `VeqF(T)` — pycalphad-адаптер
на `databases/jmatpro/Fe.tdb`. Демо-вход `startTemp=1123.15 K`,
`Grain=8.0`, доли `x=0.001/0.999`; это НЕ проверенные входы JMatPro.

* Параметры: `qf=qp=2.96875`, `sum_elements=1.536`, `ComF=69.8`,
  `ComP=5.4756`, `ComB=0.0010116`, `compo_factor=2.4025`.
* `TBs=850.5128 K` (577.36 °C), `TMs=608.3655 K` (`Ms_C=335.2155 °C`).
* `D_F, D_P, D_B` при 1000 K: `3.636572861642964e-6`,
  `3.6288443943135977e-7`, `9.681271215945099e-7` м²/с.
* TTT-нос старта (x=0.001): феррит `T=853.15 K, t=4.145 s`; перлит
  `T=873.15 K, t=11.38 s`; бейнит в низу сетки `T=823.15 K, t=2.846 s`.
* CCT: 55 кривых; для tables cooling_param 0.1 → rate 466 K/s пересечений
  на сетке нет; 1 → rate 24.5 K/s, феррит T=834.7 K,t=11.8 s; 10 →
  rate 1.12 K/s, F/P/B T=962.4/930.6/833.5 K; 1000 → rate 0.00975 K/s,
  F/P/B T=1006.4/981.5/847.7 K. Полностью — в `examples.txt`.

## Команды

```powershell
$py = 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe'
cd D:\Pets\ThermoGar-w27g
$env:PYTHONHASHSEED='0'
& $py -B -X utf8 tools\jmatpro_ttt_export.py
& $py -B -X utf8 -m pytest tools\test_jmatpro_ttt.py -v
& $py -B -X utf8 -m pytest tools\test_version_consistency.py -q
& $py -B -X utf8 results\wave27_g\scripts\thermo_5140_pycalphad.py
& $py -B -X utf8 results\wave27_g\scripts\demo_ttt.py
```

## Неизвестно/осталось

* TTP M(C,N) (`ttpcn.exe`/`tct.exe`): конфиги перенесены, но связь
  `k,alpha,L0,theta,IFE → Nr,Gr` не восстановлена; JMA-ядро отдельно,
  без выдуманных коэффициентов.
* `tcconfig.def` (1.0, 22.5) в `hslattt.exe` не используется; смысл в
  JMatPro не установлен.
* Соответствие `Grain` в `hslattt.exe` ASTM N не установлено.
* TFs/TPs/VeqF из pycalphad-адаптера — эвристика, не собственный
  термодинамический расчёт JMatPro; для остальных сталей и фазовых
  наборов не проверялась.
* M50/M90 и доля мартенсита не реализованы.
* Запуска JMatPro для сверки не было.
