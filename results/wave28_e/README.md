# Волна 28-Е — доказательства по BL-28 (`test_kwn_module`, пустая Al-ячейка 200 °C)

Дата: 19.12.2026. Дерево: `D:\Pets\ThermoGar-w28e`, ветка `wave28-e` от `main`
`f63bfa67`. В `main` не сливалось. Python:
`D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe -B -X utf8`,
`PYTHONHASHSEED=0`, один тяжёлый поток за раз.

## Коротко

* **Дефекта кода нет.** Al при 200 °C за 1 с пуст закономерно: движущая сила
  положительна, подвижности ненулевые, барьер `G*/kT = 47,4526`,
  `tau = 442,483 с >> 1 с`; множитель kawin `exp(-tau/t)` гасит зарождение
  (`J <= 7,37e-185 1/(м3*с)`, доля 0, 97 строк). Это инкубационный транзиент,
  а не нулевой расчёт из-за дефекта.
* **Тест укреплён.** `tools/test_backend_calculations.py::test_kwn_module`
  для обязательных ячеек требует итоговые долю > 0, плотность частиц > 0 и
  радиус > 0. Пустой результат (97 строк, доля 0, частиц 0, качество
  «пройдена») валит Ni- и Al-обязательные ячейки (лог
  `logs/empty_result_fails.txt`).
* **Ni** (800 °C, 1 с): 246 строк, доля 6,59958 %, R 1,547259 нм,
  плотность 3,56895e24 1/м3; требование > 0 включено.
* **Al** (200 °C): исходная ячейка 1 с оставлена без требования доли;
  добавлена ячейка 200 °C / 1000 с (> 2*tau): 968 строк,
  доля 1,042863e-14 %, R 0,848756 нм, плотность 3,58639e10 1/м3,
  качество пройдено; требование > 0 включено. **Fe** (700 °C, 1 с) тоже
  измерен (доля 4,40097 %, R 4,27745 нм, 1,11079e23 1/м3) и тоже получил
  требование > 0.
* **origin/wave22-v не вливалась.** Её выводы уже в main через волну 27:
  копии 8 ключевых файлов `wave22v_*` побайтово совпали с оригиналами
  (`verify_wave22v.txt`), те же выводы в `docs/DATABASES.md` §8.11,
  `docs/guide/08-ogranicheniya.md` §3.9, `tasks/WAVE27_REST_REPORT.md` §2.

## Что лежит здесь

* `verify_wave22v.txt` — проверка предков коммитов, SHA-256 копий
  доказательств 22-В, цитаты и строки документов main.
* `backend_reference_after.json` — `THERMOGAR_BACKEND_REPORT` прогона
  укреплённого `test_kwn_module` (ni/al/fe).
* `tables/al_nucleation_vs_T.json` — барьер, R*, Z, beta, tau, D, Jss для
  Al-4Cu-1Mg (масс. %) при T 25…500 °C той же моделью kawin (BULK, N0=1e30,
  gamma=0,15, Vm=10 см3/моль).
* `tables/al_predicted_nuclei.json` — оценка N(T,t) по Jss и
  `exp(-tau/t)` (только для выбора ячеек).
* `tables/empty_result_fails.json` — результат подстановки пустого расчёта.
* `cells/*_summary.json` — сводки фактических прогонов `run_precipitation`
  (`al_T200_1000s`, `al_T225_1000s`, `al_T250_1000s`, `al_T265_*`,
  `al_T280_1s`, `al_T300_1s`); у выбранных ячеек рядом лежат `*_kinetics.csv`.
* `logs/` — логи прогонов и тестов.
* `scripts/` — воспроизводимые скрипты:
  * `scan_al_nucleation.py` — барьер/τ/Jss по T;
  * `predict_al_time.py` — оценка N(T,t);
  * `run_kwn_cell.py` — один прогон `run_precipitation` с переопределением T и
    длительности, со сводкой и (по `--kinetics`) CSV кинетики;
  * `check_empty_result_fails.py` — подстановка пустого результата.

## Команды

