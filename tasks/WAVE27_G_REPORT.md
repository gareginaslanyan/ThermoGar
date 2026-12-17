# Волна 27-Г — TTT/CCT JMatPro 7 по модели Киркалди (`hslattt.exe`)

Дата: 17.12.2026. Worktree `D:\Pets\ThermoGar-w27g`, ветка
`wave27-ttt`, база `main` = `1f18da7`. В `main` не сливалось; основной
каталог не менялся. Python: `D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe`,
`-B -X utf8`, `PYTHONHASHSEED=0`.

## 1. Коротко

* Модель стальных TTT/CCT восстановлена статически из **`hslattt.exe`**
  (1 427 083 байта, sha256
  `295c111c72ef09c03efa5de2516d03290db350ed5dcf96b6607b608f93f85625`;
  PE32 x86 MinGW, символы сохранены; REA 6.9.0 + Ghidra 12.2, бинарь не
  запускался — в `_main` есть `hp(argv[1])`-проверка, обход не делался).
* Реализован `app/thermogar_jmatpro_ttt.py`: `calculateDiffusionF/P/B`,
  `IntegralCalc/F`, `timeCalc`, **`calculateTTT`** (феррит/перлит/бейнит
  по долям x, отсечение конкурирующих фаз, maxTime), **`calculateCCT`**
  (сетка 1 K, `calculateErrFunc`/`calculateEta`/`calculateRate`, правило
  аддитивности Шейля для 55 табличных параметров охлаждения), **Ms**
  (`calculateMs(std::string)`), **Bs** (формула из `_main`).
* `configs/jmatpro_ttt/`: `tttconfig.json` (843 записи, 10 сплавов, 86
  моделей), `ttpconfig.json` (18 записей, 2 модели M(C,N)), `tcconfig.json`
  (2 записи дословно), `steel_model.json` (транскрипт констант
  `hslattt.exe` с адресами) и `_manifest.json`; атрибуция JMatPro 7 /
  Sente Software Ltd. в каждом JSON.
* `hslattt.exe` НЕ использует `diffusion.def`, `tttconfig.def`,
  `tcconfig.def`: его вход — `temp/hslattt.in` (TFs, TPs, VeqF(T),
  MF_Ferrite, состав, Grain); TFs/TPs/VeqF приходят от термодинамики
  JMatPro. Для автономного расчёта добавлен **pycalphad-адаптер**
  (ленивый импорт) на `databases/jmatpro/Fe.tdb`; для 5140 получены
  `TFs=1023.15 K`, `TPs=998.15 K`, `VeqF(T)` — это эвристика ThermoGar,
  не выгрузка JMatPro.
* Тесты `tools/test_jmatpro_ttt.py`: **29 passed in 7.02s**.
  `tools/test_version_consistency.py`: **127 passed in 0.66s**
  (нагрузка 104 → 110: + `app/thermogar_jmatpro_ttt.py` и 5 JSON
  `configs/jmatpro_ttt/`; счётчик поднят осознанно, комментарий обновлён).
* Байты существующих `databases/` не менялись (`git diff --stat main --
  databases/` пуст). Тексты экрана, версия, установщик, UI, лицензии не
  трогались. Ничего не удалялось; временный лог первого прогона pytest
  перенесён в `_to_delete/wave27_g/` с sha256.
* Коммит с кодом, конфигами, тестами и `results/wave27_g/` — **`f584d1b`**;
  этот отчёт и строка реестра — последний docs-коммит ветки.

## 2. Источники, разрешение, атрибуция

Основание — разрешение владельца на использование данных JMatPro 7 с
атрибуцией в руководстве пользователя (`JMatPro Reverse`,
`PERENOS_FUNKCIONALA.md` §3; уже применено в 27-Б/27-В). В каждом JSON и
манифесте поле `attribution`:
«JMatPro 7, Sente Software Ltd. (configs/tttconfig.def,
configs/ttpconfig.def, configs/tcconfig.def, hslattt.exe). The right
holder allowed use of the data in ThermoGar with attribution in the user
guide (JMatPro Reverse, PERENOS_FUNKCIONALA.md, section 3).»
Тексты руководства/экрана по заданию не редактировались.

