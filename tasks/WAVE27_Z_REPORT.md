# Волна 27-З — реаустенитизация JMatPro 7 по `reaus.exe`

Дата: 17.12.2026.  Worktree `D:\Pets\ThermoGar-w27z`, ветка
`wave27-reaus`, база `main` = `68b5a6b`.  В `main` не сливалось; основной
каталог `D:\Pets\ThermoGar` не менялся.  Python:
`D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe -B -X utf8`,
`PYTHONHASHSEED=0`; тяжёлый REA-разбор — в фоне, с журналом.

## 1. Коротко

* `reaus.exe` (2 099 293 байта, sha256
  `c4a32e4677be4b1b059bdd0637100450598f5c266d16bac57b54fcae9574a0df`,
  PE32 x86 MinGW/GCC, COFF-символы, x87) разобран **статически**: REA 6.9.0 +
  Ghidra 12.2, `rea function reAust` (полный псевдокод + 3931 строка asm) и
  `rea decompile-all` (2486 selected / 2399 written / 87 external /
  0 failed).  Бинарь не запускался: в `_main` 0x42c8be есть `hp(argv[1])` —
  лицензионная проверка.
* **`dGrowthCalc` (0x432516)** — `a·b·c/(8.3144·d)`.  В вызовах:
  **a = k** из `configs/reaconfig.def` (PTOA 3e7; FATOA 1e7 для N, 2e7 для Q),
  **b = D(T) = 1.5e-5·exp(−136000/(8.3144·T))** м²/с (коэффициент диффузии
  углерода; литералы 0x4c17d0/0x4c17d8), **c = ΔG** (движущая сила,
  Дж/моль: `dLinInter(_dGTemp,_dGPA,T)` для PTOA; `fac·dLinInter(_dGTemp,
  _dGFAA,T)` для FATOA, где `fac=1−f_A`, но 0.99 при f_A≥0.01), **d = T**
  (K).  R=8.3144 — литерал 0x4c1878.
* **Модель** — KJMA/Avrami в эффективной координате x:
  `GetNG(Nv,g,L0,p)=Nv·g^p·L0^(3−p)` (0x43248c),
  `GetX(NG,x,p)=1−exp(−NG·x^p)` (0x4324ce).  Во всех четырёх наборах
  reaconfig **p=3**, поэтому `L0=2.5e-9` численно сокращается (`L0^0=1`).
  Две последовательные стадии: **PTOA** (pearlite→austenite) и **FATOA**
  (ferrite+austenite→austenite) с гейтом f_P≥0.1 (0.0 при `_bNoCm`) и
  потолком равновесной доли `Aeq(T)`.
* **Не «классическая» аддитивная Avrami:** на каждом шаге exe пересчитывает
  `x=(−ln(1−f)/NG)^(1/p)` из текущей доли и текущего NG(T), затем
  `f += GetX(NG,x+dt,p)−GetX(NG,x,p)`; первый активный шаг —
  `f=GetX(NG,dt,p)` (без проверки завершения).  Это [Н] и воспроизведено.
* **Данные:** `configs/jmatpro_reaus/reaconfig.json` — 16 параметров
  `configs/reaconfig.def` дословно (наборы N/Q × модели PTOA/FATOA ×
  `p,Nv,k,L0`; 3 комментария, 2 пустые строки, номера строк, raw, sha256);
  `reaus_model.json` — 22 double-литерала, 38 глобалов, 10 функций с VA и
  ролями; `_manifest.json` — атрибуция JMatPro 7, sha256 источников и
  выходов.  Экспортёр `tools/jmatpro_reaus_export.py` перечитывает PE и
  `.def`, сверяет sha256/размеры.
* **Код:** `app/thermogar_jmatpro_reaus.py`: `d_growth_calc`, `get_ng`,
  `get_x`, `carbon_diffusivity`, `linear_interpolate`,
  `effective_time_from_fraction`, `homogenisation_increment`,
  `grain_size_from_exposure`, датаклассы `GrowthParameters`,
  `ReaustenitisationInputs`, `ReaustenitisationCurve`, `TTAResult`,
  `ReaustenitisationResult`; `simulate_continuous_heating`,
  `calculate_reaustenitisation` (режимы TTA `_nCalType==1` и кривых
  CHT+ISO), плюс опциональный pycalphad-помощник
  `equilibrium_phase_fractions_pycalphad` (только равновесные доли фаз по
  TDB, не заменяет `createIN`).
* **Тесты:** `tools/test_jmatpro_reaus.py` — **23 passed in 0.86s**;
  `tools/test_version_consistency.py` — **152 passed in 0.64s**
  (нагрузка 131 → 135: +`app/thermogar_jmatpro_reaus.py` и 3 JSON
  `configs/jmatpro_reaus/`; счётчик и комментарий обновлены осознанно;
  выросшее число passed — за счёт новых проверяемых файлов нагрузки).
