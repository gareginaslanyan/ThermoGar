# Волна 27-В — ползучесть JMatPro 7 (creep)

Дата работы: 17.12.2026. Worktree `D:\Pets\ThermoGar-w27v`, ветка
`wave27-creep`, база `main` = `8255b35`. В `main` ничего не сливалось;
основной каталог не менялся.

## Коротко

* Модель ползучести восстановлена **статически из `creep.exe`** (sha256
  `e56001fc0ddb96245b8bf7753cdf012982aeaad15944ecb6e20052a7c7c79c72`,
  1 542 903 байта; REA 6.9.0 + Ghidra 12.2) и текстовых конфигов JMatPro 7.
  Бинарь не запускался: `_main` (0x40c85e) вызывает `hp(argv[1])` (0x41005e)
  с лицензионной проверкой; обход не делался.
* Рабочая функция — `runCreepCalc2` (0x40630c); `_main` вызывает её в обеих
  ветках, `runCreepCalc1` (0x4013de) недостижим из `_main`.
* Реализован новый модуль `app/thermogar_jmatpro_creep.py`: загрузчик,
  эффективная диффузия, back-stress, префактор A, ε̇(T,σ,состав),
  время до разрушения и совместный `creep_assessment*`. Конфиги —
  `configs/jmatpro_creep/` (4 JSON, 53 308 байт) с атрибуцией JMatPro 7,
  экспортёр `tools/jmatpro_creep_export.py` (детерминирован, проверено).
* Тесты `tools/test_jmatpro_creep.py`: **27 passed in 0.86s**.
  `tools/test_version_consistency.py`: **121 passed in 0.64s**
  (нагрузка 99 → 104: +`app/thermogar_jmatpro_creep.py` и 4 JSON; счётчик
  поднят осознанно, комментарий в тесте обновлён).
* Байты существующих `databases/` не менялись (`git diff --stat main --
  databases/` пуст). Тексты экрана, версия, установщик, UI, лицензии не
  трогались. В `_to_delete/wave27_v/` ничего не понадобилось — удалений не было.
* Подробности, адреса, расхождения со сводкой — `results/wave27_v/README.md`
  и `results/wave27_v/reverse_creep_exe.md`.

## 1. Источник, разрешение, атрибуция

Основание — разрешение владельца на использование данных JMatPro 7 с
атрибуцией в руководстве пользователя (`JMatPro Reverse`,
`PERENOS_FUNKCIONALA.md` §3; уже применено в 27-Б). В каждом JSON ползучести
и в манифесте есть поле `attribution`:
«JMatPro 7, Sente Software Ltd. (configs/creep.def, configs/diffusion.def,
creep.exe). The right holder allowed use of the data in ThermoGar with
attribution in the user guide …». Тексты руководства/экрана в этой волне по
заданию не редактировались; атрибуция в руководстве — отдельное действие при
подключении в UI.

Входные артефакты и их sha256:

| Артефакт | Размер | sha256 |
|---|---:|---|
| `D:\JMatPro7\creep.exe` | 1 542 903 | `e56001fc0ddb96245b8bf7753cdf012982aeaad15944ecb6e20052a7c7c79c72` |
| `D:\JMatPro7\configs\creep.def` | 5 108 | `3a0ca43bb33b975d8279b67b1b5c306e026169bfa19367d4a46385fcbd5e082a` |
| `D:\JMatPro7\configs\diffusion.def` | 6 611 | `007f0573f93d236d8e7711f53dbb2350c19ed364096b01d5b7f4ec6ccad54025` |

Дополнительно использованы `extract/json/configs/creep.def.json` и
`diffusion.def.json` (для сверки счётчиков), `OTCHET_DOKI.md`,
`OTCHET_TEKST.md`, `OTCHET_KOD.md`, `SVODKA.md`, статья `Creep.pdf`
(Miodownik, Li, Saunders, Schille, 2003), `Ni-superalloys-2008.pdf`,
результаты 27-Б (`results/wave27_b/equilibrium_316l_properties.json`) и
модуль 27-Б `app/thermogar_jmatpro_properties.py`. Никакие числа из
недоступных источников не подставлялись.

## 2. Какая модель реализована

