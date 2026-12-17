# Отпуск JMatPro 7: разбор `temper.exe` (волна 27-Ж)

Дата: 17.12.2026.  Объект: `D:\JMatPro7\temper.exe`, PE32 x86 MinGW
(COFF-символы, x87 `float10`), 2 340 234 байта, sha256
`d67100312ee87ef74ad267b70120869163203f0f9cc8391af8d67362663c9d73`.
Бинарь **не запускался** (в `_main` 0x42b76e есть вызов `hp(argv[1])` —
лицензионная проверка).  Дизассемблирование и псевдокод: REA 6.9.0 +
Ghidra 12.2, статически; ключевые функции — в `evidence/ghidra/`.

Обозначения: **[Н]** — прямо в инструкциях/данных PE, адрес указан;
**[В]** — интерпретация/название величины, в exe не подписано;
**[?]** — не установлено.

## 1. Функции

| Функция | VA | Роль |
|---|---|---|
| `_main` | 0x42b76e | `hp(argv[1])` → `readIn` → `getYS` → `calcTemper` |
| `readIn` | 0x42b9ee | читает вход (вызывается из `_main`); см. §7 |
| `getYS` | 0x4280ee | читает `coldfire.out`/`summary.out`, задаёт `__dMat*` |
| `calcTemper` | 0x425b2e | главный расчёт отпуска |
| `getEqMFraM3C` | 0x425b0e | равновесная доля M3C по углероду (по величине — массовая) |
| `dCemStrength` | 0x403cec | вклад цементита (Orowan + второй член) |
| `dOrowan` | 0x403c4e | Orowan-подобное слагаемое |
| `getSHValue` (обёртка) | 0x4013de | `char*`→`std::string`, вызывает 0x4015ce |
| `getSHValue` (логика) | 0x4015ce | загрузка CoefA..E, выбор пересчёта |
| `ys_to_ts` | 0x401fc4 | YS→TS (есть также 0x4020ac — в 0x4015ce зовётся 0x401fc4) |
| `ys_to_h` | 0x4020d0 | YS→Hv |
| `readConfigFile` | 0x40272e | читает `configs/sh.cfg` |
| `iniCoarsenParams` | 0x42577a | инициализация структуры строк/векторов; **не вызывается** из `_main`/`calcTemper` |

`calcTemper` вызывает: `readConfigFile`, `getEqMFraM3C`, `dCemStrength`,
`getSHValue`, `pow`, `exp`, `outErrMsg`, `exit`, `std::ofstream/vector`.
`iniCoarsenParams` в списке callees `calcTemper` отсутствует; `_main` зовёт
только `hp`, `readIn`, `getYS`, `calcTemper`.  Следовательно, к расчёту
отпуска эта инициализация отношения не имеет (остаток/общий код) [Н].

## 2. Глобалы и конфиг: важное расхождение с ожиданием

`calcTemper` действительно передаёт строку `"configs/sh.cfg"` (0x4eef68) в
`readConfigFile` (0x425b84, 0x425ba7).  Но в `D:\JMatPro7\configs\sh.cfg`
(4 346 байт, sha256 `f902d609…9208`, 120 строк) **нет** ни одного из
физических параметров M, b, N, D0, Q, R, Vm, sigma, dG, coherency.
Файл содержит 100 записей только трёх групп:

* `CoefA..CoefE-<сплав>` — 10 сплавов × 5 (пересчёт YS→Hv/TS);
* `FStrA/FStrB-<сплав>` — 10 сплавов × 2;
* `maxValue-{Yield Stress,Hardness,Tensile Stress}-<сплав>` — 30.

Физические константы лежат в `.data` `temper.exe` по 0x4e8010..0x4e8058 и
читаются в начале `calcTemper` (0x425c44..0x425c9b) как начальные значения
глобалов.  `readConfigFile` их не переписывает (ключей нет) → это
фактические значения по умолчанию, с которыми работает модель [Н].

