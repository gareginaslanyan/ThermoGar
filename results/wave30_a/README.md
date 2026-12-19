# Волна 30-А — движущие силы реаустенитизации ΔG_PA и ΔG_FAA

Ветка `wave30-dg`, worktree `D:\Pets\ThermoGar-w30a`, база `main` =
`d551b9b0`.  В `main` не сливалось.

## Что сделано

1. **Статически восстановлено определение `createIN` (0x426f9e)** — что
   именно такое `_dGPA(T)` и `_dGFAA(T)` в `reaus.exe`:

   ```
   ΔG_PA(T)  = max(0, GM_eq(FERRITE+CEMENTITE) − GM(AUSTENITE))
   ΔG_FAA(T) = (f_P·GM(AUSTENITE) + f_F·GM(FERRITE)
                − GM_eq(FERRITE+AUSTENITE)) / (1 − f_P)
   ```

   `GM` — молярная энергия Гиббса равновесного набора фаз (Дж/моль).
   `f_P = MP[AUSTENITE]/(MP[AUSTENITE]+MP[FERRITE])` при Ae1 (в exe
   `__dPeaFraTPs`), `f_F = 1−f_P` (в exe `__dFerFraTPs`).  Сетка
   `_dGTemp`: 1373.15→873.15 K, шаг −2.0 K, 251 точка.  Адреса, asm-
   выдержки и полный разбор — `reverse_createin.md`,
   `evidence/createin_relevant.asm`, `configs/jmatpro_reaus/createin_driving.json`.
   Бинарь не запускался.
2. **pycalphad-замена (оценка)** в `app/thermogar_jmatpro_inputs.py`:
   `reaustenitisation_driving_forces`, `reaustenitisation_ae1_fractions`,
   `reaustenitisation_kinetic_inputs`, `createin_driving_definition`.
   Считает те же GM через `pycalphad.equilibrium` на
   `databases/jmatpro/Fe.tdb` (family `fe`), `pdens=150`, и собирает
   `ReaustenitisationInputs` с обоими рядами ΔG для PTOA и FATOA.
   `quality == "оценка"`: определение — из createIN, числа — замена
   закрытой термобиблиотеки, не выгрузка JMatPro.
3. **Кинетика подключена к экрану** «Модели → Реаустенитизация»:
   `build_reaus_report` принимает `driving_meta`, считает CHT по всем
   скоростям, TTA-сводку по каждой (`tta_curves`), изотермическую
   выдержку; вкладка `app/thermogar_tab_models.py` показывает таблицы
   ΔG(T), f_A(T) на CHT, TTA, f_A(t) на выдержке и Aeq(T) как потолок.
   Новые/изменённые подписи блока — черновики.
4. Тесты: `tools/test_jmatpro_reaus_driving.py` (новый),
   `tools/test_tab_models.py` (обновлены ожидания и добавлены проверки
   `driving_meta`/CHT/TTA), `tools/test_jmatpro_reaus.py`,
   `tools/test_jmatpro_inputs.py`, `tools/test_version_consistency.py`
   (нагрузка 164 → 165: +`configs/jmatpro_reaus/createin_driving.json`).

## Числа 5140 (Fe-0.42C-0.68Mn-0.16Si-0.93Cr, Grain 8)

Состав масс.%: Fe 97.81, C 0.42, Mn 0.68, Si 0.16, Cr 0.93; Grain 8 =
22.45 мкм по ASTM E112 (идентификатор входа; в восстановленные формулы
PTOA/FATOA размер зерна не входит).  Pycalphad на Fe.tdb, `pdens=150`.

Входы (полная сетка 21 точка 873.15…1373.15 K шаг 25 K; скан Ae1/TMs
1200→700 K шаг 25 K):

| величина | значение |
|---|---:|
| Ae1 | 1000.0 K = 726.85 °C |
| полный аустенит (TMs) | 1050.0 K = 776.85 °C |
| f_P при Ae1 | 0.092405358 |
| f_F при Ae1 | 0.907594642 |
| Aeq(1000) / Aeq(1025) / Aeq(1050) | 0.086332 / 0.832217 / 1.0 |

ΔG(T), Дж/моль (полностью — `examples.json`):

| T, K | ΔG_PA | ΔG_FAA |
|---:|---:|---:|
| 873.15 | 0.0 | 222.507 |
| 973.15 | 0.0 | 390.406 |
| 998.15 | 0.0 | 434.643 |
| 1023.15 | 43.782 | 475.867 |
| 1048.15 | 120.060 | 511.727 |
| 1073.15 | 185.883 | 539.034 |
| 1098.15 | 243.338 | 559.184 |
| 1123.15 | 293.676 | 573.409 |
| 1148.15 | 337.769 | 582.634 |
| 1173.15 | 376.230 | 587.578 |
| 1198.15 | 409.483 | 588.815 |
| 1223.15 | 437.803 | 586.808 |
| 1248.15 | 461.350 | 581.938 |
| 1273.15 | 480.187 | 574.525 |
| 1298.15 | 494.291 | 564.835 |
| 1323.15 | 503.564 | 553.097 |
| 1348.15 | 507.837 | 539.503 |
| 1373.15 | 506.875 | 524.221 |

