# Волна 30-А — движущие силы реаустенитизации ΔG_PA и ΔG_FAA

Дата: 19.12.2026.  Worktree `D:\Pets\ThermoGar-w30a`, ветка `wave30-dg`,
база `main` = `d551b9b0`.  В `main` не сливалось; основной каталог
`D:\Pets\ThermoGar` не менялся (только `git worktree add`).
Python: `D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe -B -X utf8`,
`PYTHONHASHSEED=0`; тяжёлые прогоны — в фоне с журналом и пределом по CPU.

## 1. Коротко

* **Статически восстановлено определение `_dGPA`/`_dGFAA` из `createIN`
  (reaus.exe 0x426f9e)** — без запуска exe (в `_main` `hp(argv[1])`,
  лицензия; правило проекта).  Это не одна формула, а **четыре энергии
  Гиббса равновесных наборов фаз**, прочитанные из `summary.out`:

  ```
  ΔG_PA(T)  = max(0, GM_eq(FERRITE+CEMENTITE) − GM(AUSTENITE))
  ΔG_FAA(T) = (f_P·GM(AUSTENITE) + f_F·GM(FERRITE)
               − GM_eq(FERRITE+AUSTENITE)) / (1 − f_P)
  ```

  `GM` — молярная энергия Гиббса равновесного состояния (Дж/моль),
  `f_P = MP[AUSTENITE]/(MP[AUSTENITE]+MP[FERRITE])` при Ae1 (в exe
  `__dPeaFraTPs`), `f_F = 1−f_P` (`__dFerFraTPs`).  Сетка `_dGTemp`:
  1373.15→873.15 K шагом −2.0 K, 251 точка.  **Важно:** «перлит» в
  createIN — это мольная доля AUSTENITE (MP) при Ae1, а не цементит ниже
  Ae1, как брал слой 28-Г; в 30-А доли считаются по createIN.
* **pycalphad-замена (честно `quality == "оценка"`)**:
  `app/thermogar_jmatpro_inputs.py` — `reaustenitisation_driving_forces`,
  `reaustenitisation_ae1_fractions`, `reaustenitisation_kinetic_inputs`;
  те же GM считаются `pycalphad.equilibrium` на `databases/jmatpro/Fe.tdb`
  (`family="fe"`), `pdens=150`; определение величин — из createIN [Н],
  числа — не выгрузка JMatPro, а замена закрытой термобиблиотеки.
* **Кинетика подключена (PTOA и FATOA)**: `reaustenitisation_kinetic_inputs`
  собирает `ReaustenitisationInputs` с обоими рядами ΔG;
  `build_reaus_report` считает CHT по всем скоростям, TTA-сводку по
  каждой и изотермическую выдержку; экран «Модели → Реаустенитизация»
  (`app/thermogar_tab_models.py`) показывает ΔG(T), таблицы f_A(T) на CHT,
  TTA, f_A(t) на выдержке и Aeq(T) как потолок.  Новые/изменённые
  подписи блока — черновики.
* **Проверка 5140** (Fe-0.42C-0.68Mn-0.16Si-0.93Cr, Grain 8): Ae1=1000 K,
  TMs=1050 K, f_P=0.092405, f_F=0.907595; ΔG_PA 0→125→247→376→481→507
  Дж/моль на 1000→1348 K; ΔG_FAA 222→589→524 Дж/моль на 873→1373 K;
  CHT f_A монотонна, конечна, 0≤f_A≤1 на 1/10/100 К/с; TTA старт
  1009.15/1028.15/1050.15 K (растёт со скоростью), конец 1049.15 K;
  ISO при 1025.15 K: 0.00438 → 0.833223 (=Aeq) за 600 с, монотонно.
* **Тесты:** new `test_jmatpro_reaus_driving.py` **9 passed in 86.42s**;
  `test_jmatpro_reaus.py` **23 passed in 1.24s**;
  `test_jmatpro_inputs.py` **15 passed in 80.87s**;
  `test_tab_models.py` **22 passed in 18.87s**;
  `test_version_consistency.py` **182 passed in 1.41s** (нагрузка
  164 → 165: +`configs/jmatpro_reaus/createin_driving.json`).

