# Волна 27-Д — flow stress JMatPro 7 (кривая течения, DDG/DDC)

Дата работы: 17.12.2026. Worktree `D:\Pets\ThermoGar-w27d`, ветка
`wave27-flow`, база `main` = `bb7969a`. В `main` ничего не сливалось;
основной каталог `D:\Pets\ThermoGar` и установленная программа не менялись.

## Коротко

* Модель восстановлена **статически** из `ttpcn.exe` (sha256
  `10c427c82b085f6a76cfcf3802065e7bf3c377fc3dced94bc3e44e9cb96ae6a7`, 2 554 659
  байт), `heist.exe` (`7e23196bc8ed228c5f897d1cc4a2bdea8f621f860e2f3165e350ce60f4ee9209`,
  1 814 086 байт) и `fcreep.exe` (`0392a5214fec6427c52fc766ef58a8e79d9db2c1917239dfdaca0be03717e824`,
  1 396 817 байт) через REA 6.9.0 + Ghidra 12.2. exe не запускались.
* **DDG** (`ttpcn.exe` `dStressStrain`, VA 0x405718): упругая ветвь
  `E·ε` до `ε_el=σ0.2/(1000E)`, затем
  `K·(ε−ε_el+ε0)^n`, `K=σ0.2/ε0^n`, `n` из sh.cfg с T-фактором, затем
  `·(ε̇/3.33e-5)^m`, `m` из srs.def. ε_f — только флаг, не обрезка.
* **dHTSol** (`heist.exe` VA 0x42ae0e): высокотемпературная прочность
  твёрдого раствора; второй double — эталонная прочность, НЕ температура;
  `α,β,AE` из `str_comp.def`, формула
  `X−(1−exp((AE/−8.314)(1/298.15−1/T)))·(αX+β)`.
* **Flow_Stress.CDB** (303 PAR `F_S`) внесён в
  `configs/jmatpro_flow/flow_stress_cdb.json`; RT-прочность твёрдого раствора
  считается CEF-суммой (§2.3, статус **[В]**).
* **DDC** — обращение вторичной скорости ползучести 27-В (бисекция);
  в `heist.exe` `runHighTemp` конкурируют `min(Deform, Creep)`, причём
  Deform умножен на `(ε̇/3.33e-5)^m`.
* Новый модуль `app/thermogar_jmatpro_flow.py`, JSON
  `configs/jmatpro_flow/` (5 JSON + `_manifest.json`), экспортёр
  `tools/jmatpro_flow_export.py`, тесты `tools/test_jmatpro_flow.py`.
* Тесты: **`tools/test_jmatpro_flow.py` — 21 passed in 1.53s**;
  **`tools/test_version_consistency.py` — 134 passed in 0.67s** (нагрузка
  110 → 117: +модуль и 6 JSON, счётчик и комментарий обновлены осознанно).
* `databases/` (байты), тексты экрана, версия, установщик, лицензии, UI не
  трогались. Удалений не было — `_to_delete/wave27_d/` не понадобился.
* Подробности и адреса — `results/wave27_d/reverse_flow_exe.md`; числа —
  `results/wave27_d/examples.txt`; тексты Ghidra — `results/wave27_d/evidence/`.

## 1. Источник, разрешение, атрибуция

Основание — разрешение владельца на использование данных JMatPro 7 с
атрибуцией в руководстве пользователя (`JMatPro Reverse`,
`PERENOS_FUNKCIONALA.md` §3; уже применено в 27-Б/27-В/27-Г). Поле
`attribution` есть в каждом JSON и в манифесте: «JMatPro 7, Sente Software
Ltd. (configs/srs.def, configs/str_comp.def, configs/sh.cfg,
dbs/property/Flow_Stress.CDB; constants transcribed from ttpcn.exe,
heist.exe and fcreep.exe). The right holder allowed use of the data in
ThermoGar with attribution in the user guide …». Тексты руководства/экрана в
этой волне по заданию не редактировались; атрибуция в руководстве — отдельное
действие при подключении в UI.

