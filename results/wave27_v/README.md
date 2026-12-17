# Волна 27-В — ползучесть JMatPro 7 (creep)

Worktree `D:\Pets\ThermoGar-w27v`, ветка `wave27-creep` от `main` = `8255b35`.
В `main` не сливалось. Дата работы: 17.12.2026.

## 1. Что сделано

* Восстановлена по `creep.exe` (sha256
  `e56001fc0ddb96245b8bf7753cdf012982aeaad15944ecb6e20052a7c7c79c72`) и
  конфигам JMatPro 7 модель: вторичная скорость ползучести, back-stress,
  эмпирическая поправка, композиционные/температурные множители, Single
  Crystal, General Steel (FCC-FE-GS), время до разрушения. Детали, адреса
  функций и расхождения со сводкой — [reverse_creep_exe.md](reverse_creep_exe.md).
* Параметры вынесены в JSON с атрибуцией JMatPro 7:
  `configs/jmatpro_creep/{creep.json, diffusion.json, model_constants.json,
  _manifest.json}` (4 файла, 53 308 байт). Экспортёр:
  `tools/jmatpro_creep_export.py` (сырьё `D:\JMatPro7\configs\creep.def` и
  `diffusion.def`; экспорт детерминирован, проверено тестом).
* Модуль `app/thermogar_jmatpro_creep.py`: загрузчик, `effective_diffusivity`,
  `precipitate_back_stress`, `back_stress_mpa`, `prefactor_a`,
  `creep_rate` (ε̇, 1/с), `rupture_time_hours` (t_r, ч),
  `creep_assessment` / `creep_assessment_from_properties` (оба за один вызов).
  G и E берутся из 27-Б через `elastic_moduli_from_27b`: E, ν из
  `phase_property`, G=E/(2(1+ν)).
* Тесты `tools/test_jmatpro_creep.py`: **27 passed in 0.86s**
  (`test_jmatpro_creep.txt`). `tools/test_version_consistency.py`:
  **121 passed in 0.64s** (`test_version_consistency.txt`); нагрузка
  99 → 104 (+`app/thermogar_jmatpro_creep.py` и 4 JSON ползучести).
* `tools/test_version_consistency.py` в этой ветке изменён только счётчиком
  нагрузки и комментарием к нему. Версия, тексты экрана, UI, установщик,
  лицензии, существующие `databases/` не менялись. В `_to_delete/wave27_v/`
  ничего не понадобилось — удалений не было.

## 2. Модель (кратко; вывод из бинаря)

Обозначения: σ, σ0, σp, E — МПа; G — Па; SFE — Дж/м²; b — м; R = **8.3144**
Дж/(моль·К) (как в `creep.exe`).

```
σ0 = 0.75·σ при σ < 1.333·σp; иначе σ0 = σp    (σp=0 без выделений)

ε̇_база = A · D_eff · shape · ((σ−σ0)/E)^n

shape = (SFE/(G·b))^3   для FCC-FE, FCC-FE-GS, FCC-NI, FCC-CO
      = G·b/(R·T)       для BCC-FE, BCC-FE-GS, BCC-TI, HCP-TI

A = 10^AIndex / (Vf_prec + 0.005) / c_el
Vf_prec = total_precip_fraction / (total_precip_fraction + matrix_fraction)
c_el = max(Σ coeff_i·f_i / Σ f_i, 0.01)

D_eff = D0_avg·exp(−Q_avg/(R·T))
        + (D0_avg/DRatio-A)·exp(−(Q_avg/2)/(R·T))
D0_avg = Σ f_i D0_i / Σ f_i ; Q_avg = Σ f_i Q_i / Σ f_i
        (только элементы с парой D0/Q; значения — m²/s, Дж/моль)

поправка: ε̇ = max(ε̇_база, (ε̇_база/ACorr-A)^(1/BCorr-A))
          для FCC-NI/CO: cand=((ε̇_база/ACorr-A)/c_NiCo)^(1/BCorr-A)

t_r[с] = a·ε̇^b ; t_r[час] = t_r[с]/3600   (ε̇ — уже исправленная, 1/с)
```

* `n` из `creep.def`: FCC-FE 4, BCC-FE 3, FCC-NI/CO 4, BCC-TI/HCP-TI 4,
  FCC-FE-GS 6.67 (у второй ветки GS n=4). Single Crystal: n=5, A/0.0036,
  a=0.52, b=−0.8.
* FCC-NI/CO: при T<1023.15 K `A *= (1+exp((T−979.15)/20))/10`;
  `c_NiCo = 1+1250/(1+exp((ratio−0.5)/−0.025))`,
  ratio = Ni/(Fe+Ni) при Co<Ni, иначе (Ni+Co)/(Fe+Ni+Co).