Входные артефакты и sha256:

| Артефакт | Размер | sha256 |
|---|---:|---|
| `D:\JMatPro7\hslattt.exe` | 1 427 083 | `295c111c72ef09c03efa5de2516d03290db350ed5dcf96b6607b608f93f85625` |
| `D:\JMatPro7\configs\tttconfig.def` | 34 426 | `990ee89be9b21757c1965a7ee2cc67031fd2484db0241bd6020ac7efd9e0ab94` |
| `D:\JMatPro7\configs\ttpconfig.def` | 1 164 | `71a8bacb04120fd4de20dc2e3dc0c9987558e1861920fe3580d26a41e128ded8` |
| `D:\JMatPro7\configs\tcconfig.def` | 48 | `a5453411795bdf8aaf1be9eff2c8bf382fe73fc83f1c5bae0cf0889e61319455` |
| `D:\JMatPro7\configs\diffusion.def` | 6 611 | `007f0573f93d236d8e7711f53dbb2350c19ed364096b01d5b7f4ec6ccad54025` |

Также использованы `extract/json/configs/tttconfig.def.json` (сверка
счётчиков), `OTCHET_DOKI.md` (TTT/CCT — Kirkaldy; TTT/TTP — KWN/JMA),
`OTCHET_TEKST.md`, `OTCHET_KOD.md`, `SVODKA.md`,
`PERENOS_FUNKCIONALA.md`, `docs/pdf_text/TTT_CCT_Steels.txt`,
`Ni-superalloys-2008.txt`, `Ti-JMatPro.txt`, результаты 27-А/27-Б/27-В.

Важно: `tct.exe` (1 656 472 байта, sha256 `167c9f2cd045d58d0d837dd7f7b02d53ddc9cdc1354ffdbab38b74e290c3a73b`)
читает `configs/tttconfig.def` и `configs/diffusion.def` — это
осаждение (KWN/JMA), не сталевая модель. `hslattt.exe` читает только
`temp/hslattt.in`. Стальной TTT/CCT восстановлен из `hslattt.exe`.

## 3. Какая модель реализована

Полный разбор с адресами, инструкциями и расхождениями —
`results/wave27_g/reverse_hslattt.md`; псевдокод Ghidra 18 функций —
`results/wave27_g/evidence/ghidra/`.

### 3.1 Диффузия (замкнутые эмпирические формулы `hslattt.exe`, не `diffusion.def`)

R = 8.3144; T в K; состав в масс.%.

```
D_F = exp(((-23500 - extra) - (1-p5/10)*7500)*4.1868/(R*T)) / dBoronEffectF
extra = (1-10**(1-x1**5)/10)*4000 + ... + (1-10**(1-x2**5)/10)*5000
      + (1-10**(1-x3**5)/10)*7500 + (1-10**(1-x4**5)/10)*7000
x1=5*Cr*Ni*C/2.5; x2=Cr*(0.5+0.3*Mo)/2.5;
x3=(0.175*Cr+Mo+W)*0.5/2.5; x4=5*Mn*Mo/2.5
p5=10**(1-(sum_elements/2.5)**5)

D_P = 1/(exp(154911.6/(R*T))*((2*Mo+Cr+W)*0.015 + CrNiC)
          + exp(115137.0/(R*T))) / dBoronEffectP
CrNiC = min(Cr,1.0)*0.01*min((0.5*Ni)**3,4.0)*C
D_B = exp(-115137.0/(R*T)) / dBoronEffectB
```

Бор: `dBoronLimit=0.0005`; при B>0 P=5, B=10; при 0<B<0.0005
P=1+4B/0.0005, B=1+9B/0.0005; `dBoronEffectF=dBoronEffectB`.

### 3.2 Композиционные множители (`_main`)