| Артефакт | Размер | sha256 |
|---|---:|---|
| `configs/srs.def` | 677 | `7681aa4667eccacb35f07836e81092505e196de472ff634d93bccf81dada3b98` |
| `configs/str_comp.def` | 4 523 | `ee188abf1b8367449676c631a260eb483e6cb6a486c0906ef94697da5edb899c` |
| `configs/sh.cfg` | 4 346 | `f902d609b7f52fc6260ee20b98e2a9e417c6a7f49be73cda28299762b81e9208` |
| `dbs/property/Flow_Stress.CDB` | 23 520 | `24b12734a55aa2e7dff1d78da9ef9f6dd3f311ce8c314217634c5af6932a2e22` |
| `property_cdb_full.json` (извлечённый Flow_Stress) | 13 220 312 | `69f11a72b1019353b158c307f305fc1c5ae4b20a2b1875ee4f5a8cc6820bf166` |
| `ttpcn.exe` | 2 554 659 | `10c427c82b085f6a76cfcf3802065e7bf3c377fc3dced94bc3e44e9cb96ae6a7` |
| `heist.exe` | 1 814 086 | `7e23196bc8ed228c5f897d1cc4a2bdea8f621f860e2f3165e350ce60f4ee9209` |
| `fcreep.exe` | 1 396 817 | `0392a5214fec6427c52fc766ef58a8e79d9db2c1917239dfdaca0be03717e824` |

Дополнительно прочитаны `OTCHET_DOKI.md`, `OTCHET_KOD.md`, `OTCHET_TEKST.md`,
`SVODKA.md`, `PERENOS_FUNKCIONALA.md`, `Flow_stress_curve.pdf` (текст
`extract/docs/pdf_text/Flow_stress_curve.txt`), `DSS.pdf` (раздел о
твёрдом растворе) и `Al_Casting_Strength.pdf` (Eq. 9).

**Наблюдение:** файлов `srs.exe` и `str_comp.exe` в `D:\JMatPro7` нет.
`srs.def`/`str_comp.def` — только текстовые конфиги. Упомянутые в задании
«srs.exe/str_comp» как модули не существуют; flow stress реализован в
`ttpcn.exe`/`heist.exe`/`fcreep.exe`, см. §2 и `reverse_flow_exe.md` §0–4.

## 2. Какая модель реализована

Обозначения: σ, σ0.2, K — МПа; E — ГПа; T — K; ε, ε̇ — 1 и 1/с.

### 2.1 DDG — `ttpcn.exe` `dStressStrain` 7-арг (VA 0x405718)

```
n0 = CoefA[mat]·exp(CoefB[mat]·σ0.2)                         # getWHCoeff 2-арг, 0x4021be
n  = max(1e-4, n0·f(T))                                      # getWHCoeff 3-арг, 0x402346
     f(T)=1 при T<298.15; иначе 1+CoefD·(T−298.15)+CoefE·(T−298.15)²
ε_f = FStrA[mat]·n0/(1−n0) + FStrB[mat]                      # GetU_Str 0x4bec10 = x/(1−x)
K   = σ0.2 / 0.002^n                                          # 0x406059..0x40607d
ε_el = σ0.2 / (1000·E_GPa)                                    # 0x406083..0x406091
σ_base = E_GPa·1000·ε                          если ε ≤ ε_el  # 0x4060a9..0x4060b7
       = K·(ε − ε_el + 0.002)^n                иначе        # 0x4060bc..0x4060ec
флаг = ε > ε_f                                                # печать; НЕ обрезка
σ = σ_base · (ε̇ / 3.33e-5)^m                                 # 0x406164..0x406190
```

`m` — `StrainRateSensitivity` структуры из srs.def (FCC-FE 0.035, BCC-FE
0.018, FCC-NI/CO 0.01, BCC-TI 0.018). Константы: ε0=0.002 (0x50a340),
опорная ε̇=3.33e-5 (0x50a350), множитель 1000.0 (0x50a348), −1.0
(0x50a338). Ассемблер — в `evidence/ttpcn_dStressStrain_0x405718.asm.txt`.

