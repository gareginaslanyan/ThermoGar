# Волна 27-Е — что даёт статический разбор exe: SFE/APB, LSW, усталость

Дата: 17.12.2026.  Инструмент: REA 6.9.0 → Ghidra 12.2 (Windows P0,
ephemeral, только чтение) + Python-разбор PE/COFF, `capstone 5.0.7`.
exe JMatPro **не запускались**: у `coarse.exe` `_main` начинается с
`hp(argv[1])` (лицензионная строка), как у `creep.exe`/`hslattt.exe`.
Все «контрольные числа» — расчёт ThermoGar по восстановленным формулам,
не выгрузка JMatPro GUI.

## 1. Идентичность артефактов

| Артефакт | Размер | sha256 |
|---|---:|---|
| `D:\JMatPro7\coarse.exe` | 1 512 757 | `ce6b52efcaeed2df3be927b9fe1ec81a0117c7e4d7e7bc375973b018a7db660e` |
| `D:\JMatPro7\heist.exe` | 1 814 086 | `7e23196bc8ed228c5f897d1cc4a2bdea8f621f860e2f3165e350ce60f4ee9209` |
| `configs/tttconfig.def` | 34 426 | `990ee89be9b21757c1965a7ee2cc67031fd2484db0241bd6020ac7efd9e0ab94` |
| `configs/diffusion.def` | 6 611 | `007f0573f93d236d8e7711f53dbb2350c19ed364096b01d5b7f4ec6ccad54025` |
| `configs/creep.def` | 5 108 | `3a0ca43bb33b975d8279b67b1b5c306e026169bfa19367d4a46385fcbd5e082a` |
| `docs/pdf/CALPHAD-Ni-super.pdf` | 362 914 | `adee9f7c9dcd4a29fe3a8bbabddc7b6327c1d546ce76de87d73e44e38b8700b0` |
| `docs/pdf/Coarsening.pdf` | 993 139 | `43047093f3c06dc3030ce24a19e12c2ad1a08d4ea5f3cb4fbdd2fbbc5051a341` |
| `docs/pdf/Strain_life_relationship.pdf` | 259 509 | `04f44fdd3d5b899f7f0aa22a7afb7eb09fc8cc308c31e1178cd741e75f845c25` |
| `docs/pdf/Creep.pdf` | 250 208 | `e56c4f78ec0930bfeca0d2c5f92b3b57b5e1fc81d1d45d9087c9f9e2bb0be3a8` |
| `docs/pdf/Ni-overview.pdf` | 365 714 | `4ea9b4d09ba310478740b46efca6862afbff1ab6f4cfb3a9a02009acd2c4c0ae` |

`coarse.exe` — PE32 x86 MinGW (COFF 4066 символов), `_main` 0x404f1e,
`dCoarsenRateCal` 0x40656c, `ReadCoarIn` 0x4013de, `diffCalc` 0x4087a0 и
`diffCalc0` 0x40890e.  `heist.exe` — PE32 x86 MinGW; `runHighTemp`
0x40d3ae, `dCalcAPBE` 0x4250fe.

Псевдокод: `evidence/heist_dCalcAPBE.c`, `evidence/coarse_dCoarsenRateCal.c`,
`evidence/coarse_main.c`, `evidence/coarse_diffCalc0.c`; уравнения статьи —
`evidence/calphad_p5_eq1_2.png`, `evidence/calphad_p5_eq3_4.png` (рендер
стр. 5; текстовый слой PDF перемешивает индексы).

## 2. LSW-укрупнение — `coarse.exe::dCoarsenRateCal` (наблюдение)

Сигнатура `__Z15dCoarsenRateCalddddddd` (7 double, возврат x87 `float10`).
Псевдокод Ghidra:

```
fVar2 = pow(param_6 - param_3, 2)
fVar2 = pow( (1.0 - param_3)*param_2*8.0*param_1*param_3*param_4
             / ((param_5*9.0*8.3144*param_7) * fVar2), 0.3333)
fVar3 = pow(3600.0, 0.3333)
dVar1 = fVar2 * 1e9 * fVar3
return dVar1 + dVar1
```

