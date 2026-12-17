# Волна 27-Ж — отпуск JMatPro 7 по `temper.exe`

Дата: 17.12.2026.  Worktree `D:\Pets\ThermoGar-w27zh`, ветка
`wave27-temper`, база `main` = `ab534d1`.  В `main` не сливалось;
основной каталог не менялся.  Python:
`D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe -B -X utf8`,
`PYTHONHASHSEED=0`.

## 1. Коротко

* Модель отпуска восстановлена статически из **`temper.exe`** (2 340 234
  байта, sha256
  `d67100312ee87ef74ad267b70120869163203f0f9cc8391af8d67362663c9d73`;
  PE32 x86 MinGW, COFF-символы, x87; REA 6.9.0 + Ghidra 12.2, 17.12.2026).
  Бинарь не запускался: в `_main` 0x42b76e есть `hp(argv[1])`.
* Разобраны и реализованы: `calcTemper` (0x425b2e), `getEqMFraM3C`
  (0x425b0e), `dCemStrength` (0x403cec), `dOrowan` (0x403c4e),
  `getSHValue` (0x4013de → 0x4015ce), `ys_to_ts` (0x401fc4), `ys_to_h`
  (0x4020d0), `getYS` (0x4280ee), `readIn` (0x42b9ee), `_main` (0x42b76e),
  `iniCoarsenParams` (0x42577a).  Псевдокод + листинги инструкций —
  `results/wave27_zh/evidence/ghidra/`; разбор с адресами —
  `results/wave27_zh/reverse_temper.md`.
* **Важное расхождение с ожиданием задания:** в `configs/sh.cfg` НЕТ
  физических констант M, b, N, D0, Q, R, Vm, sigma, dG, coherency.
  Файл содержит только 100 записей пересчёта прочность↔твёрдость
  (`CoefA..E`, `FStrA/B`, `maxValue-*`).  Физические константы — это
  начальные значения глобалов в `.data` `temper.exe` по
  0x4e8010..0x4e8058; `calcTemper` читает их в локальные копии
  (0x425c44..0x425c9b), а `readConfigFile` ключей с такими именами в
  sh.cfg не находит, поэтому они остаются значениями по умолчанию.
* `getEqMFraM3C(x) = (x·0.15575)·100 − 0.0025`.  По области значений
  `x` — массовая **доля** C (0..1); для 0.42 масс.% (x=0.0042)
  f=0.062915.  `readIn` (0x42b9ee) присваивает `__dCarbonWT` значение C
  из `temp/GUI.dat` без масштабирования; значит, в GUI.dat состав задан
  массовыми долями.  По величине f — массовая доля M3C (≈ Fe3C), не
  мольная (мольная была бы ≈0.0204); в старом `OTCHET_KOD.md` она
  названа «мольной» — это уточнение волны 27-Ж.
* Критичная деталь, без которой знак монотонности обратен: в вызове
  `dCemStrength` 11-й аргумент (`local_94`, EBP−0x90) — это **r0**, а не
  текущий радиус: перед вызовом `local_94 = local_154` (сброс в r0)
  выполнен в 0x426633..0x426639; сам r0 загружается в стек в 0x4266dd.
  Первый аргумент — `2·R[i][j]` (текущий радиус, 0x4266d7..0x4266db).
* `app/thermogar_jmatpro_temper.py`: `equilibrium_m3c_fraction`,
  `equilibrium_m3c_from_wt_percent`, `initial_radius_m`,
  `carbon_diffusivity`, `growth_temperature_factor`, `d_orowan`,
  `d_cem_strength`, `ferrite_strength_pa`, `ys_to_ts`, `ys_to_h`,
  `get_sh_value`, `hrc_from_hv`, `tempering_point`,
  `calculate_tempering`, `MatrixProperties`.
* `configs/jmatpro_temper/`: `sh_cfg.json` (100 записей, 8 групп,
  комментарии, строки, raw, sha256), `temper_model.json` (10 глобалов-
  умолчаний, литералы 7 групп с адресами и hex, глобалы, формулы,
  открытые вопросы), `_manifest.json`; атрибуция JMatPro 7 в каждом JSON.
* `tools/test_jmatpro_temper.py` — **16 passed in 0.38s**;
  `tools/test_version_consistency.py` — **148 passed in 0.62s**
  (нагрузка 127 → 131: +`app/thermogar_jmatpro_temper.py` и 3 JSON
  `configs/jmatpro_temper/`; счётчик и комментарий обновлены осознанно).
