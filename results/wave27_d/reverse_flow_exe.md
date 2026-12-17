# Восстановление flow stress JMatPro 7 из exe (волна 27-Д)

Дата: 17.12.2026. Инструмент: REA 6.9.0 + Ghidra 12.2 (read-only ephemeral),
x86 PE32 MinGW с COFF-символами. exe не запускались. Все Hex-адреса — VA
(ImageBase 0x400000). Тексты декомпиляции — в `evidence/` рядом.

## 0. Что оказалось не так в формулировке задания

* Файлов `srs.exe` и `str_comp.exe` в `D:\\JMatPro7` **нет** (проверен полный
  листинг каталога). `srs.def` и `str_comp.def` — только текстовые конфиги;
  кода «srs.exe»/«str_comp.exe» не существует.
* Flow stress считается не одним exe:

  | exe | размер | sha256 | роль |
  |---|---:|---|---|
  | `ttpcn.exe` | 2 554 659 | `10c427c82b085f6a76cfcf3802065e7bf3c377fc3dced94bc3e44e9cb96ae6a7` | `dStressStrain` (DDG), `getWHCoeff`, `dHTSol`; читает sh.cfg, srs.def |
  | `heist.exe` | 1 814 086 | `7e23196bc8ed228c5f897d1cc4a2bdea8f621f860e2f3165e350ce60f4ee9209` | `runHighTemp` — высокотемпературная прочность и flow stress matrix; читает sh.cfg, srs.def, str_comp.def, creep.def, diffusion.def; **Flow_Stress.CDB не упоминает** |
  | `fcreep.exe` | 1 396 817 | `0392a5214fec6427c52fc766ef58a8e79d9db2c1917239dfdaca0be03717e824` | «полная ползучесть»; содержит **другой** 6-арг `dStressStrain` (истинное напряжение) |

  `simu.exe`/`ssc.exe` — затвердевание/Scheil; flow stress в них нет (по
  символам; есть только общие getWHCoeff). В `OTCHET_KOD.md` имена
  `srs.exe`/`str_comp.exe` не упоминались — это была гипотеза задания.

## 1. ttpcn.exe: `dStressStrain` — DDG-ветка

Символ `__Z13dStressStrainSsSsddddd` = `dStressStrain(std::string, std::string,
double, double, double, double, double)`, VA **0x405718**; обёртка с 6 double
(`__Z13dStressStrainSsSsdddd`) — **0x40559e**, она только копирует два
`std::string` и зовёт 7-арг вариант. Вызовы 7-арг: обёртка и `getDisDensity`
(0x42cfb2 → 0x42d0f0, оценка плотности дислокаций для TTP M(C,N)).
Стек (cdecl): `[ebp+8]` material (string), `[ebp+0xc]` mode (string:
`"Yield Stress"` или иное — тогда `getSHValue` конвертирует YS/TS/H в YS),
`[ebp+0x10]` σ0.2/вход (double), `[ebp+0x18]` E в **ГПа**, `[ebp+0x20]`
T в **K**, `[ebp+0x28]` ε, `[ebp+0x30]` ε̇ (1/с).

Читаются `configs/sh.cfg` (0x50a228) и `configs/srs.def` (0x50a237).
Константы в `.rdata`: `-1.0` 0x50a338, `0.002` 0x50a340, `1000.0` 0x50a348,
`3.33e-5` 0x50a350. Строки: `"Yield Stress"` 0x50a278, `"YS"` 0x50a285,
`"FStrA-"` 0x50a288, `"FStrB-"` 0x50a28f, `",StrainRateSensitivity"` 0x50a296,
`"Normal situation."` 0x50a2eb, `"The given strain is larger than fracture
strain."` 0x50a300.

Алгоритм (ассемблерные опоры в `evidence/ttpcn_dStressStrain_0x405718.asm.txt`):