Пул double в `.rdata` подтверждает литералы: 0x451310=8.0, 0x451318=9.0,
0x451320=8.3144, 0x451328=0.3333, 0x451330=3600.0, 0x451338=1e9
(дизассемблер `dCoarsenRateCal` читает их из этих адресов; последнее
`fadd st(0)` — умножение на 2).  `0.3333` — литерал, а не 1/3.

Аргументы определены по порядку загрузок в `_main` перед вызовом
(0x40f340 — для Ni-based, 0x417f52 — для сталей):

| param | что | откуда в `_main` |
|---|---|---|
| 1 | σ, Дж/м² | Ni-based: `_Hm * 7e-6`; стали: `extractValue("<alloy>,<phase>-IFE")` |
| 2 | D_eff, м²/с | `_D[фаза][шаг]` после `diffCalc0` |
| 3 | N_alpha | `_matrixMF[фаза][шаг]` |
| 4 | Vm, м³/моль | `_Vm[фаза][шаг]` — вход `coarsening.in` (не из этого exe) |
| 5 | φ | `local_64 = 2.0` (константа `_main`) |
| 6 | N_beta | `_pptMF[фаза][шаг]` |
| 7 | T, K | `_T[фаза][шаг]` |

Отсюда (ур. LSW / Coarsening.pdf eq. 5):

```
k    = 8 σ D_eff Nα(1−Nα) Vm / (9 φ (Nβ−Nα)² R T),   R=8.3144, φ=2.0
code = 2 * pow(k, 0.3333) * 1e9 * pow(3600, 0.3333)
```

Численно `code = 2·(3600·k)^(1/3)·10⁹` в нм·ч^(−1/3); `code³ = 8·3600·k·10²⁷`.
Это коэффициент для **диаметра**: D=2r → D³=D0³+8kt, т.е. кубический
корень коэффициента диаметра = 2(k·3600)^(1/3).  Наша функция
`radius_from_k` интегрирует именно радиус: r³=r0³+k·t в СИ.  Как GUI
применяет `code`, из exe не следует: `coarse.exe` только печатает
коэффициент (`coarsening.out`), кривую строит Java-часть (JMatPro.exe).
Это [В], не [Н].

### 2.1 `_main`: развилки и межфазная энергия

* `_main` читает `configs/tttconfig.def`, `configs/diffusion.def`,
  `configs/creep.def`, затем `ReadCoarIn` читает `temp/coarsening.in`
  (struct-поля `_T`, `_veqTCP`, `_Hm`, `_Vm`, `_xCom`, `_matrixMF`,
  `_pptMF`, `_numSteps`, `_phaseName`).  `_Hm` в `ReadCoarIn` — просто
  входной double-массив; формула его не вычисляет.
* **Ni Based Superalloy / NiFe Based Superalloy / Single Crystal**:
  `_Hm[i][j] *= 7e-6` (local_5c = `7e-06`, литерал в `_main`), затем σ
  идёт param_1.  По Coarsening.pdf eq. 6 `σ = α·ΔHm`; в коде α = 7e-6
  (Дж/м² на Дж/моль).  `Vm`, `Nα`, `Nβ` приходят из `coarsening.in`.
* **Ferritic / Austenitic / Duplex Stainless Steel**: для каждой фазы
  `extractValue("<alloy>,<phase>-IFE")`; если 0 →
  `"Warning: This type of carbide is not included yet!!!"` и значение
  **0.3** (double 0x3fd3333333333333).  IFE в `tttconfig.def` есть
  **только** у `Martensitic Stainless Steel` (7 записей: M(C,N) 0.50,
  Z_PHASE 0.10, LAVES 2.0, M6C 0.30, M7C3 2.0, M23C6 0.20, M2(C,N)
  0.248); `Martensitic Stainless Steel` в ветвях `_main` НЕТ, его IFE не
  используются.  У трёх обрабатываемых сталей ключа нет → заглушка 0.3.
