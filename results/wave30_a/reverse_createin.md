# createIN 0x426f9e: откуда берутся `_dGPA` и `_dGFAA` (волна 30-А)

Дата: 19.12.2026.  Источник: `D:\JMatPro7\reaus.exe` (2 099 293 байта,
sha256 `c4a32e4677be4b1b059bdd0637100450598f5c266d16bac57b54fcae9574a0df`,
PE32 x86 MinGW/GCC, image base `0x400000`).  Бинарь **не запускался**
(`hp(argv[1])` — лицензионная проверка, правило проекта).

Метод: статический разбор уже снятого REA 6.9.0 + Ghidra 12.2
(`_to_delete/wave27_z/rea_tmp/decompile_all/functions/0x426f9e.c` и
`0x4154be.c`, `0x41641e.c`, `0x423262.c`, `0x45a50e.c`; `0x426f9e.c` в
`results/wave27_z/evidence/ghidra/`), плюс независимая дизассемблерная
сверка `createIN` capstone 5.0.7 (3942 инструкции) — выдержки в
`results/wave30_a/evidence/createin_relevant.asm`.  Скрипт-помощник
дизассемблера не входит в поставку (capstone ставился во временный каталог
вне дерева).

Обозначения: **[Н]** — наблюдение в инструкциях/строках PE; **[В]** —
интерпретация; **[?]** — не установлено.

## 1. Что делает createIN

`createIN` (VA `0x426f9e`) — это `createIN(char*)` из `_main` (вызывается
после `readGUI`).  Он:

1. Задаёт оконную сетку температур: `local_20 = 1373.15`,
   `local_28 = 873.15`, `local_30 = -2.0` (строки asm `0x426fe8..0x427003`,
   константы из `.rdata`: `0x4c11e0` = 1373.15, `0x4c11e8` = 873.15,
   `0x4c11f0` = −2.0; hex — `createin_driving.json`);
   `n = round((1373.15 − 873.15)/2) + 1 = 251` (asm `0x429f1a..0x429f65`).
2. Считает равновесные входы (`getSummaryOut` 0x423262 → `psolver(...)`,
   пишет `summary.out`; `findPhaseBoundary`, `getOnePhaseInfo`,
   `iniOnePhaseInfo`, `findFractionCurve`).
3. Заполняет глобалы `_dGPA` (`0x4c7148`), `_dGFAA` (`0x4c7154`),
   `_dGTemp` (`0x4c7160`) — `std::vector<double>` длины 251 (resize:
   asm `0x429f73..0x429fec`).

`getSummaryOut` (перегрузка `0x423262`) принимает набор фаз и
`Tstart/Tstop/Tstep`, вызывает `setPhases_S`, `setTemperatureBoundsInK`,
`prepare()`, `psolver(param_1)` и пишет `summary.out`.  `print_summary_out`
(`0x45a50e`) печатает на каждый T блок:

```
[START]
T   = ...
...
GM  = %-13.5f      (формат 0x4c2b7b / 0x4c33dd)
HM  = ...
...
MP[<phase>] = ...   (мольная доля фазы)
WP[<phase>] = ...   (массовая доля фазы)
G[<phase>] = ...
...
[END]
```

`GM` — **молярная энергия Гиббса равновесного состояния системы** (всего
набора фаз, переданного в `getSummaryOut`), при заданных валовом составе и
T.  Для набора из одной фазы это энергия Гиббса этой фазы при валовом
составе.  Единицы — Дж/моль (как и у `GM` термобиблиотеки; в PE строки
единиц нет, но так её использует `dGrowthCalc`/reAust и так требует
задание; **[В]**).

`findFunctionCurve` (0x4154be) читает файл `summary.out`:

* на строке `[START]` увеличивает счётчик и читает следующее число
  (после `T`) в `param_5[count-1]` — это температура;
* на строке, чьи первые два символа совпадают с переданной двухбуквенной
  строкой (`GM` — `0x4c11b3`), берёт подстроку после первого `=` и
  `atof()` → пишет в `param_4[count-1]` (asm `0x4156a5..0x4156c1`,
  `0x415812..0x41583f`, `0x4157f3..0x4157fc`; разбор строки —
  asm `0x4155e1..0x4156c6`).