* Коммит с кодом, конфигами, тестами, результатами и доказательствами —
  **`e688de4a2f0264561461d4c1f0d59a0da43cf0c4`** (`e688de4a`).  Этот отчёт
  и строка реестра — последний docs-коммит ветки.

## 2. Источники, разрешение, атрибуция

Основание — разрешение владельца на использование данных JMatPro 7 с
атрибуцией в руководстве пользователя (`JMatPro Reverse`,
`PERENOS_FUNKCIONALA.md` §3; уже применено в 27-А…27-Ж).  Поле `attribution`
в каждом JSON: «JMatPro 7, Sente Software Ltd. (configs/reaconfig.def,
reaus.exe). The right holder allowed use of the data in ThermoGar with
attribution in the user guide (JMatPro Reverse, PERENOS_FUNKCIONALA.md,
section 3). Configuration values are copied unchanged from the JMatPro 7
files; the reaus.exe constants are transcribed from static analysis
(REA 6.9.0 + Ghidra 12.2). The binary was not executed.»  Тексты руководства,
экрана, лицензии, версия, установщик, UI не менялись.  Интерфейс/пользовательские
тексты не затронуты.

| Артефакт | Размер | sha256 |
|---|---:|---|
| `D:\JMatPro7\reaus.exe` | 2 099 293 | `c4a32e4677be4b1b059bdd0637100450598f5c266d16bac57b54fcae9574a0df` |
| `D:\JMatPro7\configs\reaconfig.def` | 743 | `960804806892dc64176d20d4215ca95cc9d9d010e67b34bcc50ac06c08c33de7` |

Использованы: `extract/OTCHET_KOD.md` §2, `OTCHET_TEKST.md` (reaconfig.def),
`SVODKA.md`, `PERENOS_FUNKCIONALA.md`, `extract/json/configs/reaconfig.def.json`;
декомпиляция — one-shot вызовами REA CLI (REA 6.9.0, Ghidra 12.2,
`GHIDRA_INSTALL_DIR=D:\Soft\ghidra_12.2_PUBLIC`, `JAVA_HOME=D:\Soft\jdk-25`),
чтобы не занимать общую MCP-сессию REA.  Полные ответы/2399 `.c` —
`_to_delete/wave27_z/rea_tmp/` (с `inventar_sha256.txt`); в результаты
положены нужные псевдокоды, asm `reAust` и README.

## 3. Восстановленная модель

Полный разбор — `results/wave27_z/reverse_reaus.md`; здесь — главное.
**[Н]** — наблюдение в инструкциях/данных PE; **[В]** — интерпретация;
**[?]** — не установлено.

### 3.1 `reAust` — карта

`reAust(char*)`, VA **0x42cb3e**, тело 19 062 байта (диапазоны
0x42cb3e…0x43248b), 195 локальных переменных, 273 базовых блока, 38 прямых
callee.  Прямые вызовы: `readConfigFile` 0x40673e, `extractValue` 0x406eca,
`dLinInter` 0x4071be, `GetNG` 0x43248c, `GetX` 0x4324ce, `dGrowthCalc`
0x432516.  `_main` 0x42c8be: `hp(argv[1])` → `readGUI` (0x432efe, читает
`GUI.in`) → `createIN` (0x426f9e, термодинамические входы) → `reAust`.

`reAust` читает `configs/reaconfig.def` через `readConfigFile`; при
`_InitMicroType==0` (normalised) — ключи `Reaustenitisation,N-*`, при
`==1` (quenched & tempered) — `Q-*`: по 8 ключей (PTOA/FATOA × p,Nv,k,L0).
Сами значения — в §4.

Глобалы (полная таблица с адресами — в `reaus_model.json`): `_dGPA` 0x4c7148,
`_dGFAA` 0x4c7154, `_dGTemp` 0x4c7160, `_dFerFraTPs` 0x4c7170,
`_dPeaFraTPs` 0x4c7178, `_dTA0` 0x4c7180, `_dAusMFraEq0` 0x4c718c,
`_TMs` 0x4c7198, `_TPs` 0x4ba018, `_bNoCm` 0x4c71a0, `_bNoF` 0x4c71a1,
`_dIniAusFra` 0x4c71a8, `_nNumCHT` 0x4c7200, `_dAusFraCHT` 0x4c7204,
`_dPeaFraCHT` 0x4c7210, `_dFerFraCHT` 0x4c721c, `_dTempCHT` 0x4c7228,
`_dTimeCHT` 0x4c7234, `_dAusFraISO` 0x4c7240, `_dPeaFraISO` 0x4c724c,
`_dFerFraISO` 0x4c7258, `_dTempISO` 0x4c7264, `_dTimeISO` 0x4c7270,
`_dNewAusFraCHT` 0x4c727c, `_dNewPeaFraCHT` 0x4c7288, `_dNewFerFraCHT`
0x4c7294, `_nCalType` 0x4c72bc, `_InitMicroType` 0x4c72c0,
`_NosHeatingRates` 0x4c72c4, `_HeatingRate` 0x4c72f0, `_dHeatRate` 0x4c7300,
`_dTst` 0x4c7308, `_dStopTime` 0x4c7310, `_dGrainSize` 0x4c7318.