| Глобал | VA | double (начальное значение) | смысл [В] |
|---|---:|---:|---|
| `__TaylorFactor` | 0x4e8010 | 3.1 | фактор Тейлора M |
| `__BurgersVector` | 0x4e8018 | 2.51e-10 | вектор Бюргерса b, м |
| `__NumberNucleationSite` | 0x4e8020 | 5.0e21 | число мест зародышеобразования N, м^-3 |
| `__D0_CarbonDiffusion` | 0x4e8028 | 4.25e-08 | D0 диффузии C, м²/с |
| `__Q_CarbonDiffusion` | 0x4e8030 | **-85000.0** | Q со знаком минус, Дж/моль |
| `__GasConstant` | 0x4e8038 | 8.3145 | R |
| `__MolarVolumeCementite` | 0x4e8040 | 7.16e-06 | Vm цементита, м³/моль |
| `__InterfacialEnergyCementite` | 0x4e8048 | 1.0 | sigma (см. замечание в §5) |
| `__DeltaCementite` | 0x4e8050 | 0.03096 | ΔG (движущая сила) [В]/[?] |
| `__CoherencyCementite` | 0x4e8058 | 0.89 | когерентность [В]/[?] |

Другие глобалы:

| Глобал | VA | назначение |
|---|---:|---|
| `__dMatYS` | 0x4f7110 | YS матрицы, Па (getYS ×1e6 из МПа); в calcTemper не используется |
| `__dMatSM` | 0x4f7118 | SM матрицы, Па (getYS: ×1e9 из ГПа); параметр G модели |
| `__dMatYM` | 0x4f7120 | YM (E) матрицы, Па (getYS: ×1e9) |
| `__dMatBM` | 0x4f7128 | BM (B) матрицы, Па (getYS: ×1e9) |
| `__dMatPR` | 0x4f7130 | PR (nu) матрицы, безразмерный |
| `__dEqMFraM3C0` | 0x4f7148 | равновесная доля M3C (по величине — массовая; пишет calcTemper 0x425caf) |
| `_nCalType` | 0x4f71a0 | 0 — сетка T×t; 1 — шаги отпуска |
| `_sAlloyName` | 0x4f71ac | имя сплава в `temper.out` |
| `_nTpTempStep` | 0x4f71e8 | число температур |
| `_nTpTimeStep` | 0x4f71ec | число времён |
| `_dTpTemp` | 0x4f7218 | `std::vector<double>` температур, K |
| `_dTpTime` | 0x4f7224 | `std::vector<double>` времён, с |
| `_dCarbonWT` | 0x4f7230 | массовая **доля** C (0..1) [В] |
| `_coefA.._coefE` | 0x4f7010, 0x4f7018, 0x4f7020, 0x4f7028, 0x4f7030 | текущие CoefA..E из sh.cfg (getSHValue 0x4015ce) |

`getYS` (0x4280ee) читает из `temp/coldfire.out` свойства фазы `FERRITE`
при RT (`getProp1T1Ph1P`):

```
__dMatYS = 1e6 * value_MPa
__dMatSM = 1e9 * value_GPa
__dMatYM = 1e9 * value_GPa
__dMatBM = 1e9 * value_GPa
__dMatPR = value
```

Строка, которую `getYS` печатает: `YS(MPa)/SM(GPa)/BM(GPa)/YM(GPa)/PR of
matrix at RT = ` (0x4ef3ac).  Значит в `calcTemper` M, B, E уже в Па;
`dCemStrength`/`dOrowan` возвращают Па.  `getYS` также временно пишет
`__dEqMFraM3C0` из `summary.out`, но `calcTemper` сразу перезаписывает его
значением `getEqMFraM3C` (0x425caf) [Н].

## 3. Углерод и начальный радиус

`getEqMFraM3C(double x)` (0x425b0e) — три инструкции x87:

```
0x425b11 FLD [EBP+8]       ; x
0x425b14 FLD [0x4eef50]    ; 0.15575
0x425b1a FMULP
0x425b1c FLD [0x4eef58]    ; 100.0
0x425b22 FMULP
0x425b24 FLD [0x4eef60]    ; -0.0025
0x425b2a FADDP
```

```
f_M3C = (x_C * 0.15575) * 100.0 + (-0.0025)
```

`calcTemper` зовёт её с `__dCarbonWT` (0x425ca1..0x425caa).  При
`0.42 масс.%` получается разумное `f=0.062915` только если x_C — массовая
**доля** `0.0042`; при x=0.42 формула дала бы 6.54.  Поэтому
`__dCarbonWT` — доля (0..1), а `mass.% = 100*x_C` [В, по формуле; см. §7].
Если `f <= 0`, `calcTemper` печатает `Warning: No cementite appears in this
alloy. Calculation stops.` и вызывает `exit` (0x425cb5..0x425dd8).