## 2. Что именно восстановлено из createIN (статика)

Подробно — `results/wave30_a/reverse_createin.md`; машинное описание —
`configs/jmatpro_reaus/createin_driving.json`; asm-выдержки —
`results/wave30_a/evidence/createin_relevant.asm` (capstone 5.0.7, 3942
инструкции createIN сверены; exe не запускался).  Псевдокоды 27-З:
`results/wave27_z/evidence/ghidra/0x426f9e.c`; helper-функции —
`_to_delete/wave27_z/rea_tmp/decompile_all/functions/{0x4154be,0x41641e,
0x423262,0x45a50e}.c`.

**[Н] — наблюдения в инструкциях/строках PE:**

* `getSummaryOut` (перегрузка 0x423262) с набором фаз и
  `Tstart=1373.15, Tstop=873.15, Tstep=−2.0` пишет `summary.out`;
  `findFunctionCurve` (0x4154be) читает из каждого `[START]`-блока
  `GM  = %-13.5f` (формат 0x4c2b7b/0x4c33dd; `GM` — `0x4c11b3`) и `T`
  → два массива double.
* В ветви `_bNoCm==0` (сталь с цементитом) четыре вызова:

  | роль | getSummaryOut | фазы | findFunctionCurve | массив (стек) |
  |---|---:|---|---:|---|
  | `GM(AUSTENITE)` | `0x42a461` | `{AUSTENITE}` | `0x42a607` | `[ebp-0x840]` |
  | `GM_eq(FERRITE+CEMENTITE)` | `0x42a94a` | `{FERRITE,CEMENTITE}` | `0x42aaf0` | `[ebp-0x844]` |
  | `GM(FERRITE)` | `0x42affc` | `{FERRITE}` | `0x42b1a2` | `[ebp-0x848]` |
  | `GM_eq(FERRITE+AUSTENITE)` | `0x42b4db` | `{FERRITE,AUSTENITE}` | `0x42b681` | `[ebp-0x84c]` |

* Цикл `_dGPA` — asm `0x42ab7e..0x42ac54`:
  `_dGTemp[i]=T[i]`; `_dGPA[i]=G_FC_EQ[i]-G_A[i]`; если `<0` → `0`.
* Цикл `_dGFAA` — asm `0x42b7a0..0x42b88b`:
  `tmp=(f_P·G_A+f_F·G_F)/(f_P+f_F)` (фактически при f_P+f_F=1),
  `_dGFAA[i]=(tmp-G_FA_EQ[i])/(1-f_P)`.  Отдельного clamp у `_dGFAA`
  нет; по выпуклости числитель ≥0.
* `f_P`/`f_F`: `iniOnePhaseInfo` для AUSTENITE (`0x428f3c`) и FERRITE
  (`0x4290f8`); `getOnePhaseInfo` (`0x41641e`) при `T=_TPs` (`0x4ba018`)
  — вызовы `0x4292da`/`0x4294c6`; читаются строки `MP[<phase>]` (мольная
  доля, не `WP`); `__dPeaFraTPs=MP[AUSTENITE]`, `__dFerFraTPs=MP[FERRITE]`;
  затем деление на сумму (`0x4295d2..0x429922`, `__dPeaFraTPs=1−__dFerFraTPs`).
* сетка: константы 0x4c11e0=1373.15, 0x4c11e8=873.15, 0x4c11f0=−2.0
  (asm `0x426fe8..0x427003`), `n=round(500/2)+1=251` (asm `0x429f1a..0x429f65`);
  `_dGTemp` — из T-строк `[START]` (asm `0x42aba4..0x42abcb`).
* крайние ветви: `_bNoCm!=0` → `_dGPA=0`, `_dGTemp[i]=1373.15+2i` (asm
  `0x42acf4..0x42ad5e`); `_bNoF!=0` → `_dGFAA=0` (asm `0x42be72..`).
  В 30-А основной путь; крайние ветви задокументированы, не используются.