```
qf = qp = 3.0 - (W*1.62 + Cr*0.5 + Mo*0.5 + Si)*0.05
sum_elements = 2*V + 2*W + 0.3*Si + 1.4*Mo + 0.75*Mn + 0.6*Cr + C
CrMo = Cr*15*Mo
ComF = Cr*600*Ni*C + Mn*10 + Ni*6 + Cr*W*150 + C*150 + Cr*Mo*150
ComP = (2*Mo + 2*W + Mn + CrMo + min(Ni*25*Mo,40.0))*5.42 + 1.79
ComB = 1e-4*(10.1*C + 2.34 + 3.8*Cr + 19.0*Mo)
compo_factor = W*0.2 + Mo*0.2 + Mn*0.25 + Ni*0.25 + 2.0 + Cr*0.25
beta = 0.25
```

`V` и `W` в `sum_elements` входят дважды — это видно в инструкциях x87
(`fld V; fadd W; fadd st(0)`), не опечатка. `ComB` у Ghidra выглядел как
`pow(10,-4)*(-4.0)`: декомпилятор терял `Mo`, оставшийся на x87-стеке от
`ComP`; трассировка стека даёт положительную формулу выше. Без этой
правки времена бейнита были бы отрицательными.

### 3.3 Интеграл и timeCalc

```
IntegralCalc(p,q): step=p/100000; x_i=i*step; i=1..100000
  sum step*exp(q*x_i**2)/(x_i**(2*(1-x_i)/3)*(1-x_i)**(2*x_i/3))
IntegralCalcF(start,width,q): 10000 шагов, x_i=start+i*width/10000
timeCalc(a,b,c,d,e,f,g) = a*b / (c*d * e**f * 2**((g-1)*0.5))
tau_F = timeCalc(I_F,ComF,beta,D_F(T),TFs-T,qf,Grain)
tau_P = timeCalc(I_P,ComP,beta,D_P(T),TPs-T,qp,Grain)
tau_B = timeCalc(I_B,ComB,beta,D_B(T),TBs-T,2.0,Grain)
```

`Grain` входит как `2^((Grain-1)/2)`, а не `2^(N/8)` из PDF; соответствие
ASTM N не установлено (JMatPro-фронтенд может передавать своё значение).

### 3.4 TTT (`calculateTTT`, 0x402ac4)

* Сетка: `low=max(dStopTemp,TMs)`, `nT=int(ROUND(startTemp-low))/10`,
  `T_i=ROUND(low-273.15)+i*10+273.15` (шаг 10 K).
* Доли x: mode `"0"` → одна `percentage/100`; иначе две
  `x0=a/100`, `x1=b/100` (в тестах/демо 0.001 и 0.999).
* `I_P=IntegralCalc(x,0)`, `I_B=IntegralCalc(x,compo_factor)` до цикла T.
  При `nFlagCutOff=1`: `I_F=IntegralCalcF(MF_Ferrite, x/VeqF(T),0)`,
  `VeqF(T)` — линейная интерполяция `dLinInter`, отрицательное → 0,
  `x>VeqF(T)` → HOLE; `T>=TFs` → HOLE. При `nFlagCutOff=0`:
  `I_F=IntegralCalcF(MF_Ferrite,x,0)` без VeqF.
* `T>=TPs`/`TPs<=0` → P HOLE; `T>=TBs`/`TBs<=0` → B HOLE. HOLE = `-1.0`.
* Отсечение при `nFlagCutOff==1` для каждого T, если `T<=TBs`,
  `displayBainite==1`, `TPs>0`: `B<F → F=-1`; `B<P → P=-1`; и если
  `B[frac0] > P[frac1]` и `P[frac1]>0` и долей ≥2 → `B[frac0]=-1`
  (так в инструкциях: индекс `nT+I`, доля 1). Затем `tau>maxTime → -1`.

### 3.5 Ms и Bs

`Ms` (`calculateMs(std::string)`, 0x40903e):
```
A = 1.5*N**2 + 0.6*N + C
B = 0.5*W + Mo + Cr + Si
g = 10**((0.5*Co + Ni + B)/-15.0)
P = 5*A + B*1.25*(1-g)**3 + 0.5*Co + Ni
Ms_C = 540 - 24.8*P + 1.095*P**2 - 0.032*P**3
       - 18*B + 1.42*B**2 - 267*A
       - 42*Mn + 2.25*Mn - 0.1*Mn**3 + 22*Co - 7.5*Mo - 10*Cu
TMs = max(0, Ms_C + 273.15) K
```
(Al с коэффициентом 0.0; V, Nb, Ta, Ti, O, B в Ms не входят.)