Начальный радиус (0x425de7..0x425e14):

```
0x425de7 FLD [0x4ef210]            ; 1/3
0x425ded FSTP [ESP+8]              ; arg2 pow
0x425df1 FLD [0x4f7148]            ; f_M3C
0x425df7 FDIV [EBP-0x50]           ; / N (NumberNucleationSite)
0x425dfa FLD [0x4ef218]            ; 0.2387318563789152
0x425e00 FMULP
0x425e02 FSTP [ESP]                ; arg1
0x425e0f CALL pow
0x425e14 FSTP [EBP-0x90]           ; r0, м
```

```
r0 = pow(0.2387318563789152 * (f / N), 1/3),   N = 5e21 м^-3
```

Константа 0.2387318563789152 — не ровно 3/(4π); это литерал exe (double по
адресу 0x4ef218, байты little-endian `6a95d4f5c38ece3f`; в `temper_model.json`
значение и hex сохранены; на 3/(4π) не подменяем).  Печать: `r0 * 1e9` нм
(0x4ef220=1e9).  Для 0.42 масс.% C:
r0 = 1.4428843532354752e-08 м = 14.428843532354753 нм.

## 4. Временной цикл calcTemper

Внешние счётчики: `_nTpTempStep` (0x4f71e8), `_nTpTimeStep` (0x4f71ec);
массивы — `_dTpTemp` (0x4f7218) и `_dTpTime` (0x4f7224).  Вначале
`calcTemper` выделяет 7 матриц `[T][t]` (векторы векторов):

| матрица (EBP) | что |
|---|---|
| -0x28 | R — радиус, м |
| -0x38 | FerStr — ферритная прочность, Па |
| -0xa8 | CohStr = dCemStrength, Па |
| -0xb8 | TotYS = FerStr + CohStr, Па |
| -0xc8 | TS, Па |
| -0xd8 | Hv |
| -0xe8 | HRc |

### 4.1 Температурные префакторы (одни на температуру)

Для каждой T (`i` в [EBP-0xfc]) (0x4263d3..0x42646a):

```
0x4263f9 _dTpTemp[i]
0x426411 * 0.0069  [0x4ef228]
0x42641c exp
0x426421 * 5e-6    [0x4ef230]
→ g(T) = 5e-6 * exp(0.0069*T)                  (0x4263ef..0x426429)
```

```
0x42642f..0x426435  Q / R   (Q=-85000, R=8.3145)
0x42644c _dTpTemp[i]
0x426457  / T
0x42645c  exp
0x426461  * D0 (4.25e-8)
→ D(T) = D0 * exp( (Q/R) / T )                (0x4263ef..0x426464)
```

**`g(T)` и D — единственные температурные величины в цикле роста**; оба
берутся из `_dTpTemp[i]` (K).  g(T) в коде не подписана; её физический
смысл [?].  `Q` отрицательна, поэтому exp(Q/(RT))<1.

### 4.2 Внутренний шаг роста (k = 1, 2, ... floor(t))

В начале температуры `local_154 = local_94` (=r0; 0x42646a..0x426470).
Для каждого времени `j` (0x426476 и т.д.) счётчик `k` (double, с 0: 1.0)
растёт, пока `_dTpTime[j] >= k` (0x4264a8..0x4264d9); фактически число
шагов = `floor(t_j)` и **для каждого (T,t) радиус стартует с r0 заново**
(сброс `local_94 = local_154` в 0x426633..0x426639 после сохранения
результата).  Один шаг — 1 секунда.

В теле (0x4264de..0x4265e5), `r` — текущий радиус, `r0` — `local_154`:

```
A = 5.0 * pow(r0 / r, 3.0) + sigma              (0x4264de..0x426511)
    (0x4ef240=5.0; 0x4ef238=3.0; sigma=[EBP-0x78]=0x4e8048)
B = (((8.0 * D) * A) * g(T)) * Vm               (0x426517..0x426534)
    (0x4ef248=8.0; [EBP-0x70]=Vm=0x4e8040)
den = (9.0 * R) * T                              (0x42653a..0x426545, 0x42655c..0x426567)
    (0x4ef250=9.0; R=[EBP-0x68])
x = B / den                                      (0x426569..0x426577, FDIVRP)
root = pow(x, 1/3)                               (0x426583; 0x4ef210=1/3)
inc = pow(root, 3.0)                             (0x4265a1)
r_new = pow(inc + pow(r, 3.0), 1/3)              (0x4265a7..0x4265d9)
```