**[?] — не восстановлено:** численная термобиблиотека за
`getSummaryOut → psolver` (собственные TDB/модели JMatPro), поэтому
конкретные значения GM берутся не из createIN, а из pycalphad.  Реализация
`findPhaseBoundary`/Aeq остаётся эвристикой 28-Г.  Единицы GM в PE не
подписаны — принято Дж/моль [В] (соглашение термобиблиотеки + использование
в `dGrowthCalc` с R=8.3144).

## 3. Код и подключение

* `app/thermogar_jmatpro_inputs.py` (+531 строка):
  * `createin_driving_definition()` — читает/кэширует JSON определения;
  * `reaustenitisation_driving_forces(composition_wt, temperatures_k,
    *, pearlite_fraction, ferrite_fraction, family="fe", pdens=150, ...)`
    → `ReaustenitisationDrivingForces` (T, ΔG_PA, ΔG_FAA, GM-массивы,
    f_P/f_F, quality, sources, method; `as_dict()`);
  * `reaustenitisation_ae1_fractions(...)` — MP[AUSTENITE]/MP[FERRITE]
    при Ae1 → `(f_P, f_F)` по createIN;
  * `reaustenitisation_kinetic_inputs(...)` — равновесные входы 28-Г +
    f_P/f_F + ΔG-таблица (21 точка 873.15…1373.15 K шаг 25 K) +
    `ReaustenitisationInputs` (оба ряда ΔG, Ae1/TMs, Aeq(T), скорости,
    Tst, ISO); `ReaustenitisationKineticInputs` с quality/sources.
  Кэш GM (`_GM_CACHE`) — повторные equilibrium в одном процессе не считаются;
  `pdens=150`.
* `app/thermogar_jmatpro_reaus.py`: публичный `tta_from_curve` (алиас
  `_tta_from_curve` сохранён); сама модель `reAust` 27-З не менялась.
* `app/thermogar_jmatpro_models_report.py`: `build_reaus_report(...,
  driving_meta=...)` — CHT-кривые `kinetic["curves"]`, TTA по скоростям
  `kinetic["tta_curves"]` (при сохранении `kinetic["tta"]` для calc_type=0),
  изотермическая `kinetic["isothermal"]` (только если >1 точки),
  `driving_forces` с GM/методом/источниками, `quality["dG"]` из
  `driving_meta` (по умолчанию «оценка»), обновлённый note.  Ручные
  синтетические ΔG (27-З) по-прежнему работают.
* `app/thermogar_tab_models.py`: `_render_reaus_block` — поля скоростей
  нагрева (по умолчанию `1, 10, 100`), конечной T (900 °C), изотермической
  выдержки (0 с); кнопка «Рассчитать кинетику реаустенитизации (CHT)»;
  метрики Ae1/TMs/f_P/f_F/f_A в конце; таблицы ΔG(T), TTA, CHT f_A(T) по
  каждой скорости, ISO f_A(t), Aeq(T); quality/sources.  Подписи блока —
  черновики (существующие тексты других блоков не тронуты).
* `configs/jmatpro_reaus/createin_driving.json` — адреса, hex-константы,
  сетка, четыре summary-вызова, формулы, смысл долей, quality-политика,
  атрибуция JMatPro 7 (exe не запускался).

## 4. Числа 5140 и доказательства

Полные числа/массивы — `results/wave30_a/examples.json`, журнал —
`demo_run.log`, скрипт — `results/wave30_a/scripts/demo_reaus_driving.py`
(1 прогон 118.4 с).  Состав: Fe 97.81, C 0.42, Mn 0.68, Si 0.16, Cr 0.93
масс.%; Grain 8 = 22.45 мкм (ASTM E112; в формулы PTOA/FATOA размер зерна
не входит).  `pdens=150`, Fe.tdb, скан 1200→700 K шаг 25 K, ΔG-сетка 21
точка 873.15…1373.15 K шаг 25 K.

| вход | значение |
|---|---:|
| Ae1 (низшая T сетки с FCC≥0.01) | 1000.0 K = 726.85 °C |
| TMs (FCC≥0.999) | 1050.0 K = 776.85 °C |
| f_P = FCC/(FCC+BCC) при 1000 K | 0.092405358 |
| f_F = 1−f_P | 0.907594642 |
| MP при 1000 K: FCC / BCC / CEMENTITE | 0.086332 / 0.847943 / 0.065725 |
| Aeq(1000) / Aeq(1025) / Aeq(1050) | 0.086332 / 0.832217 / 1.0 |

