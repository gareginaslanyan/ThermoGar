# Восстановление `hslattt.exe` (волна 27-Г)

Дата: 17.12.2026. Инструмент: REA 6.9.0 (Ghidra 12.2, PE32 x86, read-only
ephemeral) + Unicorn для проверки x87-формул. Бинарь не запускался (в
`_main` есть `hp(argv[1])`-проверка, как у `creep.exe`; обход не делался).
Исходный файл: `D:\JMatPro7\hslattt.exe`, 1 427 083 байта, sha256
`295c111c72ef09c03efa5de2516d03290db350ed5dcf96b6607b608f93f85625`.

Символы COFF сохранены (MinGW GCC 3.4.5): `calculateTTT`, `calculateCCT`,
`calculateDiffusionF/P/B`, `calculateErrFunc`, `calculateEta`,
`calculateRate`, `IntegralCalc`, `IntegralCalcF`, `timeCalc`,
`calculateMs` (3 перегрузки), `calculateBs` (2 перегрузки), `dLinInter`.

`hslattt.exe` НЕ читает `configs/tttconfig.def`, `tcconfig.def` или
`diffusion.def`: его вход — `temp/hslattt.in`, выход — `temp/ttt.out`,
`temp/cct.out`. `configs/tttconfig.def` читает другой модуль, `tct.exe`
(1 656 472 байта, sha256 `167c9f2c…a73b`): это KWN/JMA-осаждение, не
Киркалди. Поэтому стальная модель восстановлена из `hslattt.exe`, а
осаждение — только данные `tttconfig/ttpconfig` (см. отчёт).

## Адреса

| Функция | Адрес |
|---|---|
| `_main` | `0x401396` |
| `calculateTTT` | `0x402ac4` |
| `calculateCCT` | `0x404718` |
| `IntegralCalc` | `0x40739c` |
| `IntegralCalcF` | `0x407456` |
| `calculateDiffusionF` | `0x407512` |
| `calculateDiffusionP` | `0x40770e` |
| `calculateDiffusionB` | `0x407820` |
| `timeCalc` | `0x407846` |
| `calculateErrFunc` | `0x4078a8` |
| `calculateEta` | `0x4078f4` |
| `calculateRate` | `0x407982` |
| `calculateMs(std::string)` | `0x40903e` |
| `calculateMs(int,std::string*)` | `0x4099d4` |
| `calculateMs(std::string,double)` | `0x409b40` |
| `calculateBs` overloads | `0x40a4ca`, `0x40acec` |
| `dLinInter` | `0x40df9e` |

Текст псевдокода Ghidra для всех этих функций — в
`results/wave27_g/evidence/ghidra/`. Это не исходный код, а
декомпилированный текст; числа ниже — транскрипт инструкций и проверены
эмуляцией x87 там, где декомпилятор терял операнды.

## Вход `temp/hslattt.in`

Порядок полей (по `_main`, чтение `getline('=')` + `operator>>`):

1. `verbosity` (int)
2. `Grain` (double) — параметр `__Grain`, в `timeCalc` входит как `2^((Grain-1)*0.5)`
3. `mode` (string: `"0"` или `"a-b"`, например `"0.1-99.9"`)
4. `percentage` (double; для mode `"0"` делится на 100)
5. `displayFerrite` (int)
6. `displayPearlite` (int)
7. `displayBainite` (int)
8. `maxTime` (double)
9. `startTemp` (double, K)
10. `MF_Ferrite` (double)
11. `compostring` (string, `C_0.42_MN_0.68_...`; `_main` читает B, C, Co, Cr, Cu, Mn, Mo, N, Ni, Si, V, W, Al, Nb, O, Ta, Ti)
12. `TFs` (double, K) — старт феррита / Ae3-подобная граница
13. `TPs` (double, K) — старт перлита / Ae1-подобная граница
14. `npointsJominy` (int)
15. `nFlagCutOff` (int)
16. `dTempInterval` (double)
17. `dStopTemp` (double, K)
18. `nStepNumber = int(ROUND((floor(startTemp)-floor(dStopTemp))/dTempInterval))+1`
    пар: `dTempIn` (double), `VeqF` (double, проценты → делится на 100)

Если `TFs < TPs`, `_main` печатает «Cementite forms above ferrite…» и
ставит `displayFerrite=0`. `TBs` и `TMs` вычисляются в `_main` до расчёта.

## Композиционные параметры (_main)

Все — массовые проценты; Fe не входит.

