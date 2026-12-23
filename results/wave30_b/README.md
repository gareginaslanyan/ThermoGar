# results/wave30_b — TTP M(C,N) (ttpcn.exe), волна 30-Б

Дата: 23.12.2026. Ветка `wave30-ttp`, база `main` = `d551b9b0`.

## Что внутри

| Файл | Что |
|---|---|
| `reverse_ttpcn.md` | полный разбор `ttpcn.exe`: адреса, формулы Nr/Gr/t, гварды, отличия от документации |
| `evidence/` | ассемблер и псевдокод Ghidra 12.2 ключевых функций (README внутри) |
| `examples.txt`, `examples.json` | демо-числа TTP (синтетические термодинамические входы — см. примечание) |
| `demo_ttp_console.txt` | консоль скрипта демо |
| `scripts/demo_ttp.py` | генератор демо-чисел |
| `test_jmatpro_ttp.txt` | лог тестов модели (**22 passed**) |
| `test_tab_models.txt` | лог тестов экрана (**24 passed**) |
| `test_version_consistency.txt` | лог нагрузки (**184 passed**) |
| `hashes.sha256` | sha256 кода, конфигов, тестов и результатов |

## Команды

```powershell
$env:PYTHONHASHSEED = '0'
$py = 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe'
& $py -B -X utf8 results\wave30_b\scripts\demo_ttp.py
& $py -B -X utf8 -m pytest tools\test_jmatpro_ttp.py tools\test_tab_models.py tools\test_version_consistency.py -q
```

## Ключевые числа (демо)

Состав Fe–18Cr–12Ni–1.5Mn–0.5Mo–0.5Si–0.08C–0.02N–0.4Nb (масс.%),
Tst = 1300 K, solvus 1200 K, доли X = 0.001/0.999 от равновесного
количества. Термодинамические таблицы Veq/DG/HM — синтетический
демо-вход (JMatPro считает их закрытым createIN; pycalphad-адаптер на
M(C,N) хрупок — см. отчёт).

* Нос GB (0.1 %): **T = 1150 K, t = 1693 с**; нос Matrix: **T = 1100 K,
  t = 9.73 с**.
* dNrRatio = 50·(xV+xTi+xNb) = 20; f(θ=10°)=1.72e-4, f(θ=35°)=2.31e-2.
* D(1000 °C) = 1.44e-15 м²/с (FCC-FE, diffusion.def).

Все числа — расчёт ThermoGar по восстановленной модели, не выгрузка
JMatPro; бинарь не запускался.
