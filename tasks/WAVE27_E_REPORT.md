# Волна 27-Е — SFE/APB, LSW-укрупнение, усталость (Coffin–Manson) по JMatPro 7

Дата работы: 17.12.2026.  Worktree `D:\Pets\ThermoGar-w27e`, ветка
`wave27-sfe`, база `main` = `99d1da2`.  В `main` ничего не сливалось;
основной каталог `D:\Pets\ThermoGar` и установленная программа не менялись.

## Коротко

* **LSW** восстановлен статически из `coarse.exe` (sha256 `ce6b52ef…660e`,
  1 512 757 байт; REA 6.9.0 + Ghidra 12.2; exe не запускался — `_main`
  начинается с `hp(argv[1])`).  `dCoarsenRateCal` (VA 0x40656c) —
  `k=8σD_effNα(1−Nα)Vm/(9φ(Nβ−Nα)²RT)`, R=8.3144, φ=2.0, затем
  `2·pow(k,0.3333)·1e9·pow(3600,0.3333)`.  Развилки `_main`: Ni-based
  σ=7e-6·Hm; стали — IFE из `tttconfig.def` (есть только у Martensitic,
  которая в `_main` не входит → для Ferritic/Austenitic/Duplex заглушка
  0.3 Дж/м²).  `theta` exe не читает.
* **APB[111]** восстановлен из `heist.exe::dCalcAPBE` (VA 0x4250fe;
  `heist.exe` sha256 `7e23196b…4ee9209`).  Это замкнутая алгебра по долям
  (NI/CO/FE исключаются) и двум энергиям; W3=W1/6, множитель
  `0.013806/0.2244672/1000`.  Сверено с CALPHAD-Ni-super.pdf ур. 1–4
  (прочитаны по рендеру страницы 5, OCR текстового слоя их портит).
  Смысл двух энергий в коде не подписан; мы трактуем их как энергии
  образования FCC и L1₂ из TDB (это [В]).
* **SFE** — кода в нативных exe НЕТ (только вход `_dSFE` в creep.exe).
  В PDF только фраза «from the Gibbs energy difference between fcc and
  hcp structures»; численной формулы/коэффициента нет.  Реализована
  явно помеченная [В]-реконструкция `γ=coefficient·(G_HCP−G_FCC)/A₁₁₁`
  (A₁₁₁ из Vm 27-Б), coefficient=1.0.
* **Усталость** — кода в нативных exe НЕТ; строки `fatigue` только в
  `JMatPro.exe` (JET-нативный образ, не декомпилировался).  Справка
  `fatigueplot.html`: **b и c остаются user-defined** (нижняя панель),
  т.е. JMatPro их не подбирает.  Внесены формула
  `Δε/2=(σf'/E)(2N)^b+εf'(2N)^c`, подход σf'=σu, εf'=εf и таблицы 1–3
  PDF дословно (b,c и σf',E,εf' по T; Hastelloy X, Haynes 230, SS304).
* Новые модули: `app/thermogar_jmatpro_sfe.py`,
  `app/thermogar_jmatpro_coarsen.py`, `app/thermogar_jmatpro_fatigue.py`.
  JSON: `configs/jmatpro_sfe/` (3), `configs/jmatpro_coarsening/` (2),
  `configs/jmatpro_fatigue/` (2).  Экспортёр
  `tools/jmatpro_wave27e_export.py`; тесты `tools/test_jmatpro_sfe.py`
  (20), `tools/test_jmatpro_coarsen.py` (18),
  `tools/test_jmatpro_fatigue.py` (17).
* Итоги: **20 passed in 0.56s**, **18 passed in 0.62s**,
  **17 passed in 0.46s**; `tools/test_version_consistency.py` —
  **144 passed in 2.23s** (нагрузка 117 → 127: +3 модуля и +7 JSON,
  счётчик/комментарий обновлены осознанно).  Совместно с 27-В/Г/Д —
  **276 passed in 9.30s**.
* `databases/` (байты), тексты экрана, версия, установщик, UI, лицензии
  не трогались.  Удалений нет; `_to_delete/wave27_e/` не понадобился
  (черновики — в `D:\Pets\w27e_scratch`, вне git).