* **`theta` не читается `coarse.exe`** (строки `theta` в бинаре нет; в
  `_main`/`ReadCoarIn`/`diffCalc0`/`dCoarsenRateCal` обращений нет).
  `theta` из `tttconfig.def` (86 записей) — угол смачивания KWN (27-Г).
* Прочие alloy (Cobalt, Ti, Zr, Al) в `_main` не обрабатываются.

### 2.2 Nα, Nβ в Ni-based (`ReadCoarIn`)

`ReadCoarIn` суммирует `_xCom` по спискам имён, разным для семейства
фаз.  Для Ni-based: matrix — `Al_M, Nb_M, Ti_M` (строки 0x45107a,
0x45107f, 0x451084), precipitate — `Al, Nb, Ti` (0x451089, 0x45108c,
0x45108f).  Для стальных фаз списки другие (например, M23C6 —
Fe,Cr,Mo,Ni; см. псевдокод `ReadCoarIn`).  Эти списки вынесены в
`coarsening.json`; `nickel_solute_fraction` их применяет.

### 2.3 Диффузия — `diffCalc0` (0x40890e), отличие от 27-В

`diffCalc` (0x4087a0) → `diffCalc0(name, xCom, 0.0, true)`.  Структура —
`map[alloy]` (0x454120; в JSON 27-В это `alloy_map` diffusion.json).
Для каждого элемента из `xCom`:
`D0_i=extractValue("Diff-<structure>,<element>-D0")`,
`Q_i=...-Q`; суммы по ВСЕМ элементам с `x_i>0`:
`D0_avg=Σx_iD0_i/Σx_i`, `Q_avg=Σx_iQ_i/Σx_i` (отсутствующий ключ даёт
0 и в числителе, и в знаменателе).  Затем

```
D = D0_avg*exp(-Q_avg/(8.3144*T))
    + (D0_avg/DRatio-A)*exp(-(Q_avg/2)/(8.3144*T))
```

`DRatio-A` читается ключом `"<structure>,DRatio-A"` из `creep.def`
(например FCC-FE 1.5e7).  В 27-В `effective_diffusivity` усредняет
**только по покрытым элементам**; поэтому числа разные: для 316L
1173.15 K по 27-А составу `diffCalc0`-вариант =
**2.79511732540892e−16 м²/с**, 27-В = **1.7163405709687134e−16**.
В `coarsen.py` есть `coarse_effective_diffusivity` именно с
нормировкой `diffCalc0`; тест это фиксирует.

## 3. APB — `heist.exe::dCalcAPBE` (наблюдение) + статья (ур. 1–4)

`dCalcAPBE(vector<string>, vector<double>, double, double)`, VA 0x4250fe.
Вызывается из `runHighTemp` (0x40d3ae) в 0x40f340 и 0x417f52; на обоих
сайтах оба double читаются из потока (`istream >> double`) —
`temp/strength.in`.  Псевдокод (полный — `evidence/heist_dCalcAPBE.c`):

```
local_44 = 1.0
for i: if upper(elements[i]) in {"NI","CO","FE"}: local_44 -= values[i]
if local_44 == 0 or local_44 == 1: стderr "Total solute cannot be zero or one!"; exit(1)
x  = 1 - local_44                 # сумма долей всех НЕ (NI,CO,FE)
E1 = p3 / 1.075
E2 = p4 - E1
A  = ((1-x)*E2/x + 3.0*E1) / ((1-x)*x*(-199.5456))
W1 = 0.75*A ;  W2 = ((1-x)*E2 - x*E1)/((1-x)*x*99.7728*x) ;  W3 = 0.125*A
APB[111] = (((4*W3 + (W1 - 3*W2))*0.013806) / 0.2244672) / 1000.0
```

Константы сняты с пула double (0x47bd70..0x47bdc8):
`8.3144, 0.36, 1.075, 3.0, -24.0, 0.75, 12.0, 0.125, 4.0, 0.013806,
1.732, 1000.0`.  Видно тождества: `199.5456 = 24*8.3144`,
`99.7728 = 12*8.3144`, `0.2244672 = 1.732*0.36²` (1.732 — приближённая
√3, a=0.36 нм).  `0.013806` совпадает с k_B·10²¹ с точностью ~4 знаков;
происхождение не доказано.