`TBs` вычисляется в `_main` (0x401396), не в `calculateBs*`:
```
TBs = max(0, 693 - 150*C - 35*Mn - 75*Si + 18*Si**2 - 15*Ni
            - 22*Cr*Ni*C - min(22*Cr*Ni*Mo,40.0)
            - 9*Mo - 15*W - 18.6*Cr + 273.15) K
```
Три перегрузки `calculateMs` и `calculateBs` (0x40a4ca/0x40acec) в
`_main`/TTT/CCT не вызываются для основных выходов; M50/M90 в
`hslattt.exe` отдельно не найдены и не реализованы.

### 3.6 CCT (`calculateCCT`, 0x404718)

1. Сетка `T_j=startTemp-1.0-j`, `j=0..ROUND(startTemp-max(dStopTemp,TMs))-1`
   (1 K). Времена долей — те же `timeCalc`/интегралы; HOLE=`1e30`.
   Доп. условия: феррит `T<TFs-1.0`, `T>=TMs`, `TFs>0` и только доля 0;
   перлит `T<TPs-1.0`; бейнит `T<TBs-1.0`; перлит/бейнит — все доли.
2. 55 табличных параметров охлаждения (`0x44e010`: 0.1…1e6; в JSON
   `steel_model.json`). Для каждого:
   ```
   err = 0.4406*x**3.725 + 0.886*x, x=(973.15-297)/(startTemp-297)
   a=(18.9*xt+23.23)/1000 if xt>=0.572 else (55.31*xt+3.226)/1000
   b=(14.99*xt+23.23)/1000 if xt>=0.826 else (39.87*xt+3.226)/1000
   eta=(startTemp-1116)*(a-b)/83.3 + b
   rate=exp(-err**2)*err**3*((startTemp-297)*2.257*eta)/xt**2   [K/s]
   ```
3. Аддитивность: для каждой доли i и каждого k, T_j сверху вниз:
   `acc += 1/(rate*tau[i][j])`; при первом `acc>=1`:
   `T=(acc-1)/(1/(rate*tau))+T_j`, `time=(startTemp-T)/rate`.
   Феррит — только i=0; перлит/бейнит — все i. Внутренние счётчики
   maxTime влияют на печать; `CctResult` хранит все пересечения.

### 3.7 Термодинамика (pycalphad) и TTP M(C,N)

`hslattt.exe` не считает движущую силу: TFs, TPs, VeqF(T), MF_Ferrite —
входы `temp/hslattt.in`. `thermo_inputs_pycalphad` (в модуле) — наш
адаптер: `Fe.tdb` JMatPro, фазы FCC_A1+BCC_A2+CEMENTITE, pdens=200,
шаг 25 K, порог 1%. Для 5140: `TFs=1023.15 K` (первая T сверху с BCC>1%),
`TPs=998.15 K` (нижняя T с FCC>1% перед исчезновением FCC), `VeqF` —
доли BCC; 15 точек 1173.15…823.15 K сохранены в
`results/wave27_g/thermo_5140_pycalphad.json` (45 с wall). Это не
собственный термодинамический движок JMatPro; числа адаптера — оценка.

TTP M(C,N): `ttpconfig.def` (18 записей) и `tttconfig.def` (843)
перенесены полностью: `n,Nv,theta,k,alpha,L0,DG,IFE`; для ttpconfig
две модели `M(C,N) GB` (Nv=2e17, theta=10, k=4.5e7, L0=50e-9, DG=1) и
`M(C,N) Matrix` (Nv=3e21, theta=35, k=9e7, L0=10e-9, DG=1), IFE=0.50 на
уровне фазы; комментарий «DG flag: 0 normal (constant), 1 unnormal
(decreasing)» сохранён. Численная модель `ttpcn.exe`/`tct.exe` не
восстановлена: `n=2.25` не равно n=3 site-saturation JMA, а связь
`k,alpha,L0,theta,IFE → Nr,Gr` без бинаря неизвестна — подставлять
коэффициенты было бы выдумкой. Модуль даёт только опубликованное ядро
`kwn_time_to_fraction` (site-saturation JMA, Ni-superalloys-2008 eq.6)
и требует `Gr` извне.