* Коммит с кодом, конфигами, тестами, результатами и доказательствами —
  **`05b0f872d39aa48db3f504e2ece3a414d8d7e616`** (`05b0f87`); этот
  отчёт и строка реестра — последний docs-коммит ветки.

## 2. Источники, разрешение, атрибуция

Основание — разрешение владельца на использование данных JMatPro 7 с
атрибуцией в руководстве пользователя (`JMatPro Reverse`,
`PERENOS_FUNKCIONALA.md` §3; уже применено в 27-Б…27-Е).  Поле
`attribution` в JSON: «JMatPro 7, Sente Software Ltd. (configs/sh.cfg,
temper.exe). The right holder allowed use of the data in ThermoGar with
attribution in the user guide (JMatPro Reverse, PERENOS_FUNKCIONALA.md,
section 3). … The binary was not executed.»  Тексты руководства, экрана,
лицензии, версия, установщик, UI не менялись.

| Артефакт | Размер | sha256 |
|---|---:|---|
| `D:\JMatPro7\temper.exe` | 2 340 234 | `d67100312ee87ef74ad267b70120869163203f0f9cc8391af8d67362663c9d73` |
| `D:\JMatPro7\configs\sh.cfg` | 4 346 | `f902d609b7f52fc6260ee20b98e2a9e417c6a7f49be73cda28299762b81e9208` |

Использованы также `extract/OTCHET_KOD.md` §1, `extract/json/`,
`SVODKA.md`, `PERENOS_FUNKCIONALA.md`, `D:\JMatPro7\inits\defaults.ini`
(только сверка диапазонов `Temper*-C/K/F`, в модель не переносились),
результаты 27-А…27-Е.  Декомпиляция — отдельными one-shot вызовами
`rea function` CLI (REA 6.9.0, Ghidra 12.2, окружение
`GHIDRA_INSTALL_DIR=D:\Soft\ghidra_12.2_PUBLIC`,
`JAVA_HOME=D:\Soft\jdk-25`), чтобы не занимать общую MCP-сессию REA.

## 3. Восстановленная модель

Полный разбор — `results/wave27_zh/reverse_temper.md`; здесь — формулы и
константы, достаточные для чтения кода.  **[Н]** — наблюдение в
инструкциях/данных PE; **[В]** — интерпретация/название; **[?]** — не
установлено.

### 3.1 Константы `.data` (глобалы, значения по умолчанию) [Н]

`calcTemper` загружает их в 0x425c44..0x425c9b; имена — из ссылок Ghidra.

| Глобал | VA | double |
|---|---:|---:|
| `__TaylorFactor` (M) | 0x4e8010 | 3.1 |
| `__BurgersVector` (b), м | 0x4e8018 | 2.51e-10 |
| `__NumberNucleationSite` (N), м^-3 | 0x4e8020 | 5.0e21 |
| `__D0_CarbonDiffusion`, м²/с | 0x4e8028 | 4.25e-08 |
| `__Q_CarbonDiffusion`, Дж/моль | 0x4e8030 | **-85000.0** |
| `__GasConstant` (R) | 0x4e8038 | 8.3145 |
| `__MolarVolumeCementite` (Vm), м³/моль | 0x4e8040 | 7.16e-06 |
| `__InterfacialEnergyCementite` (sigma) | 0x4e8048 | 1.0 |
| `__DeltaCementite` | 0x4e8050 | 0.03096 |
| `__CoherencyCementite` | 0x4e8058 | 0.89 |

`getYS` (0x4280ee) из `temp/coldfire.out` (FERRITE, RT) задаёт
`__dMatYS = 1e6·YS(МПа)`, `__dMatSM = 1e9·SM(ГПа)`,
`__dMatYM = 1e9·YM(ГПа)`, `__dMatBM = 1e9·BM(ГПа)`, `__dMatPR = PR`
(строки 0x4f7110, 0x4f7118, 0x4f7120, 0x4f7128, 0x4f7130).  Поэтому
в `dOrowan`/`dCemStrength` G, B, E уже в Па, и результат — Па.
`__dMatYS` в `calcTemper` не используется.

### 3.2 Литералы x87 по адресам [Н]

`calcTemper`:

| VA | double | смысл/место |
|---|---:|---|
| 0x4ef210 | 0.3333333333333333 | показатель pow (1/3), начальный радиус и r_new |
| 0x4ef218 | 0.2387318563789152 | префактор r0 (не ровно 3/(4π); литерал exe) |
| 0x4ef220 | 1.0e9 | м→нм при печати |
| 0x4ef228 | 0.0069 | показатель exp в g(T) |
| 0x4ef230 | 5.0e-6 | префактор g(T) |
| 0x4ef238 | 3.0 | степень (r0/r)^3 (и inc=root^3) |
| 0x4ef240 | 5.0 | коэффициент 5·(r0/r)^3 + sigma |
| 0x4ef248 | 8.0 | числитель шага роста |
| 0x4ef250 | 9.0 | знаменатель 9·R·T |
| 0x4ef258 | 273.15 | K→°C |
| 0x4ef260 | 0.15 | наклон ферритной прочности, МПа/K |
| 0x4ef268 | 630.0 | прочность при 273.15 K, МПа |
| 0x4ef270 | 1.0e6 | МПа→Па |
| 0x4ef278 | 20.0 | Hv+20 в HRc |
| 0x4ef280 | 0.5 | sqrt в HRc |
| 0x4ef288 | 1659.2 | числитель HRc |
| 0x4ef290 | 122.0 | свободный член HRc |

`dCemStrength`: 0x4ec308=2.0; 0x4ec310=3.0; 0x4ec318=1.5;
0x4ec320=0.5; 0x4ec328=0.477464829275686 (=3/(2π)).

`dOrowan`: 0x4ec2d0=2.0; 0x4ec2d8=2.0943953333333334 (=2π/3);
0x4ec2e0=1.23; 0x4ec2e8=1.632993161855452 (=sqrt(8/3));
0x4ec2f0=1.2; 0x4ec2f8=6.283186 (2π с шестью цифрами); 0x4ec300=0.84.

`getEqMFraM3C`: 0x4eef50=0.15575; 0x4eef58=100.0;
0x4eef60=−0.0025.

`getSHValue`-обёртка: 0x4ec000=298.15 (пятый аргумент 0x4015ce).
`ys_to_ts`: 0x4ec0e8=298.15; 0x4ec0f0=0.0001; 0x4ec0f8=40.0;
0x4ec100=12.5.  `ys_to_h`: 0x4ec110=298.15; 0x4ec118=0.0001;
0x4ec120=40.0; 0x4ec128=9.8.

Полные double-hex и адреса — в `configs/jmatpro_temper/temper_model.json`
(`literals.*`, `global_defaults.*`).

### 3.3 Формулы

1. Углерод и M3C ([Н], `getEqMFraM3C` 0x425b0e):

```
f_M3C = (x_C * 0.15575) * 100.0 + (-0.0025)
```

   `x_C=__dCarbonWT` — массовая доля (0..1); при f<=0 calcTemper
   печатает Warning и выходит.  Для 0.42 масс.%: f=0.062915; порог
   f>0 при x_C>0.00016051364366 (0.01605 масс.%).

2. Начальный радиус (0x425de7..0x425e14):

```
r0 = pow(0.2387318563789152 * (f / N), 1/3),  N=5e21 м^-3
```

   r0=14.428843532 нм для f=0.062915.  Печать r0·1e9.

3. Температурные префакторы на каждую T (0x4263ef..0x426464), T в K:

```
D = D0 * exp((Q / R) / T),   Q=-85000, R=8.3145, D0=4.25e-8
g(T) = 5e-6 * exp(0.0069 * T)
```

4. Шаг роста (0x4264de..0x4265e5), k=1..floor(t), время t в секундах:

```
A   = 5.0 * pow(r0 / r, 3.0) + sigma
B   = (((8.0 * D) * A) * g(T)) * Vm
x   = B / ((9.0 * R) * T)
root= pow(x, 1/3)
r_new = pow(pow(root, 3.0) + pow(r, 3.0), 1/3)
```

   Внутренний `while (_dTpTime[j] >= k)` начинается с k=1; **для каждой
   пары (T,t) r стартует с r0**, число шагов = floor(t), шаг = 1 с.
   `local_154` (в A — r0) фиксирован на температуру; в коде это r0.
   После шага r_new^3 ≈ r^3 + B/(9RT) (две лишние pow — как в exe).