Обозначения: σ, σ0, σp, E — МПа; G — Па; SFE — Дж/м²; b — м; R = **8.3144**
Дж/(моль·К) (литерал из exe, не CODATA).

```
σ0 = 0.75·σ   если σ < 1.333·σp ; иначе σp
     (σp = 0, если выделений нет; литерал 1.333, не 4/3)

ε̇_база = A · D_eff · shape · ((σ − σ0)/E)^n

shape = (SFE/(G·b))^3      FCC-FE, FCC-FE-GS, FCC-NI, FCC-CO
      = G·b/(R·T)          BCC-FE, BCC-FE-GS, BCC-TI, HCP-TI

A = 10^AIndex / (Vf_prec + 0.005) / c_el
Vf_prec = total_precip_fraction / (total_precip_fraction + matrix_fraction)
c_el = max(Σ_i coeff_i·f_i / Σ_i f_i, 0.01)
       coeff_i = <Элемент>-A из creep.def (отсутствует → 0)

D_eff = D0_avg·exp(−Q_avg/(R·T))
        + (D0_avg/DRatio-A)·exp(−(Q_avg/2)/(R·T))
D0_avg = Σ f_i·D0_i / Σ f_i ; Q_avg = Σ f_i·Q_i / Σ f_i
       по элементам матрицы с парой D0/Q (diffusion.def)

поправка (всегда):
cand = (ε̇_база/ACorr-A)^(1/BCorr-A)          (общий случай)
cand = ((ε̇_база/ACorr-A)/c_NiCo)^(1/BCorr-A)  (FCC-NI, FCC-CO)
ε̇ = max(ε̇_база, cand)

t_r[с] = a·ε̇^b ;  t_r[час] = t_r[с]/3600   (ε̇ — уже исправленная, 1/с)
```

* n из `creep.def`: FCC-FE 4, BCC-FE 3, FCC-NI/CO 4, BCC-TI/HCP-TI 4,
  FCC-FE-GS 6.67 (у второй ветки GS n=4). Single Crystal: n=5, A/0.0004/9,
  a=0.52, b=−0.8.
* FCC-NI/CO: при T<1023.15 K `A *= (1+exp((T−979.15)/20))/10`;
  `c_NiCo = 1+1250/(1+exp((ratio−0.5)/−0.025))`, ratio=Ni/(Fe+Ni) при
  Co<Ni, иначе (Ni+Co)/(Fe+Ni+Co).
* FCC-NI/CO с выделениями: a,b = P (0.4, −0.85) при T≥1034.0 K, иначе
  T (1.07, −0.85); без выделений A (0.2, −1.0). Остальные структуры —
  ARupture-A/BRupture-A (FCC-FE 0.4/−0.875, BCC-FE 0.2424/−0.85,
  HCP-TI/BCC-TI 0.2065/−0.9226).
* σp = Σ_j w_j·YS_PH_j, w_j=0.33+2f_j⁴ (обычные выделения) или
  0.5+2f_j⁴ для имени `GAMMA"` (gamma double prime). Это вход
  `precipitate_back_stress`; YS_PH JMatPro передаёт из своих модулей.
* b по `readCreepIn`: 2.48e-10 м для Ferritic SS, Duplex SS, Austenitic SS,
  General Steel; 2.86e-10 м ровно для `Titanium Alloy`; иначе 2.54e-10 м.
* FCC-FE-GS (General Steel + Austenitic Stainless Steel): первая ветка —
  конфиг FCC-FE-GS (AIndex 35.2, n 6.67); вторая — константы FCC-FE с
  AIndex=(Ni·27.7+Fe·25.3)/(Ni+Fe), n=4; после поправок слияние
  `rate=rate1^(1−w)·rate2^w`, `w=0` при Cr≤0.03, `w=1` при Cr≥0.09,
  иначе `1/(1+exp((0.06−Cr)/0.006))`. BCC-FE-GS специального слияния не имеет.
* E и G — входы; для 27-Б маршрута `elastic_moduli_from_27b(phase,
  site_fractions, T)` берёт E и ν из `phase_property` 27-Б и считает
  `G=E/(2(1+ν))`. SFE — обязательный параметр для FCC-пути (в 27-Б её нет),
  для BCC-пути не используется. σp — параметр или результат
  `precipitate_back_stress`.