Значит, `findFunctionCurve(..., "GM", ...)` возвращает ряд `GM(T)` по
блокам `[START]`; для каждого блока берётся значение `GM` (одно на блок).
Тот же приём (`param_5`) даёт T, но в createIN для `_dGTemp` берутся
именно T-значения из `[START]`.

## 2. Какие четыре GM складываются в `_dGPA`/`_dGFAA` (ветвь `_bNoCm == 0`)

После ветвления `cmp byte ptr [0x4c71a0], 0; jne ...` (asm `0x42a1c5`)
идёт основной путь стали с цементитом.  В нём **четыре** вызова
`getSummaryOut` (все — перегрузка `0x423262`, файл `summary.out`,
`calcType=1`, `matType=0`, `pbSearch=0`, сетка T 1373.15→873.15, шаг
−2.0) и четыре `findFunctionCurve` с `"GM"` (`0x4c11b3`):

| Роль | `getSummaryOut` | Набор фаз | `findFunctionCurve` | Куда (стек) |
|---|---:|---|---:|---|
| `G_AUSTENITE` | `0x42a461` | `{AUSTENITE}` | `0x42a607` | `[ebp-0x840]` (`[ebp-0x628]`) |
| `G_FC_EQ` | `0x42a94a` | `{FERRITE, CEMENTITE}` | `0x42aaf0` | `[ebp-0x844]` (`[ebp-0x62c]`) |
| `G_FERRITE` | `0x42affc` | `{FERRITE}` | `0x42b1a2` | `[ebp-0x848]` (`[ebp-0x630]`) |
| `G_FA_EQ` | `0x42b4db` | `{FERRITE, AUSTENITE}` | `0x42b681` | `[ebp-0x84c]` (`[ebp-0x634]`) |

Строки фаз в `.rdata`: `AUSTENITE` `0x4c0ecc`, `FERRITE` `0x4c0ed6`,
`CEMENTITE` `0x4c0ede`; `"GM"` — `0x4c11b3`; `"summary.out"` — `0x4c0f5c`.
Указатели массивов разложены перед вызовами в asm `0x42a189..0x42a1bf`
(`[ebp-0x624]` = `[ebp-0x83c]` — массив T; `[ebp-0x628]` = `[ebp-0x840]`
и т.д.).  Порядок аргументов `findFunctionCurve(char*, char*, string,
double* values, double* temperatures)` — из её пролога/asm.

### 2.1 `_dGPA` (PTOA)

Цикл asm **`0x42ab7e..0x42ac54`** (псевдокод 0x426f9e.c: строки ~1362–1378):

```
for i in 0..n-1:
    _dGTemp[i] = T[i]                                  # [ebp-0x83c][i]
    _dGPA[i]   = G_FC_EQ[i] - G_AUSTENITE[i]
    if (_dGPA[i] < 0) _dGPA[i] = 0
```

То есть **[Н]:**

```
ΔG_PA(T) = max(0, GM_eq(FERRITE + CEMENTITE) − GM(AUSTENITE))
```

при валовом составе сплава (обе величины — на один и тот же состав и T,
Дж/моль).  `GM_eq(FERRITE+CEMENTITE)` — равновесная смесь феррита и
цементита (перлит), `GM(AUSTENITE)` — чистая аустенитная фаза того же
валового состава.  Отрицательная разность (аустенит уже устойчивее)
заменяется нулём — asm `fld [eax]; fldz; fucompp; sahf; ja 0x42ac28`.

### 2.2 `_dGFAA` (FATOA)

Перед циклом asm `0x42b7a0..0x42b88b` в регистре/стеке:

* `f_P = __dPeaFraTPs` (`[ebp-0x550]` = `local_554`);
* `f_F = __dFerFraTPs` (`[ebp-0x5c0]` = `local_5c4`);
* `G_A = [ebp-0x840]`, `G_F = [ebp-0x848]`, `G_FA_EQ = [ebp-0x84c]`.

asm:

```
0042b7dc  mov ecx, [ebp-0x840]        ; G_AUSTENITE[i]
0042b7e2  fld qword [ecx+eax*8]
0042b7e5  fmul qword [ebp-0x550]       ; * f_P
0042b7f1  mov ebx, [ebp-0x848]        ; G_FERRITE[i]
0042b7f7  fld qword [ebx+eax*8]
0042b7fa  fmul qword [ebp-0x5c0]       ; * f_F
0042b800  faddp st(1)
0042b802  fld qword [ebp-0x550]
0042b808  fadd qword [ebp-0x5c0]       ; (f_P + f_F)
0042b80e  fdivp st(1)                  ; tmp = (f_P*G_A + f_F*G_F)/(f_P+f_F)
...
0042b84c  fld qword [eax]              ; tmp
0042b84e  mov eax, [ebp-0x84c]         ; G_FA_EQ[i]
0042b854  fsub qword [eax+edx*8]       ; tmp - G_FA_EQ[i]
0042b85d  fstp qword [edx]             ; _dGFAA[i] = ...
...
0042b875  fld1
0042b877  fsub qword [ebp-0x550]       ; 1 - f_P
0042b87d  fld qword [eax]              ; _dGFAA[i]
0042b87f  fdivrp st(1)                 ; _dGFAA[i] / (1 - f_P)
0042b881  fstp qword [eax]
```

То есть **[Н]:**

```
ΔG_FAA(T) = (f_P·GM(AUSTENITE) + f_F·GM(FERRITE)
             − GM_eq(FERRITE + AUSTENITE)) / (1 − f_P)
```

Числитель — насколько энергия «смеси исходных фаз» (f_P — доля перлита,
который в createIN считается аустенитом; f_F — феррит) выше энергии
равновесной смеси FERRITE+AUSTENITE при том же составе.  Деление на
`1−f_P = f_F` (после нормировки f_P+f_F=1) — как в коде; это даёт
движущую силу на единицу превращающегося феррита.  Отдельного clamp
`max(0, ·)` для `_dGFAA` в asm нет; по выпуклости равновесной энергии
числитель ≥ 0 (для питоновского входного шума возможно малое
отрицательное — не зажимаем, чтобы повторять формулу).

### 2.3 `f_P`, `f_F` при Ae1 — это **MP[AUSTENITE] и MP[FERRITE]**, не цементит

Это важная поправка к прежнему слою 28-Г, где «перлит» брался как доля
`CEMENTITE` ниже Ae1.  В createIN (ветвь `_bNoCm==0`):

* создаются два `strOnePhaseInfo` (`[ebp-0x558]` и `[ebp-0x5c8]`,
  asm `0x428e52..0x428e8a`);
* `iniOnePhaseInfo` (0x42502e) для `"AUSTENITE"` — `0x428f3c`
  (инфо `[ebp-0x4d0]` → `[ebp-0x558]`), для `"FERRITE"` — `0x4290f8`
  (`[ebp-0x5cc]` → `[ebp-0x5c8]`);
* `getOnePhaseInfo` (0x41641e) при `T = _TPs` (`0x4ba018`):
  `0x4292da` — AUSTENITE (param5 `[ebp-0x4d0]`), `0x4294c6` — FERRITE
  (`[ebp-0x5cc]`);
* `getOnePhaseInfo` читает строки `MP[<phase>]` (мольная доля фазы) и
  кладёт число в поле `+8` своего `strOnePhaseInfo`; `WP[...]` — массовая
  доля — в другое поле (псевдокод 0x41641e.c: ветви `MP`/`WP`, около
  строк 530–550; `findFractionCurve` 0x42490e явно читает только `MP` —
  ветвь `local_40c=='M' && local_40b=='P'` и берёт первую положительную
  долю).
* `[ebp-0x550]` = `[ebp-0x558]+8` — доля AUSTENITE при `_TPs`;
  `[ebp-0x5c0]` = `[ebp-0x5c8]+8` — доля FERRITE при `_TPs`
  (asm `0x4295d2..0x4295fc` копирует их в глобалы
  `0x4c7178 _dPeaFraTPs`, `0x4c7170 _dFerFraTPs`);
* затем (asm `0x4298a8..0x42991e`) `__dFerFraTPs /= (__dFerFraTPs +
  __dPeaFraTPs)`, `__dPeaFraTPs = 1 − __dFerFraTPs` (asm
  `0x4298a8..0x429922`; печать «Pearlite/ferrite/total fraction at Ae1»).

Таким образом **[Н]:** `__dPeaFraTPs` — нормированная **мольная доля
AUSTENITE** (MP) при `T=_TPs` (Ae1), `__dFerFraTPs` — нормированная
мольная доля FERRITE; это не доля цементита.  В 30-А так и считается:
`f_P = FCC_A1/(FCC_A1+BCC_A2)` при Ae1 (pycalphad), `f_F = 1 − f_P`.