5. Ферритная прочность (0x42663f..0x4266ac):

```
FerStr = (630.0 - 0.15*(T - 273.15)) * 1e6  Па
```

6. `dOrowan` (0x403c4e), аргументы — как в exe:
   `(2r, f, b, G, M)`; возвращает Па.

```
r = (2r)/2
sp = 1.23 * sqrt(2.0943953333333334 / f) - 1.632993161855452
A  = sp * r                        (r до clamp)
rr = max(r, b)
dOrowan = ln(rr / b) * (((G*1.2*b) / (A*6.283186)) * 0.84) * M
```

7. `dCemStrength` (0x403cec); аргументы
   `(2*r_cur, f, b, G, M, B, E, nu, dG, coh, r0)`:

```
c = max(r_cur, b)
L = (B*3*dG) / (3B + 2E/(nu+1))
dCemStrength = dOrowan(2*r_cur, f, b, G, M)
  + sqrt(f) * ((r0/c)*coh)^1.5 * M*G * L^1.5
    * sqrt(c/b) * sqrt(0.477464829275686)
```

   Здесь `r0` — 11-й аргумент, НЕ `r_cur`: см. §1.  Оба слагаемых при
   укрупнении убывают (`r_cur^-1` и `ln(r/b)/r`).

8. `TotYS = FerStr + dCemStrength` (0x42677a..0x426817).

9. `getSHValue` (0x4013de → 0x4015ce).  Конструирует строки и зовёт
   0x4015ce(alloy, from, to, value, 298.15).  Загружает
   `CoefA..E` через `extractValue("CoefX-"+alloy)` в глобалы
   0x4f7010..0x4f7030; `maxValue-…` только предупреждает, не обрезает.
   В `calcTemper` alloy всегда `"General Steel"` (строка 0x4ef034):
   * `TS = getSHValue("General Steel","Yield Stress","Tensile Stress",
     TotYS/1e6) * 1e6` (0x426819..0x42698b; в Па);
   * `Hv = getSHValue("General Steel","Yield Stress","Hardness",
     TotYS/1e6)` (0x426b1c..0x426c90).

   Прямые переходы `Yield Stress` → `Tensile Stress/Hardness`:

```
f = coefA * exp(coefB*YS)
    * ((T-298.15)^2*coefE + (T-298.15)*coefD + 1)
if (T < 298.15) f = coefA * exp(coefB*YS)
if (f < 0.0001) f = 0.0001
ys_to_ts = pow(f*12.5/(1-f), f) * (1-f) * YS * pow(40.0, f)
ys_to_h  = coefC * YS * pow(40.0, f) / 9.8
```

   В `calcTemper` T=298.15 K (константа 0x4ec000 в обёртке), поэтому
   члены D/E не влияют: f=coefA·exp(coefB·YS).  General Steel:
   A=0.1675, B=-0.0007, C=2.9, D=0.00045, E=-9.38e-07.  При
   YS=500 МПа: TS=724.2661538 МПа, Hv=228.6870047.

10. Твёрдость по Роквеллу (0x426e89..0x426ebb):

```
HRc = 122.0 - 1659.2 / sqrt(Hv + 20.0)
```

11. Выход: матрицы R (м), FerStr (Па), CohStr=dCemStrength (Па),
    TotYS=FerStr+CohStr (Па), TS (Па), Hv, HRc; для nCalType==0
    печатаются `Temp(K)^Time(s)^YS(MPa)^TS(MPa)^Hv^HRc`.

### 3.4 Что осталось [В]/[?]

* `sigma` (1.0) складывается с безразмерным `5*(r0/r)^3` в A; единицы и
  физический смысл места в коде не подписаны **[?]** (в `dCemStrength`
  sigma тоже не участвует — там `Delta` и `Coherency`, см. выше).
* `g(T)=5e-6·exp(0.0069T)` — эмпирический множитель без имени **[?]**.
* `DeltaCementite=0.03096`, `CoherencyCementite=0.89` — значения `.data`,
  физическая расшифровка в exe отсутствует **[В]/[?]** (в отчёте 27-Е
  это другие сущности — не путать с `sigma` из `tttconfig`).
* Разложение `dCemStrength` на `dOrowan` + второй член — **[В]**; в exe
  подписаны только `dCemStrength` и колонка `CohStr`.