### Расхождения с формулировкой задания/сводкой

1. **SFE в обратной степени и E в знаменателе.** Сводка/задание:
   `ε̇=A·D_eff·(G·b/γ_SFE^m)·((σ−σ0)/G)^n`. В exe: `(γ_SFE/(G·b))^3` и
   `((σ−σ0)/E)^n`. Для BCC-FE/BCC-FE-GS/BCC-TI/HCP-TI SFE вообще не входит:
   `shape=G·b/(R·T)`. Проверка масштаба для 316L при 900 °C/100 МПа даёт
   `(SFE/(Gb))^3≈7.5e-8` и ε̇≈1e-8 1/с; обратная степень дала бы на 16
   порядков больше.
2. **n=4 не универсально:** BCC-FE n=3; FCC-FE-GS конфиг 6.67 (вторая
   ветка 4); Single Crystal 5.
3. **A=19.7+10·Vf** из статьи в exe отсутствует; там `10^AIndex/(Vf_prec+
   0.005)/c_el`, а составной множитель c_el нормируется на сумму долей.
4. **ACorr/BCorr** — эмпирическая поправка, в статье не описана; применяется
   всегда (для 316L обе скорости выше порога).
5. **σ0:** в exe порог `1.333·σp` (литерал), не 4/3.
6. **`Creep-ISRatio`** в `creep.exe` не читается (в runCreepCalc1/2 нет
   обращения к ключу); его роль неизвестна, вероятно fcreep.exe.
7. В Creep.pdf текстовый слой путает m/n (n=3,m=4), в Ni-superalloys-2008
   m=3,n=4; бинарь однозначен: степень SFE-отношения = 3.

Подробный разбор с адресами и цитатами декомпиляции —
`results/wave27_v/reverse_creep_exe.md`.

## 3. Параметры: откуда и где

| Файл `configs/jmatpro_creep/` | Содержимое | Счётчики |
|---|---|---|
| `creep.json` | 14 alloy-карт, 10 структур: n, AIndex, DRatio, ACorr/BCorr, ARupture/BRupture (и P/T), `<Эл>-A`; сырые строки и номера строк | 189 активных записей, 188 уникальных (дубль `BCC-TI,O-A` строки 213 и 225, значения 1.0), 31 имя параметра |
| `diffusion.json` | 18 alloy-карт, 11 структур, D0/Q по элементам | 28 элементов, 100 пар D0/Q |
| `model_constants.json` | b, R, single crystal, FCC-NI/CO поправки, A, back-stress, rate correction, GS-слияние, rupture 3600/1034, адреса и sha256 `creep.exe` | — |
| `_manifest.json` | схема, атрибуция, sha256/размеры файлов и сырья | 3 JSON + манифест |

`tools/jmatpro_creep_export.py` читает сырые `creep.def`/`diffusion.def`,
пишет JSON детерминированно (без обходов set) и проверяется тестом
побайтового совпадения. В `creep.json` сохранены `raw_values` и `lines`;
`Creep-ISRatio` присутствует, но в модели не используется. У HCP-ZR и
BCC-ZR есть только `DRatio-A`; модуль для них выдаёт
`CreepNotSupportedError`, а не считает некалиброванную формулу.

## 4. Числа

**SFE=0.05 Дж/м² и σp=0 — явно тестовые входы**, не свойства 316L из
JMatPro/литературы: SFE в 27-Б отсутствует, YS выделений 27-Б не даёт.
Числа — расчёт ThermoGar по восстановленной модели, **не выгрузка JMatPro**.

### 4.1 Простой контроль (чистое Fe, FCC-FE, T=1000 K, E=150 ГПа, G=60 ГПа)

D_eff=2.70717302202546e-18 м²/с, A=3.990524629937766e27, n=4, b=2.48e-10 м:

| σ, МПа | ε̇_база, 1/с | ε̇, 1/с | t_r, ч |
|---:|---:|---:|---:|
| 80 | 3.316210883e-11 | 7.737876819e-11 | 78201.2 |
| 100 | 8.096217976948e-11 | 2.235358539454e-10 | 30908.6 |
| 120 | 1.678831760e-10 | 5.318476401e-10 | 14477.5 |
| 150 | 4.098710351e-10 | 1.536429426e-09 | 5722.15 |

