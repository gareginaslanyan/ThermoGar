# Реаустенитизация `reaus.exe` — статический разбор (волна 27-З)

Дата: 17.12.2026.  Бинарь `D:\JMatPro7\reaus.exe`, 2 099 293 байта, sha256
`c4a32e4677be4b1b059bdd0637100450598f5c266d16bac57b54fcae9574a0df`,
PE32 x86 MinGW/GCC, COFF-символы, x87 (`float10`).  exe **не запускался**:
в `_main` (0x42c8be) первой вызывается `hp(argv[1])` — лицензионная проверка.
REA 6.9.0 + Ghidra 12.2: `rea function reAus` (полный псевдокод + 3931 строка
листинга инструкций) и `rea decompile-all` (2399 функций, 0 failed).  Время
анализа — только на CPU, тяжёлых расчётов нет.

Обозначения: **[Н]** — непосредственно видно в инструкциях/данных PE;
**[В]** — интерпретация/название; **[?]** — не установлено.

## 1. Карта функций и данных

| VA | Имя | Роль |
|---:|---|---|
| 0x42c8be | `_main` | `hp(argv[1])` → `readGUI` → `createIN` → `reAust` → время CPU |
| 0x426f9e | `createIN` | термодинамические входы (Ae1/Ae3, фазовые доли при Ae1, `_dGPA/_dGFAA/_dGTemp/_dTA0/_dAusMFraEq0`, `_TMs`, `_dIniAusFra`); вызывает библиотеку JMatPro |
| 0x432efe | `readGUI` | читает `GUI.in`: материал, состав, режимы, скорости нагрева, `_dTst`, `_dStopTime`, `_dGrainSize` |
| 0x42cb3e | `reAust` | ядро: `readConfigFile` → CHT по скоростям нагрева → TTA-сводка или ISO-выдержка → `temp/tta.out` / `temp/reaust.out` |
| 0x43248c | `GetNG` | `Nv·growth^p·L0^(3−p)` |
| 0x4324ce | `GetX` | `1 − exp(−NG·x^p)` |
| 0x432516 | `dGrowthCalc` | `k·D·ΔG/(8.3144·T)` |
| 0x4071be | `dLinInter` | линейная интерполяция (векторы по значению), вне диапазона — экстраполяция крайним отрезком [В] |
| 0x40673e | `readConfigFile` | `configs/reaconfig.def` → таблица ключ→строка |
| 0x406eca | `extractValue` | double по ключу `Reaustenitisation,…` |

`reAust`: 195 локальных переменных, 273 базовых блока, 19 062 байта тела
(непрерывные диапазоны 0x42cb3e…0x43248b); 38 прямых callee, 42 строки,
1267 имён.  Псевдокод и `.asm` — `evidence/ghidra/0x42cb3e.c|asm`.

Глобалы, которые читает/пишет `reAust` (адреса — из Ghidra-ссылок; полная
таблица с ролями — `configs/jmatpro_reaus/reaus_model.json`):

| Глобал | VA | Смысл [В] |
|---|---:|---|
| `_dGPA` | 0x4c7148 | vector<double>: ΔG pearlite→austenite(T) |
| `_dGFAA` | 0x4c7154 | vector<double>: ΔG ferrite+austenite→austenite(T) |
| `_dGTemp` | 0x4c7160 | vector<double>: T-сетка для обеих ΔG |
| `_dFerFraTPs` | 0x4c7170 | доля феррита в исходной структуре (нормированная) |
| `_dPeaFraTPs` | 0x4c7178 | доля перлита в исходной структуре |
| `_dTA0` | 0x4c7180 | vector<double>: T-сетка равновесной доли аустенита |
| `_dAusMFraEq0` | 0x4c718c | vector<double>: Aeq(T) — верхний предел аустенита |
| `_TMs` | 0x4c7198 | верхняя T межкритического интервала (в createIN — «massive transformation temperature») |
| `_TPs` (__TPs) | 0x4ba018 | Ae1 = min(__Tcm, __TFs) |
| `_bNoCm` / `_bNoF` | 0x4c71a0 / 0x4c71a1 | нет перлита(цементита) / нет феррита |
| `_dIniAusFra` | 0x4c71a8 | начальная доля аустенита |
| `_nNumCHT` | 0x4c7200 | число CHT-шагов |
| `_dAusFraCHT/_dPeaFraCHT/_dFerFraCHT` | 0x4c7204/0x4c7210/0x4c721c | доли на CHT-сетке |
| `_dTempCHT/_dTimeCHT` | 0x4c7228/0x4c7234 | T (K) и время (с) CHT-сетки |
| `_dAusFraISO/_dPeaFraISO/_dFerFraISO` | 0x4c7240/0x4c724c/0x4c7258 | доли ISO-выдержки |
| `_dTempISO/_dTimeISO` | 0x4c7264/0x4c7270 | T и время ISO-выдержки |
| `_dNewAusFraCHT/_dNewPeaFraCHT/_dNewFerFraCHT` | 0x4c727c/0x4c7288/0x4c7294 | копии CHT-кривых по скоростям нагрева |
| `_nCalType` | 0x4c72bc | 1 — TTA-сводка `temp/tta.out`, иначе — кривые `temp/reaust.out` (CHT + ISO) |
| `_InitMicroType` | 0x4c72c0 | 0 — normalized (набор N), 1 — quenched&tempered (набор Q) |
| `_dHeatRate` | 0x4c7300 | текущая скорость нагрева, K/s |
| `_dTst` | 0x4c7308 | конечная T нагрева и T изотермы, K |
| `_dStopTime` | 0x4c7310 | время изотермической выдержки (в asm читается как 32-bit int) |
| `_dGrainSize` | 0x4c7318 | исходный размер зерна (только заголовок вывода) |