ΔG(T), Дж/моль (выборка; все 21 — в `examples.json`):

| T, K | GM(A) | GM(F) | GM_eq(F+C) | GM_eq(F+A) | ΔG_PA | ΔG_FAA |
|---:|---:|---:|---:|---:|---:|---:|
| 900.0 | −35871.610 | −35931.691 | −36400.302 | −36165.792 | 0.0 | 264.052 |
| 1000.0 | −42842.649 | −42432.629 | −42882.558 | −42867.901 | 0.0 | 437.844 |
| 1050.0 | −46450.405 | −45936.378 | −46325.152 | −46450.405 | 125.253 | 514.027 |
| 1100.0 | −50135.804 | −49575.377 | −49888.510 | −50135.804 | 247.294 | 560.427 |
| 1173.15 | −55662.164 | −55074.585 | −55285.933 | −55662.164 | 376.230 | 587.578 |
| 1273.15 | −63464.199 | −62889.674 | −62984.011 | −63464.199 | 480.187 | 574.525 |
| 1348.15 | — | — | — | — | 507.837* | 539.503* |
| 1373.15 | −71537.513 | −71013.292 | −71030.637 | −71537.513 | 506.875 | 524.221 |

*значения ΔG на 1348.15 — из сетки 25 K (`examples.json`); GM там не
снимались (в таблице `—`).  Полная сетка 21 точки — в `examples.json`.

ΔG_PA: 0 при 900–1000 K (`GM_eq(F+C) < GM(A)`, clamp), затем растёт до
максимума 507.837 при 1348.15 K и слегка снижается 506.875 при 1373.15.
ΔG_FAA положительна всюду, максимум 588.815 при 1198.15 K, к 1373.15 —
524.221 (не строго монотонна — свойство разности GM).

TTA (CHT до 1173.15 K):

| скорость, К/с | старт f_A>0.01 | конец f_A>0.99 | гомогенизация |
|---:|---:|---:|---:|
| 1 | 1009.15 K (736.0 °C) | 1049.15 K (776.0 °C) | 1116.15 K (843.0 °C) |
| 10 | 1028.15 K (755.0 °C) | 1049.15 K | — |
| 100 | 1050.15 K (777.0 °C) | 1050.15 K | — |

CHT f_A(T):

| T, K | 1 К/с | 10 К/с | 100 К/с |
|---:|---:|---:|---:|
| 1000.15 | 3.09403e-7 | 3.09403e-10 | 3.09403e-13 |
| 1010.15 | 0.389161 | 2.37473e-05 | 2.37503e-08 |
| 1025.15 | 0.833223 | 0.0043832 | 4.49046e-06 |
| 1040.15 | 0.933893 | 0.933893 | 0.000141043 |
| 1050.15 | 1.0 | 1.0 | 1.0 |

На всех скоростях CHT: все f_A/перлит/феррит конечны, 0≤f_A≤1, f_A
не убывает (mono_all=True, mono_intercritical=True в `examples.json`).
При T≥TMs exe принудительно ставит f_A=1 (не кинетика).  Резкий рост при
10/100 К/с перед TMs — гейт FATOA f_P≥0.1 и потолок Aeq (поведение exe).

ISO при 1025.15 K (752 °C) после нагрева 10 К/с, dt=1 с:

| t, с | f_A |
|---:|---:|
| 72.7 (старт) | 0.004383 |
| 73.7 (+1 с) | 0.584570 |
| 77.7 (+5 с) | 0.833223 |
| 672.7 (+600 с) | 0.833223 |

Конец = Aeq(1025.15)=0.833223; монотонно, NaN нет.

## 5. Тесты

Команды — из `D:\Pets\ThermoGar-w30a`, `PYTHONHASHSEED=0`, Python
`-B -X utf8 -m pytest ... -q`; логи — `results/wave30_a/test_*.txt`.