```
qf = 3.0 - (W*1.62 + Cr*0.5 + Mo*0.5 + Si)*0.05
qp = 3.0 - (W*1.62 + Cr*0.5 + Mo*0.5 + Si)*0.05
sum_elements = 2*V + 2*W + 0.3*Si + 1.4*Mo + 0.75*Mn + 0.6*Cr + C
CrMo = Cr*15.0*Mo
ComF = Cr*600*Ni*C + Mn*10 + Ni*6 + Cr*W*150 + C*150 + Cr*Mo*150
ComP = (2*Mo + 2*W + Mn + CrMo + min(Ni*25*Mo, 40.0))*5.42 + 1.79
ComB = 1e-4 * (10.1*C + 2.34 + 3.8*Cr + 19.0*Mo)
compo_factor = W*0.2 + Mo*0.2 + Mn*0.25 + Ni*0.25 + 2.0 + Cr*0.25
beta = 0.25
```

Важные детали:

* `V` и `W` в `sum_elements` входят **дважды**. В `_main` (0x4023cc)
  `fld V; fadd W; fadd st(0)` — удвоение `st(0)` — не ошибка транскрипта.
* `ComB` в декомпиляторе Ghidra выглядел как `pow(10,-4)*(-4.0)` (отрицательное
  число). Это артефакт: x87-стек сохраняет `Mo` от предыдущего `ComP`
  (`fxch st(1)` в 0x40271d). Настоящая формула положительна:
  `ComB = 1e-4*(10.1*C+2.34+3.8*Cr+19*Mo)`. Для 5140 это 0.0010116, что
  даёт положительные времена бейнита. Проверено трассировкой стека и
  порядком инструкций 0x4026fd–0x402761.
* `beta = 0.25` — double по адресу 0x44e000 (литерал 0.25f в 0x44f1fc).

## Диффузия

`D_F`, `D_P`, `D_B` — НЕ `diffusion.def` и не `kawin`; это замкнутые
эмпирические формулы `hslattt.exe`. `R = 8.3144` (литерал .rdata
0x44f398), T в K.

### D_F — calculateDiffusionF(0x407512)

```
x1 = 5.0*Cr*Ni*C/2.5;             p1 = 10**(1 - x1**5); extra = (1-p1/10)*4000
x2 = Cr*(0.5 + 0.3*Mo)/2.5;       p2 = 10**(1 - x2**5); extra += (1-p2/10)*5000
x3 = (0.175*Cr + Mo + W)*0.5/2.5; p3 = 10**(1 - x3**5); extra += (1-p3/10)*7500
x4 = 5.0*Mn*Mo/2.5;               p4 = 10**(1 - x4**5); extra = (1-p4/10)*7000 + extra
p5 = 10**(1 - (sum_elements/2.5)**5)
D_F = exp((( -23500 - extra) - (1-p5/10)*7500)*4.1868 / (8.3144*T)) / dBoronEffectF
```

### D_P — calculateDiffusionP(0x40770e)

```
Cr_eff = min(Cr, 1.0)
Ni_eff = min((0.5*Ni)**3, 4.0)
CrNiC = Ni_eff*0.01*Cr_eff*C
D_P = 1 / ( exp(154911.6/(R*T))*((2*Mo+Cr+W)*0.015 + CrNiC)
           + exp(115137.0/(R*T)) ) / dBoronEffectP
```

### D_B — calculateDiffusionB(0x407820)

```
D_B = exp(-115137.0/(R*T)) / dBoronEffectB
```

### Бор (в _main)

`dBoronLimit = 0.0005`. По умолчанию все три фактора 1. При `B>0`:
`P=5, B=10`; если `B<0.0005`: `P=1+4*B/0.0005`, `B=1+9*B/0.0005`.
`dBoronEffectF = dBoronEffectB`.

Проверка: для 5140 при 1000 K эмулятор x87 и Python-модуль дают
`D_F=3.636572861642964e-6`, `D_P=3.6288443943135977e-7`,
`D_B=9.681271215945099e-7` м²/с (совпадение по rel 1e-15).

## Интегралы и timeCalc

`IntegralCalc(p,q)` (0x40739c), 100000 шагов:
```
step=p/100000; sum_{i=1..100000} step * exp(q*x_i**2)
       / ( x_i**(2*(1-x_i)/3) * (1-x_i)**(2*x_i/3) ), x_i=i*step
```
`IntegralCalcF(start,width,q)` (0x407456), 10000 шагов, x_i=start+i*width/10000.
Обе — правые прямоугольники.