* При `t<1` с в exe `local_9c` не инициализирован (цикл с k=1 и
  условием `t>=k`), поведение не определено; модуль бросает
  `TemperModelError`.
* Обратные переходы `getSHValue` (T→Y, H→Y) идут через `Newton`
  (0x403940), в модуле не реализованы; прямые YS→TS и YS→Hv — да.
* `iniCoarsenParams` (0x42577a) не вызывается из `_main`/`calcTemper`
  (в callees отсутствует); это инициализация строк/векторов структуры,
  к расчёту отпуска отношения не имеет **[Н]**, её потребитель — [?].
* Сверки с запуском JMatPro (лицензия) не было; `temper.exe` не
  запускался.  `getYS`/`readIn` разобраны только настолько, чтобы
  установить источник и единицы матричных свойств, состава, T и t.

## 4. Конфиги и данные

`configs/jmatpro_temper/sh_cfg.json` — 100 записей `sh.cfg` дословно
(8 групп: `CoefA..E` по 10 сплавов, `FStrA/B` по 10, `maxValue-*` 30),
6 комментариев, 14 пустых строк, raw-строки и номера строк; исходник
UTF-8 с CRLF, sha256 в шапке.  `sh.cfg` — единственный конфиг, который
читает `calcTemper`.  Для General Steel: CoefA=0.1675, CoefB=-0.0007,
CoefC=2.9, CoefD=0.00045, CoefE=-9.38e-07; FStrA=1.8328,
FStrB=-0.0079 (в текущем `calcTemper` не используются: YS→TS идёт через
ys_to_ts на CoefA..E); maxValue: YS 3500, Hv 1000, TS 4000 МПа.

`temper_model.json` — все 10 глобалов `.data` с адресами, hex IEEE-754
и значениями; 7 групп литералов (`calcTemper`, `dCemStrength`,
`dOrowan`, `getEqMFraM3C`, `getSHValue_wrapper`, `ys_to_ts`,
`ys_to_h`) с адресами/hex/значениями; таблица глобалов; формулы;
`open_questions_ru`.  `_manifest.json` — счётчики
(`sh_cfg_entries=100`, `sh_cfg_groups=8`, `global_defaults=10`,
`literal_groups=7`), sha256 файлов и сырых источников.

`tools/jmatpro_temper_export.py` перечитывает `sh.cfg` и PE-байты
`temper.exe`, сверяет sha256 исходников и пишет эти три JSON
(детерминированно, UTF-8, LF).

## 5. Примеры чисел

Сталь 5140 (C=0.42 масс.%, x_C=0.0042), матрица — **тестовый вход**:
G=80 ГПа (=80e9 Па), B=170 ГПа, E=210 ГПа, ν=0.3 (круглые значения;
это не измерение и не выгрузка JMatPro — в exe они приходят из
`temp/coldfire.out` для FERRITE при RT).  Полная сетка 4×5 —
`results/wave27_zh/examples.json|txt`.

* f_M3C=0.062915; r0=1.4428843532354752e-08 м = 14.428843532 нм.
* T=773.15 K: D=7.688790922937223e-14 м²/с;
  g=1.037088879068742e-03; FerStr=555.0 МПа.
* Контроль T=773.15 K, t=3600 с: R=69.22223554527216 нм;
  dOrowan=148.381289584 МПа; dCemStrength=297.207123409 МПа;
  TotYS=852.207123409 МПа; TS=1111.417172067 МПа;
  Hv=354.403229147; HRc=36.2510232729.
* T=723.15 K, t=3600 с: R=49.2511 нм, YS=967.591 МПа; t=1 с:
  R=14.6554 нм, YS=1772.681 МПа.
* T=773.15 K, t=1 с: R=15.1505 нм, YS=1729.641 МПа; T=823.15 K
  (550°C)/3600 с: R=96.6846 нм, YS=766.605 МПа; T=873.15 K
  (600°C)/3600 с: R=133.1036 нм, YS=703.544 МПа.
* Монотонность: при фиксированной T (773.15 K) t=1→10→100→1000→3600 с
  R растёт, а dCemStrength, TotYS, TS, Hv, HRc строго убывают; при
  t=3600 с T=450→500→550→600°C R растёт, FerStr/YS/TS/Hv/HRc строго
  убывают.  FerStr от времени не зависит.
* Пересчёты sh.cfg: ys_to_ts(500 МПа, General Steel)=724.266153773 МПа;
  ys_to_h(500)=228.687004684 Hv; HRc(600 Hv)=55.364924474.