```
tools/test_jmatpro_reaus_driving.py   9 passed in 86.42s
tools/test_jmatpro_reaus.py           23 passed in 1.24s
tools/test_jmatpro_inputs.py          15 passed in 80.87s
tools/test_tab_models.py              22 passed in 18.87s
tools/test_version_consistency.py     182 passed in 1.41s
```

* Новый `tools/test_jmatpro_reaus_driving.py` (9): статика JSON
  (sha256/size exe, createIN 0x426f9e, 4 вызова, фазы, формулы, сетка
  251, asm-адреса); сетка pycalphad 21 точка; 5140 ΔG на 900/1000/1050/
  1100/1173.15 (125.253/247.294/376.230; ΔG_FAA 514.027/560.427/587.578;
  clamp 0 при 900/1000; самосогласованность формул); сборка
  `reaustenitisation_kinetic_inputs` (сжатая сетка Ae1/TMs 1080→960
  шаг 20: Ae1=1000, TMs=1060, f_P/f_F, 6 точек ΔG, quality); MP-доли
  при Ae1; `build_reaus_report` → CHT/TTA монотонность, нет NaN,
  f_A→1; ISO 1025.15 растёт до Aeq; записанный `examples.json` 5140.
* `test_tab_models.py` (было 21 → 22): обновлено ожидание note
  (движущие силы восстановлены/оценка), добавлены проверки
  `driving_meta` (quality «оценка», метод/источник), `kinetic["curves"]`,
  `tta_curves`, `driving_forces`; существующие проверки 27-З чисел
  кинетики сохранены (f_A(1000.15)=0.0005469752 и др.).
* `test_version_consistency.py`: намеренно 164 → 165
  (+`configs/jmatpro_reaus/createin_driving.json` в нагрузке `configs/`);
  число passed 181 → 182 (новый проверяемый файл нагрузки).
* `test_jmatpro_reaus.py` (23) и `test_jmatpro_inputs.py` (15) —
  существующие, не менялись, зелёные; модель `reAust` 27-З не менялась
  (только публичный алиас `tta_from_curve`).

## 6. Правила (`tasks/RULES.md`)

* В `main` не слито; ветка `wave30-dg`; основной каталог не менялся.
* Байты `databases/` не менялись (`git diff main -- databases/` пуст);
  TDB не трогались.  Версия/установщик/лицензии/другие экраны не менялись;
  `app/ThermoGar_app.py` не менялся.
* Ничего не удалено.  Лишнее/временное — `_to_delete/wave30_a/`
  (`probe_5140_eq.log` 3190 Б sha256 `2b379cbb…`, три пустых `.err`,
  `inventar_sha256.txt`).  Временный capstone ставился в `%TEMP%` вне
  дерева; в дерево не входит.
* Источники: только разрешённые данные JMatPro 7 (reaus.exe, 27-З) и
  TDB JMatPro `databases/jmatpro/Fe.tdb`; числа не выдуманы — где
  замена pycalphad, стоит `quality="оценка"` и это написано в
  `sources`/`method`/`note` (и на экране).
* Тяжёлый поток — один: demo — 118.4 с фоновый процесс с watchdog по
  CPU 900 с и журналом; тесты — по одному тяжёлому процессу (inputs 80.9
  с, driving 86.4 с), лёгкие — без параллельного pycalphad.  Пик
  памяти процесса ~0.35 ГБ (рабочее множество по `Get-Process`).
* Тексты экрана: блок «Реаустенитизация» получил новые подписи/поля
  (черновики на согласование); остальные тексты не тронуты.

## 7. Что проверено / не проверено, риски, что осталось

**Проверено:** статика определения createIN по PE (адреса/смещения,
строки, константы, сетка) — независимой дизассемблерной сверкой;
pycalphad-числа 5140 на Fe.tdb (ΔG, GM, f_P/f_F, CHT/TTA/ISO); все
пять тестовых файлов; `test_version_consistency`; демо-пример
`examples.json`.

**Не проверено:**

* сверка с лицензионным JMatPro (exe не запускался, `hp`-лицензия);
  pycalphad-замена не обязана совпадать с закрытой термобиблиотекой
  createIN численно — это оценка;