## 1. Источник, разрешение, атрибуция

Основание — разрешение владельца на использование данных JMatPro 7 с
атрибуцией в руководстве (`JMatPro Reverse`, `PERENOS_FUNKCIONALA.md` §3;
применено в 27-Б/В/Г/Д).  Поле `attribution` есть в каждом JSON и
манифесте: «JMatPro 7, Sente Software Ltd. … The right holder allowed use
of the data in ThermoGar with attribution in the user guide …».  Тексты
руководства/экрана в этой волне не редактировались.

| Артефакт | Размер | sha256 |
|---|---:|---|
| `coarse.exe` | 1 512 757 | `ce6b52efcaeed2df3be927b9fe1ec81a0117c7e4d7e7bc375973b018a7db660e` |
| `heist.exe` | 1 814 086 | `7e23196bc8ed228c5f897d1cc4a2bdea8f621f860e2f3165e350ce60f4ee9209` |
| `configs/tttconfig.def` | 34 426 | `990ee89be9b21757c1965a7ee2cc67031fd2484db0241bd6020ac7efd9e0ab94` |
| `configs/diffusion.def` | 6 611 | `007f0573f93d236d8e7711f53dbb2350c19ed364096b01d5b7f4ec6ccad54025` |
| `configs/creep.def` | 5 108 | `3a0ca43bb33b975d8279b67b1b5c306e026169bfa19367d4a46385fcbd5e082a` |
| `docs/pdf/CALPHAD-Ni-super.pdf` | 362 914 | `adee9f7c9dcd4a29fe3a8bbabddc7b6327c1d546ce76de87d73e44e38b8700b0` |
| `docs/pdf/Coarsening.pdf` | 993 139 | `43047093f3c06dc3030ce24a19e12c2ad1a08d4ea5f3cb4fbdd2fbbc5051a341` |
| `docs/pdf/Strain_life_relationship.pdf` | 259 509 | `04f44fdd3d5b899f7f0aa22a7afb7eb09fc8cc308c31e1178cd741e75f845c25` |
| `docs/pdf/Creep.pdf` | 250 208 | `e56c4f78ec0930bfeca0d2c5f92b3b57b5e1fc81d1d45d9087c9f9e2bb0be3a8` |
| `docs/pdf/Ni-overview.pdf` | 365 714 | `4ea9b4d09ba310478740b46efca6862afbff1ab6f4cfb3a9a02009acd2c4c0ae` |

Прочитаны (кроме PDF): `OTCHET_DOKI.md`, `OTCHET_KOD.md`, `SVODKA.md`,
`PERENOS_FUNKCIONALA.md`, `docs/html/fatiguebox.html`,
`fatigueplot.html`, `coarsebox.html`, `faultbox.html`; исходники статьи
PDF — рендером (Windows.Data.Pdf) и текстовым слоем.

**Наблюдение:** файла `coarsen.exe` нет; есть `coarse.exe` (1 512 757).
`temper.exe` в этой волне не разбирался (отпуск — вне задания).

## 2. Что реализовано и откуда

### 2.1 LSW-укрупнение — `coarse.exe::dCoarsenRateCal` [Н]

```
k = 8·σ·D_eff·Nα·(1−Nα)·Vm / (9·φ·(Nβ−Nα)²·R·T),  R=8.3144, φ=2.0
dCoarsenRateCal = 2·pow(k,0.3333)·1e9·pow(3600.0,0.3333)
```

* литералы подтверждены пулом double: 0x451310 8.0, 0x451318 9.0,
  0x451320 8.3144, 0x451328 **0.3333** (не 1/3), 0x451330 3600.0,
  0x451338 1e9; ×2 — `fadd st(0)` в конце; `_main` передаёт φ=2.0.
* Порядок аргументов (по загрузкам в `_main`): σ, D_eff, Nα, Vm, φ, Nβ, T.
  `dCoarsenRateCal` возвращает `K_code` в нм·ч^(−1/3) — `K_code³=8·3600·k·10²⁷`;
  это коэффициент диаметра (D=2r).  exe сам r(t) не интегрирует; наша
  `radius_from_k` считает r³=r0³+k·t в СИ.