## 6. Тесты

`tools/test_jmatpro_temper.py` — 16 тестов: манифест/атрибуция/hash
исходников; 100 записей sh.cfg и отсутствие в нём физических ключей;
глобалы и адреса; литералы и адреса; `getEqMFraM3C` и порог;
начальный радиус; D(T) и g(T); ферритная прочность и HRc; коэффициенты
и YS→TS/YS→Hv (включая T-зависимость и ошибки); `dOrowan` и
`dCemStrength` (включая r_ref=r0 и r<b); контрольная точка; ошибки
входа; сетка и порядок строк; монотонность по времени и температуре;
наличие файлов результатов.

Итоговые строки (полные логи — `results/wave27_zh/test_*.txt`):

```
$ python -B -X utf8 -m pytest tools/test_jmatpro_temper.py -q
16 passed in 0.38s

$ python -B -X utf8 -m pytest tools/test_version_consistency.py -q
148 passed in 0.62s
```

`tools/test_version_consistency.py`: счётчик нагрузки 127 → 131
(+`app/thermogar_jmatpro_temper.py` и 3 JSON в `configs/jmatpro_temper/`),
комментарий дописан осознанно; новых TDB/БД в нагрузке нет.

## 7. Правила (tasks/RULES.md)

* В `main` не сливалось; основной каталог `D:\Pets\ThermoGar` не
  изменялся (только чтение/`git worktree`); ветка `wave27-temper`.
* Байты существующих `databases/` не менялись
  (`git diff --stat main -- databases/` пуст); TDB/CDB не трогались.
* Тексты экрана, версия, установщик, UI, лицензии не менялись.
* Ничего не удалено: временные журналы REA, снапшот и черновые скрипты
  (49 файлов, ~31.7 МБ) перенесены в `_to_delete/wave27_zh/` с
  `inventar_sha256.txt` и `README.md`; они вошли в коммит кода как
  временное.  Пустой каталог `results/wave27_zh/logs` после переноса
  убран (файлов в нём уже не было).
* `results/wave27_zh/hashes.sha256` — 39 строк sha256 для кода, JSON,
  тестов, логов, доказательств и README.
* Тяжёлые вычисления не запускались; Ghidra-вызовы шли по одному-два
  (REA CLI), расчёт модели — доли секунды.

## 8. Git (на момент оформления отчёта)

Коммит с кодом, конфигами, тестами, результатами, доказательствами и
`_to_delete/`: **`05b0f872d39aa48db3f504e2ece3a414d8d7e616`**.  Этот
отчёт и строка реестра — последний docs-коммит ветки.

```
$ git log --oneline -5
05b0f87 feat(27-Zh): JMatPro 7 temper model from temper.exe, configs, tests, evidence
ab534d1 docs(27-E): report, register row and final results
d683399 feat(27-E): JMatPro 7 SFE/APB, LSW coarsening and fatigue models, configs, tests, evidence
99d1da2 docs(27-D): report, register row and final results
d43861e feat(27-D): JMatPro 7 flow stress model from ttpcn/heist, configs, tests, evidence

$ git status --short
 M tasks/REGISTER.md
?? tasks/WAVE27_ZH_REPORT.md
```

Эти две позиции входят в последний docs-коммит ветки `wave27-temper`;
после него `git status --short` пуст.  Хеш последнего коммита — в
ответе исполнителя и в `git log` ветки.  Ветка пушится после последнего
коммита.

## 9. Где смотреть

* `results/wave27_zh/README.md` — опись, команды, ключевые числа;
* `results/wave27_zh/reverse_temper.md` — модель, адреса, формулы,
  расхождения, неизвестное;
* `results/wave27_zh/evidence/ghidra/` — 12 функций (`.c` + `.asm`),
  README об артефактах декомпилятора;
* `results/wave27_zh/examples.json|txt`,
  `results/wave27_zh/scripts/demo_temper.py`;
* `results/wave27_zh/test_jmatpro_temper.txt`,
  `test_version_consistency.txt`, `hashes.sha256`;
* `configs/jmatpro_temper/` — JSON и манифест;
* `app/thermogar_jmatpro_temper.py`, `tools/jmatpro_temper_export.py`,
  `tools/test_jmatpro_temper.py`, `tools/test_version_consistency.py`.