Рост T при фиксированных E,G,SFE (900→1000→1100 K):
ε̇=1.3153224e-11 → 2.2353585e-10 → 4.4345694e-09 1/с.

### 4.2 316L на равновесии 27-Б (FCC_A1), σ=100 МПа, SFE=0.05, σp=0

| T | E, ГПа | ν | G, ГПа | D_eff, м²/с | A | ε̇_база, 1/с | ε̇, 1/с | t_r, ч |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 900 °C | 127.640827 | .337429 | 47.718737 | 1.715054361874157e-16 | 7.908070343779292e26 | 3.853702005372875e-09 | **2.204122094244661e-08** | **556.4501945370966** |
| 1100 °C | 111.661797 | .345948 | 41.480721 | 9.534201838381747e-15 | 3.990524629937766e27 | 2.8100364870883156e-06 | **5.569622344174271e-05** | **0.586354092716008** |

900 °C: фазы FCC_A1 .9797692876 + CHI_A12 .0188685472 + M23C6 .0013621630;
c_el=1.0; D0_avg=2.4190112271794126e-4 м²/с; Q_avg=273640.66676209983
Дж/моль; covered_fraction=0.982008375 (Mn и C не покрыты diffusion.def
FCC-FE); Vf_prec=0.02023071025. 1100 °C: только FCC_A1 (NP=1.0),
Vf_prec=0. σ=80/100/120/150 МПа при 900 °C → ε̇=7.629749303e-09 /
2.204122094e-08 / 5.244157094e-08 / 1.514959674e-07 1/с и
t_r=1407.86 / 556.45 / 260.64 / 103.016 ч. При σp=50 МПа, σ=100 МПа:
σ0=50 МПа, ε̇=8.167551879e-10 1/с (меньше, чем при σp=0).
Всё — в `results/wave27_v/examples.json|txt`; скрипт —
`results/wave27_v/scripts/demo_creep.py`.

## 5. Тесты

Окружение: `D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe`, Python
3.11.9, pytest 9.1.1, `PYTHONHASHSEED=0`, `-B -X utf8`. Запуски из
`D:\Pets\ThermoGar-w27v`:

```powershell
& $py -m pytest tools\test_jmatpro_creep.py -v
& $py -m pytest tools\test_version_consistency.py -q
```

Итоговые строки:

* `tools/test_jmatpro_creep.py` — **27 passed in 0.86s**
  (`results/wave27_v/test_jmatpro_creep.txt`). Покрытие: схемы, атрибуция,
  манифест/sha256; значения creep.def/diffusion.def; константы exe;
  воспроизводимый экспорт; alloy-карты, GS; b по типам; E/ν/G из 27-Б;
  D_eff (чистое Fe, смесь, пропуск Mn); back-stress; σp от выделений; A и
  поправки; rate correction и c_NiCo; формула и контрольные числа чистого
  Fe; монотонность σ↑→ε̇↑, T↑→ε̇↑; back-stress снижает ε̇; BCC-ветка без
  SFE; Single Crystal; GS-слияние; ошибки входа; t_r и перевод с→ч; выбор
  P/T/A; контрольные числа 316L 900/1100 °C; тренды σ и σp для 316L.
* `tools/test_version_consistency.py` — **121 passed in 0.64s**
  (`results/wave27_v/test_version_consistency.txt`). 116 прежних + 5 новых
  параметризаций (модуль и 4 JSON); `assert len(payload) == 104` с
  комментарием 27-В (99 → 104). Версия/тексты/установщик не менялись.

## 6. Соответствие правилам

* `tasks/RULES.md`: ветка не слита в `main`; коммит и пуш — после отчёта.
  `git log --oneline` и `git status --short` — в §8.
* Ничего не удалялось; `_to_delete/wave27_v/` не понадобился.
* Байты существующих `databases/` не менялись; в этой волне `databases/`
  вообще не трогались. Сырые `creep.def`, `diffusion.def`, `creep.exe`
  только читались (sha256 зафиксированы).
* Тексты экрана, версия, установщик, UI-вкладки, лицензии не трогались.
  `configs/` пополнился только `configs/jmatpro_creep/` (4 JSON), `app/` —
  только новым модулем; поэтому счётчик нагрузки изменён осознанно.