### 3.2 `dGrowthCalc` (0x432516) — аргументы по asm вызовов

Псевдокод: `return (param_1 * param_2 * param_3) / 8.3144 / param_4;`
(сигнатура `float10 __cdecl dGrowthCalc(double,double,double,double)`).

| param | значение в вызовах `reAust` | откуда |
|---|---|---|
| 1 | `k` — PTOA 3.0e7; FATOA 1.0e7 (N) / 2.0e7 (Q) | `extractValue` ключей `…-k` → local_f4 (PTOA), local_114 (FATOA) |
| 2 | `D(T)=1.5e-5·exp(−136000/(8.3144·T))`, м²/с | prologue 0x42cb82…0x42cb91; D считается 0x42e220…0x42e25a (local_34) |
| 3 | `ΔG` Дж/моль: PTOA — `dLinInter(_dGTemp,_dGPA,T)`; FATOA — `fac·dLinInter(_dGTemp,_dGFAA,T)` | local_17c (PTOA), local_1b4 (FATOA); `fac=1−f_A`, но при f_A≥0.01 → 0.99 |
| 4 | `T`, K: `_dTempCHT[i]` / `_dTempISO[i]` | `[ESP+0x18]` перед `CALL 0x432516` |

Доказательство по asm первого вызова PTOA (0x42e4fd…0x42e538):
`[ESP+0x18]←_dTempCHT[i]`, `[ESP+0x10]←local_17c` (результат dLinInter в
0x42e45c), `[ESP+8]←local_34` (D), `[ESP]←[EBP−0xF0]` = local_f4 = N-PTOA-k
(загружено в 0x42d11b).  Для FATOA (0x42ec98 и др.) `[ESP]←[EBP−0x110]` =
local_114 = k_FATOA, `[ESP+0x10]←local_1b4` = fac·ΔG_FAA.

В asm D: `exp(136000 / (−8.3144·T)) · 1.5e-5`; экспонента использует
отрицательный литерал 0x4c1820, R в dGrowthCalc — положительный 0x4c1878.
**[В]** D — аррениусовская диффузия углерода (D0=1.5e-5 м²/с,
Q=136 кДж/моль); `D·ΔG/(RT)` — диффузионно-контролируемый рост; `k` —
эмпирическая константа скорости из reaconfig (единицы в коде не подписаны;
при v в м/с k имеет размерность 1/м).  `fac=0.99` при f_A≥0.01 — особенность
exe [Н], не (1−f_A).

### 3.3 `GetNG`, `GetX`, KJMA/Avrami

```
GetNG(Nv, g, L0, p) = Nv · g^p · L0^(3−p)        (0x43248c, 4 double)
GetX(NG, x, p)      = 1 − exp(−NG · x^p)          (0x4324ce, 3 double)
```

* `GetNG`: `Nv` — эффективная плотность мест зарождения (м^-3), `g` —
  скорость роста из dGrowthCalc, `L0` — характерная длина нормировки (м),
  `p` — показатель Аврами/размерность роста.  При p=3 `L0^0=1`; во всех
  наборах p=3.  Размерность NG — с^-p.  `3.0` — литерал 0x4c1870.
* `GetX`: Ghidra теряет знак (XOR старшего слова), asm даёт
  `1−exp(−NG·x^p)`.  Это KJMA/Avrami; дополнительных геометрических
  множителей в коде нет (Nv — уже эффективный) [В].
* `x` — эффективная координата Аврами, не абсолютное время: на каждом шаге
  exe пересчитывает `x=(−ln(1−f)/NG)^(1/p)`.  Поэтому модель не аддитивна
  по времени в классическом смысле [Н/В].

### 3.4 Алгоритм `reAust`

**CHT-сетка.** Для каждой `j` из `_HeatingRate`: `_dHeatRate=_HeatingRate[j]`;
`_nNumCHT = trunc((_dTst−298.15)/1.0)+1` (asm: FPU RC=trunc, FISTP +1);
`T_i=298.15+i·1.0`; `t_i=(T_i−298.15)/_dHeatRate`; `D_i` как выше.
На начало скорости: `p_not_started=1`, `f_not_started=1`, `p_complete=0`,
`f_complete=0`, `f_P=f_F=0`; на каждом шаге инициализируются
`aus=0, pea=_dPeaFraTPs, fer=_dFerFraTPs, tmpA=0, tmpC=0`.