### 1.1 double-литералы `.rdata` (все прочитаны из PE по VA)

| VA | Значение | Где/что [В] |
|---:|---:|---|
| 0x4c17d0 | 1.5e-5 | D0 диффузии C, м²/с |
| 0x4c17d8 | 136000.0 | Q диффузии C, Дж/моль |
| 0x4c17e0 | 0.01 | порог f_A в FATOA (и TTAStart) |
| 0x4c17e8 | 3e-7 | порог hom-интеграла N |
| 0x4c17f0 | 6e-8 | порог hom-интеграла Q |
| 0x4c17f8 | 0.95 | порог f_A для hom-интеграла / TTAHomogTemp |
| 0x4c1800 | −1.0 | начальное заполнение массивов времени |
| 0x4c1808 | 0.1 | гейт старта FATOA при `_bNoCm==0` |
| 0x4c1810 | 0.999 | порог завершения PTOA |
| 0x4c1818 | 298.15 | нижняя T CHT-сетки / начало отсчёта времени |
| 0x4c1820 | −8.3144 | знаменатель exp в D(T) |
| 0x4c1828 | 0.99 | TTAEndTemp |
| 0x4c1830 | 0.0003 | префактор hom-интеграла (под sqrt) |
| 0x4c1838 | −33026.640206867516 | exp(−A/T) в hom-интеграле |
| 0x4c1840 | 4.948e13 | префактор роста зерна |
| 0x4c1848 | −63900.0 | exp(−A/T) в росте зерна |
| 0x4c1850 | 0.25 | показатель pow роста зерна |
| 0x4c1858 | 1000.0 | множитель pow-члена зерна |
| 0x4c1860 | 6.0 | аддитивный член размера зерна |
| 0x4c1868 | 273.15 | K→°C при печати |
| 0x4c1870 | 3.0 | степень L0 в GetNG (`3.0−p`) |
| 0x4c1878 | 8.3144 | R в dGrowthCalc |

Порог 0.1 **не константа в коде, а загружается в local_134**: если `_bNoCm==0`,
local_134=0.1; иначе 0.0 (asm 0x42cee5…0x42cf04).  `D0`, `Q` копируются в
локальные стеки в прологе (0x42cb82…0x42cb91); `R` приходит из литерала
0x4c1878/0x4c1820.

## 2. Ответ на главный вопрос: что за аргументы `dGrowthCalc`

Сигнатура (Ghidra): `float10 __cdecl dGrowthCalc(double param_1, double param_2,
double param_3, double param_4)` → `(param_1·param_2·param_3) / 8.3144 /
param_4`.  Все четыре double лежат на стеке `[ESP]`, `[ESP+8]`, `[ESP+16]`,
`[ESP+24]` (cdecl x87), возврат — в ST0.

**В вызовах `reAust`** (PTOA: 0x42e533; FATOA: 0x42ec98, 0x42efc1, 0x4301e5,
0x4307b6, 0x430aa7 и др.) аргументы такие:

| param | Что реально передаёт вызывающий код | Как названо в задаче |
|---|---|---|
| 1 | `k` из reaconfig: `[N|Q]-[PTOA|FATOA]-k` (3.0e7 PTOA; 1.0e7 N-FATOA; 2.0e7 Q-FATOA) | `a` = k |
| 2 | `D(T) = 1.5e-5 · exp(−136000/(8.3144·T))`, м²/с (local_34; asm `FLD [EBP-0x30]`) | `b` = D, коэффициент диффузии углерода |
| 3 | `ΔG`, Дж/моль: `dLinInter(_dGTemp,_dGPA,T)` для PTOA; для FATOA `fac·dLinInter(_dGTemp,_dGFAA,T)` | `c` = движущая сила |
| 4 | `T`, K: `_dTempCHT[i]` или `_dTempISO[i]` | `d` = T |

Доказательство по asm первого вызова (0x42e4fd…0x42e538):
`[ESP+0x18] ← _dTempCHT[i]`; `[ESP+0x10] ← local_17c` (результат `dLinInter`,
0x42e45c); `[ESP+8] ← local_34` (D, 0x42e25a); `[ESP] ← [EBP−0xF0]` = `local_f4`
= N-PTOA-k (загружено из `extractValue` в 0x42d11b).  Для FATOA: `[ESP] ←
[EBP−0x110]` = local_114 = N-FATOA-k, `[ESP+0x10] ← local_1b4` = fac·ΔG_FAA.

`fac` для FATOA (0x42ec11…0x42ec52; повтор 0x42ef39…0x42ef7b):
`fac = 1 − _dAusFraCHT[i]` на первом активном шаге (или `1 −
_dAusFraCHT[i−1]` на последующих); **если эта доля ≥ 0.01, fac жёстко
приравнивается `1 − 0.01 = 0.99`**.  Иначе говоря, код считает движущую силу
почти полной (0.99·ΔG_FAA) уже при f_A≥1%; это особенность exe [Н], а не
опечатка переноса.

Для PTOA ΔG берётся без множителя (fac нет).

**Физический смысл [В].**  `D(T)` — аррениусовская диффузия углерода
(D0=1.5e-5 м²/с, Q=136 кДж/моль — типичные значения для C в γ-Fe, но здесь
они просто литералы exe).  `D·ΔG/(R·T)` — диффузионно-контролируемая скорость
роста (произведение подвижности на движущую силу); `k` — эмпирическая
константа скорости из `reaconfig.def` (в коде единицы не подписаны; при
размерности `v` м/с размерность `k` — 1/м).  Это НЕ скорость роста слоя в
чистом виде: `dGrowthCalc` сразу умножается на `k` и возводится в степень `p`.

Константа 8.3144 — литерал 0x4c1878; знак минус — только в экспоненте D:
`exp(136000 / (−8.3144·T))` = `exp(−136000/(R·T))` (asm 0x42e220…0x42e25a:
`FLD 136000; FLD −8.3144; FDIVP; FDIV T; exp; ·1.5e-5`).

## 3. Модель: `GetNG`, `GetX`, KJMA/Avrami

```
GetNG(Nv, g, L0, p) = Nv · g^p · L0^(3−p)        (0x43248c)
GetX(NG, x, p)      = 1 − exp(−NG · x^p)          (0x4324ce)
```

`GetNG` (псевдокод: `pow(param_2,param_4) * pow(param_3, 3.0−param_4) *
param_1`).  При `p=3` (все четыре набора reaconfig) показатель L0 равен нулю,
`L0^0=1`: **L0=2.5e-9 численно ни на что не влияет при p=3** (при p≠3 это
характерная длина нормировки Nv: Nv[м^-3]·g^p[м^p/с^p]·L0^(3−p)[м^(3−p)] =
с^-p).  `Nv` — эффективная плотность мест зарождения (м^-3), [В].
`p` — одновременно показатель Аврами в `1−exp(−NG·x^p)` и размерность роста в
`GetNG`; в reaconfig p=3 везде.

`GetX`: Ghidra теряет знак (`XOR` старшего слова param_1 со знаком), но asm
даёт `exp(pow(x,p)·(−NG))`, результат `1 − exp(−NG·x^p)`.  Это классическое
уравнение Колмогорова–Джонсона–Мела–Аврами (KJMA) для доли превращения от
эффективного времени `x`; никаких дополнительных геометрических множителей
(4π/3 и т.п.) в коде нет — они уже «внутри» эмпирического Nv/k [В].

`x` в exe — не физическое абсолютное время, а **эффективная координата
Аврами, пересчитываемая из текущей доли на каждом шаге**:
`x = (−ln(1−f)/NG)^(1/p)`.  Поэтому это не классическое аддитивное
суммирование времени; при изменении NG(T) история «перевзвешивается»
текущим NG [Н/В].