`timeCalc(a,b,c,d,e,f,g)` (0x407846):
```
t = a*b / (c*d * e**f * 2**((g-1)*0.5))
```
Вызовы в `calculateTTT` (и в первом цикле `calculateCCT`):
```
tau_F = timeCalc(I_F, ComF, beta, D_F(T), TFs-T, qf, Grain)
tau_P = timeCalc(I_P, ComP, beta, D_P(T), TPs-T, qp, Grain)
tau_B = timeCalc(I_B, ComB, beta, D_B(T), TBs-T, 2.0, Grain)
```

## TTT (`calculateTTT` 0x402ac4)

* Сетка температур: `low=max(dStopTemp,TMs)`;
  `nT=int(ROUND(startTemp-low))/10`;
  `T_i=ROUND(low-273.15)+i*10+273.15`, i=0..nT-1 (шаг 10 K).
* Доли x: mode `"0"` → одна `percentage/100`; иначе две
  `x0=a/100`, `x1=b/100` (`_limit=1`).
* Для феррита при `nFlagCutOff=1`: `I_F=IntegralCalcF(MF_Ferrite,
  x/VeqF(T),0)`, где `VeqF(T)` — линейная интерполяция `dLinInter` по
  таблице входа (`VeqF` в долях), отрицательное → 0; если `x>VeqF(T)`
  или `T>=TFs` → HOLE. При `nFlagCutOff=0`: `I_F=IntegralCalcF(MF_Ferrite,x,0)`.
* `I_P=IntegralCalc(x,0)`; `I_B=IntegralCalc(x,compo_factor)` — до цикла по T.
* `T>=TPs` или `TPs<=0` → P HOLE; `T>=TBs` или `TBs<=0` → B HOLE.
* Массивы времени: `[frac_index][T_index]`; HOLE = `-1.0`.
* Отсечение (`nFlagCutOff==1`) для каждого T:
  если `T<=TBs`, `displayBainite==1`, `TPs>0`:
  * `B<F` → `F=-1`
  * `B<P` → `P=-1`
  * если `B[frac0] > P[frac1]` и `P[frac1]>0` и есть вторая доля → `B[frac0]=-1`
    (так в ассемблере: индекс `nT+I`, т.е. frac=1)
* Затем для всех фаз/долей: `tau>maxTime` → `-1`.
* Выход `temp/ttt.out` — ASCII-массив с колонками Ferrite/Pearlite/Bainite
  для выбранных долей; в `TttResult` — те же массивы.

## Ms

`calculateMs(std::string)` (0x40903e) разбирает `compostring`, затем:
```
A = 1.5*N**2 + 0.6*N + C
B = 0.5*W + Mo + Cr + Si
g = 10**((0.5*Co + Ni + B)/-15.0)
P = 5*A + B*1.25*(1-g)**3 + 0.5*Co + Ni
Ms_C = 540 - 24.8*P + 1.095*P**2 - 0.032*P**3
       - 18*B + 1.42*B**2 - 267*A
       - 42*Mn + 2.25*Mn - 0.1*Mn**3 + 22*Co - 7.5*Mo - 10*Cu
```
Al входит с коэффициентом 0.0. `TMs = max(0, Ms_C + 273.15)` K.
`calculateMs(std::string,double)` подставляет переданный C вместо
углерода из строки; `calculateMs(int,std::string*)` — пакетный вызов по
массиву строк. M50/M90 в `hslattt.exe` как отдельные функции не найдены
(перегрузки с double — не M50/M90; их назначение в UI не проверялось).

## Bs

В `_main` (не в `calculateBs*`, которые, судя по всему, мёртвый код):
```
CrNiMo = min(Cr*22*Ni*Mo, 40.0)
TBs = max(0, 693 - 150*C - 35*Mn - 75*Si + 18*Si**2 - 15*Ni
            - 22*Cr*Ni*C - CrNiMo - 9*Mo - 15*W - 18.6*Cr + 273.15)
```

## CCT (`calculateCCT` 0x404718)

1. Сетка `T_j = startTemp - 1.0 - j`, j=0..`ROUND(startTemp-max(dStopTemp,TMs))-1`
   (шаг 1 K). Время до превращения для каждой доли пересчитывается по
   тем же `timeCalc`/интегралам; HOLE первого цикла = `1e30`
   (`0x44f318`). Дополнительные условия CCT:
   `T<TFs-1.0`, `TMs<=T`, `TFs>0` для феррита; `T<TPs-1.0` для перлита;
   `T<TBs-1.0` для бейнита.
   Феррит считается **только для доли 0** (`i==0`); перлит/бейнит — для всех.