Т.е. `r_new^3 = r^3 + (B/(9RT))` (с точностью до двух лишних pow как в
exe), где `B` содержит `5*(r0/r)^3 + sigma`.  Когда r растёт, член
`5*(r0/r)^3` падает → скорость укрупнения замедляется.  После `while`
результат `local_9c` пишется в матрицу R (0x426602..0x426631), затем
`r_cur` сбрасывается в r0 (0x426633..0x426639).

Замечание: `sigma` (1.0) складывается с безразмерным `5*(r0/r)^3`;
размерность/физический смысл этого места в коде не подписаны [?].

### 4.3 Прочность феррита

(0x42663f..0x4266ac, матрица -0x38):

```
FerStr = (630.0 - (T - 273.15) * 0.15) * 1e6  Па
```

Литералы: 0x4ef258=273.15, 0x4ef260=0.15, 0x4ef268=630.0, 0x4ef270=1e6.

### 4.4 Вклад цементита: вызов dCemStrength

Перед вызовом (0x4266ae..0x42673b):

* `param_1` = `2 * R[i][j]` (двойное сложение, 0x4266d7..0x4266db);
* `param_2` = `__dEqMFraM3C0` (f_M3C);
* `param_3` = `__BurgersVector` (b=2.51e-10);
* `param_4` = `__dMatSM` (G, 0x4f7118);
* `param_5` = `__TaylorFactor` (M, 3.1);
* `param_6` = `__dMatBM` (0x4f7128);
* `param_7` = `__dMatYM` (0x4f7120);
* `param_8` = `__dMatPR` (0x4f7130);
* `param_9` = `__DeltaCementite` (0x4e8050);
* `param_10` = `__CoherencyCementite` (0x4e8058);
* `param_11` = `local_94` **после сброса = r0** (0x4266dd загружает
  [EBP-0x90], куда только что записали local_154 в 0x426633..0x426639!).

Последний пункт критичен: в формуле ниже `r_ref` — это **r0**, а
`r_cur = param_1/2 = R[i][j]`.  Если ошибочно подставить r_cur как
param_11, получится рост прочности с временем; exe даёт разупрочнение
(см. тесты).

`dCemStrength` (0x403cec), все аргументы переданы в стеке cdecl:

```
c = param_1 / 2.0
if (c <= param_3) c = param_3;              // c = max(r_cur, b)
L = (param_6 * 3.0 * param_9)
    / (param_6 * 3.0 + (param_7 + param_7) / (param_8 + 1.0))
  = (B*3*dG) / (3B + 2E/(nu+1))
t1 = pow((param_11 / c) * param_10, 1.5) * param_5 * param_4
t2 = pow(L, 1.5) * t1
t3 = pow(c / param_3, 0.5) * t2
t4 = pow(0.477464829275686, 0.5) * t3
cem = pow(param_2, 0.5) * t4
return dOrowan(param_1,param_2,param_3,param_4,param_5) + cem
```

Литералы dCemStrength: 0x4ec308=2.0; 0x4ec310=3.0; 0x4ec318=1.5;
0x4ec320=0.5; 0x4ec328=0.477464829275686 (=3/(2π)).

Свёрнуто, при `r_cur >= b`:

```
L  = (B*3*dG)/(3B + 2E/(nu+1))
dCemStrength = dOrowan(2*r_cur, f, b, G, M)
  + sqrt(f) * ((r0 / c) * coh)^1.5 * M * G * L^1.5 * sqrt(c/b)
    * sqrt(0.477464829275686)
c = max(r_cur, b)
```

Разложение на «Orowan» и «когерентно-модульный» член — [В]: в exe
подписано только имя `dCemStrength` и колонка вывода `CohStr`.  При
`r_cur>b` второй член ∝ r_cur^(-1.5)*r_cur^0.5 = r_cur^(-1); dOrowan ∝
ln(r/b)/r → оба убывают с ростом радиуса (разупрочнение).

`dOrowan(double param_1..5)` (0x403c4e):