* σ: Ni-based/NiFe/Single Crystal — `_Hm*7e-6` (local_5c в `_main`);
  Ferritic/Austenitic/Duplex — `extractValue("<alloy>,<phase>-IFE")`, при
  отсутствии ключа предупреждение и **0.3** (0x3fd3333333333333).
  В `tttconfig.def` IFE есть только у Martensitic Stainless Steel
  (7 записей: M(C,N) .50, Z_PHASE .10, LAVES 2.0, M6C .30, M7C3 2.0,
  M23C6 .20, M2(C,N) .248); Martensitic в ветвях `_main` НЕТ, а у трёх
  обрабатываемых сталей IFE нет → заглушка 0.3.  Это наблюдение кода, а
  не рекомендация.
* `theta` (86 записей в tttconfig) `coarse.exe` не читает — это угол
  смачивания KWN (27-Г).
* Ni-based Nα/Nβ: `ReadCoarIn` суммирует xCom по `Al_M,Nb_M,Ti_M`
  (matrix) и `Al,Nb,Ti` (precipitate); для сталей списки другие.
* Диффузия — `diffCalc0` (0x40890e): веса D0/Q по всем элементам с x>0
  (отсутствующий ключ → 0), затем D=D0avg·exp(−Qavg/RT)+
  (D0avg/DRatio-A)·exp(−Qavg/(2RT)), DRatio из `creep.def`.  Это
  **отличается** от 27-В (та нормирует только на покрытые элементы):
  для 316L 1173.15 K `diffCalc0`=2.79511732540892e−16 м²/с против
  1.7163405709687134e−16 у 27-В.  В модуле есть
  `coarse_effective_diffusivity` с нормировкой `diffCalc0`.
* Подробно: `results/wave27_e/reverse_wave27e_exe.md` §2; псевдокод —
  `results/wave27_e/evidence/coarse_dCoarsenRateCal.c`, `coarse_main.c`,
  `coarse_diffCalc0.c`.

### 2.2 APB[111] — `heist.exe::dCalcAPBE` [Н] + статья (ур. 1–4)

Для элементов (регистр не важен) `x=Σдолей элементов вне {NI,CO,FE}`,
s=1−x; при s=0 или s=1 exe печатает "Total solute cannot be zero or
one!" и выходит:

```
E1=p3/1.075; E2=p4−E1
A=((s·E2)/x + 3·E1)/(s·x·(−199.5456))
W1=0.75A; W2=(s·E2−x·E1)/(s·x·99.7728·x); W3=0.125A
APB[111]=(((4W3+(W1−3W2))·0.013806)/0.2244672)/1000
```

Константы из пула double (0x47bd70..0x47bdc8): 8.3144, 0.36, 1.075,
3.0, −24.0, 0.75, 12.0, 0.125, 4.0, 0.013806, 1.732, 1000.0.
Тождества: −199.5456=−24·8.3144; 99.7728=12·8.3144;
0.2244672=1.732·0.36² (a=0.36 нм).  W3/W1=1/6 — замыкание кода, которого
в статье нет.

Статья (стр. 5): (1) W1=W_AB−½(W_AA−W_BB); (2) APB[hkl]=W1a⁻²h/√(h²+k²+l²);
(3) APB[111]=a⁻²(1/3)^(−1/2)[W1−3W2+4W3−…]; (4) APB[001]=a⁻²[−W2+4W3−…].
Код считает только комбинацию [111] из (3); её множитель
6.15056e−5 в 2.771 раза больше геометрического √3/a²·10¹⁸/N_A при
a=0.36 нм (статья не даёт перехода J/mol→J/m²).  В модуле отдельно
реализованы ур. 2–4 (`apb_l12_111_j_m2`, `apb_l12_001_j_m2`,
`apb_first_neighbour_j_m2`).

Смысл p3,p4 в exe не подписан (оба double читаются из
`temp/strength.in`).  По статье это formation energy γ и ordering energy
к γ′; мы берём p3=E_form(FCC), p4=E_form(L1₂) из TDB (pycalphad) — [В].

### 2.3 SFE — только фраза PDF; наша [В]-реконструкция