```
n0 = CoefA[mat] * exp(CoefB[mat] * sigma02)                 # getWHCoeff(mat, σ0.2), 0x4021be
n  = max(1e-4, n0 * f(T))                                   # getWHCoeff(mat, σ0.2, T), 0x402346
     f(T)=1, если T<298.15; иначе 1+CoefD*(T-298.15)+CoefE*(T-298.15)^2
eps_f = FStrA[mat] * n0/(1-n0) + FStrB[mat]                  # GetU_Str 0x4bec10: x/(1-x)
K = sigma02 / 0.002**n                                       # 0x406059..0x40607d
eps_el = sigma02 / (1000*E_GPa)                              # 0x406083..0x406091: (σ0.2/E)/1000
if eps <= eps_el:  base = E_GPa*1000 * eps                   # 0x4060a9..0x4060b7
else:              base = K * (eps - eps_el + 0.002)**n      # 0x4060bc..0x4060ec
flag = eps > eps_f                                          # печать, НЕ обрезка; 0x4060ef..0x406160
sigma = base * (eps_dot / 3.33e-5) ** m                       # 0x406164..0x406190
return sigma                                                 # 0x406193..0x4061b7
```

`m` берётся из `srs.def`: строка `<структура>,StrainRateSensitivity`.
`getWHCoeff` 2-арг (0x4021be) читает `CoefA-<mat>`, `CoefB-<mat>`;
3-арг (0x402346) читает `CoefD-<mat>`, `CoefE-<mat>`, при T<298.15 кладёт
множитель 1.0, затем умножает на результат 2-арг и клампит результат снизу
`1e-4`. Степень `pow` для n и K — x87 `pow` (0x4be740). `GetU_Str`
(0x4bec10) — ровно `x/(1-x)`.

Важно: `dStressStrain` **не обрезает** напряжение выше ε_f: при ε>ε_f он
только печатает предупреждение и ставит флаг (в коде `local_3d=1`), затем
считает ту же формулу. Верхний предел ε_f используется как «флаг
разрушения», а не как отсечка.

## 2. heist.exe: `dHTSol` — высокотемпературная прочность твёрдого раствора

`dHTSol(double,double,std::string,vector<string>,vector<double>)` VA
**0x42ae0e** (рядом 0x42bb94 — вариант с доп. double,int для выделений).
Вызывается из `runHighTemp` (0x40d3ae) в ветках General Steel/аустенит и др.
(см. `evidence/heist_runHighTemp_excerpts.pseudo.txt`, строки 5708–5778).
Аргументы cdecl: `[ebp+8]` T (K),
`[ebp+0x10]` **эталонная прочность X (Па)**, `[ebp+0x18]` phase string,
`[ebp+0x1c]` vector<string> elements, `[ebp+0x20]` vector<double> fractions.

* Нормализация фазы (сравнения строк 0x42aee4..): `FCC-NI`, `FCC-FE`,
  `FCC-CO` → «FCC» (0x50d0f5); `BCC-FE` (0x50d0f9) и `BCC-TI` (0x50d100) —
  как есть. **HCP-TI не обрабатывается**; для Titanium Alloy `runHighTemp`
  вызывает отдельную `dTiStrength` (0x41f0fa), не восстановлена.
* Векторы alpha/beta/AE инициализируются на каждый элемент константами
  `0.65` (0x50d128), `100.0` (0x50d130), `3500.0` (0x50d138). Затем для
  каждого элемента собирается ключ
  `<норм.фаза>,<Элемент>-Alpha`, `...-Beta`, `...-AE` и читается
  `extractValue` (0x402eba). Элементы — из вектора `elements` (как в
  сильном коде, `C`, `Si`, `Mn`, …; регистр важен → в ThermoGar канонизируем).
* Средние (псевдокод 0x42b711..0x42b89a):
  `weight_sum = Σ_i fraction_i, только если AE_i != 0`;
  `alpha = Σ alpha_i f_i / weight_sum`, аналогично beta, AE. То есть
  нормировка идёт на сумму долей элементов с AE≠0, а не на полную сумму;
  вклад в числитель дают все элементы.
* Для `BCC-FE`, если элемент Fe (или `FE`) имеет долю ≥ **0.99**
  (0x50d140), константы принудительно `alpha=0.75` (0x50d148),
  `beta=0.0` (0x50d150), `AE=5000.0` (0x50d150+8) — ветка 0x42b8c2..0x42b98f.