## 4. Алгоритм `reAust` целиком

### 4.1 Инициализация

* `local_24=1.5e-5`, `local_2c=136000.0` — загружены из 0x4c17d0/0x4c17d8;
  `local_1f4=1.0` (FLD1) — шаг CHT-сетки по T, K.
* `local_5c=0.01`, `local_64=0`, `local_6c=3e-7`, `local_74=6e-8`,
  `local_7c=0.95`, `local_38=1` (целочисленный шаг ISO, local_38 в EBP−0x34).
* `local_13c=0.999`; `local_134=0.1 if _bNoCm==0 else 0.0`.
* `readConfigFile("configs/reaconfig.def")`; при `_InitMicroType==0` читаются
  8 ключей `N-PTOA-*`, `N-FATOA-*`, при `==1` — `Q-*` (по 4 поля: `p`, `Nv`,
  `k`, `L0`; строки и адреса чтения — 0x42cf29…0x42dc2e).  Если ни 0, ни 1 —
  ни один набор не читается (поля остаются −1.0!).  Реальные значения
  `_InitMicroType` — 0/1 (readGUI).
* Три вектора под TTA-сводку (`TTAStartTemp`, `TTAEndTemp`, `TTAHomogTemp`,
  фактические имена — локальные `local_8c/9c/ac` в начале функции) и
  матрицы `_dNew*FraCHT` ([скорость][шаг]) создаются/резервируются.

### 4.2 CHT-сетка и внешний цикл по скоростям

Для каждой `j` из `_HeatingRate[0.._NosHeatingRates)`:
`_dHeatRate = _HeatingRate[j]`;

```
_nNumCHT = trunc((_dTst − 298.15)/1.0) + 1          # asm: FNSTCW/OR 0xC00/FISTP (усечение)
```

`_dTempCHT[i] = 298.15 + i·1.0`; `_dTimeCHT[i] = (T_i − 298.15)/_dHeatRate`.
`D_i = 1.5e-5·exp(−136000/(8.3144·T_i))` (local_34).

На начало каждой скорости: `p_not_started=1`, `f_not_started=1`,
`p_complete=0`, `f_complete=0`, `f_P=0`, `f_F=0`, `local_4c=0`; TTA-флаги
`d5,d6,d7=0`.  На каждом шаге i сначала:

```
_dAusFraCHT[i]=0; _dPeaFraCHT[i]=_dPeaFraTPs; _dFerFraCHT[i]=_dFerFraTPs
tmpA[i]=0; tmpC[i]=0
```

(tmpA/tmpC — локальные массивы-накопители вклада PTOA/FATOA в аустенит.)

* `T_i ≤ _TPs` (Ae1): `_dAusFraCHT[i]=_dIniAusFra`, `_dPeaFraCHT[i]=
  _dPeaFraTPs`, `_dFerFraCHT[i]=_dFerFraTPs`.
* `T_i ≥ _TMs`: `_dAusFraCHT[i]=1`, `_dPeaFraCHT[i]=_dFerFraCHT[i]=0`,
  `p_complete=f_complete=1`.
* иначе — межкритический интервал (ниже).

### 4.3 Стадия PTOA (pearlite → austenite)

Выполняется, пока `p_complete==0` (0x42e571…0x42e912 и 0x42e6a3…0x42e8ce):

```
ΔG_PA = dLinInter(_dGTemp, _dGPA, T_i)
g     = max(0, dGrowthCalc(k_PTOA, D_i, ΔG_PA, T_i))
NG    = GetNG(Nv_PTOA, g, L0_PTOA, p_PTOA)
dt    = _dTimeCHT[i] − _dTimeCHT[i−1] = 1/_dHeatRate
```

* **первый активный шаг** (`p_not_started=1`, как после инициализации):
  `f_P = GetX(NG, dt, p_PTOA)`; **проверки завершения здесь нет** [Н].
* **последующие шаги** (`p_not_started=0`):
  если `NG>0`: `x = (−ln(1−f_P)/NG)^(1/p)`; `f_old=GetX(NG,x,p)`;
  `f_new=GetX(NG,x+dt,p)`; `f_P += f_new − f_old`;
  если `f_P ≥ 0.999` → `p_complete=1`, `f_P=1.0`.
  При `NG≤0`: `x=0`, `f_new=f_old=0`, доля не меняется.
  В Python-переносе `f_P==1.0` обрабатывается как `x=+∞` (`ln 0=−∞` в exe;
  `GetX(...,∞)=1`), чтобы не было DomainError.