```
r = param_1 / 2.0
sp = 1.23 * sqrt(2.0943953333333334 / param_2) - 1.632993161855452
A  = sp * r                                  (r до clamp)
rr = r; if (rr <= param_3) rr = param_3
return log(rr / param_3)
       * (((param_4 * 1.2 * param_3) / (A * 6.283186)) * 0.84)
       * param_5
```

Литералы dOrowan: 0x4ec2d0=2.0; 0x4ec2d8=2.0943953333333334 (=2π/3);
0x4ec2e0=1.23; 0x4ec2e8=1.632993161855452 (=sqrt(8/3));
0x4ec2f0=1.2; 0x4ec2f8=6.283186 (2π с шестью цифрами); 0x4ec300=0.84.
При r<b: log(1)=0 → слагаемое 0.  param_2=f, param_3=b (оба длины),
param_4=G (Па), param_5=M.

### 4.5 Полная прочность, TS, Hv, HRc

1. `TotYS = FerStr + dCemStrength` (матрица -0xb8; 0x42677a..0x426817).
2. `TS = getSHValue("General Steel","Yield Stress","Tensile Stress",
   TotYS/1e6) * 1e6` (0x426819..0x42698b; строки 0x4ef018/0x4ef027/
   0x4ef034; результат в Па).
3. `Hv = getSHValue("General Steel","Yield Stress","Hardness",TotYS/1e6)`
   (0x426b1c..0x426c90; строки 0x4ef042/0x4ef027/0x4ef034).
4. `HRc = 122.0 - 1659.2 / sqrt(Hv + 20.0)` (0x426e89..0x426ebb;
   0x4ef278=20.0, 0x4ef280=0.5, 0x4ef288=1659.2, 0x4ef290=122.0).

Оба вызова getSHValue в `calcTemper` передают сплав-литерал `"General
Steel"` (0x4ef034) независимо от имени сплава.  Выход печатается в
`temp/temper.out` и stdout: для `_nCalType==0` —
`Temp(K)^Time(s)^YS(MPa)^TS(MPa)^Hv^HRc`;
для `_nCalType==1` — `Temp(K) R(nm) FerStr CohStr TotYS(MPa) Hv HRc`.

## 5. getSHValue и пересчёты sh.cfg

Обёртка `getSHValue(char* alloy, char* from, char* to, double value)`
(0x4013de) конструирует три `std::string` и зовёт `0x4015ce(alloy, from,
to, value, 298.15)`; пятый аргумент — литерал `[0x4ec000]=298.15` (K), см.
0x401476..0x4014a5.  Внутри 0x4015ce:

* `extractValue("CoefA-"+alloy)`, ..., `"CoefE-"+alloy` → `_coefA..E`
  (глобалы 0x4f7010..0x4f7030); `extractValue("maxValue-"+from+"-"+alloy)`
  → только предупреждение `CAUTION Value may be out of range...` при
  `value<0` или `value>max`; значение не обрезается [Н].
* для `from` = "Yield Stress"/"YS" (первая буква 'Y') и `to` =
  "Tensile Stress"/"TS" → `ys_to_ts(value, 298.15)`;
  для `to` = "Hardness"/"H" → `ys_to_h(value, 298.15)`;
  равенство from==to возвращает value.
* Обратные переходы (T→Y, H→Y и т.п.) идут через `Newton` и в модуле не
  реализованы (см. §8).

`ys_to_ts` (0x401fc4), пусть `YS` в МПа, `T=298.15`:

```
f = coefA * exp(coefB*YS) * ((T-298.15)^2*coefE + (T-298.15)*coefD + 1)
if (T < 298.15) f = coefA * exp(coefB*YS)
if (f < 0.0001) f = 0.0001
TS = pow(f*12.5/(1-f), f) * (1-f) * YS * pow(40.0, f)
```

Литералы ys_to_ts: 0x4ec0e8=298.15; 0x4ec0f0=0.0001; 0x4ec0f8=40.0;
0x4ec100=12.5.  Глобалы coefA=0x4f7010, coefB=0x4f7018,
coefD=0x4f7028, coefE=0x4f7030 (coefC тут не участвует).

`ys_to_h` (0x4020d0):

```
то же f (coefA,B,D,E) с T=298.15
Hv = coefC * YS * pow(40.0, f) / 9.8
```