### 2.4 Сетка `_dGTemp`

В основном пути (`_bNoCm==0`) `_dGTemp[i]` берётся из `[START]`-T
`summary.out` (asm `0x42aba4..0x42abcb`: `_dGTemp[i] = [ebp-0x83c][i]`).
Порядок — как печатает `print_summary_out` по `Tstart=1373.15 →
Tstop=873.15`, шаг −2.0: **251 точка, убывание** (первая 1373.15,
последняя 873.15).  `linear_interpolate`/`dLinInter` работают с любой
монотонной сеткой (и с убывающей).

Особенность **[Н]:** при `_bNoCm!=0` (цементита нет) createIN заполняет
`_dGTemp[i] = 1373.15 − i·(−2.0) = 1373.15 + 2·i` (asm `0x42acf4..0x42ad5e`,
`fild i; fmul −2; fld 1373.15; fsubrp`) и обнуляет `_dGPA`; при
`_bNoF!=0` (феррита нет) — обнуляет `_dGFAA` (ветвь `0x42be72..`).  Это
крайние ветви «только феррит/только перлит»; в 30-А они не используются
(сталь с цементитом и ферритом), но задокументированы.

## 3. Что восстановлено, что нет

**Восстановлено [Н] (статически, без запуска exe):**

* какие четыре `GM` и каких наборов фаз дают `_dGPA`/`_dGFAA`;
* формулы (вычитание, веса, деление на `1−f_P`, clamp для `_dGPA`);
* сетка T (1373.15…873.15, шаг −2 K, 251), адреса глобалов и литералов;
* смысл `f_P`/`f_F` при Ae1 (MP[AUSTENITE]/MP[FERRITE], нормировка);
* что `GM` — энергия Гиббса равновесного набора фаз (не на фазу, не на
  подрешётку) и что для одной фазы это её GM при валовом составе;
* что `reAust` берёт готовые массивы (`dLinInter(_dGTemp,_dGPA,T)` и
  `fac·dLinInter(_dGTemp,_dGFAA,T)` — 27-З).

**Не восстановлено [?]:**

* численная термодинамическая библиотека JMatPro за `psolver`
  (`getSummaryOut → psolver → summary.out`): собственные TDB/модели
  `createIN`, значения `GM` для конкретного состава.  Запускать exe
  нельзя (`hp`-лицензия); таблицы `_dGPA/_dGFAA` в PE не вшиты — они
  зависят от состава.
* Точная реализация `findPhaseBoundary`/`getOnePhaseInfo` для Ae1/TMs/Aeq
  (27-З/28-Г уже используют эвристики pycalphad; 30-А их не меняет).
* Точные единицы `GM` в PE не подписаны; принято Дж/моль (Дж/моль атомов)
  по соглашению термобиблиотеки и по использованию в `dGrowthCalc` с
  `R=8.3144` — **[В]**.

**Замена чисел (честно):** `app/thermogar_jmatpro_inputs.py`:

* `reaustenitisation_driving_forces(composition_wt, temperatures_k,
  pearlite_fraction=..., ferrite_fraction=..., family="fe", pdens=150)`
  — pycalphad `equilibrium` на `databases/jmatpro/Fe.tdb`:
  * `GM(AUSTENITE)` = `equilibrium(db, comps, ["FCC_A1"], ...).GM`;
  * `GM(FERRITE)` = `equilibrium(..., ["BCC_A2"], ...).GM`;
  * `GM_eq(FERRITE+CEMENTITE)` = `equilibrium(..., ["BCC_A2","CEMENTITE"], ...).GM`;
  * `GM_eq(FERRITE+AUSTENITE)` = `equilibrium(..., ["BCC_A2","FCC_A1"], ...).GM`;
  затем формулы выше;
* `reaustenitisation_kinetic_inputs(...)` — Ae1/TMs/Aeq (28-Г) +
  `f_P,f_F` (MP при Ae1) + ΔG-таблица + сборка `ReaustenitisationInputs`;
* `quality == "оценка"`: определение [Н], но числа — pycalphad-замена,
  не выгрузка JMatPro.  `quality == "данные"` имел бы смысл только для
  таблиц, прямо прочитанных из `createIN`.

Pycalphad-сетка по умолчанию — 21 точка 873.15…1373.15 K шаг 25 K
(родная 251 точка, шаг 2 K); `reAust` линейно интерполирует, поэтому
грубая сетка — осознанное удешевление.  `pdens=150`.