* `beta *= 1e6` (0x50d158) — приведение beta к Па.
* Формула (0x42b99d..0x42b9e7):
  ```
  arg = (AE / -8.314) * (1/298.15 - 1/T)        # -8.314 at 0x50d160, 1/298.15 at 0x50d168 (0.0033540164346805303)
  sigma = X - (1 - exp(arg)) * (alpha*X + beta*1e6)     # X, sigma в Па
  ```
  При T=298.15 K exp(0)=1 → sigma=X. Второй double — это **не температура**,
  а эталонная прочность (обычно RT-пористость/предел твёрдого раствора).
  В `str_comp.def` Alpha/Beta/AE — не коэффициенты `α+β·exp(−Q/RT)`, а
  параметры этой формулы (alpha — доля, beta — МПа, AE — Дж/моль).
* Второй overload (0x42bb94) добавляет члены для выделений (exp/log-комбинации
  в 0x42...); полностью не разбирался и в модуле не реализован.

## 3. heist.exe: `runHighTemp` и конкуренция Deform/Creep

`runHighTemp(char*)` VA 0x40d3ae (0x40d3ae..0x41f0fa, псевдокод Ghidra 640 КБ /
9058 строк). Читает `<root>temp/strength.in`, пишет `temp/strength.out`,
конфиги: diffusion.def, str_comp.def, sh.cfg, creep.def, srs.def (строки
2929–2965 псевдокода). В начале читает m из
`<structure>,StrainRateSensitivity`, печатает `The Initial Strain Rate
Sensitivity is:`; `local_73c=3.33e-5` (опорная скорость). В `strength.in`
передаётся готовое число «RT solid solution contribution» — он печатает его
(псевдокод, строка 3273); сам heist **не считает** RT-твёрдый раствор из
Flow_Stress.CDB.

Что делает (сжато, по псевдокоду и колонкам strength.out):
* считает по сетке T × ε̇ массив «Deform» (DDG): для однофазного твёрдого
  раствора — dHTSol(T, X, phase, elements, fractions) × доля фазы;
  после этого умножает массив на `pow(ε̇/3.33e-5, m)` (псевдокод
  `runHighTemp`, строка 7842; `m=local_6d4` из srs.def; см. excerpt). Для General Steel/
  аустенитного состояния m выбирается специально (FCC-FE 0.035; BCC-FE
  0.018) — см. строки 7689–7826; при одной матрице и special-case.
* «Creep» (DDC) — `dCreepStrCalc` (перегрузки 0x4013de…0x40afc4;
  `dCreepRate_to_dStress` 0x40c65a), по creep.def/diffusion.def. В heist
  есть также `dCalDualCreepRate`, `dMergeRate`, `dMergeRatio` — многоматричные
  ветки.