* после шага `p_not_started=0`;
  `_dPeaFraCHT[i]=(1−f_P)·_dPeaFraTPs`; `tmpA[i]=f_P·_dPeaFraTPs`.
* если `p_complete` уже был на входе шага: `_dPeaFraCHT[i]=0`;
  `tmpA[i]=_dPeaFraTPs`.
* Если `T_i ≥ _TMs`, вся ветка пропускается (аустенит уже 1).

### 4.4 Гейт и стадия FATOA (ferrite + austenite → austenite)

После PTOA-ветки:

* если `f_P < local_134` **или** `_bNoF != 0`: `_dAusFraCHT[i] = tmpA[i]`
  (феррит `_dFerFraCHT[i]` остаётся равным `_dFerFraTPs`), ветка FATOA
  пропущена.  `local_134=0.1` при `_bNoCm==0`; `0.0` при `_bNoCm==1`.
* иначе, если `f_complete==0`:
  ```
  ΔG_F = dLinInter(_dGTemp, _dGFAA, T_i)
  Aeq  = dLinInter(_dTA0, _dAusMFraEq0, T_i)
  ```
  **первый активный шаг** (`f_not_started=1`):
  ```
  _dAusFraCHT[i] = _dAusFraCHT[i−1] + _dIniAusFra
  fac = 1 − _dAusFraCHT[i];  if _dAusFraCHT[i] ≥ 0.01: fac = 0.99
  g   = max(0, dGrowthCalc(k_FATOA, D_i, fac·ΔG_F, T_i))
  NG  = GetNG(Nv_FATOA, g, L0_FATOA, p_FATOA)
  f_F = GetX(NG, dt, p_FATOA);  if f_F ≥ 0.999: f_F=1.0
  ```
  **последующие шаги** (`f_not_started=0`):
  ```
  fac = 1 − _dAusFraCHT[i−1];  if _dAusFraCHT[i−1] ≥ 0.01: fac = 0.99
  g, NG — как выше при T_i, D_i
  x  = (−ln(1−f_F)/NG)^(1/p) при NG>0, иначе 0
  f_F += GetX(NG,x+dt,p) − GetX(NG,x,p);  if f_F ≥ 0.999: f_F=1.0
  ```
  `f_not_started=0` (флаг f_complete в этой ветке **не выставляется** —
  см. §6).
  ```
  tmpC[i] = f_F · _dFerFraTPs
  _dAusFraCHT[i] = tmpA[i] + tmpC[i] + _dIniAusFra
  if _dAusFraCHT[i] > Aeq: _dAusFraCHT[i] = Aeq          # верхний предел равновесия
  _dFerFraCHT[i] = 1 − _dPeaFraCHT[i] − _dAusFraCHT[i]     # баланс, не FerTPs·(1−f_F)
  ```
  При `_InitMicroType==0/1` отдельного «Q-механизма» нет — только другие
  p/Nv/k/L0 из reaconfig и другой порог hom-интеграла.
* иначе (`f_complete==1`, практически только когда `T_i≥TMs`): копируются
  значения предыдущего шага.  При «нормальном» ходе превращения
  `f_complete` остаётся 0 до `T≥TMs` — в промежуточной области exe
  продолжает считать FATOA на каждом шаге с f_F→1 (см. §6).

### 4.5 TTA-режим (`_nCalType==1`)

После CHT-цикла по всем скоростям (матрицы `_dNew*FraCHT[j][i]` заполнены)
пишется `temp/tta.out` с заголовком
`Label = Heating rate (K/s) ^ TTAStartTemp ^ TTAEndTemp ^ TTAHomogTemp`.
Для каждой скорости [Н]:

* `TTAStartTemp` — первая T, где `_dAusFraCHT[i] > 0.01` (строго), флаг `d5`;
* `TTAEndTemp` — первая T, где `_dAusFraCHT[i] > 0.99` (строго), флаг `d6`;
* `TTAHomogTemp` — первая T, где `_dAusFraCHT[i] > 0.95` **и** накопленный
  `Σ sqrt(0.0003·Δt·exp(−33026.640206867516/T_i)) > 3e-7` (N) или `6e-8` (Q),
  флаг `d7`; `Δt=1/_dHeatRate`.