`σ0.2` можно задать прямо (режим «Yield Stress»); ttpcn при ином режиме
конвертирует YS/TS/H через `getSHValue` (sh.cfg, Newton) — в наш модуль
передаётся уже σ0.2 в МПа, конвертация TS/H не дублируется.

### 2.2 dHTSol — `heist.exe` VA 0x42ae0e (`str_comp.def`)

Второй double — **эталонная прочность X (в exe Па)**, не температура.
`α, β, AE` — средние по элементам; вес — атомная доля; нормировка на
`Σ f_i` только по элементам с `AE_i ≠ 0`. Умолчания 0.65 / 100.0 МПа /
3500.0 (0x50d128/130/138). Фаза нормализуется: FCC-NI/FCC-FE/FCC-CO → `FCC`,
BCC-FE/BCC-TI без изменений (HCP-TI dHTSol не обрабатывает). Для BCC-FE при
доле Fe (или FE) ≥ 0.99 — принудительно α=0.75, β=0, AE=5000
(0x50d140/148/150).

```
arg = (AE / −8.314)·(1/298.15 − 1/T)          # −8.314 0x50d160; 1/298.15 0x50d168
σ(T) = X − (1 − exp(arg))·(α·X + β·1e6)        # Па; в МПа: β без 1e6
```

Наша `high_temperature_solid_solution_strength(T, X_МПа, phase, elements,
fractions)` возвращает МПа. Полный `dHTSol`-overload 0x42bb94 (с
выделениями) не реализован.

### 2.3 Flow_Stress.CDB — `F_S` (CEF-сумма, статус [В])

303 PAR: 166 числовых, 137 ссылок `FS_UN_ASS` (FUN `+0.0`), 3 фазы, 2 FUN,
2 степени (298 degree0 + 5 degree1). Таблица T-независима в 273.15–6000 K.
Вес CEF: произведение долей подрешёток; для пары в группе —
`y_i·y_j·(y_i−y_j)^degree`. Прочность твёрдого раствора:
`σ_RT = Σ w_PAR·F_S(PAR)`. Чистые фазы: FCC-Fe 85, BCC-Fe 36, HCP-Ti 79 МПа;
316L (FCC_A1, `site_fractions` 27-Б): 194.641513095 МПа (900 °C) и
202.016251061 МПа (1100 °C), 23 ненулевых члена.

Это **вывод [В]** по статьям JMatPro (DSS.pdf: две базы твёрдого раствора —
flow stress и Hall–Petch, «pure metals + pairwise mixing»;
Al_Casting_Strength.pdf Eq.9 `σ=Σx_iσ_i+ΣΣx_ix_jΩ_ij`) и по формату CDB,
общему с 27-Б. Трассировки вызова в exe нет: `heist.exe` строку
`Flow_Stress` не содержит; `ttpcn.exe` держит `Flow_Stress.CDB` только в
таблице `checkDbs`; JMatPro.exe (15 МБ, без COFF-символов) не разбирался.
Поэтому «RT solid solution contribution» в `strength.in` heist только
печатает готовым числом. В модуле `solid_solution_flow_stress` используется
как `reference_strength_mpa` для dHTSol — цепочка правдоподобна (316L
194.6→90.2 МПа при 900 °C), но не сверена с GUI.

### 2.4 DDC и конкуренция механизмов (`heist.exe` `runHighTemp` 0x40d3ae)

`runHighTemp` читает sh.cfg, srs.def, str_comp.def, creep.def, diffusion.def
и `temp/strength.in`; пишет `temp/strength.out`. В нём:
* «Deform» (DDG) = dHTSol(T, X, phase, elements, fractions)·доля фазы, затем
  `·(ε̇/3.33e-5)^m` (псевдокод runHighTemp, строка 7842; m из srs.def);
* «Creep» (DDC) = `dCreepStrCalc` (creep.def/diffusion.def; перегрузки
  0x4013de…0x40afc4, `dCreepRate_to_dStress` 0x40c65a);