## 4. Параметры: откуда и где

| Файл `configs/jmatpro_ttt/` | Содержимое | Счётчики |
|---|---|---|
| `tttconfig.json` | сырые записи + разбор по сплавам/фазам/моделям: n,Nv,theta,k,alpha,L0,DG,IFE | 843 записи, 10 сплавов, 86 моделей, 26 строк-комментариев; строки и raw сохранены |
| `ttpconfig.json` | M(C,N) в аустените, 2 модели | 18 записей, 1 сплав, 2 модели; IFE фазы 0.50 |
| `tcconfig.json` | `n-param-value=1.0`, `excess-param-value=22.5` дословно | 2 записи; в `hslattt.exe` не используется, смысл неизвестен |
| `steel_model.json` | константы `hslattt.exe`: адреса, D_F/P/B, qf/qp, ComF/P/B, compo_factor, Ms, Bs, таблица CCT, err/eta/rate, cutoff, вход hslattt.in | с транскриптом формул и sha256 |
| `_manifest.json` | атрибуция, sha256/размеры JSON и сырья, счётчики | 4 JSON + манифест |

`tools/jmatpro_ttt_export.py` читает сырые `tttconfig.def`,
`ttpconfig.def`, `tcconfig.def` из `D:\JMatPro7\configs`, пишет JSON
детерминированно (indent=1, ensure_ascii=False, LF); тест проверяет
побайтовое совпадение повторного экспорта. В `tttconfig.json` 86
моделей: у Ti 3 (`ALPHA GB`, `ALPHA MATRIX`, `TI3AL`), у Zr 2 ALPHA,
остальные по одной; `nCalc` фазы Ti=1, но моделей больше — так в
исходном файле.

## 5. Числа

Все числа ниже — **расчёт ThermoGar по восстановленной модели, не
выгрузка JMatPro**. Демо: 5140 (Fe–0.42C–0.68Mn–0.16Si–0.93Cr из
`TTT_CCT_Steels.pdf` Fig.1), TFs=1023.15 K, TPs=998.15 K из
pycalphad-адаптера, startTemp=1123.15 K, Grain=8.0 (демо-вход, не
проверенное ASTM N), x=0.001/0.999. Полный вывод —
`results/wave27_g/examples.txt|json`.

Параметры 5140: `qf=qp=2.96875`, `sum_elements=1.536`, `ComF=69.8`,
`ComP=5.4756`, `ComB=0.0010116`, `compo_factor=2.4025`;
`TBs=850.5128 K`, `TMs=608.3655 K` (`Ms_C=335.2155 °C`).

Диффузия, м²/с:

| T, K | D_F | D_P | D_B |
|---:|---:|---:|---:|
| 1000 | 3.636572861642964e-6 | 3.6288443943135977e-7 | 9.681271215945099e-7 |
| 1100 | 1.1354677721754152e-5 | 1.6393515455787452e-6 | 3.409304613828439e-6 |

Эти значения совпадают с эмуляцией x87-функций бинаря (Unicorn) до
rel 1e-15. `err(1100)=0.9782530460100434`, `eta(0.1,1100)=
0.006916433373349339`, `rate=450.68408284648217 K/s`,
`timeCalc(1,2,.25,3,4,5,8)=0.00023017798866749594`.

TTT (после cutoff; время до x=0.001, с):

| T, K | Феррит | Перлит | Бейнит | P(x=.999) | B(x=.999) |
|---:|---:|---:|---:|---:|---:|
| 823.15 | — | — | 2.846 | — | 151.7 |
| 843.15 | 4.163 | 12.31 | 26.37 | 167.6 | 1406 |
| 863.15 | 4.186 | 11.43 | — | 155.6 | — |
| 903.15 | 5.171 | 13.23 | — | 180.1 | — |
| 953.15 | 12.374 | 44.689 | — | 608.379 | — |
| 983.15 | 43.724 | 676.283 | — | 9206.584 | — |
| 1003.15 | 282.148 | — | — | — | — |
| 1013.15 | 2287.246 | — | — | — | — |
| 1043.15 | — | — | — | — | — |