* другие составы/стали и другие TDB-семейства, чувствительность к
  `pdens` (150) и шагу сеток (ΔG 25 K vs родная 2 K; Ae1/TMs 25 K);
* живой рендер вкладки Streamlit не снимался (проверены синтаксис,
  импорт чистого слоя и pytest; регрессия `test_ui_f` не запускалась —
  правило памяти ≥6 ГиБ);
* `findPhaseBoundary`/Aeq-кривая createIN не восстановлены — остаются
  эвристиками 28-Г; полный createIN не воспроизведён;
* `k` и Grain size — как в 27-З (единицы не подписаны); Grain 8 в
  восстановленные формулы PTOA/FATOA не входит.

**Риски:** pycalphad Fe.tdb даёт плавные ΔG без скачков; ΔG_PA/ΔG_FAA
не строго монотонны у верхней границы (физически это разность GM);
TMs=1050 K на сетке 25 K может быть завышен на ≤25 K — влияет на
CHT-окно; f_P/f_F — мольные доли по createIN, отличаются от цементита
ниже Ae1 (28-Г) — старые числа 28-Г для долей не сравнивать напрямую;
на экране новые подписи — черновик, живой UI не проверен.

**Что осталось:** калибровка/сверка с JMatPro createIN (если появится
легальная выгрузка `_dGPA/_dGFAA` → можно переключить quality на
«данные» без смены формул); проверка других сталей/TDB; живой снимок
вкладки; уточнение Ae1/TMs (bisection/шаг) — отдельная задача.

## 8. Где смотреть

* `results/wave30_a/README.md` — опись и числа;
* `results/wave30_a/reverse_createin.md` — полный статический разбор
  createIN (адреса, формулы, доли, сетка, [Н]/[В]/[?]);
* `results/wave30_a/evidence/createin_relevant.asm` — asm-выдержки;
* `results/wave30_a/examples.json`, `demo_run.log`,
  `scripts/demo_reaus_driving.py` — числа/журнал/демо;
* `results/wave30_a/test_*.txt`, `hashes.sha256`;
* `configs/jmatpro_reaus/createin_driving.json`;
* `app/thermogar_jmatpro_inputs.py`,
  `app/thermogar_jmatpro_models_report.py`,
  `app/thermogar_tab_models.py`, `app/thermogar_jmatpro_reaus.py`;
* `tools/test_jmatpro_reaus_driving.py`, `tools/test_tab_models.py`,
  `tools/test_version_consistency.py`;
* `tasks/WAVE30_A_OTCHET_RUKOVODITELU.md` (кратко руководителю).

## 9. Git

Коммит кода, конфига, тестов, результатов и `_to_delete/wave30_a`:
**`f649fd722f3c50162fed3d021a4be03566157f32`** (`f649fd72`).
Этот отчёт, отчёт руководителю и строка реестра — последний docs-коммит
ветки; ветка пушится после него.  Хеш docs-коммита — в ответе
исполнителя и в `git log` ветки.

```
$ git log --oneline -6
f649fd72 feat(30-A): ΔG_PA/ΔG_FAA реаустенитизации из createIN (статика) + pycalphad-замена, кинетика PTOA/FATOA на экране, тесты
d551b9b0 docs(25): вариант Б — волны 30-А…30-Г (ΔG reaus, TTP M(C,N), dTiStrength/γ′γ″/DDC, fcreep) до версии
e6798de1 docs(25): 29-Б влита — jm_* не падает в старых вкладках; все пункты ворот до версии закрыты
d86fbfb8 docs(29-Б): итоговый журнал ветки в отчётах
0eedbe4f docs(29-Б): отчёт руководителю, полный отчёт и раздел Git
2cb8b169 fix(29-Б): умолчания шести разделов для 11 баз jm_* — без KeyError в старых вкладках

$ git status --short
 M tasks/REGISTER.md
?? tasks/WAVE30_A_REPORT.md
?? tasks/WAVE30_A_OTCHET_RUKOVODITELU.md
```

Эти три позиции входят в последний docs-коммит; после него
`git status --short` пуст.