* FCC-NI/CO с выделениями: a,b = P (0.4, −0.85) при T≥1034.0 K, иначе
  T (1.07, −0.85); без выделений A (0.2, −1.0). Остальные структуры —
  `ARupture-A/BRupture-A` (FCC-FE 0.4/−0.875, BCC-FE 0.2424/−0.85,
  HCP-TI/BCC-TI 0.2065/−0.9226).
* σp = Σ w_j·YS_PH_j, w_j=0.33+2f_j⁴ (обычные) или 0.5+2f_j⁴ для `GAMMA"`.

**Расхождения с формулировкой задания/сводки (важно):** в бинаре SFE стоит
в числителе и в **обратной** степени `(SFE/(G b))^3`, а знаменатель
напряжения — **E**, не G. У BCC-FE/BCC-TI/HCP-TI SFE вообще не используется:
`shape=G·b/(R·T)`. n=4 не универсально (BCC-FE n=3, GS конфиг 6.67, SC 5).
`A=19.7+10Vf` из статьи в exe отсутствует; A — `10^AIndex/(Vf_prec+0.005)/c_el`.
Поправка `ACorr/BCorr` в статье не описана, но в exe применяется всегда.
`Creep-ISRatio` в `creep.exe` не читается. Подробнее — `reverse_creep_exe.md`.

## 3. Откуда параметры

| Что | Откуда | Где в репозитории |
|---|---|---|
| n, AIndex, DRatio, ACorr/BCorr, ARupture/BRupture, P/T, элементные `<El>-A` | `D:\JMatPro7\configs\creep.def` (189 активных записей, 188 уникальных: дубль `BCC-TI,O-A`; 14 alloy-карт, 10 структур, 31 имя) | `configs/jmatpro_creep/creep.json` |
| D0, Q по элементам и структурам | `D:\JMatPro7\configs\diffusion.def` (18 alloy-карт, 11 структур, 28 элементов, 100 пар) | `configs/jmatpro_creep/diffusion.json` |
| b (2.48/2.54/2.86e-10 м), R=8.3144, поправки, SC, GS-слияние, порог 1034 K, 3600 | `creep.exe` (Ghidra 12.2/REA 6.9.0, статически; адреса и hex-константы — в JSON и `reverse_creep_exe.md`) | `configs/jmatpro_creep/model_constants.json` |
| E, ν → G=E/(2(1+ν)) | 27-Б, `configs/jmatpro_properties/*.json` | `elastic_moduli_from_27b` |

Атрибуция JMatPro 7 стоит в `attribution` каждого JSON и манифеста; правило
владельца — атрибуция в руководстве пользователя; тексты руководства/UI в
этой волне по заданию не редактировались. Сырые sha256 и размеры —
в `_manifest.json`; экспорт детерминирован и воспроизводится тестом.

## 4. Контрольные числа

**Явно тестовые входы:** SFE=0.05 Дж/м² и σp=0 (нижняя оценка: YS
выделений в 27-Б не считается). Это не свойства 316L из JMatPro и не
рекомендация; SFE в 27-Б отсутствует. Числа — расчёт ThermoGar, **не
выгрузка JMatPro** (creep.exe не запускался: в `_main` лицензионная проверка
`hp(argv[1])`).

### 4.1 Простой контроль: чистое Fe, FCC-FE, T=1000 K, E=150 ГПа, G=60 ГПа

| σ, МПа | ε̇_база, 1/с | ε̇ после поправки, 1/с | t_r, ч |
|---:|---:|---:|---:|
| 80 | 3.316210883e-11 | 7.737876819e-11 | 78201.2 |
| 100 | 8.096217976948e-11 | 2.235358539454e-10 | 30908.6 |
| 120 | 1.678831760e-10 | 5.318476401e-10 | 14477.5 |
| 150 | 4.098710351e-10 | 1.536429426e-09 | 5722.15 |

D_eff=2.70717302202546e-18 м²/с, A=3.990524629937766e27, n=4, b=2.48e-10 м.
Рост T при фиксированных E,G,SFE: 900→1000→1100 K даёт
ε̇ = 1.3153224e-11 → 2.2353585e-10 → 4.4345694e-09 1/с.

### 4.2 316L на равновесии 27-Б (FCC_A1), σ=100 МПа, SFE=0.05, σp=0

| T | фазы 27-Б (NP) | E, ГПа | ν | G, ГПа | D_eff, м²/с | A | ε̇_база, 1/с | ε̇, 1/с | t_r, ч |
|---:|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 900 °C | FCC_A1 .979769 + CHI_A12 .018869 + M23C6 .001362 | 127.640827 | .337429 | 47.718737 | 1.715054361874157e-16 | 7.908070343779292e26 | 3.853702005372875e-09 | **2.204122094244661e-08** | **556.4501945370966** |
| 1100 °C | FCC_A1 1.0 | 111.661797 | .345948 | 41.480721 | 9.534201838381747e-15 | 3.990524629937766e27 | 2.8100364870883156e-06 | **5.569622344174271e-05** | **0.586354092716008** |