* Выбирает МЕНЬШУЮ из «Deform» и «Creep» (строки 7856–7885 псевдокода:
  `if a9c <= a8c then a9c else a8c` → `local_aac`), затем по этой величине
  считает YS, TS, VPN, печатает колонки `YS (MPa)`, `TS (MPa)`, `VPN`,
  `Creep (MPa)`, `Deform (MPa)` (+ Gamma Prime / Gamma" для Ni/Co).
  Заголовок — строки 8194–8211, 8386–8404, 8655–8671.
* Кроме того, в runHighTemp есть расчёт `dCalcAPBE`/`MyPPT` (γ′/γ″),
  `dTiStrength` (Ti), специальные ветки для высокоэнтропийных/General Steel,
  ступенчатая сетка по T с шагом 5e-10/…, — эта часть не портирована.

**Вывод:** «DDC» в JMatPro — не та же формула `K ε^n ε̇^m`. Это отдельная
ветка ползучести (дислокационный подъём), конкурирующая с DDG; на
высокотемпературной прочности берётся min(Deform, Creep). Наш модуль
реализует DDG по ttpcn и DDC как обращение вторичной скорости ползучести
27-В (`creep_rate`), а `controlling_strength` = min. Полный `dCreepStrCalc`
с многоматричными/выделенческими ветками не переписывался.

## 4. fcreep.exe — другая 6-арг версия dStressStrain

`dStressStrain(std::string,std::string,double,double,double,double)` VA
**0x404d0a**; `dDStressStrain(int, vector<string>, vector<double>, string,
double,double,double,double)` VA 0x4052e4 — сумма по фазам
`Σ f_i·dStressStrain(...)`; `strain_calc` 0x404b06 — интегрирование полной
кривой ползучести. В fcreep `dStressStrain`:
* читает sh.cfg; `n0=getWHCoeff(mat,σ0.2)`, `U=n0/(1-n0)`, ε_f как в ttpcn;
* `n=getWHCoeff(mat,σ0.2,T)`, `K=σ0.2/0.002^n`;
* если `eps <= 0.002` → `stress = 1000*E*eps/(1+eps)` (ветка по 0.002, а НЕ
  по σ0.2/E);
* иначе `stress = K*((eps - σ0.2/(1000E)) + 0.002)^n / (1+eps)`;
* множителя `(ε̇/3.33e-5)^m` и чтения srs.def/str_comp.def/Flow_Stress.CDB нет.
Это «истинное» напряжение для кривой ползучести; для flow stress analysis
используется ttpcn-вариант. В `thermogar_jmatpro_flow` fcreep-вариант
доступен как `fcreep_true_stress` и проверен тестом на отличие.

## 5. Flow_Stress.CDB (F_S)

Файл `D:\\JMatPro7\\dbs\\property\\Flow_Stress.CDB`, 23 520 байт, sha256
`24b12734a55aa2e7dff1d78da9ef9f6dd3f311ce8c314217634c5af6932a2e22`.
В `property_cdb_full.json` раздел `Flow_Stress`: 2 FUN (`ZERO`, `FS_UN_ASS`),
0 XFN, 303 PAR (166 числовых + 137 ссылок `FS_UN_ASS`), 3 PHASE (`BCC_A2`,
`FCC_A1`, `HCP_A3`), 3 CONST (виды подрешёток). `FS_UN_ASS` — функция FUN со
значением **+0.0**, не «нет данных».

Тип: property-CDB в TDB-подобном синтаксисе. `PAR F_S(phase, constituent;
degree)` — CEF-подобные коэффициенты прочности твёрдого раствора (`F_S` =
flow stress solid solution): одиночные `FE:VA=36` (BCC) / `FE:VA=85` (FCC),
пары `AL,FE:VA=1148.52`, `NI,ZR:VA=31504.2`, интерстициальные `TI:C,VA=56000`,
`TI:N,VA=213000`, `TI:O,VA=22000`, degree=1 `AL,TI:VA=3500` и т.д.
Все tlow=273.15, thigh=6000.00; значения в записях не зависят от T.

**Как использовано.** Статьи JMatPro (DSS.pdf: «Two types of databases for
solid solution hardening… flow stress … coefficients for pure metals and
… pairwise mixing»; Al_Casting_Strength.pdf Eq.9: `σ=Σx_iσ_i+ΣΣx_ix_jΩ_ij`)
описывают именно такую таблицу. Мы применили ту же CEF-сумму, что 27-Б для
свойств CDB: вес = произведение долей подрешёток, для пары
`y_i*y_j*(y_i−y_j)^degree`. Результаты: чистые FCC-Fe 85, BCC-Fe 36,
HCP-Ti 79 МПа; для 316L по равновесию 27-Б (FCC_A1, site_fractions) —
202.016 МПа (1100 °C) и 194.642 МПа (900 °C), по 23 ненулевым членам.

**Статус:** [В] — это реконструкция по статье и формату CDB, а НЕ
трассированная функция exe. `heist.exe` строку `Flow_Stress` не содержит;
`ttpcn.exe` содержит `dbs/property/Flow_Stress.CDB` только в общем списке
`checkDbs` (строка в таблице имён файлов), прямого использования `F_S`
в ttpcn/heims не найдено. То есть RT-прочность твёрдого раствора в
`runHighTemp` приходит из strength.in, а кто её считает в GUI (возможно
JMatPro.exe, 15 МБ, без символов) — не установлено. Независимой сверки с
JMatPro GUI нет. При использовании `solid_solution_flow_stress` как
`reference_strength_mpa` для dHTSol это единая, но не подтверждённая
end-to-end цепочка; её числа правдоподобны (316L: 194.6→90.2 МПа при
900 °C), однако это не выгрузка JMatPro.

## 6. Расхождения с документацией (Flow_stress_curve.pdf и сводкой)

1. **PDF Eq.5: `σ=K·ε^n·ε̇^m`, `K=σ0.2/ε0^n`, `n=a·exp(−b·σ0.2)`.** В ttpcn
   сверх этого: упругая ветвь `E·ε` до `ε_el=σ0.2/(1000E)`, сдвиг
   пластической ветви на `ε_el` (аргумент `ε−ε_el+ε0`), T-поправка к n
   (CoefD/E, T<298.15 → 1), кламп n≥1e-4, отдельный n0 (без T) для ε_f,
   множитель скорости действует на обе ветви, ε_f — только флаг.
   В PDF нет T-зависимости n и нет ε_el/ε0-сдвига.
2. **PDF Eq.3 `n=a·exp(−b·σ0.2)`.** В sh.cfg это `CoefA`, `CoefB`; но
   `CoefC` (log-член) в flow stress не используется (он для YS↔TS/Hardness
   перевода), а `CoefD/E` в PDF не описаны.
3. **PDF Eq.4 `K=σ0.2/ε0^n`.** Совпадает, но ε0=0.002 — литерал 0x50a340;
   n в K — T-исправленный (3-арг getWHCoeff), а не n0 из ε_f.
4. **PDF: «Whichever has the lower resistance controls the final strength».**
   В heist это min(Deform, Creep) по сетке T×ε̇ (Deform после
   `(ε̇/3.33e-5)^m`), а не сравнение двух напряжений при одной ε. В
   heist нет единой формулы `K ε^n ε̇^m` для DDC: DDC — dCreepStrCalc.
5. **«DDC: σ = K ε^n ε̇^m»** — неверно как описание DDC. DDC — ползучесть
   (Barrett–Sherby/creep.def); в our module — обращение 27-В скорости
   ползучести, только вторая стадия.
6. **`dHTSol` второй double** — не температура, а эталонная прочность;
   `str_comp.def` Alpha/Beta/AE не `α+β·exp(−Q/RT)`, а коэффициенты
   `X − (1−exp(...))·(αX+β)` (см. §2). Сводка `OTCHET_DOKI`/`SVODKA`
   называет их «прочность от состава» без формулы — формула добыта здесь.
7. **Две реализации dStressStrain**: ttpcn (7-арг, с ε̇^m, пластическая ветвь
   от ε−ε_el+ε0) и fcreep (6-арг, `/ (1+ε)`, ветка по ε≤0.002, без ε̇^m).
   Использовать ttpcn для flow stress; fcreep — для полной кривой ползучести.
8. **Карты alloy→structure**: в `srs.def` General Steel→BCC-FE (m=0.018), в
   `str_comp.def` General Steel→FCC-FE. heist для General Steel имеет
   отдельную логику (аустенитное состояние → FCC-FE m=0.035, иначе BCC-FE
   0.018). Наш простой API буквально следует srs.def; это ограничение.
9. **`FCC` vs `FCC-FE`**: блок параметров str_comp.def называется `FCC`, а
   карта сплавов — `FCC-FE`; dHTSol нормализует FCC-*→FCC. HCP-TI в
   str_comp.def есть, но dHTSol(HCP-TI) не обрабатывает; для Ti heist зовёт
   dTiStrength.
10. **`Flow_Stress.CDB`** в heist не читается; его роль как RT-прочности
    твёрдого раствора — вывод по статьям, не трассировка exe.

## 7. Что осталось неизвестным

* Нет запуска JMatPro/GUI и независимых эталонных выгрузок flow stress для
  316L/других сплавов; все числа — расчёт ThermoGar по статически
  восстановленным формулам.
* Нет трассировки, где именно GUI считает RT solid-solution contribution из
  Flow_Stress.CDB (JMatPro.exe 15 МБ без COFF-символов; не разбирался).
* `dTiStrength` (Ti/HCP), `dCalcAPBE`, `MyPPT`, γ′/γ″-упрочнение, полный
  `dHTSol`-overload 0x42bb94, многоматричные ветки creep — не восстановлены.
* `dCreepStrCalc` heist не портирован построчно; DDC = инверсия вторичной
  скорости ползучести 27-В. Полная кривая DDC (первичная/третичная стадии,
  `strain_calc` fcreep, `fcreep.in`) не реализована.
* `General Steel` m: литеральная карта srs.def (BCC-FE) vs специальная
  логика heist; API не воспроизводит вторую.
* Семантика `beta`/`AE` за пределами формулы и точность CEF-суммы F_S
  (degree=1 Редлих–Кистер) не проверены независимо.