Носы старта: феррит T=853.15 K, t=4.145 s; перлит T=873.15 K,
t=11.38 s; бейнит T=823.15 K, t=2.846 s. **Форма C-кривая нормальная**:
на верхней ветви выше носа T↑ → время↑ (медленнее), ниже носа T↑ →
время↓ (быстрее). Утверждение из задания «T↑ → время↓ в верхней части»
формулой не подтверждается буквально: если понимать «верхняя часть» как
ветвь выше носа, знак обратный; T↑→время↓ выполняется на нижней ветви
при движении к носу. Тест проверяет C-образность и знаки по обе стороны
носа. Отсечение `nFlagCutOff=1`: при 823.15 K B<F/P → F/P=-1; при
833.15 K B<P → P=-1, F остаётся; при 1043.15 K выше TFs F=-1.

CCT (55 кривых) для выбранных `cooling_param` (табличный параметр, не
скорость; rate получен `calculateRate`):

| param | rate, K/s | F start | P start | B start |
|---:|---:|---|---|---|
| 0.1 | 466.45 | — | — | — |
| 1 | 24.483 | T=834.7 K, t=11.8 s | — | — |
| 10 | 1.1207 | T=962.4 K, t=143 s | T=930.6 K, t=172 s | T=833.5 K, t=258 s |
| 100 | 0.098795 | T=992.7 K, t=1320 s | T=966.2 K, t=1590 s | T=843.6 K, t=2830 s |
| 1000 | 0.0097467 | T=1006.4 K, t=1.20e4 s | T=981.5 K, t=1.45e4 s | T=847.7 K, t=2.83e4 s |
| 1e6 | 9.732e-6 | T=1020.6 K, t=1.05e7 s | T=995.8 K, t=1.31e7 s | T=850.1 K, t=2.81e7 s |

Найдено пересечений (из 55 кривых): феррит 46 (только доля 0), перлит
44 стартов/34 конца, бейнит 42 старта/25 концов. Полные таблицы — в
`examples.json`.

## 6. Тесты

Окружение: Python 3.11.9, pytest 9.1.1, `PYTHONHASHSEED=0`, `-B -X utf8`.

```powershell
& $py -m pytest tools\test_jmatpro_ttt.py -v
& $py -m pytest tools\test_version_consistency.py -q
```

Итоговые строки:

* `tools/test_jmatpro_ttt.py` — **29 passed in 7.02s**
  (`results/wave27_g/test_jmatpro_ttt.txt`). Покрытие: файлы/атрибуция/
  манифест/sha256; сырые записи tttconfig (843, 10 сплавов, 86 моделей,
  строки/raw/комментарии); поля моделей; ttpconfig M(C,N) GB/Matrix,
  IFE фазы, DG flag; tcconfig 1.0/22.5 и пометка «не используется»;
  воспроизводимый экспорт побайтово; параметры 5140 (включая ComB>0 и
  дубли V/W); Ms/Bs чистого Fe и 5140; контрольные D_F/D_P/D_B из
  эмулятора x87; рост D с T и торможение бором; err/eta/rate; timeCalc;
  интегралы; dLinInter; TTT сетка/TFs/TPs/TBs/TMs; C-образность и знак
  ветвей; контрольные времена 5140; cutoff и maxTime; ошибки входа;
  CCT 55 кривых/монотонность rate/феррит только доля 0/аддитивность/
  time=(start-T)/rate; JMA-ядро; артефакт pycalphad-адаптера.
* `tools/test_version_consistency.py` — **127 passed in 0.66s**
  (`results/wave27_g/test_version_consistency.txt`). 126 прежних +
  проверка полноты нагрузки; `assert len(payload) == 110` с комментарием
  27-Г (104 → 110). Версия/тексты/установщик не менялись.

## 7. Неизвестно/осталось