Литералы ys_to_h: 0x4ec110=298.15; 0x4ec118=0.0001; 0x4ec120=40.0;
0x4ec128=9.8.  coefC=0x4f7020.  Для General Steel: A=0.1675, B=-0.0007,
C=2.9, D=0.00045, E=-9.38e-07.  При YS=500 МПа: ys_to_ts=724.26615377
МПа, ys_to_h=228.68700468 Hv; при YS=852.20712341 МПа (500°C, 3600 с):
TS=1111.41717207 МПа, Hv=354.40322915, HRc=36.25102327.

## 6. iniCoarsenParams (0x42577a)

Единственный известный по символу «инициализатор»:
`std::string::operator=`, `std::vector<std::string>::resize`,
`std::vector<double>::resize` с тремя нулевыми double по смещениям
0x1c/0x20, 0x34/0x38/0x40, 0x50..0x60.  Он **не вызывается** ни из
`_main`, ни из `calcTemper` (в callees отсутствует).  Это не часть
численного расчёта отпуска; вероятно, общий код инициализации диалога
параметров укрупнения (ср. `coarse.exe`), но по нашему бинарнику это [?].

## 7. Вход (readIn) и что осталось неизвестно

`_main` (0x42b76e): `hp(argv[1])` → `readIn` → `getYS` → `calcTemper`.
`readIn` (0x42b9ee, псевдокод `evidence/ghidra/0x42b9ee.c`) открывает
`temp/GUI.dat`:

* читает `_sMatType`, имя расчёта, `_nCalType`, `_sAlloyName`, список
  элементов и их состав; при `symbol=="C"` прямо присваивает
  `__dCarbonWT = value` (строка 202) — без деления на 100 и без
  множителя; следовательно, состав в GUI.dat задан массовыми долями
  (0.0042 для 0.42 масс.%), это согласуется с формулой getEqMFraM3C
  (см. §3) [В по формуле, присваивание — Н];
* при `_nCalType==0` читает `_nTpTimeStep`, затем `_dTpTime[j]` (значения
  сразу в секундах: при печати делит их на 3600 и пишет "(hr)", строки
  226–236); затем `_dUpperTemp`, `_dStepTemp`, `_dLowerTemp` и строит
  `_dTpTemp[k] = upper − k*step` от верхней температуры вниз до нижней
  (строки 239–275) — это Kelvin (по метке вывода `Tempering temperature
  (K)` и вычитанию 273.15 в calcTemper);
* при `_nCalType==1/2` — варианты «шагов отпуска» и временной сетки
  (0x... строки 291–363); они в модуль не переносились, поскольку
  `calculate_tempering` воспроизводит основную ветвь nCalType==0.

В `calcTemper` `_dTpTemp` и `_dTpTime` уже готовые векторы; модуль берёт
их напрямую параметрами `temperatures_k` и `times_s`.

Осталось [В]/[?]:

* `sigma` в `5*(r0/r)^3 + sigma` — размерность/смысл не подписаны [?];
* `g(T)=5e-6*exp(0.0069*T)` — эмпирический множитель без имени [?];
* `DeltaCementite=0.03096`, `CoherencyCementite=0.89` — значения .data,
  физическая расшифровка в коде отсутствует [В]/[?];
* назначение разделения `dCemStrength` на dOrowan + второй член — [В];
* `t<1 с` — `local_9c` в exe не инициализирован при входе в цикл
  (`while (time>=k)`, k=1), поведение не определено; модуль отказывает;
* обратные пересчёты getSHValue через `Newton` не реализованы;
* `iniCoarsenParams` не используется в temper-расчёте; его вызовы в
  других модулях не проверялись;
* сверки с запуском JMatPro нет (бинарник не запускался).

## 8. Соответствие модулю

`app/thermogar_jmatpro_temper.py` — функции:
`equilibrium_m3c_fraction`, `initial_radius_m`, `carbon_diffusivity`,
`growth_temperature_factor`, `d_orowan`, `d_cem_strength`,
`ferrite_strength_pa`, `ys_to_ts`, `ys_to_h`, `get_sh_value`,
`hardness_from_yield_strength`, `tensile_strength_from_yield_strength`,
`hrc_from_hv`, `tempering_point`, `calculate_tempering`.
`MatrixProperties` — вход G/B/E/ν в Па.  При `time_s<1` — `TemperModelError`
(см. §7).  `calculate_tempering` для каждой (T,t) повторяет сброс r→r0 и
`floor(t)` шагов; порядок строк — T снаружи, t внутри.