Для 900 °C: c_el=1.0; D0_avg=2.4190112271794126e-4 м²/с,
Q_avg=273640.66676209983 Дж/моль; не покрыты diffusion.def элементы Mn и C
(covered_fraction=0.9820084); Vf_prec=0.02023071. n=4, b=2.48e-10 м.
Поправка ACorr/BCorr применяется (обе скорости > порога).
Форма: σ=80/100/120/150 МПа → ε̇=7.629749303e-09 / 2.204122094e-08 /
5.244157094e-08 / 1.514959674e-07 1/с; t_r=1407.86 / 556.45 / 260.64 /
103.016 ч. При σp=50 МПа, σ=100 МПа: σ0=50 МПа, ε̇=8.167551879e-10 1/с
(меньше, чем при σp=0). Всё — в `examples.json` / `examples.txt`.

## 5. Тесты и логи

```
$env:PYTHONHASHSEED='0'
& 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe' -B -X utf8 -m pytest tools\test_jmatpro_creep.py -v
& 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe' -B -X utf8 -m pytest tools\test_version_consistency.py -q
```

* `test_jmatpro_creep.py` — **27 passed in 0.86s**. Покрытие: схемы/атрибуция/
  манифест/sha256; значения creep.def (FCC-FE, BCC-FE, FCC-FE-GS, FCC-NI P/T,
  дубль и ZR); diffusion.def; константы exe; воспроизводимый экспорт из сырья;
  alloy-карты и GS; b по типам; E/ν/G из 27-Б; D_eff (чистое Fe, смесь,
  пропуск Mn); back-stress; σp от выделений; A и его поправки; rate correction
  и c_NiCo; контрольное число чистого Fe и его независимая формула;
  монотонность по σ и T; back-stress снижает скорость; BCC-ветка без SFE;
  Single Crystal; GS-слияние; ошибки входа; t_r и единицы; выбор P/T/A;
  контрольные числа 316L при 900 и 1100 °C; тренды σ и σp для 316L.
* `test_version_consistency.py` — **121 passed in 0.64s** (116 прежних + 5
  новых параметризаций: модуль и 4 JSON; счётчик нагрузки 99 → 104).
* `demo_creep.py` пишет `examples.json` / `examples.txt` (полные входы и
  промежуточные величины). `python -B -X utf8 results/wave27_v/scripts/demo_creep.py`.

## 6. Состав `results/wave27_v/`

| Файл | Что |
|---|---|
| `README.md` | эта опись |
| `reverse_creep_exe.md` | восстановленная модель, адреса, расхождения, неизвестное |
| `examples.json`, `examples.txt` | контрольные числа и все промежуточные величины |
| `scripts/demo_creep.py` | воспроизводимый расчёт примеров |
| `test_jmatpro_creep.txt` | полный лог pytest 27 тестов |
| `test_version_consistency.txt` | лог 121 теста согласованности |
| `hashes.sha256` | sha256 кода, конфигов, тестов и результатов этой волны |

## 7. Ограничения и что осталось

1. **JMatPro не запускался** — лицензионная проверка `hp(argv[1])` в
   `_main`; обход не делался. Сверки с GUI JMatPro нет; числа — наш расчёт.
   Реверс закрыт, данные разрешены владельцем; атрибуция в JSON/README.
2. **SFE и σp — входы.** SFE в 27-Б нет (не выдумывали; тестовое 0.05
   помечено). YS_PH выделений 27-Б не даёт; σp=0 в примерах — нижняя оценка.
   `precipitate_back_stress` принимает YS/доли, если их дадут.
3. **`fcreep.exe` не анализировался**: полные кривые (первичная/третичная),
   возможная роль `Creep-ISRatio` и `Creep-ISRatio=3.0` — вне модуля.
4. **Физический смысл `ACorr/BCorr`** не установлен; внесена буквальная
   формула из exe. Это эмпирическая низкоскоростная поправка, не из статьи.
5. **HCP-ZR/BCC-ZR** — в creep.def только DRatio-A; модуль явно отказывает.
   **Многоматричные сплавы** (усреднение по матричным фазам и
   `dCalDualCreepRate`) в API не обёрнуты; 316L — одна матрица FCC_A1.
6. **Независимой проверки на JMatPro-выгрузках** для FCC-NI/CO, Ti, GS нет:
   формулы и константы прочитаны из exe, но не сверены с эталонными числами
   GUI. `ARupture-P/T` в конфиге есть только у FCC-NI/CO; для остальных
   структур P/T не применяются.
7. Существующие `databases/` не менялись; версия/тексты/UI/установщик/
   лицензии не трогались. Байты `creep.def`, `diffusion.def`, `creep.exe`
   только читались; их sha256 зафиксированы в `_manifest.json`.