* `T_i ≤ TPs` (Ae1): `aus=_dIniAusFra`, `pea=_dPeaFraTPs`, `fer=_dFerFraTPs`.
* `T_i ≥ TMs`: `aus=1`, `pea=fer=0`, `p_complete=f_complete=1`.
* иначе — две стадии.

**PTOA (пока `p_complete==0`):**
`g=max(0,dGrowthCalc(k_PTOA,D_i,dLinInter(_dGTemp,_dGPA,T_i),T_i))`;
`NG=GetNG(Nv_PTOA,g,L0_PTOA,p_PTOA)`; `dt=t_i−t_{i−1}=1/_dHeatRate`.
Первый активный шаг (`p_not_started=1`): `f_P=GetX(NG,dt,p)`, **без проверки
завершения**.  Далее: если NG>0 `x=(−ln(1−f_P)/NG)^(1/p)`, иначе 0;
`f_P += GetX(NG,x+dt,p) − GetX(NG,x,p)`; если `f_P ≥ 0.999` →
`p_complete=1`, `f_P=1`.  После шага:
`_dPeaFraCHT=(1−f_P)·_dPeaFraTPs`; `tmpA=f_P·_dPeaFraTPs`.  Если
`p_complete` уже был — `_dPeaFraCHT=0`, `tmpA=_dPeaFraTPs`.

**Гейт.** Если `f_P < local_134` или `_bNoF`: `_dAusFraCHT=tmpA`
(`_dFerFraCHT` остаётся `_dFerFraTPs`).  `local_134 = 0.1` при
`_bNoCm==0`, иначе `0.0` (asm 0x42cee5…0x42cf04).

**FATOA (если гейт пройден и `f_complete==0`):**
`ΔG_F=dLinInter(_dGTemp,_dGFAA,T_i)`; `Aeq=dLinInter(_dTA0,_dAusMFraEq0,T_i)`.
Первый активный шаг (`f_not_started=1`):
`_dAusFraCHT[i]=_dAusFraCHT[i−1]+_dIniAusFra`;
`fac=1−_dAusFraCHT[i]`, при `_dAusFraCHT[i]≥0.01` → `fac=0.99`;
`g=max(0,dGrowthCalc(k_FATOA,D_i,fac·ΔG_F,T_i))`;
`NG=GetNG(Nv_FATOA,g,L0_FATOA,p_FATOA)`; `f_F=GetX(NG,dt,p_FATOA)`;
`f_F=min(f_F,1)`; `f_not_started=0`.
Последующие: `fac=1−_dAusFraCHT[i−1]` (0.99 при ≥0.01), те же g/NG;
`x=(−ln(1−f_F)/NG)^(1/p)`; `f_F += GetX(NG,x+dt,p)−GetX(NG,x,p)`;
`f_F=min(f_F,1)`.  Затем:
`tmpC=f_F·_dFerFraTPs`;
`_dAusFraCHT=tmpA+tmpC+_dIniAusFra`;
если `_dAusFraCHT>Aeq` → `_dAusFraCHT=Aeq`;
`_dFerFraCHT=1−_dPeaFraCHT−_dAusFraCHT`.
При `f_complete==1` копируются значения предыдущего шага (на практике
`f_complete` в FATOA не выставляется; см. §3.5).

**TTA (`_nCalType==1`).** После CHT по всем скоростям — `temp/tta.out`,
`Label = Heating rate (K/s) ^ TTAStartTemp ^ TTAEndTemp ^ TTAHomogTemp`:
`TTAStartTemp` — первая T с `f_A>0.01`; `TTAEndTemp` — первая T с
`f_A>0.99`; `TTAHomogTemp` — первая T с `f_A>0.95` **и** накопленным
`Σ sqrt(0.0003·Δt·exp(−33026.640206867516/T_i)) > 3e-7` (N) или `6e-8` (Q),
`Δt=1/_dHeatRate`.

**Кривые (`_nCalType != 1`).** После CHT — ISO-выдержка: `N_iso=trunc(_dStopTime/1)`
(`_dStopTime` в asm читается как 32-bit int); индекс 0 — последний шаг CHT
(`_dAusFraISO[0]=_dAusFraCHT[last]`, `_dPeaFraISO[0]=…`, `_dFerFraISO[0]=…`,
`_dTimeISO[0]=_dTimeCHT[last]`, `_dTempISO[0]=_dTst`, f_P/f_F/флаги
продолжаются).  `_dTimeISO[i]=_dTimeISO[0]+i·1`; `dt=1 с`; `T=_dTst`.
Если `T≥TMs` — принудительно aus=1, pea=fer=0, флаги завершения; иначе —
те же PTOA/FATOA-шаги.  `temp/reaust.out`: Material type, Alloy composition
(wt%), Heating rate, Grain size (m) [входной `_dGrainSize`], Number of
heating steps, Number of iso time steps; `Label = Temp(K)^time(s)^Pearlite^
Ferrite^Austenite^Homogenised^Grain size`.  В режиме кривых печатается
CHT-таблица **последней** скорости (`_HeatingRate[-1]`).