2. 55 табличных параметров охлаждения (`0x44e010`, 55 double):
   `0.1,0.2,...,1.0,1.5,2.0,3,...,10,15,...,100,150,...,1000,1250,...,1e6`.
   Для каждого k:
   ```
   err = calculateErrFunc(973.15, startTemp)
       = 0.4406*((973.15-297)/(startTemp-297))**3.725
         + 0.886*((973.15-297)/(startTemp-297))
   eta = calculateEta(table[k], startTemp)
       a = (18.9*x+23.23)/1000 if x>=0.572 else (55.31*x+3.226)/1000
       b = (14.99*x+23.23)/1000 if x>=0.826 else (39.87*x+3.226)/1000
       eta = (startTemp-1116.0)*(a-b)/83.3 + b
   rate = calculateRate(startTemp,eta,err,x)
        = exp(-err**2)*err**3 * ((startTemp-297.0)*2.257*eta) / x**2   [K/s]
   ```
   `err` и `eta`/`rate` — проверены эмулятором: `err(1100)=0.9782530460100434`,
   `eta(0.1,1100)=0.006916433373349339`, `rate=450.68408284648217` K/s.
3. Правило аддитивности (для каждой доли i и каждого k):
   ```
   acc += 1/(rate * tau_phase[i][j])    (T_j сверху вниз)
   при первом acc>=1:
       T = (acc-1)/(1/(rate*tau)) + T_j
       time = (startTemp - T)/rate
   ```
   Феррит — только i=0; перлит/бейнит — все доли. Внутренние счётчики
   `local_27c/28c/29c` увеличиваются, если time<=maxTime; они влияют на
   печать/итоговые колонки, но `CctResult` хранит все пересечения.
4. Выход `temp/cct.out` — ASCII с колонками `GENERAL` для 55 кривых.

## Расхождения с PDF/сводкой и неизвестное

* PDF TTT_CCT_Steels.pdf даёт только старые eq.5–9 (`D_F=exp(-23500/RT)`,
  `D_P` с Mo, `q`≈3). В `hslattt.exe` `D_F/P/B` — другие эмпирические
  формулы с сильной композиционной зависимостью; `qf/qp` зависят от
  W/Cr/Mo/Si. Для 5140 `qf=qp=2.96875`, `ComF=69.8`, `ComP=5.4756`,
  `ComB=0.0010116`, `compo_factor=2.4025`.
* `tcconfig.def` (`n-param-value=1.0`, `excess-param-value=22.5`) в
  `hslattt.exe` не читается (нет строки `tcconfig`; поиск по PE и
  символам). Восстановленные `qf/qp` не равны 1.0/22.5, так что
  предположение «n-param-value=q, excess-param-value=избыточный член»
  не подтверждается для этой модели. Числа сохранены дословно.
* `Grain` в `hslattt.exe` входит как `2^((Grain-1)/2)`, а не `2^(N/8)`
  из PDF. JMatPro-фронтенд, вероятно, передаёт уже преобразованное
  значение; соответствие ASTM N не установлено.
* `diffusion.def`/`configs/jmatpro_creep/diffusion.json` в сталиевой
  модели не используются: `hslattt.exe` не читает `diffusion.def`.
  Аррениусовские D0/Q из 27-В относятся к ползучести и (потенциально)
  к KWN-осаждению, не к Киркалди F/P/B.
* Термодинамика: `hslattt.exe` не вычисляет движущую силу. TFs, TPs,
  VeqF(T), MF_Ferrite — входы. Наш `thermo_inputs_pycalphad` — адаптер
  на `databases/jmatpro/Fe.tdb` (FCC_A1+BCC_A2+CEMENTITE, pdens=200,
  шаг 25 K) с порогами 1%; это не формулы JMatPro и может давать
  смещённые TFs/TPs относительно JMatPro.
* TTP M(C,N): конфиги `ttpconfig.def`/`tttconfig.def` прочитаны и
  сохранены (n,Nv,theta,k,alpha,L0,DG,IFE, DG flag). Численная
  `TTP`-модель из `ttpcn.exe`/`tct.exe` не восстановлена: знание
  `n=2.25` (не совпадает с n=3 site-saturation JMA) и набора
  коэффициентов недостаточно, чтобы честно связать `k,alpha,L0,theta,IFE`
  с `Nr,Gr`. Модуль даёт только опубликованное ядро
  `kwn_time_to_fraction` (Ni-superalloys-2008 eq.6) и явно требует
  `Gr` извне; подстановка неизвестных коэффициентов не делалась.
* `calculateBs` (0x40a4ca/0x40acec) не вызывается из `_main` и
  `calculateTTT/CCT`; используется формула TBs из `_main`.
* M50/M90 и мартенситная доля по энтропии из PDF не реализованы; в
  `hslattt.exe` найдены только три перегрузки `calculateMs`.