## 4. Числа 5140 (проверка; pycalphad-замена, оценка)

Состав `Fe-0.42C-0.68Mn-0.16Si-0.93Cr`, Fe баланс 97.81 масс.%,
Grain 8 (22.45 мкм по ASTM E112 — только вход-идентификатор, в
восстановленные формулы PTOA/FATOA размер зерна не входит).

`reaustenitisation_kinetic_inputs` (сетка T 873.15…1373.15 шаг 25 K,
`pdens=150`, скан Ae1/TMs 1200→700 шаг 25 K):

| величина | значение |
|---|---:|
| Ae1 (низшая T сетки, где FCC≥0.01) | 1000.0 K = 726.85 °C |
| полный аустенит (FCC≥0.999) | 1050.0 K = 776.85 °C |
| `f_P` = FCC/(FCC+BCC) при 1000 K | 0.092405358 |
| `f_F` = 1−f_P | 0.907594642 |
| fcc/bcc/cementite при 1000 K (MP) | 0.086332 / 0.847943 / 0.065725 |
| Aeq(1000) / Aeq(1025) / Aeq(1050) | 0.086332 / 0.832217 / 1.0 |

ΔG(T) (Дж/моль; полная таблица в `results/wave30_a/examples.json`):

| T, K | GM(AUSTENITE) | GM(FERRITE) | GM_eq(F+C) | GM_eq(F+A) | ΔG_PA | ΔG_FAA |
|---:|---:|---:|---:|---:|---:|---:|
| 900.0 | −35871.610 | −35931.691 | −36400.302 | −36165.792 | 0.0 | 264.052 |
| 1000.0 | −42842.649 | −42432.629 | −42882.558 | −42867.901 | 0.0 | 437.844 |
| 1050.0 | −46450.405 | −45936.378 | −46325.152 | −46450.405 | 125.253 | 514.027 |
| 1100.0 | −50135.804 | −49575.377 | −49888.510 | −50135.804 | 247.294 | 560.427 |
| 1173.15 | −55662.164 | −55074.585 | −55285.933 | −55662.164 | 376.230 | 587.578 |
| 1273.15 | −63464.199 | −62889.674 | −62984.011 | −63464.199 | 480.187 | 574.525 |
| 1373.15 | −71537.513 | −71013.292 | −71030.637 | −71537.513 | 506.875 | 524.221 |

Замечания:

* при 900/1000 K `GM_eq(F+C) < GM(A)` (аустенит менее устойчив, чем
  смесь феррита с цементитом) → `max(0, ·)` даёт 0; драйв PTOA
  появляется между 1000 и 1050 K;
* `ΔG_FAA` положительна на всей сетке, имеет максимум ~588.8 Дж/моль при
  1198.15 K (не строго монотонна по T — это свойство разности GM, не
  ошибка);
* `ΔG_PA` растёт выше Ae1 от 0 до максимума ~507.84 Дж/моль при
  1348.15 K, затем слегка снижается до 506.88 при 1373.15 K (тоже не
  строго монотонна на самом верху сетки; на 900–1173 K — 0 → 125 → 247 →
  376 Дж/моль);
* при T≥TMs CHT-цикл `reAust` принудительно ставит f_A=1 (как exe),
  поэтому кинетические числа интересны в окне Ae1…TMs.

Числа CHT/TTA/ISO — в `results/wave30_a/examples.json` и
`results/wave30_a/README.md` (получены `demo_reaus_driving.py`).

## 5. Где лежит

* `configs/jmatpro_reaus/createin_driving.json` — машинное описание
  (адреса, константы, формулы, фазы, качество);
* `app/thermogar_jmatpro_inputs.py` — `reaustenitisation_driving_forces`,
  `reaustenitisation_ae1_fractions`, `reaustenitisation_kinetic_inputs`,
  `createin_driving_definition`;
* `results/wave30_a/evidence/createin_relevant.asm` — выдержки asm;
* `results/wave27_z/evidence/ghidra/0x426f9e.c` — псевдокод createIN
  (27-З), `_to_delete/wave27_z/rea_tmp/decompile_all/functions/` —
  псевдокоды helper-функций (27-З);
* `tools/test_jmatpro_reaus_driving.py` — тесты 30-А.