**Второй проход вывода (Homogenised / Grain size), [Н].**  Для CHT:
`hom += sqrt(0.0003·Δt·exp(−33026.640206867516/T_i))` при `f_A[i]>0.95`
(`Δt=1/_dHeatRate`); `hom_flag=True` при `hom>3e-7` (N: `_InitMicroType==0`)
или `>6e-8` (Q: `==1`).  При `f_A[i]≥0.999`: первый раз
`grain=6+1000·(4.948e13·Δt·exp(−63900/T_i))^0.25`, `t_start=t_i`; далее
`grain=6+1000·(4.948e13·(t_i−t_start)·exp(−63900/T_i))^0.25`.  Для ISO:
`measure=hom_CHT+sqrt(0.0003·i·exp(−33026.640206867516/T_iso))` (не
накапливается; сравнивается с порогом); при первом `f_A≥0.999` в ISO
печатаемый grain становится `6.0` (ветка перезаписывает), иначе растёт от
`t_start` CHT/ISO.  Константы — §3.6.

### 3.5 Особенности/ловушки exe (воспроизведены в модуле)

1. **p=3 везде → L0 не влияет.** `L0=2.5e-9` хранится, но `L0^0=1`; для
   p≠3 формула использует `L0^(3−p)`.
2. **Порог FATOA** — `0.1` только при `_bNoCm==0`; при `_bNoCm==1` — `0.0`.
   `_bNoF==1` полностью пропускает FATOA.
3. **Aeq-потолок только в FATOA.** До гейта 0.1 `tmpA` может превысить
   `Aeq(T)`, и на шаге включения FATOA доля падает.  При dG_PA=(50,500),
   dG_FAA=(20,200), 1 K/s: f(1001.15)=0.0225808472 →
   f(1002.15)=0.0172 (Aeq(1002.15)=0.0172), т.е. малый немонотонный шаг.
   Это поведение exe, не ошибка переноса; есть тест
   `test_exe_gate_artifact_before_ferrite_stage_is_reproduced`.  Канонический
   пример подобран без артефакта — на нём f_A неубывающая на всех скоростях.
4. **`f_complete` не выставляется в FATOA.** В asm байт [EBP−0x15c] пишется
   только при инициализации (0) и в ветке `T≥TMs` (1); в отличие от
   `p_complete` (0x42e800), в FATOA записи нет.  Ghidra-псевдокод содержит
   `local_160=1` в ветке clamp, но asm этого не подтверждает — модуль следует
   asm (FATOA продолжает считать f_F→1 на каждом шаге).
5. **Первый шаг PTOA не проверяет завершение.** Если он даёт f_P≥0.999 (в
   т.ч. ровно 1.0), на следующем шаге `x=(−ln(1−f)/NG)^(1/p)`: `ln 0=−∞` в
   C → `x=+∞` → GetX=1 → p_complete=1.  Python обрабатывает `f≥1` как
   `x=+∞`; f_P не превышает 1 (GetX≤1).
6. **FATOA fac=0.99 при f_A≥0.01** (не 1−f_A).
7. **T≥TMs принудительно** aus=1, pea=fer=0 — поэтому TTAEndTemp часто равен
   первой T≥TMs (в примере 1100.15 K) для всех скоростей.
8. **CHT-хвост усекается:** при `_dTst=1150.0` последняя точка 1149.15 K.
9. **ISO:** `dt=1 с`; `t_ISO[i]=t_heat_end+i`; продолжение — с последней
   скорости нагрева (`_HeatingRate[-1]`); в режиме кривых печатается CHT
   только последней скорости (остальные — в `_dNew*` для TTA).
10. **Homogenised/Grain size** — см. §3.4: ISO-hom не накапливается; первый
    full в ISO даёт grain=6; рост зерна в CHT стартует с `Δt=1/rate`, затем
    `t_i−t_start`.
11. **[?]** единицы `k` и печатаемого Grain size, физический смысл
    констант hom/роста зерна в exe не подписаны; «Homogenised» — флаг по
    f_A>0.95 и порогу sqrt-интеграла, не строгая гомогенизация.

### 3.6 Литералы `.rdata` reaus.exe (полная таблица с hex — в JSON)