Важно: при `T_i ≥ _TMs` exe принудительно ставит `_dAusFraCHT[i]=1`, поэтому
`TTAEndTemp` часто равен первой сеточной T ≥ `_TMs` (в примере 1100.15 K) для
любой скорости — это [Н], а не ошибка переноса.

### 4.6 Режим кривых (`_nCalType != 1`): CHT + изотермическая выдержка

После CHT-цикла `_dAusFraCHT` и др. содержат последнюю скорость нагрева.
В `_nCalType != 1` выполняется ISO-ветка:

* `N_iso = trunc(_dStopTime / 1)` (asm: 32-bit `IDIV` на local_38=1);
  массивы `_dAusFraISO` и др. длины `N_iso+1` (индекс 0…N_iso);
* **начало ISO — из последнего шага CHT**: `_dAusFraISO[0]=_dAusFraCHT[last]`,
  `_dPeaFraISO[0]=_dPeaFraCHT[last]`, `_dFerFraISO[0]=_dFerFraCHT[last]`,
  `_dTempISO[0]=_dTst`, `_dTimeISO[0]=_dTimeCHT[last]`; локальные f_P,f_F,
  флаги и tmpA/tmpC продолжаются с последнего CHT-шага;
* `_dTempISO[i]=_dTst`; `_dTimeISO[i] = _dTimeISO[0] + i·local_38`
  (то есть `t_heat_end + i` с; asm 0x42ffb5…0x42ffe7 суммирует с
  `_dTimeISO[0]`, а не с предыдущим элементом); `dt=1 с`;
* для i=1…N_iso повторяются те же ветви: если `_dTst ≥ _TMs` —
  принудительно aus=1, pea=fer=0, p_complete=f_complete=1; иначе — те же
  PTOA/FATOA-шаги при T=`_dTst` с `dt=1 с` и сквозными f_P/f_F/флагами;

`temp/reaust.out`: `Material type = …`, `Alloy composition (wtNOT%) = …`,
`Heating rate (1/s) = …`, `Grain size (m) = …` (исходный `_dGrainSize`),
`Number of heating steps`, `Number of iso time steps`,
`Label = Temp(K)^time(s)^Pearlite^Ferrite^Austenite^Homogenised^Grain size`;
печатаются CHT-таблица (последняя скорость) и ISO-таблица.

### 4.7 Homogenised и Grain size — второй проход вывода

Это отдельный проход по уже готовым массивам; на кинетику долей он не влияет.
**[Н]**:

```
hom = 0; hom_flag = False; grain = 0; t_start = 0; full_seen = False
для каждого шага CHT (dT=1/_dHeatRate):
  if aus[i] > 0.95:
      hom += sqrt(0.0003 · dT · exp(−33026.640206867516 / T_i))
      if hom > (3e-7 при N, 6e-8 при Q): hom_flag = True
  if aus[i] >= 0.999:
      if not full_seen:
          grain = 6 + 1000·(4.948e13·dT·exp(−63900/T_i))^0.25
          t_start = t_i; full_seen = True
      else:
          grain = 6 + 1000·(4.948e13·(t_i−t_start)·exp(−63900/T_i))^0.25
  печать: aus, hom_flag, grain
```

Для ISO второй проход продолжает переменные CHT (`hom`, `hom_flag`,
`grain`, `t_start`, `full_seen` не сбрасываются):

```
для i=1…N_iso:
  if ausISO[i] > 0.95:
      measure = hom_CHT + sqrt(0.0003 · (1·i) · exp(−33026.640206867516/T_iso))
      if measure > limit: hom_flag=True          # hom_CHT не увеличивается!
  if ausISO[i] >= 0.999:
      если first time: t_start=t_i; grain=6.0    # ветка перезаписывает grain
      иначе: grain = 6+1000·(4.948e13·(t_i−t_start)·exp(−63900/T_iso))^0.25
      full_seen=True
```

То есть:
* hom-интеграл в ISO **не накапливается по ISO-шагам**: к `hom_CHT`
  прибавляется одно слагаемое с `i` (абсолютное i-е время шага), затем
  `measure` сравнивается с порогом; `hom_CHT` остаётся итогом CHT;
* при первом достижении `f_A≥0.999` уже в ISO печатаемый `grain` (local_64)
  становится ровно `6.0` (в exe сначала считается local_6a4 по
  `t_i−t_start`, затем перезаписывается вторым блоком с `dt=0`);
* если `f_A≥0.999` уже в конце CHT (обычный случай `_dTst≥TMs`), ISO
  продолжает рост зерна от `t_start` CHT с `dt=timeISO[i]−t_start`;