В нативных exe расчёта SFE нет: `creep.exe`/`fcreep.exe` читают `_dSFE`
готовым; `heist.exe` содержит только `dCalcAPBE`, не SFE.  У
`JMatPro.exe` есть строки классов `FaultBox`/`FaultTweaker`
(JET-нативный образ; class-файлов нет; не декомпилировался).

В `Creep.pdf` (стр. 3) и `Ni-overview.pdf`: γSFE берётся «from the Gibbs
energy difference between fcc and hcp structures [11]»; ссылка 11 —
Miodownik, CALPHAD 2 (1978) 207, не приложена.  Численной формулы,
коэффициента и межфазного члена в доступных PDF НЕТ.

Реконструкция [В] (`app/thermogar_jmatpro_sfe.py`):
`a=(4Vm/N_A)^(1/3)`, `A₁₁₁=√3a²N_A/4`,
`γ_SFE=coefficient·(G_HCP−G_FCC)/A₁₁₁`, coefficient=1.0.  Для чистого
Ni 1000 K: G_FCC=−44814.728776, G_HCP=−40363.528776 Дж/моль,
Vm=6.806965e−6 м³/моль (27-Б) → **134.498 мДж/м²**.  Это только
иллюстрация [В], не JMatPro: тренд с T в модели положительный (127.8 →
147.6 мДж/м² при 800→1400 K), без магнитного/межфазного члена.
Термопомощник `pure_gibbs_fcc_hcp`/`pure_element_sfe_from_tdb` — ленивый
pycalphad и только для чистого элемента.

### 2.4 Усталость Coffin–Manson — только PDF и справка

Нативные exe модели не содержат (поиск строк `fatigue/Fatigue/Coffin/
Manson` по всем exe: только `JMatPro.exe`, JET-нативный образ с классами
`FatiguePlot`/`FatigueTweaker`/`fatigueCalc`).  Справка
`docs/html/fatigueplot.html`: b и c «remain user-defined … can be set in
the bottom toolbar»; `fatiguebox.html`: сначала High Temperature
Strength, затем Strain amplitude (%), Loading frequency (Hz), T.

PDF (Guo, Saunders, Miodownik, Schille, CREEP8/PVP2007-26074):
`Δε/2=(σf'/E)(2N)^b+εf'(2N)^c` (ур. 2); циклическое Ramberg–Osgood (ур. 1);
подход σf'=σu, εf'=εf; b,c — константы-фиты сплава:
Hastelloy X −0.07/−0.75, Haynes 230 −0.07/−0.90, SS304 −0.087/−0.45.
Таблицы 1–3 внесены дословно: 4+4+12 строк (304 — две частоты 10 и
0.001 cpm).  Несогласованности: таблицы 1–2 подписывают σf' сноской
«calculated from high temperature yield stress», а текст говорит
σf'=σu; в таблице 3 колонка «Total strain (%)» содержит 0.06 и т.п.,
что при подстановке b,c даёт Δε≈6.7 % при N=100 (видимо, доли/сдвиг
единиц); «эквивалентная скорость» в тексте `2∆ε/ν`, по примерам
имеется в виду `2∆ε·ν`.  Всё это — в `fatigue.json.notes_ru` и
`reverse_wave27e_exe.md` §5; в формулу колонка total strain не входит.

## 3. Параметры: откуда и где

| Каталог | Файлы | Что |
|---|---|---|
| `configs/jmatpro_sfe/` | `apb.json`, `sfe.json`, `_manifest.json` | 11 констант dCalcAPBE + пул double/адреса/ур. 1–4; [В]-параметры SFE и пример; атрибуция, sha256 |
| `configs/jmatpro_coarsening/` | `coarsening.json`, `_manifest.json` | 10 констант dCoarsenRateCal; пул double; IFE/theta из tttconfig (7/86); списки элементов Ni-based; σ=7e-6Hm и 0.3; описание diffCalc0 |
| `configs/jmatpro_fatigue/` | `fatigue.json`, `_manifest.json` | формула; правила статьи; b,c; пресеты Tables 1–3 (20 строк) |