| VA | double | роль [В] |
|---:|---:|---|
| 0x4c17d0 | 1.5e-5 | D0 диффузии C |
| 0x4c17d8 | 136000.0 | Q диффузии C, Дж/моль |
| 0x4c17e0 | 0.01 | порог f_A FATOA / TTAStart |
| 0x4c17e8 | 3e-7 | порог hom N |
| 0x4c17f0 | 6e-8 | порог hom Q |
| 0x4c17f8 | 0.95 | порог f_A для hom/TTAHomogTemp |
| 0x4c1800 | −1.0 | начальное заполнение массивов |
| 0x4c1808 | 0.1 | гейт FATOA (N-структура) |
| 0x4c1810 | 0.999 | завершение PTOA |
| 0x4c1818 | 298.15 | старт CHT-сетки |
| 0x4c1820 | −8.3144 | exp D(T) |
| 0x4c1828 | 0.99 | TTAEndTemp |
| 0x4c1830 | 0.0003 | префактор hom-интеграла |
| 0x4c1838 | −33026.640206867516 | exp(−A/T) hom |
| 0x4c1840 | 4.948e13 | префактор роста зерна |
| 0x4c1848 | −63900.0 | exp(−A/T) зерна |
| 0x4c1850 | 0.25 | показатель pow зерна |
| 0x4c1858 | 1000.0 | множитель pow зерна |
| 0x4c1860 | 6.0 | аддитивный член зерна |
| 0x4c1868 | 273.15 | K→°C |
| 0x4c1870 | 3.0 | степень L0 в GetNG |
| 0x4c1878 | 8.3144 | R в dGrowthCalc |

### 3.7 Равновесные входы — `createIN`, не `reAust`

`reAust` **TDB не читает**: `_TPs`, `_TMs`, `_dPeaFraTPs`, `_dFerFraTPs`,
`_dIniAusFra`, `_bNoCm`, `_bNoF`, `_dGPA`, `_dGFAA`, `_dGTemp`, `_dTA0`,
`_dAusMFraEq0` считает `createIN` 0x426f9e через `findPhaseBoundary`,
`getSummaryOut`, `getOnePhaseInfo`, `findFractionCurve`, `findFunctionCurve`,
`iniOnePhaseInfo` (термодинамическая библиотека JMatPro).
`__TPs=min(__Tcm,__TFs)` = Ae1, `__TMs` — «massive transformation
temperature» из `findPhaseBoundary("FERRITE")`; `_dPeaFraTPs/_dFerFraTPs`
нормируются на сумму; при `_bNoCm` `Pea=0`, `_dIniAusFra=1−Fer`, при
`_bNoF` `Fer=0`.  Конкретные значения движущих сил/долей в exe не вшиты.
Модуль принимает всё это через `ReaustenitisationInputs`; опциональный
`equilibrium_phase_fractions_pycalphad` по TDB JMatPro (`databases/jmatpro/
Fe.tdb`, pycalphad) даёт только равновесные мольные доли фаз (может помочь с
`Aeq(T)`/границами), **драйв. силы `_dGPA/_dGFAA` не вычисляет и не
заменяет createIN**.  В тестах/примерах равновесные входы — синтетический
тестовый набор (явно указано в `examples.json`, README, docstring).

## 4. Конфиги и данные

`configs/jmatpro_reaus/reaconfig.json` — 16 записей `reaconfig.def`
дословно: строки 2…7, 9, 10, 12…17, 19, 20; комментарии 1, 8, 18; строки 11,
21 пустые; `source.sha256`, bytes=743, CRLF.  Наборы:
N-PTOA: p=3, Nv=1e18, k=3.0e7, L0=2.5e-9;
N-FATOA: p=3, Nv=1e18, k=1.0e7, L0=2.5e-9;
Q-PTOA: p=3, Nv=5.0e20, k=3.0e7, L0=2.5e-9;
Q-FATOA: p=3, Nv=5.0e20, k=2.0e7, L0=2.5e-9.
Комментарий строки 1: «Two sets of parameters, N for normalised and Q for
quenched & tempered.»  Строки 8 и 18 — закомментированные альтернативные
`N-FATOA-k=1.75e+8`, `Q-FATOA-k=2.0e+8` (в модель не входят; активны
1.0e7 и 2.0e7).

`reaus_model.json`: 22 double-литерала с VA/hex/значением/ролью, 38 глобалов
с VA/типом/ролью, 10 функций с VA/диапазоном/ролью, `dGrowthCalc`,
`GetNG`, `GetX`, `dLinInter`, пошаговый `algorithm_ru`, `equilibrium_inputs_ru`,
`open_questions_ru`.  `_manifest.json`: attribution, exporter, counts, sha256
файлов и сырых источников.  Полные REA-ответы/2399 `.c` — `_to_delete/
wave27_z/rea_tmp/`; доказательства в `results/wave27_z/evidence/ghidra/`.