* единицы гранулы в коде не подписаны; `Grain size (m)` в заголовке — это
  входной `_dGrainSize`, а не результат этой формулы.  Порог 0.95 и
  hom-интеграл — не «гомогенизация» в строгом металловедческом смысле, а
  именно то, что написано в коде.

Эквивалентные формулы вынесены в `app/thermogar_jmatpro_reaus.py`
(`homogenisation_increment`, `grain_size_from_exposure`,
`_output_measures_cht`, `_output_measures_iso`).

## 5. Равновесные входы: что даёт `createIN`, а что нет

`reAust` **не читает TDB** и не считает равновесие.  Все `_dGPA`, `_dGFAA`,
`_dGTemp`, `_dTA0`, `_dAusMFraEq0`, `_TPs`, `_TMs`, `_dPeaFraTPs`,
`_dFerFraTPs`, `_dIniAusFra`, `_bNoCm`, `_bNoF` — глобалы, заполненные
`createIN` (0x426f9e) до вызова `reAust`:

* `createIN` вызывает `getSummaryOut`, `getOnePhaseInfo`, `findPhaseBoundary`,
  `findFractionCurve`, `findFunctionCurve`, `iniOnePhaseInfo` — функции
  статически слинкованной термодинамической библиотеки JMatPro (её исходников
  в разборе нет).  TDB-таблицы `databases/jmatpro/*.tdb` — уже результат
  волны 27-А; `reaus.exe` их не открывает.
* `__TFs = findPhaseBoundary("FERRITE")`, `__Tcm =
  findPhaseBoundary("CEMENTITE")`; `__TPs = min(__Tcm,__TFs)` — печать
  «Ae1 temperature is»; «A3 temperature is» = max.  Позже
  `findPhaseBoundary("FERRITE")` на 25-градусной сетке даёт
  «Massive transformation temperature is» → `__TMs`.
* `__dFerFraTPs`, `__dPeaFraTPs` — равновесные доли при Ae1; нормируются:
  `_dFerFraTPs = fer/(fer+pea)`, `_dPeaFraTPs = 1 − _dFerFraTPs`.
  Если `__Tcm<0` (`_bNoCm=1`): `_dPeaFraTPs=0`, `_dIniAusFra=1−_dFerFraTPs`.
  Если `__TFs<__Tcm`: `_dFerFraTPs=0`, `_bNoF=1` (только перлит).
* `_dGPA/_dGFAA/_dGTemp` — выход `getSummaryOut` + `findFunctionCurve`
  (драйв. силы); `_dTA0/_dAusMFraEq0` — `findFractionCurve("AUSTENITE")` на
  2000 точек.  Количество точек `_dG*` = round((Tmax−Tmin)/step)+1 из
  createIN; T-сетка спадающая/возрастающая — не документировано, `dLinInter`
  работает с обоими порядками.

**Для автономного вызова** в `ReaustenitisationInputs` эти величины задаются
явно.  Опциональный `equilibrium_phase_fractions_pycalphad()` (pycalphad +
TDB JMatPro `databases/jmatpro/Fe.tdb` или другой) даёт только равновесные
мольные доли фаз и может помочь с `Aeq(T)`/границами; **драйв. силы
`_dGPA/_dGFAA` он не вычисляет и не заменяет createIN**.  В тестах и
примерах равновесные входы — синтетический тестовый набор, не выгрузка
JMatPro (явно указано в `examples.json` и docstring).

## 6. Особенности/ловушки exe (учитываются в модуле)

1. **L0 сокращается**: p=3 во всех наборах → L0^(3−p)=1.  Значение 2.5e-9
   сохранено в конфиге/модуле, но на числа не влияет.  Для p≠3 формула
   использует L0^(3−p).
2. **Гейт 0.1 только для N-перлитной структуры**: `local_134=0.1` при
   `_bNoCm==0`, 0.0 при `_bNoCm==1`.  До достижения f_P≥0.1 (или всегда при
   b_no_cm) `_dAusFraCHT[i]=tmpA[i]`; `_dFerFraCHT[i]` остаётся
   `_dFerFraTPs`.  Баланс `Pea+Fer+Aus` сохраняется, потому что
   `_dPeaFraCHT=(1−f_P)·PeaTPs`, а austenite = f_P·PeaTPs.