ΔG_PA на 900–1000 K = 0 (GM_eq(F+C) ниже GM(A), clamp `max(0,·)`), растёт
до максимума 507.84 при 1348 K; ΔG_FAA положительна всюду, максимум
588.82 при 1198 K (не строго монотонна — свойство разности GM).

TTA (CHT до 1173.15 K = 900 °C, скорости 1/10/100 К/с):

| скорость, К/с | старт f_A>0.01, K | конец f_A>0.99, K | гомогенизация, K |
|---:|---:|---:|---:|
| 1 | 1009.15 (736.0 °C) | 1049.15 (776.0 °C) | 1116.15 (843.0 °C) |
| 10 | 1028.15 (755.0 °C) | 1049.15 | — |
| 100 | 1050.15 (777.0 °C) | 1050.15 | — |

CHT f_A(T) (контрольные точки; конечная T 1173.15 K):

| T, K | 1 К/с | 10 К/с | 100 К/с |
|---:|---:|---:|---:|
| 1000.15 | 3.094e-7 | 3.094e-10 | 3.094e-13 |
| 1010.15 | 0.389161 | 2.37473e-05 | 2.37503e-08 |
| 1025.15 | 0.833223 | 0.0043832 | 4.49046e-06 |
| 1040.15 | 0.933893 | 0.933893 | 0.000141043 |
| 1050.15 | 1.0 | 1.0 | 1.0 |

(При T≥TMs exe принудительно ставит f_A=1 — это не кинетика.  В окне
Ae1…TMs f_A монотонно не убывает на всех трёх скоростях; все значения
конечны, 0≤f_A≤1.  Резкий рост при 10/100 К/с перед TMs — гейт FATOA
f_P≥0.1 и потолок Aeq, поведение восстановленного exe.)

Изотермическая выдержка при 1025.15 K (752 °C) после нагрева 10 К/с
(Δt = 1 с):

| t, с | f_A |
|---:|---:|
| 72.7 (старт) | 0.004383 |
| 73.7 (+1 с) | 0.584570 |
| 77.7 (+5 с) | 0.833223 |
| 672.7 (+600 с) | 0.833223 |

Конец = Aeq(1025.15) = 0.833223 (потолок); f_A монотонно растёт, NaN нет.

## Чем проверено

* Статика createIN — `results/wave30_a/reverse_createin.md`, asm-
  выдержки `evidence/createin_relevant.asm`; тест
  `test_createin_driving_definition_static`.
* pycalphad-числа — `test_driving_forces_5140_probe_numbers`,
  `test_reaustenitisation_kinetic_inputs_5140`,
  `test_reaus_report_kinetics_5140_monotone_no_nan`,
  `test_isothermal_hold_5140_grows_to_aeq`.
* Демо: `python -B -X utf8 results/wave30_a/scripts/demo_reaus_driving.py`
  → `examples.json`, журнал `demo_run.log`.
* Полные логи pytest — `test_*.txt` в этой папке.

## Границы и риски

* **Числа — не JMatPro.**  Определение величин [Н] из createIN, но GM
  считает pycalphad на `Fe.tdb`; закрытая термобиблиотека JMatPro
  (`psolver` внутри createIN) не запускалась и не воспроизведена.
  `quality == "оценка"`.  Абсолютная сверка с лицензионным JMatPro не
  выполнялась.
* pycalphad-сетка ΔG — 21 точка, шаг 25 K (родная 251 точка, шаг 2 K) —
  осознанно грубее; reAust линейно интерполирует.  Скан Ae1/TMs/Aeq —
  шаг 25 K, эвристики 28-Г (оценка); `f_P`/`f_F` — MP при Ae1 по
  createIN (не цементит ниже Ae1, как в 28-Г).
* Проверено только на 5140 (Fe-база).  Другие стали/составы, другие
  TDB-семейства, чувствительность к `pdens`/шагу сетки — не проверялись.
* Живой рендер вкладки Streamlit не снимался; проверены чистый слой
  отчёта и импорт/синтаксис вкладки.  Тексты новых подписей — черновики.
* Полный createIN не восстановлен: `findPhaseBoundary`/Aeq-кривая остаются
  эвристиками 28-Г; единицы `k` и Grain size — как в 27-З.
* Мастер-ветка `main` не менялась; байты `databases/` не менялись;
  ничего не удалялось.

## Файлы

* `app/thermogar_jmatpro_inputs.py` — ΔG-таблицы и сборка входов;
* `app/thermogar_jmatpro_models_report.py` — `build_reaus_report` (CHT/TTA/ISO,
  `driving_meta`);
* `app/thermogar_tab_models.py` — экран блока «Реаустенитизация»;
* `app/thermogar_jmatpro_reaus.py` — публичный `tta_from_curve`;
* `configs/jmatpro_reaus/createin_driving.json` — восстановленное
  определение (адреса, константы, формулы, фазы);
* `tools/test_jmatpro_reaus_driving.py`, `tools/test_tab_models.py`,
  `tools/test_version_consistency.py`;
* `results/wave30_a/` — этот README, `reverse_createin.md`,
  `examples.json`, `scripts/demo_reaus_driving.py`, `demo_run.log`,
  `evidence/createin_relevant.asm`, `test_*.txt`, `hashes.sha256`.