## 5. Примеры чисел

`results/wave27_z/examples.json|txt`, скрипт `scripts/demo_reaus.py`.
**Равновесные входы — синтетический тестовый набор** (не выгрузка JMatPro):
Ae1=1000 K, полный аустенит=1100 K; исходно 25% перлита + 75% феррита;
ΔG_PA(T): 30→300 Дж/моль на [1000,1100] K; ΔG_FAA(T): 10→100;
Aeq(T): 0→0.4→1 на [1000,1050,1100] K; скорости нагрева 1/10/100 K/s;
Tst=1150 K; выдержка 3600 с при 1060 K (последняя скорость 100 K/s).

* `D(1000 K)=1.1810422172944213e-12` м²/с; `D(1200)=1.8039994255798224e-11`.
* `dGrowthCalc(3e7, D(1000), 1000, 1000)=4.2614339602175315e-06`.
* `GetX(NG=1,x=1,p=3)=0.6321205588285577`.
* CHT 100 K/s: T≈1040.15 K → f_A=0.0024918206223, перлит=0.2475081794,
  феррит=0.75; T≈1060.15 K → f_A=0.0321328930, перлит=0.2178672928,
  феррит=0.7499998142; T≈1080.15 K → f_A=0.1683588277,
  перлит=0.0818342704, феррит=0.7498069019.
* CHT 10 K/s: T≈1020.15 K → f_A=0.0523681268, перлит=0.1976378462,
  феррит=0.7499940270; T≈1060.15 K → f_A=0.3483477855,
  перлит=0, феррит=0.6516522145.
* CHT 1 K/s: T≈1000.15 K → f_A=0.0005469752, перлит=0.2494530248,
  феррит=0.75; T≈1100.15 K → f_A=1, grain=7.3101682, hom=False;
  T≈1140.15 K → f_A=1, hom=True, grain=11.4838547.
* TTA: 1 K/s → start=1002.15 K, end=1100.15 K, homog=1140.15 K;
  10 K/s → 1014.15 / 1100.15 / None; 100 K/s → 1051.15 / 1100.15 / None.
* ISO при 1060 K после нагрева 100 K/s до 1060 K: старт (t=7.61 с)
  f_A=0.0288277475, перлит=0.2211723053, феррит=0.7499999472;
  через 1 с (t=8.61 с) f_A=0.2577768050, перлит=0, феррит=0.7422231950;
  к 10 с — f_A=0.52 (Aeq(1060)), феррит=0.48.
* Монотонность: T↑ вдоль CHT и при фиксированной выдержке t — f_A не
  убывает (на каноническом входе строго растёт до потолка); t↑ при 1060 K —
  полнее; T↑ (1020→1080 K, фиксированное время) — f_A 0.16, 0.24, 0.32,
  0.40, 0.52, 0.64, 0.76; быстрее нагрев (1→10→100 K/s) при T≈1060.15 K —
  меньше f_A: 0.5218 > 0.3483 > 0.03213.  Малый немонотонный шаг до гейта
  0.1 — см. §3.5 п.3 (отдельный тест).

## 6. Тесты

`tools/test_jmatpro_reaus.py` — 23 теста: манифест/атрибуция/sha256
источников и выходов; 16 записей reaconfig, строки/комментарии/сырые k;
4 набора параметров и ошибки; 22 литерала с VA/hex; 10 функций и адреса
глобалов; D(T) и Аррениус; dGrowthCalc и порядок аргументов; GetNG/GetX и
обращение x; dLinInter (интерполяция/экстраполяция/нисходящая сетка);
hom/grain формулы; контрольные числа CHT (3 скорости); TTA; ISO; монотонность
(T↑/t↑/скорость); артефакт гейта exe; N vs Q; `_bNoF`/`_bNoCm`; первый шаг
по замкнутой формуле; ошибки входа; согласованность results/examples;
хеши источников; наличие опционального pycalphad-помощника.

Итоговые строки (полные логи — `results/wave27_z/test_*.txt`):

```
$ python -B -X utf8 -m pytest tools/test_jmatpro_reaus.py -q
23 passed in 0.86s

$ python -B -X utf8 -m pytest tools/test_version_consistency.py -q
152 passed in 0.64s
```

`tools/test_version_consistency.py`: счётчик нагрузки 131 → 135
(+`app/thermogar_jmatpro_reaus.py` и 3 JSON в `configs/jmatpro_reaus/`),
комментарий дописан осознанно; новых TDB/БД в нагрузке нет.  Число passed
выросло 148 → 152 (добавленные файлы нагрузки проверяются тестом).

## 7. Правила (tasks/RULES.md)

* В `main` не сливалось; основной каталог `D:\Pets\ThermoGar` не менялся
  (только чтение и `git worktree add`); ветка `wave27-reaus`.