* выбирается **меньшая** из «Deform» и «Creep» (строки 7856–7885), по ней —
  YS, TS, VPN; печатаются колонки `YS (MPa)`, `TS (MPa)`, `VPN`,
  `Creep (MPa)`, `Deform (MPa)` (+ Gamma Prime/Gamma" для Ni/Co).

В ThermoGar:
`ddc_stress_from_rate(structure,T,ε̇,composition,...)` — численное обращение
вторичной скорости ползучести 27-В (`creep_rate`), бисекция по σ
(`invert_rate`; для 316L 900 °C σ=100 МПа ↔ rate=2.204122094244661e-8 1/с
воспроизведено до 1e−7 относительно). `controlling_strength(deform,creep)`
= min. Это не побайтовый порт `dCreepStrCalc`: heist-функция не
декомпилирована построчно, но использует те же creep.def/diffusion.def, что
и 27-В.

### Расхождения exe с документацией/сводкой

1. **PDF Eq.5 `σ=K·ε^n·ε̇^m`, `K=σ0.2/ε0^n`, `n=a·exp(−b·σ0.2)`** — в
   ttpcn сверх этого: упругая ветвь `E·ε` до `ε_el=σ0.2/(1000E)`, сдвиг
   пластической ветви `ε−ε_el+ε0`, T-поправка к n (CoefD/E; T<298.15 → 1),
   кламп n≥1e−4, отдельный n0 (без T) для ε_f, множитель скорости на обеих
   ветвях, ε_f — только флаг. В PDF нет T-зависимости n, ε_el и сдвига ε0.
2. **`CoefC` (log-член sh.cfg)** в flow stress не участвует — он для
   YS↔TS/Hardness (`getSHValue`).
3. **`n` в K — T-исправленный** (3-арг getWHCoeff), а n0 в ε_f — без T.
4. **DDC — не `K·ε^n·ε̇^m`.** Это отдельная ветка ползучести; в heist
   конкурирует min(Deform, Creep) по сетке T×ε̇, а не одна формула.
5. **`dHTSol`: второй double не температура**, а эталонная прочность;
   `str_comp.def` Alpha/Beta/AE — не `α+β·exp(−Q/RT)`, а коэффициенты
   `X−(1−exp((AE/−8.314)(1/298.15−1/T)))·(αX+β)`; нормировка только на
   сумму долей с AE≠0, умолчания и pure-Fe override.
6. **Две реализации `dStressStrain`:** ttpcn (7-арг, с `ε̇^m`, ветка
   ε≤σ0.2/(1000E)) и fcreep (6-арг: ветка ε≤0.002, деление на 1+ε,
   без `ε̇^m`; `dDStressStrain` 0x4052e4 — сумма по фазам). Для flow stress
   матрицы — ttpcn; fcreep-вариант документирован как `fcreep_true_stress`.
7. **Карты alloy→structure различаются:** `srs.def` General Steel→BCC-FE
   (m=0.018), `str_comp.def` General Steel→FCC-FE. В heist для General Steel
   отдельная логика (аустенитное состояние → FCC-FE m=0.035). Наш простой
   API буквально следует srs.def; это ограничение.
8. **`FCC` vs `FCC-FE`:** блок параметров str_comp.def зовётся `FCC`, карта
   сплавов — `FCC-FE`; dHTSol нормализует FCC-*→`FCC`. `HCP-TI` в
   str_comp.def есть, но dHTSol(HCP-TI) не обрабатывает; для Titanium Alloy
   heist зовёт `dTiStrength` (0x41f0fa), не восстановлена.
9. **`Flow_Stress.CDB`** heist не читает; его роль RT-прочности — вывод [В].
10. **BCC-FE Fe≥0.99 override** (0.75/0/5000) в документации не описан;
    найден в ассемблере dHTSol.

Подробный разбор с адресами и цитатами — `results/wave27_d/reverse_flow_exe.md`;
сами тексты Ghidra — `results/wave27_d/evidence/`.

## 3. Параметры: откуда и где

| Файл `configs/jmatpro_flow/` | Содержимое | Счётчики |
|---|---|---|
| `srs.json` | alloy→structure (9), структура→StrainRateSensitivity (5) | 14 активных записей, 26 строк |
| `str_comp.json` | 11 alloy-карт, 4 области (BCC-FE 15, FCC 15, HCP-TI 16, BCC-TI 16 элементов), Alpha/Beta/AE | 186 записей, 62 элемента×области, дублей нет |
| `sh_cfg.json` | 10 сплавов × (CoefA–E, FStrA/B, maxValue-Yield/Hardness/Tensile) | 100 записей |
| `flow_stress_cdb.json` | Flow_Stress.CDB: FUN 2, PAR 303, PHASE 3, CONST 3; числовые значения и ссылки | 166 чисел + 137 FS_UN_ASS=0; degree0 298 / degree1 5 |
| `model_constants.json` | константы и адреса ttpcn/heist/fcreep, единицы, примечания | — |
| `_manifest.json` | схема, атрибуция, sha256/размеры 5 JSON и сырья (configs+exe+CDB) | 6 файлов всего |

`tools/jmatpro_flow_export.py` читает сырые `srs.def`, `str_comp.def`,
`sh.cfg`, `Flow_Stress.CDB` (через `extract/json/property_cdb_full.json`,
значения без изменения) и пишет JSON детерминированно. Тест проверяет
побайтовое совпадение повторного экспорта. Экспортёр также сохраняет
`raw`, номера строк, комментарии и сырые `entries` (можно проверить источник
каждого числа).

## 4. Числа

**SFE=0.05 Дж/м² и σp=0 — явно тестовые входы** для DDC (SFE в 27-Б нет);
это не свойства 316L. RT-прочность твёрдого раствора — расчёт по CEF [В],
не выгрузка JMatPro. Все числа — расчёт ThermoGar по восстановленным
формулам, не вывод JMatPro.

### 4.1 Чистый BCC Fe, dHTSol

T=1000 K, X=300 МПа, α=0.75, β=0, AE=5000 (override): **σ=129.620328521 МПа**;
при T=298.15 → 300 МПа. F_S(BCC_A2,Fe:VA)=36 МПа.

### 4.2 316L на равновесии 27-Б (FCC_A1)

| T | E, ГПа | F_S CEF, МПа | dHTSol σ_y, МПа | n | K, МПа | ε_el | ε_f |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 900 °C (1173.15 K) | 127.640827 | 194.641513 | **90.179298** | 0.192024487 | 297.423434 | 0.000706508 | 0.472387404 |
| 1100 °C (1373.15 K) | 111.661797 | 202.016251 | **92.004043** | 0.113317387 | 186.057483 | 0.000823953 | 0.470835651 |

dHTSol-средние для 900 °C: α=0.532382951, β=83.8452559 МПа,
AE=2707.590845 Дж/моль (weight_sum=1); для 1100 °C — α=0.531882887,
β=83.9375621, AE=2707.945477.

При ε=0.1, ε̇=3.33e-5 1/с:

| T | DDG (Deform), МПа | DDC (Creep) при 3.33e-5, МПа | min / механизм |
|---:|---:|---:|---|
| 900 °C | **191.611905** | 466.360637 | DDG/deform 191.611905 (и при yield 90.179298) |
| 1100 °C | 143.517595 | **89.745655** | DDC/creep 89.745655 (и при yield 92.004043 vs 89.745655 → DDC) |

DDG 900 °C, ε=0.1: ε̇=0.001 / 1 / 100 1/с → 215.842489 / 274.876075 /
322.951229 МПа. ε↑ при ε̇=3.33e-5: 0.0005→63.820414; 0.000706508→90.179298;
0.001→92.581883; 0.002→99.244046; 0.01→125.739151; 0.05→168.141745;
0.1→191.611905; 0.2→218.621790; 0.4→249.591735; 0.6→269.745608 (флаг
ε>ε_f=True, напряжение не обрезано).

DDC-инверсия 27-В: 900 °C rate(100 МПа)=2.20412209424e−8 → σ=99.999999996 МПа
(33 итерации); 1100 °C rate(100 МПа)=5.56962234417e−5 → 99.999999996 МПа.
fcreep-истинное (900 °C, ε=0.1): 174.192641212 МПа (≠ ttpcn/1.1).

Всё — в `results/wave27_d/examples.json|txt`; скрипт —
`results/wave27_d/scripts/demo_flow.py`.

## 5. Тесты

Окружение: `D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe` (Python 3.11.9,
pytest 9.1.1), `PYTHONHASHSEED=0`, `-B -X utf8`. Запуск из
`D:\Pets\ThermoGar-w27d`:

```powershell
& $py -B -X utf8 -m pytest tools\test_jmatpro_flow.py -v
& $py -B -X utf8 -m pytest tools\test_version_consistency.py -q
```

Итоговые строки:

* `tools/test_jmatpro_flow.py` — **21 passed in 1.53s**
  (`results/wave27_d/test_jmatpro_flow.txt`). Покрытие: схемы/атрибуция/
  счётчики; sha256 манифеста и сырья; srs.def (m, карты, расхождение General
  Steel); str_comp.def (α/β/AE, регистр, области); sh.cfg; Flow_Stress.CDB
  (значения, degree1, FS_UN_ASS=0); воспроизводимый экспорт; константы/
  адреса exe; n и ε_f (независимые формулы, T-фактор, кламп 1e−4); dHTSol
  (pure-Fe override, T=298.15 identity, 316L средние и σ_y, T↑→σ↓,
  HCP-TI [В]); CEF F_S (чистые фазы, влияние C, 27-Б 316L); DDG
  контрольные числа 316L 900 °C, упругая ветвь/непрерывность, монотонность
  ε↑→σ↑, ε̇↑→σ↑, T↑→σ↓, флаг ε_f; отличие fcreep-варианта; invert_rate;
  DDC-инверсия 27-В (900/1100 °C, монотонность); min(Deform,Creep);
  ошибки входа.
* `tools/test_version_consistency.py` — **134 passed in 0.67s**
  (`results/wave27_d/test_version_consistency.txt`). 127 прежних + 7 новых
  параметризаций (модуль и 6 JSON); `assert len(payload) == 117` с
  комментарием 27-Д (110 → 117, +1 модуль, +6 JSON). Версия/тексты/
  установщик не менялись.
* Дополнительно (не в логах): совместный прогон
  `test_jmatpro_flow.py test_jmatpro_creep.py test_jmatpro_ttt.py
  test_version_consistency.py -q` — **211 passed in 9.72s**.

## 6. Соответствие правилам

* `tasks/RULES.md`: в `main` не слито, коммит и пуш — в ветке `wave27-flow`;
  `git log`/`git status` — §8. После финального docs-коммита ветка
  запушена (хеш — в ответе и в `git log`).
* Ничего не удалялось; `_to_delete/wave27_d/` не понадобился (временные
  файлы анализа лежали вне worktree, в `D:\Pets\w27d_scratch`, и в git не
  входят).
* Байты `databases/` не менялись: `git diff --stat main -- databases/` пуст;
  в этой волне `databases/` вообще не трогались.
* Тексты экрана, версия, установщик, UI, лицензии не трогались.
  `configs/` пополнился только `configs/jmatpro_flow/` (6 JSON), `app/` —
  только новым модулем; поэтому счётчик нагрузки изменён осознанно.
* Источники: используются только разрешённые данные владельца JMatPro 7,
  текстовые конфиги и наши результаты 27-Б; SFE/σp не выдуманы — явные
  входы. «Общеизвестных» чисел без источника не подставлялось.
* Тяжёлых расчётов (pycalphad, приложение, exe JMatPro) не запускалось;
  тесты лёгкие (<2 с), равновесия 316L взяты готовыми из 27-Б.

## 7. Что осталось / неизвестно

1. **Нет независимого эталона JMatPro.** exe не запускались; сверки с
   GUI/выгрузками JMatPro для 316L/Ti/Ni нет. Все числа — расчёт ThermoGar
   по статически восстановленным формулам.
2. **Flow_Stress.CDB** внесён, но его использование как RT-прочности
   твёрдого раствора — вывод [В] (CEF+статьи DSS/Al-Casting). Трассировки,
   где GUI считает это число из F_S, нет; `heist.exe` его не читает.
   Независимая проверка CEF-суммы (особенно degree1 Редлих–Кистер) не
   делалась.
3. **Полный high-temp strength** в heist включает γ′/γ″ (`dCalcAPBE`,
   `MyPPT`), `dTiStrength` для Ti, перегрузку `dHTSol` 0x42bb94, особые
   ветки General Steel/HEA, расчёт TS/VPN — это не портировано. Модуль даёт
   лишь твёрдый раствор (FCC/BCC, HCP-TI — [В]-расширение).
4. **DDC** — обращение вторичной ползучести 27-В; побайтовый порт
   `dCreepStrCalc` heist и многоматричных веток не делался. Полная кривая
   DDC (первичная/третичная стадии, `fcreep.exe` `strain_calc`) не
   реализована. SFE для FCC — обязательный тестовый вход.
5. **General Steel** в srs.def→BCC-FE, а в heist m выбирается по состоянию
   (FCC-FE 0.035 для аустенитного). API следует буквальной карте srs.def.
6. **fcreep.exe** 6-арг dStressStrain и `dDStressStrain` восстановлены и
   документированы, но основной API использует ttpcn-вариант; `strain_calc`,
   полная кривая ползучести и `fcreep.in` не портированы.
7. Семантика `β`/`AE` вне формулы не проверялась; `Flow_Stress.CDB`
   T-диапазон 273.15–6000 K не проверяется при вызове CEF-суммы (значения
   T-независимы). dHTSol ниже 298.15 K не клампится (в getWHCoeff n — да).

## 8. Git (на момент оформления отчёта)

Коммит с кодом, конфигами, тестами и `results/wave27_d/` уже в ветке:
`d43861e feat(27-D): JMatPro 7 flow stress model from ttpcn/heist, configs,
tests, evidence`. Этот отчёт и строка реестра — последний docs-коммит ветки.

```
$ git log --oneline -5
d43861e feat(27-D): JMatPro 7 flow stress model from ttpcn/heist, configs, tests, evidence
bb7969a docs(27-G): report, register row and final results
f584d1b feat(27-G): JMatPro 7 steel TTT/CCT Kirkaldy model, configs, tests, evidence
1f18da7 docs(27-V): report, register row and final results
e079803 feat(27-V): JMatPro 7 creep model from creep.exe, configs, tests, evidence

$ git log --oneline main..HEAD
d43861e feat(27-D): JMatPro 7 flow stress model from ttpcn/heist, configs, tests, evidence

$ git status --short
 M tasks/REGISTER.md
?? tasks/WAVE27_D_REPORT.md
```

Эти две позиции входят в последний docs-коммит ветки `wave27-flow`; после
него `git status --short` пуст. Хеш последнего коммита — в ответе
исполнителя и в `git log` ветки. Ветка запушена после финального коммита.

## 9. Где смотреть

* `results/wave27_d/README.md` — опись, команды, ключевые числа;
* `results/wave27_d/reverse_flow_exe.md` — восстановленная модель, адреса,
  hex-константы, расхождения, неизвестное;
* `results/wave27_d/examples.json|txt` — контрольные числа и промежуточные
  величины; `results/wave27_d/scripts/demo_flow.py` — их расчёт;
* `results/wave27_d/evidence/` — тексты декомпиляции Ghidra (dStressStrain
  pseudo+asm, getWHCoeff, GetU_Str, dHTSol, heist runHighTemp excerpts,
  fcreep-вариант);
* `results/wave27_d/test_jmatpro_flow.txt`,
  `results/wave27_d/test_version_consistency.txt` — логи;
* `results/wave27_d/hashes.sha256` — sha256 кода, конфигов, тестов,
  результатов и evidence;
* `configs/jmatpro_flow/` — JSON и манифест;
* `app/thermogar_jmatpro_flow.py`, `tools/jmatpro_flow_export.py`,
  `tools/test_jmatpro_flow.py` — код, экспортёр, тесты.