Статья (CALPHAD-Ni-super.pdf, стр. 5; рендер — в evidence):

1. `W1 = W_AB − ½(W_AA − W_BB)`
2. `APB[hkl] = W1·a⁻²·h/√(h²+k²+l²)`
3. `APB[111] = a⁻²·(1/3)^(−1/2)·[W1 − 3W2 + 4W3 − …]`
4. `APB[001] = a⁻²·[−W2 + 4W3 − …]`

`dCalcAPBE` считает ровно комбинацию `W1−3W2+4W3` из ур. 3 и задаёт
замыкание `W3 = W1/6` (0.125/0.75), которого в статье нет.  Итоговый
множитель кода `6.15056e−5` в 2.771 раза больше геометрического
`√3/a²·10¹⁸/N_A` при a=0.36 нм; перехода J/mol→J/m² статья не даёт.
Поэтому модуль реализует и буквальный `dCalcAPBE`, и ур. 1–4 отдельно
(`apb_l12_111_j_m2`, `apb_l12_001_j_m2`, `apb_first_neighbour_j_m2`).

Смысл `p3,p4` в коде не подписан.  По статье это «energy of formation
of the γ phase and the subsequent ordering energy to γ′»; мы берём
`p3 = E_form(FCC)`, `p4 = E_form(L1₂)` из TDB (pycalphad) — это [В].
Для стехиометрического Ni3Al при 1000 K: `G_FCC(Ni)=−44814.7288`,
`G_FCC(Al)=−41915.2759`, `G_FCC(x_Al=.25)=−78213.1383`,
`G_GAMMA_PRIME=−80763.5340` Дж/моль; `p3=−34123.2727`,
`p4=−36673.6685`; `W1=2205.4308`, `W2=906.0218`, `W3=367.5718` Дж/моль;
**APB[111] = 0.05890105 Дж/м²**.  Ур. 3 с теми же W и a=0.36 даёт
0.02125264 Дж/м² (отношение 2.7715).  При 1400 K наша подстановка даёт
−0.001815 Дж/м² (отрицательное) — прямое указание, что [В]-назначение
p3/p4 не подтверждено.

APB[001] и [hkl] в exe не считаются; в модуле они есть только как ур.
2 и 4.

## 4. SFE — кода нет, только фраза статьи

В `creep.exe`/`fcreep.exe` SFE — вход (`_dSFE` из `creep.in`), не расчёт.
Поиск по всем exe (`SFE`, `stack`, `fault`, `coheren` в ASCII-строках)
не нашёл функции расчёта SFE; `heist.exe` имеет только `dCalcAPBE`.
У `JMatPro.exe` (15 281 152 байт) есть строки классов `FaultBox`,
`FaultTweaker` (Excelsior JET-нативный образ; Java class-файлов внутри
нет; не декомпилировался).  Это означает: **SFE только по формуле-
описанию из PDF**, численного уравнения и коэффициента в доступных
PDF НЕТ.

Что написано в PDF (Creep.pdf стр. 3; то же Ni-overview.pdf):
«γSFE at the creep temperature is calculated from the Gibbs energy
difference between fcc and hcp structures [11]».  Ссылка 11 —
A.P. Miodownik, CALPHAD 2 (1978) 207; статьи у нас нет.

Наша [В]-реконструкция в `app/thermogar_jmatpro_sfe.py`:

```
a = (4 Vm / N_A)^(1/3)                # FCC, 4 атома/ячейку
A_111 = sqrt(3) a² N_A / 4            # площадь (111) на моль атомов
γ_SFE = coefficient * (G_HCP − G_FCC) / A_111,   coefficient default 1.0
```

Чистый Ni, 1000 K: `G_FCC=−44814.7288`, `G_HCP=−40363.5288`
(ΔG=4451.2 Дж/моль), `Vm=6.806965e−6 м³/моль` (27-Б, FCC_A1{NI:1}{VA:1}),
a=3.56249e−10 м, `A_111=33094.8139 м²/моль` → **134.498 мДж/м²**.
По T 800/1000/1200/1400 K: 127.775 / 134.498 / 141.089 / 147.561 мДж/м².
Направление тренда (SFE растёт с T) противоположно обычному
экспериментальному — модель без магнитного/межфазного члена, не
калибрована.  `coefficient` — явный вход.