`tools/jmatpro_wave27e_export.py` читает `D:\JMatPro7\configs\tttconfig.def`
(sha256 сверяется с `990e…ab94`) и пишет JSON детерминированно.  Тест
`test_exporter_is_reproducible` сравнивает байты повторного экспорта с
репозиторием.  В `hashes.sha256` — 35 записей: файлы `results/wave27_e/`
(кроме самого файла хешей) и новые `app/`, `tools/`, `configs/` волны.

## 4. Числа

### 4.1 APB (dCalcAPBE, [В]-подстановка энергий из TDB Ni.tdb)

Ni–25 at.% Al (Ni3Al), 1000 K: G_FCC(Ni)=−44814.728776,
G_FCC(Al)=−41915.275886, G_FCC(.25)=−78213.138259,
G_GAMMA_PRIME=−80763.534005 Дж/моль; p3=−34123.272705,
p4=−36673.668451; E_ordering=−2550.395746; W1=2205.430846,
W2=906.021772, W3=367.571808 Дж/моль; **APB[111]=0.05890105116 Дж/м²**.
Ур. 3 статьи с теми же W и a=0.36 нм: 0.02125263527 Дж/м²
(код/статья=2.77147).  По T: 800 K 0.08915967; 1000 K 0.05890105;
1200 K 0.02855681; 1400 K **−0.00181485** Дж/м² (отрицательное —
сигнал, что [В]-назначение p3/p4 не подтверждено).

### 4.2 SFE (чистый Ni, [В])

1000 K: ΔG=4451.2 Дж/моль; Vm=6.806965e−6 м³/моль;
a=3.5624945e−10 м; A₁₁₁=33094.813859 м²/моль;
**γ_SFE=0.1344984147 Дж/м²=134.498 мДж/м²**.  По T: 800 K 127.775;
1000 K 134.498; 1200 K 141.089; 1400 K 147.561 мДж/м².

### 4.3 LSW

Синтетический пример (tutorial inputs, не JMatPro output):
σ=0.2 Дж/м², D=1e−17 м²/с, Vm=7e−6 м³/моль, Nα=0.05, Nβ=0.18,
T=1173.15 K, φ=2.0 → **k=1.79294911155e−27 м³/с**;
**dCoarsenRateCal=37.304379567 нм·ч^(−1/3)**; r(100 ч) из 10 нм =
**86.466443 нм**.

316L@900 °C, M23C6 — [В]-иллюстрация на входах 27-А/Б/В (НЕ прогноз):
σ=0.3 (заглушка exe), D по diffCalc0=2.7951173e−16 м²/с,
Vm(M23C6)=1.9082240e−4 м³/моль (на формульную единицу 20+3+6),
Nα=0.967882, Nβ=0.786522 (Fe,Cr,Mo,Ni; подрешётки 20:3:6 из
site_fractions 27-Б) → k=6.890977e−25 м³/с, rate=271.17185
нм·ч^(−1/3), r(100 ч из 10 нм)=628.34 нм.  Реальный `coarsening.in`
не проверялся.

### 4.4 Coffin–Manson (PDF)

| пример | Δε/2 при N=100 | Δε |
|---|---:|---:|
| Hastelloy X, 816 °C (Table 1) | 0.01185136045 | 0.02370272 |
| SS304, 430 °C, 10 cpm, row0 (Table 3) | 0.03368917254 | 0.06737835 |

SS304 430 °C row0: амплитуда при N=1 0.25241; N=1e3 0.013045;
N=1e5 0.00269094; N=1e6 0.00155350.  Обращение: амплитуда 0.01 →
2N=3951.717, N=1975.8585 (обратно 0.01).  Всё — в
`results/wave27_e/examples.json|txt`; скрипты — `scripts/demo_wave27e.py`,
`scripts/thermo_examples.py`.

## 5. Тесты

Окружение: `D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe`
(Python 3.11.9, pytest 9.1.1, pycalphad 0.11.2), `PYTHONHASHSEED=0`,
`-B -X utf8`.  Запуск из `D:\Pets\ThermoGar-w27e`:

```powershell
$py = 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe'
& $py -B -X utf8 -m pytest tools\test_jmatpro_sfe.py -q
& $py -B -X utf8 -m pytest tools\test_jmatpro_coarsen.py -q
& $py -B -X utf8 -m pytest tools\test_jmatpro_fatigue.py -q
& $py -B -X utf8 -m pytest tools\test_version_consistency.py -q
```