* Байты существующих `databases/` не менялись (`git diff main -- databases/`
  пуст); TDB/CDB/паспорта не трогались.
* Тексты экрана, версия, установщик, UI, лицензии не менялись
  (`git diff main -- app/ThermoGar_app.py docs packaging licenses` пуст).
* Ничего не удалено: временные REA-логи, `reAust.json` (27 МБ), 2399 `.c`
  decompile-all, журнал/индекс, черновой `proto.py` — 2409 файлов по описи (+ сама опись = 2410), 34.3 МБ —
  в `_to_delete/wave27_z/` с `inventar_sha256.txt` и `README.md`; они вошли в
  коммит кода как временные.
* `results/wave27_z/hashes.sha256` — 24 строки sha256 для кода, JSON, тестов,
  логов, доказательств и README.
* Тяжёлые вычисления не запускались: Ghidra-вызовы — по одному (REA CLI,
  function reAust ≈186 с, decompile-all в фоне); расчёт модели/тесты — доли
  секунды.

## 8. Git (на момент оформления отчёта)

Коммит с кодом, конфигами, тестами, результатами, доказательствами и
`_to_delete/`: **`e688de4a2f0264561461d4c1f0d59a0da43cf0c4`** (`e688de4a`).
Этот отчёт и строка реестра — последний docs-коммит ветки.

```
$ git log --oneline -5
e688de4a feat(27-Z): JMatPro 7 reaustenitisation model from reaus.exe, configs, tests, evidence
68b5a6b4 docs(27-Zh): report, register row and final results
05b0f872 feat(27-Zh): JMatPro 7 temper model from temper.exe, configs, tests, evidence
ab534d16 docs(27-E): report, register row and final results
d683399a feat(27-E): JMatPro 7 SFE/APB, LSW coarsening and fatigue models, configs, tests, evidence

$ git status --short
 M tasks/REGISTER.md
?? tasks/WAVE27_Z_REPORT.md
```

Эти две позиции входят в последний docs-коммит ветки `wave27-reaus`; после
него `git status --short` пуст.  Хеш docs-коммита — в `git log` ветки и в
ответе исполнителя.  Ветка пушится после последнего коммита.

## 9. Где смотреть

* `results/wave27_z/README.md` — опись, команды, ключевые числа;
* `results/wave27_z/reverse_reaus.md` — полный разбор: аргументы
  dGrowthCalc, KJMA/Avrami, алгоритм, ловушки, неизвестное;
* `results/wave27_z/evidence/ghidra/` — псевдокод Ghidra 12.2 (reAust,
  dGrowthCalc, GetNG, GetX, dLinInter, _main, readGUI, createIN), asm reAust,
  README об артефактах/неточностях;
* `results/wave27_z/examples.json|txt`, `scripts/demo_reaus.py`;
* `results/wave27_z/test_jmatpro_reaus.txt`,
  `test_version_consistency.txt`, `hashes.sha256`;
* `configs/jmatpro_reaus/` — `reaconfig.json`, `reaus_model.json`,
  `_manifest.json`; `tools/jmatpro_reaus_export.py`;
* `app/thermogar_jmatpro_reaus.py`, `tools/test_jmatpro_reaus.py`,
  `tools/test_version_consistency.py`.

## 10. Что осталось / неизвестно

* Как закрытая термодинамическая библиотека JMatPro (через `createIN`)
  вычисляет `_dGPA/_dGFAA` — **[?]**; в `reaus.exe` формул для них нет,
  TDB он не читает.  В модуле они — явные входы; pycalphad-помощник даёт
  только равновесные доли фаз.
* Единицы `k` (1/м? мобильность?) и печатаемого Grain size в коде не
  подписаны — **[В]/[?]**; `dGrowthCalc` формально даёт скорость, если k
  имеет размерность 1/м.
* `L0` при p=3 численно неактивен; для p≠3 — характерная длина [В].
* Физический смысл констант hom/роста зерна (33026.64, 0.0003, 4.948e13,
  63900, 0.25, 6, 1000) и критерия «Homogenised» — **[?]**; воспроизведены
  как в коде [Н].
* Численная сверка с запущенным лицензионным JMatPro не выполнялась: exe не
  запускался (`hp`-лицензия, правило проекта).  Контрольные числа — расчёт
  ThermoGar по восстановленным формулам; равновесные входы примеров —
  синтетические, не выгрузка JMatPro.
* Полный layout `GUI.in` и внутренние thermo-функции `createIN` не
  восстанавливались: нужные для reAust входы установлены по обращениям к
  глобалам [Н].
* В `reAust` p≠3 не встречается; ветка `_InitMicroType` не 0/1 оставляет
  конфигованные поля −1.0 — модуль такое отвергает.