* Источники: используются только разрешённые данные владельца JMatPro 7 и
  собственные результаты 27-А/27-Б; SFE/σp не выдуманы — явные входы.
* Тяжёлых расчётов (pycalphad, приложение, creep.exe) не запускалось;
  тесты лёгкие, заняли <1 с; пик памяти не измерялся как отдельный тяжёлый
  поток — равновесия 316L взяты готовыми из 27-Б.

## 7. Что осталось / неизвестно

1. **Нет независимого прогона JMatPro.** `creep.exe` не запускался из-за
   лицензионной проверки `hp(argv[1])` (обход не делался); сверки с GUI /
   эталонными выгрузками JMatPro для 316L, никелевых, титановых и GS-сплавов
   нет. Все числа — расчёт ThermoGar по статически восстановленным формулам.
2. **SFE** в 27-Б отсутствует: обязательный вход API; тестовое значение 0.05
   Дж/м² помечено как тестовое. **σp/YS_PH** 27-Б не даёт: примеры при σp=0
   — нижняя оценка; `precipitate_back_stress` готов принять YS и доли.
3. **`fcreep.exe`** не анализировался: полные кривые (первичная/третичная
   стадии), возможная роль `Creep-ISRatio=3.0`, Monkman-Grant damage — вне
   модуля. Модуль даёт только вторичную скорость и t_r.
4. **ACorr-A/BCorr-A**: формула внесена буквально, физический смысл не
   установлен.
5. **HCP-ZR/BCC-ZR** не поддержаны (в creep.def только DRatio-A).
   **Многоматричные сплавы**: усреднение по матричным фазам и
   `dCalDualCreepRate` (0x4134de) в API не обёрнуты; 316L — одна матрица FCC.
6. **Точность единиц входа `creep.in`** (SFE, E, G, σ, YS) установлена по
   коду как отсутствие масштабирования; модуль использует СИ внутри и
   ГПа/МПа на границе. Если внешний JMatPro подаёт YS_PH в других единицах,
   это нужно проверить по его выгрузкам.
7. Параметры P/T для FCC-NI/CO есть только у них; для остальных структур
   код их не применяет. Роль `Creep-ISRatio` в creep.exe отсутствует.

## 8. Git (на момент оформления отчёта)

Коммит с кодом, конфигами, тестами и `results/wave27_v/` уже в ветке
(`e079803`). Этот отчёт и строка реестра — последний коммит ветки.

```
$ git log --oneline -5
e079803 feat(27-V): JMatPro 7 creep model from creep.exe, configs, tests, evidence
8255b35 docs(27-B): report, register row and thermal-excess diagnostic
75b96ab feat(27-B): JMatPro 7 property CDB loader, phase/alloy models, tests, 316L demo
f120b18 docs(27-A): report, register row and final version-consistency log
1d0a358 docs(27-A): commit measurement logs as text artifacts

$ git status --short
 M tasks/REGISTER.md
?? tasks/WAVE27_V_REPORT.md
```

Эти две позиции входят в последний docs-коммит ветки `wave27-creep`; после
него `git status --short` пуст. Хеш последнего коммита — в ответе
исполнителя и в `git log` ветки. Ветка не запушена до финального коммита;
пуш — после него.

## 9. Где смотреть

* `results/wave27_v/README.md` — опись, команды, ключевые числа;
* `results/wave27_v/reverse_creep_exe.md` — восстановленная модель, адреса,
  hex-константы, расхождения, неизвестное;
* `results/wave27_v/examples.json|txt` — контрольные числа и промежуточные
  величины; `results/wave27_v/scripts/demo_creep.py` — их расчёт;
* `results/wave27_v/test_jmatpro_creep.txt`,
  `results/wave27_v/test_version_consistency.txt` — логи;
* `results/wave27_v/hashes.sha256` — sha256 кода, конфигов, тестов,
  результатов;
* `configs/jmatpro_creep/` — JSON и манифест;
* `app/thermogar_jmatpro_creep.py`, `tools/jmatpro_creep_export.py`,
  `tools/test_jmatpro_creep.py` — код, экспортёр, тесты.