Итоговые строки:

* `tools/test_jmatpro_sfe.py` — **20 passed in 0.56s**
  (`results/wave27_e/test_jmatpro_sfe.txt`).  Схемы/атрибуция/манифест;
  воспроизводимость экспорта; константы и тождества пула double;
  ур. 2–4; алгебра `dCalcAPBE` (независимая запись), W3/W1=1/6,
  контрольное число Ni3Al@1000K и W1–W3; линейность по энергиям;
  ошибки входа; отличие множителя кода от геометрического; SFE:
  контрольное 134.498 мДж/м², линейность/знак/coefficient, A₁₁₁/a,
  порядок с Vm, ошибки; ленивость pycalphad.
* `tools/test_jmatpro_coarsen.py` — **18 passed in 0.62s**
  (`.../test_jmatpro_coarsen.txt`).  Конфиг/манифест; константы и пул
  double; tttconfig IFE (7, только Martensitic) vs theta (86, не
  используется); развилки σ (7e-6·Hm, IFE→0.3, Martensitic вне
  ветвей); контрольные k/rate/радиус; литеральный 0.3333 (≠1/3) и
  φ/R; круговое обращение k↔rate; монотонность по σ,D,Vm,T,φ,Nα,Nβ;
  r³−r0³=k·t, time_to_radius; ошибки; Ni-списки элементов;
  `coarse_effective_diffusivity` 316L=2.7951173e−16 (и ≠ 27-В
  1.7163406e−16).
* `tools/test_jmatpro_fatigue.py` — **17 passed in 0.46s**
  (`.../test_jmatpro_fatigue.txt`).  Конфиг/манифест/атрибуция;
  таблицы 1–3 (4+4+12 строк, значения, частоты); пресеты/row;
  контрольные амплитуды Hastelloy X 816 °C и SS304 430 °C; упругая/
  пластическая части; монотонность Δε/2(N)↓; обращение 2N (5
  параметризаций) и монотонность; ошибки; валидация параметров и
  b,c≥0; `from_tensile`; тексты о «кода нет» и user-defined b,c.
* `tools/test_version_consistency.py` — **144 passed in 2.23s**
  (`.../test_version_consistency.txt`).  134 прежних + 10 новых
  параметризаций; `assert len(payload) == 127` с комментарием 27-Е
  (117 → 127, +3 модуля, +7 JSON).  Версия/тексты/установщик не менялись.
* Совместно `test_jmatpro_{sfe,coarsen,fatigue,flow,creep,ttt}.py` +
  `test_version_consistency.py` — **276 passed in 9.30s**
  (`.../test_joint_with_previous.txt`).

## 6. Соответствие правилам

* `tasks/RULES.md`: в `main` не слито; коммит и пуш — в ветке
  `wave27-sfe`; `git log`/`git status` — §8.  Чужие файлы не
  редактировались; `tools/test_version_consistency.py` изменён только в
  счётчике/комментарии нагрузки (осознанно).
* Ничего не удалялось; `_to_delete/wave27_e/` не понадобился.
  Черновики — `D:\Pets\w27e_scratch` (вне worktree/гита).
* Байты `databases/` не менялись: `git diff --stat main -- databases/`
  пуст; `databases/` не трогались.
* Тексты экрана, версия, установщик, UI, лицензии не трогались.
  `configs/` пополнился тремя каталогами (7 JSON), `app/` — тремя
  модулями; поэтому счётчик нагрузки изменён осознанно.
* Источники: только разрешённые данные JMatPro 7 и PDF из поставки/
  `JMatPro Reverse`; числа без источника не подставлялись.  Где модель
  [В] (SFE, p3/p4, K_code→radius), это явно сказано в docstring/JSON.
* Тяжёлых потоков не было (pycalphad-пример — один, 80 с, 4 точки T,
  пик не измерялся; тесты 3 с).  JMatPro exe/приложение не запускались.

## 7. Что осталось / неизвестно

1. **Нет эталона JMatPro**: exe/GUI не запускались, выгрузок Coarsening/
   Fault/Fatigue нет.  Все числа — расчёт ThermoGar.