1. TTP M(C,N) (`ttpcn.exe`/`tct.exe`) численно не восстановлен: данные
   `t,n,Nv,theta,k,alpha,L0,DG,IFE` и JMA-ядро есть, но связь
   коэффициентов с `Nr,Gr` и смысл `n=2.25` не установлены. Запуска
   `ttpcn.exe` не было.
2. `tcconfig.def` (1.0, 22.5) в `hslattt.exe` не читается; его роль в
   JMatPro не установлена. Гипотеза «q/excess» из `OTCHET_DOKI.md` не
   подтверждается числами `qf/qp` (2.96875 для 5140).
3. `Grain` в `hslattt.exe` — свой параметр с `2^((Grain-1)/2)`; перевод
   из ASTM N не найден.
4. TFs/TPs/VeqF — не выгрузка JMatPro. Наш pycalphad-адаптер (Fe.tdb,
   FCC+BCC+CEMENTITE, 25 K, 1%, pdens=200) — эвристика; для 316L и
   других сталей, других фазовых наборов, точности TFs/TPs не
   проверялись. JMatPro определяет TPs/Ae1 собственным движком, возможно
   иначе.
5. `diffusion.def`/`configs/jmatpro_creep/diffusion.json` (27-В) в
   формуле Киркалди не участвуют: `hslattt.exe` их не читает. D_F/P/B —
   отдельные эмпирические формулы бинаря.
6. `calculateBs` (0x40a4ca/0x40acec) не вызывается из `_main`/TTT/CCT;
   реализована формула TBs из `_main`.
7. M50/M90 и доля мартенсита (энтропийная модель PDF) не реализованы;
   три перегрузки `calculateMs` разобраны, но в API основного расчёта
   нужна только `calculateMs(std::string)`.
8. Декомпилятор Ghidra терял операнды x87 в `IntegralCalc`,
   `calculateErrFunc`, `timeCalc`, `ComB`; формулы восстановлены по
   инструкциям и проверены Unicorn-эмуляцией на нескольких точках, но
   полного совпадения всех выходов TTT/CCT с запущенным JMatPro нет.
9. Сверки с реальным запуском JMatPro (лицензия, временный вход/выход)
   не было; бинарь `hslattt.exe` не запускался.

## 8. Git (на момент оформления отчёта)

Коммит с кодом, конфигами, тестами, результатами и псевдокодом —
`f584d1b`. Этот отчёт и строка реестра — последний коммит ветки.

```
$ git log --oneline -5
f584d1b feat(27-G): JMatPro 7 steel TTT/CCT Kirkaldy model, configs, tests, evidence
1f18da7 docs(27-V): report, register row and final results
e079803 feat(27-V): JMatPro 7 creep model from creep.exe, configs, tests, evidence
8255b35 docs(27-B): report, register row and thermal-excess diagnostic
75b96ab feat(27-B): JMatPro 7 property CDB loader, phase/alloy models, tests, 316L demo

$ git status --short
 M tasks/REGISTER.md
?? tasks/WAVE27_G_REPORT.md
```

Эти две позиции входят в последний docs-коммит ветки `wave27-ttt`; после
него `git status --short` пуст. Хеш последнего коммита — в ответе
исполнителя и в `git log` ветки. Ветка пушится после последнего коммита.

## 9. Где смотреть

* `results/wave27_g/README.md` — опись, команды, ключевые числа;
* `results/wave27_g/reverse_hslattt.md` — модель, адреса, формулы,
  расхождения, неизвестное;
* `results/wave27_g/evidence/ghidra/` — 18 файлов псевдокода Ghidra и
  README об артефактах декомпилятора;
* `results/wave27_g/examples.json|txt`, `thermo_5140_pycalphad.json`,
  `scripts/demo_ttt.py`, `scripts/thermo_5140_pycalphad.py`;
* `results/wave27_g/test_jmatpro_ttt.txt`,
  `test_version_consistency.txt`, `hashes.sha256`;
* `configs/jmatpro_ttt/` — JSON и манифест;
* `app/thermogar_jmatpro_ttt.py`, `tools/jmatpro_ttt_export.py`,
  `tools/test_jmatpro_ttt.py`, `tools/test_version_consistency.py`.