```powershell
$env:PYTHONHASHSEED='0'
$py = 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe'
& $py -B -X utf8 results/wave28_e/scripts/scan_al_nucleation.py
& $py -B -X utf8 results/wave28_e/scripts/predict_al_time.py
& $py -B -X utf8 results/wave28_e/scripts/run_kwn_cell.py --db al --temp 200 --duration-s 1000 --tag al_T200_1000s --kinetics
& $py -B -X utf8 results/wave28_e/scripts/check_empty_result_fails.py
& $py -B -X utf8 -m pytest tools/test_backend_calculations.py -k "kwn" -q
& $py -B -X utf8 -m pytest tools/test_kwn_step_cap_22b.py tools/test_precipitation_grid.py tools/test_precipitation_bl35.py tools/test_version_consistency.py -q
```

## Ключевые числа Al при 200 °C (`al_current_beta.json` волны 27 и
`cells/al_T200_1000s_summary.json` волны 28-Е)

| величина | значение |
|---|---|
| T | 473,15 K |
| x0 (мольн. доли добавок) | Cu 0,01736448, Mg 0,01134996 |
| D(Cu), D(Mg), D(Al), м2/с | 9,7795e-20; 2,4572e-19; 1,6531e-18 |
| D в разбавленном пределе (1e-6), Cu/Mg/Al | 1,2611e-19; 1,9339e-19; 7,2945e-19 |
| движущая сила, Дж/м3 | 4,27117e8 (положительна) |
| R*, нм | 0,702383 |
| G*, Дж | 3,09976e-19 |
| G*/kT | 47,4526 |
| beta, 1/с | 1,71470 |
| Z | 0,0256710 |
| tau = 1/(theta*beta*Z^2), с | 442,483 |
| Jss = N0*Z*beta*exp(-G*/kT), 1/(м3*с) | 1,08535e8 |
| строк MQ/MF FCC_A1 | 214 |
| 1 с: строк / доля % / R нм / плотность 1/м3 | 97 / 0 / 0 / 5,879e-188 |
| 1000 с: строк / доля % / R нм / плотность 1/м3 | 968 / 1,042863e-14 / 0,848756 / 3,58639e10 |

`J = N0*Z*beta*exp(-G*/kT)*exp(-tau/t)` (kawin `NucleationRate.nucleationRate`):
при t = 1 с `exp(-442,483) ≈ 1,3e-192` — зарождения нет; при t = 1000 с
`exp(-0,442483) = 0,6426` — `J ≈ 6,97e7 1/(м3*с)`, что и видно в кинетике
(`nuc_rate_max = 6,9674e7`). При 300 °C за 1 с доля формально ненулевая, но
1,93e-33 % (G*/kT = 85,93, tau = 0,808 с, Jss = 2,8e-6 1/(м3*с)) —
физически это по-прежнему пусто; см. таблицу `tables/al_nucleation_vs_T.json`.

## Итоговые тесты

| Команда | Результат | Лог |
|---|---|---|
| `pytest tools/test_version_consistency.py -q` | 176 passed in 2.47s | `logs/test_version_consistency.txt` |
| `pytest tools/test_backend_calculations.py -k kwn -v` | 6 passed in 181.92s | `logs/test_final_backend_kwn.txt` |
| `pytest tools/test_kwn_step_cap_22b.py -q` | 9 passed in 31.10s | `logs/test_kwn_step_cap_22b.txt` |
| `pytest tools/test_precipitation_grid.py -q` | 32 passed in 256.03s | `logs/test_precipitation_grid.txt` |
| `pytest tools/test_precipitation_bl35.py -q` | 11 passed in 46.30s | `logs/test_precipitation_bl35.txt` |
| `pytest tools/test_database_repair.py -q` | 44 passed in 489.90s | `logs/test_database_repair.txt` |
| `pytest tools/test_wave15_z.py -q` | 15 passed in 147.29s | `logs/test_wave15_z.txt` |
| `pytest tools/test_wave21_x.py -q` | 6 passed in 46.98s | `logs/test_wave21_x.txt` |
| `pytest tools/test_ui_g.py -k kwn -q` | 10 passed in 654.33s | `logs/test_final_ui_g_kwn.txt` |
| `pytest tools/test_wave21_o.py::test_precipitation_excel_ni -q` | 1 passed in 284.03s | `logs/test_final_wave21_o_precipitation.txt` |

До изменения: `logs/baseline_kwn_module.txt` — 3 passed in 110.29s.
После изменения только `test_kwn_module`: `logs/kwn_module_after.txt` —
3 passed in 161.25s. Подробности — `tasks/WAVE28_E_REPORT.md`.