3. **Aeq-потолок применяется только в FATOA-ветке**.  До гейта 0.1 доля
   `tmpA` может превысить `Aeq(T)`; на шаге включения FATOA cap применяется.
   Отсюда возможен маленький **немонотонный** шаг CHT (при dG_PA=(50,500),
   dG_FAA=(20,200), 1 K/s: f(1001.15)=0.0225808 → f(1002.15)=0.0172, т.к.
   Aeq(1002.15)=0.0172).  Это воспроизведённое поведение exe, не ошибка
   переноса; в тесте `test_exe_gate_artifact_before_ferrite_stage_is_reproduced`.
   Канонический пример подобран без этого артефакта — на нём f_A
   неубывающая на всех трёх скоростях.
4. **`f_complete` не выставляется в FATOA**: байт [EBP−0x15c] в asm
   пишется только в инициализации (0) и в ветке `T≥TMs` (1); в отличие от
   `p_complete` (0x42e800), в FATOA его записи нет.  Ghidra-псевдокод
   содержит `local_160=1` в ветке с clamp, но в asm этого нет; модуль
   следует asm (f_not_started/первые шаги, затем f_F→1 и повторный расчёт с
   насыщением; ветка «f_complete==1» практически только T≥TMs).
5. **Первый шаг PTOA не проверяет завершение**: `p_complete` ставится только
   в последующих шагах.  Если один шаг даёт f_P≥0.999 (в т.ч. ровно 1.0),
   следующий шаг входит в `x=(−ln(1−f)/NG)^(1/p)`: в C `ln(0)=−∞` →
   `x=+∞` → `GetX=1` → clamp p_complete=1.  В Python это handled явно
   (`effective_time_from_fraction(f≥1)=+∞`).  f_P не может превысить 1
   (GetX=1−exp(−...)≤1).
6. **FATOA `fac`=0.99 при f_A≥0.01** (см. §2), а не (1−f_A).
7. **T≥TMs принудительно**: в CHT (и ISO при Tst≥TMs) aus=1, pea=fer=0
   независимо от кинетики; это причина `TTAEndTemp≈TMs+0.15` для всех
   скоростей в примере.
8. **CHT-сетка усекает хвост**: `_nNumCHT=trunc((Tst−298.15)/1)+1`.  При
   `Tst=1150.0` последняя точка 1149.15 K, а не 1150.15.
9. **ISO**: `dt=1 с`; время `t_ISO[i]=t_heat_end+i` (не сумма приращений);
   продолжение состояния идёт с последней скорости нагрева (`_HeatingRate[-1]`);
   в `reaust.out` в режиме кривых печатается CHT-таблица только последней
   скорости (остальные сохранены в `_dNew*` и используются в TTA-режиме).
10. **Homogenised/размер зерна**: формулы и их особенности — §4.7
    (ISO-hom не накапливается; первый full в ISO даёт grain=6; рост зерна
    в CHT стартует с `dT=1/rate`, затем `t_i−t_start`).
11. **Единицы и физический смысл k, Grain size, «гомогенизации»** в exe не
    подписаны — см. §7.

## 7. Что осталось неизвестным / [В]

* **Точная природа `_dGPA`/`_dGFAA`**: имена и использование в dGrowthCalc
  восстановлены; но как `createIN`/закрытая термодинамическая библиотека
  JMatPro считает эти движущие силы (разность G фаз, химические потенциалы,
  нормировка) — [?].  В `reaus.exe` формул для них нет.
* **Единицы `k`** (1/м? мобильность?): в коде только числа reaconfig;
  `dGrowthCalc` формально даёт скорость, если k имеет 1/м; [В]/[?].
* **L0** при p=3 неактивно; для p≠3 физический смысл характерной длины [В].
* **Смысл констант роста зерна** (4.948e13, 63900, 0.25, 6, 1000) и единицы
  печатаемого «Grain size» — [?]; воспроизведены как в коде.
* **«Homogenised»** — флаг по f_A>0.95 и порогу sqrt-интеграла, не
  металловедческая гомогенизация; [?] почему выбран именно такой критерий.
* **Численная сверка с работающим JMatPro** не выполнялась: exe не
  запускался (hp-лицензия, правило проекта).  Все проверки — статический
  разбор + расчёт перенесённой модели; контрольные числа — расчёт ThermoGar
  по этим формулам.
* **Точный разбор `readGUI`/`createIN`** вне нужного для reAust: layout
  GUI.in и внутренние thermo-функции не восстанавливались полностью;
  адреса/роли входов установлены по обращениям reAust к глобалам [Н].
* **Геометрический множитель KJMA** в Nv не выделен: в коде его нет,
  Nv — уже эффективный параметр [В].