## 5. Усталость — кода exe нет; PDF + справка

Строки `fatigue/Fatigue/Coffin/Manson` есть только в `JMatPro.exe`;
в нативных модулях — нет.  `JMatPro.exe` — JET-нативный образ; его
классы `FatiguePlot`/`FatigueTweaker`/`fatigueCalc` не декомпилированы.
Справка `docs/html/fatigueplot.html`: b и c «remain user-defined; …
can be set in the bottom toolbar».  `fatiguebox.html`: сначала
High Temperature Strength, затем inputs: Strain amplitude (%), Loading
frequency (Hz), Temperature.

PDF (Guo, Saunders, Miodownik, Schille, CREEP8/PVP2007-26074):

* ур. 2: `Δε/2 = (σf'/E)(2N)^b + εf'(2N)^c`;
* ур. 1: циклическое Ramberg–Osgood `Δε/2 = Δσ/(2E) + (Δσ/(2K'))^(1/n')`;
* σf' = σu, εf' = εf (текст, стр. 3–4); b,c — константы-фиты сплава:
  Hastelloy X −0.07/−0.75; Haynes 230 −0.07/−0.90; 304 −0.087/−0.45;
* таблицы 1–3 внесены в `configs/jmatpro_fatigue/fatigue.json` дословно
  (4 + 4 + 12 строк).  Таблица 3: колонки T, total strain, cycles,
  strain rate, E, σf', εf', b, c; строки двух частот 10 и 0.001 cpm.

Несогласованности источника:
1. В таблицах 1–2 сноска `* calculated from high temperature yield
   stress`, а текст говорит `σf' = σu` (UTS).  В модуле — подход текста
   (σf'=σu), табличные σf' только хранятся.
2. В таблице 3 колонка «Total strain (%)» содержит 0.06, 0.0025, …;
   при подстановке b,c,σf',εf' в ур. 2 при N=100 получается Δε≈6.74 %,
   то есть табличные числа, видимо, доли (или колонка перепутана), а не
   проценты.  Мы храним как напечатано и не используем колонку в
   формуле.
3. «Эквивалентная скорость деформации» в тексте — `2∆ε/ν`; по примерам
   (Δε=0.01, 1 Гц → 0.02 с⁻¹) имеется в виду `2·Δε·ν`.  В модуль не
   входит (это вход для high-temp strength).

## 6. Что осталось неизвестно

1. Нет ни одного запуска JMatPro/GUI и нет выгрузок JMatPro: все числа —
   ThermoGar.  Сверка с FaultBox/Fatigue/Coarsening GUI не делалась.
2. Смысл `p3,p4` в dCalcAPBE не подписан.  Наша подстановка
   formation energies из TDB даёт физичный порядок при 800–1200 K и
   отрицательное APB при 1400 K; какое именно число GUI пишет в
   `strength.in` — неизвестно.
3. Формат `temp/coarsening.in` и откуда GUI берёт `_Hm`, `_Vm`,
   `xCom`, `Nα`, `Nβ` — не восстановлены из JMatPro.exe.  `_Hm`
   (Ni-based) и `IFE` (стали) — два разных пути к σ.
4. Как GUI использует `K_code` (множитель 2) — не установлено.
5. SFE: численная формула Miodownik (1978) и коэффициент не найдены;
   наша ρ·ΔG — минимальная реконструкция без калибровки.
6. Усталость: код Coffin–Manson в JMatPro.exe не декомпилирован;
   b,c в GUI задаёт пользователь, своих фитов JMatPro в доступных
   файлах нет.
7. «Первый»/второй вызов dCalcAPBE и различие аргументов в
   `runHighTemp` (0x40f340 vs 0x417f52) детально не разбирались: оба
   читают два double из потока; формула одна.