2. **p3/p4 в `dCalcAPBE`** — смысл не подписан.  Наша подстановка
   formation energies из TDB даёт физичный порядок при 800–1200 K, но
   отрицательное APB при 1400 K.  Настоящие числа `strength.in`
   неизвестны.
3. **SFE**: только фраза PDF; формула Miodownik (1978) не найдена.
   Наша ρ·ΔG — минимальная реконструкция без калибровки, с неверным
   знаком температурного тренда.  Нужен источник/калибровка.
4. **Усталость**: код JMatPro.exe не декомпилирован; b,c в GUI —
   пользовательские.  Таблицы 1–2 имеют противоречие σu vs σy во
   сноске, таблица 3 — сомнительные единицы total strain.  Самостоятельный
   расчёт σu/εf/E (high-temp strength) не входит в модуль.
5. **Вход `coarsening.in`**: откуда GUI берёт `_Hm`, `_Vm`, `xCom`,
   `Nα`, `Nβ` — не восстановлено (JMatPro.exe не разбирался).
   `_Hm` для Ni-based и `IFE` для сталей — два разных пути к σ;
   список элементов для стальных карбидов в `ReadCoarIn` разный и
   целиком в JSON не переносился (только Ni-based списки и IFE).
6. **K_code ×2**: как GUI применяет коэффициент (диаметр/радиус) —
   только вывод [В]; exe r(t) не считает.
7. `dCalcAPBE` вызывается дважды в `runHighTemp` (0x40f340, 0x417f52),
   оба раза с двумя double из потока; различие контекстов детально не
   разбиралось.  APB[001]/[hkl] в exe отсутствуют.
8. `temper.exe` (отпуск, своё LSW-подобное укрупнение цементита) не
   разбирался — вне задания; 27-Е его не подменяет.

## 8. Git (на момент оформления отчёта)

Коммит с кодом, конфигами, тестами и `results/wave27_e/` уже в ветке:
`d683399 feat(27-E): JMatPro 7 SFE/APB, LSW coarsening and fatigue
models, configs, tests, evidence`.  Этот отчёт и строка реестра —
последний docs-коммит ветки.

```
$ git log --oneline -5
d683399 feat(27-E): JMatPro 7 SFE/APB, LSW coarsening and fatigue models, configs, tests, evidence
99d1da2 docs(27-D): report, register row and final results
d43861e feat(27-D): JMatPro 7 flow stress model from ttpcn/heist, configs, tests, evidence
bb7969a docs(27-G): report, register row and final results
f584d1b feat(27-G): JMatPro 7 steel TTT/CCT Kirkaldy model, configs, tests, evidence

$ git log --oneline main..HEAD
d683399 feat(27-E): JMatPro 7 SFE/APB, LSW coarsening and fatigue models, configs, tests, evidence

$ git status --short
 M tasks/REGISTER.md
?? tasks/WAVE27_E_REPORT.md
```

Эти две позиции входят в последний docs-коммит ветки `wave27-sfe`;
после него `git status --short` пуст.  Хеш последнего коммита — в ответе
исполнителя и в `git log` ветки.  Ветка запушена после финального
коммита.

## 9. Где смотреть

* `results/wave27_e/README.md` — опись, команды, ключевые числа;
* `results/wave27_e/reverse_wave27e_exe.md` — восстановленные модели,
  адреса, константы, тождества, расхождения, неизвестное;
* `results/wave27_e/examples.json|txt` — контрольные числа;
  `scripts/demo_wave27e.py`, `scripts/thermo_examples.py`;
  `thermo_examples.json|log`;
* `results/wave27_e/evidence/` — псевдокод Ghidra и рендеры уравнений;
* `results/wave27_e/test_*.txt` — логи прогонов; `hashes.sha256`;
* `configs/jmatpro_sfe/`, `configs/jmatpro_coarsening/`,
  `configs/jmatpro_fatigue/` — JSON и манифесты;
* `app/thermogar_jmatpro_sfe.py`, `..._coarsen.py`, `..._fatigue.py`;
  `tools/jmatpro_wave27e_export.py`; `tools/test_jmatpro_{sfe,coarsen,
  fatigue}.py`.
