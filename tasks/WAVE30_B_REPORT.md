# Волна 30-Б — TTP M(C,N) JMatPro 7 (зарождение/рост из `ttpcn.exe`)

Дата: 23.12.2026. Worktree `D:\Pets\ThermoGar-w30b`, ветка
`wave30-ttp`, база `main` = `d551b9b0`. В `main` не сливалось; основной
каталог не менялся. Python: `D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe`,
`-B -X utf8`, `PYTHONHASHSEED=0`.

## 1. Коротко

* Численная связь параметров `ttpconfig` с кинетикой TTP M(C,N)
  восстановлена статически из **`ttpcn.exe`** (2 554 659 байт, sha256
  `10c427c82b085f6a76cfcf3802065e7bf3c377fc3dced94bc3e44e9cb96ae6a7`;
  PE32 x86 MinGW, символы сохранены; REA 6.9.0 + Ghidra 12.2; бинарь не
  запускался — в `_main` есть `hp(argv[1])`-проверка).
* Новый модуль **`app/thermogar_jmatpro_ttp.py`**: `diffusion_averages`,
  `lattice_diffusivity_m2_s`, `wetting_factor`, `nucleation_energy_factor`,
  `nr_ratio_default`, `nucleation_rate_per_m3_s`, `growth_rate_m_per_s`,
  `rate_constant`, `time_to_fraction`, **`ttp_curve`** (кривые TTP по T,
  доли 0.001/0.999), `ttp_thermo_inputs_pycalphad` (адаптер-«оценка»),
  загрузчики `load_ttp_config`/`ttp_models`/`load_ttp_model_constants`.
* `configs/jmatpro_ttp/`: `ttp_model.json` (константы и формулы с адресами
  `ttpcn.exe`, атрибуция) + `_manifest.json`; параметры моделей — из
  `configs/jmatpro_ttt/ttpconfig.json` (27-Г, без изменений).
* Экран: подблок **«TTP M(C,N)»** во вкладке «Модели» (7 подвкладок,
  сразу после «TTT/CCT»); `build_ttp_report` в
  `app/thermogar_jmatpro_models_report.py`. Сталь/аустенит с Fe и C/N —
  обязательное условие; без фазы M(C,N) в базе — честный недоступный
  блок.
* Тесты: `tools/test_jmatpro_ttp.py` — **22 passed in 0.34s**;
  `tools/test_tab_models.py` — **24 passed** (было 21);
  `tools/test_version_consistency.py` — **184 passed in 0.97s**
  (нагрузка 164 → 167: +модуль, +2 JSON; счётчик обновлён осознанно).
* Байты существующих `databases/` не менялись (`git diff --stat main --
  databases/` пуст). Тексты экрана, версия, установщик, UI, лицензии не
  трогались (новые подписи блока — черновики на согласование, как 28-В).
  Ничего не удалялось; временные файлы анализа лежали вне worktree
  (`D:\Pets\w30b_scratch`), `_to_delete/` не понадобился.
* Коммит кода — `5a4ef90b` (и правка `13409da2`); отчёт и реестр —
  последний docs-коммит ветки.

## 2. Источники, разрешение, атрибуция

Основание — разрешение владельца на использование данных JMatPro 7 с
атрибуцией в руководстве пользователя (`JMatPro Reverse`,
`PERENOS_FUNKCIONALA.md` §3; применено в 27-Б…27-З). Атрибуция — в каждом
JSON и в докстринге модуля: «JMatPro 7, Sente Software Ltd.
(configs/ttpconfig.def, configs/diffusion.def, ttpcn.exe)…».

| Артефакт | Размер | sha256 |
|---|---:|---|
| `D:\JMatPro7\ttpcn.exe` | 2 554 659 | `10c427c82b085f6a76cfcf3802065e7bf3c377fc3dced94bc3e44e9cb96ae6a7` |
| `D:\JMatPro7\configs\ttpconfig.def` | 1 164 | `71a8bacb04120fd4de20dc2e3dc0c9987558e1861920fe3580d26a41e128ded8` |
| `D:\JMatPro7\configs\diffusion.def` | 6 611 | `007f0573f93d236d8e7711f53dbb2350c19ed364096b01d5b7f4ec6ccad54025` |

Документация: статья **Deformation-induced precipitation (Guo &
Miodownik, Sente Software)** — `extract/docs/pdf_text/
Deformation_Induced_Precipitation_Steels.txt` (eq. 1–8: JMA с насыщением
мест, Nr, Gr=κ(D/RT)ΔGm, N0=0.5ρ^1.5); `OTCHET_DOKI.md` §3.3;
`ttpbox.html` (входы TTP: температуры закалки/деформации, размер зерна,
деформация, доля превращения). `tct.exe` в этой волне не разбирался:
его осаждение (tttconfig.def, 843 записи) — отдельная модель; численная
связь M(C,N) найдена в `ttpcn.exe` (читает `configs/ttpconfig.def`,
строка 0x50d640).

## 3. Какая модель восстановлена (все адреса — VA ttpcn.exe)

Полный разбор с инструкциями — `results/wave30_b/reverse_ttpcn.md`;
ассемблер/псевдокод — `results/wave30_b/evidence/`. Итог:

```
Поток: readGUI → createIN (закрытая термодинамика: Veq, DG, HM, Tst,
dNrRatio → temp/ttp_mcn.in «T Veq DG HM») → readTTTIn → diffCalc0 →
nucCalc → growthCalc → TTTCalc.

Диффузия (diffCalc0 0x4037be; diffusion.def «Diff-<El>,D0»/«,Q»):
  D0_avg = ΣxᵢD0ᵢ/Σxᵢ;  Q_avg = ΣxᵢQᵢ/Σxᵢ   (элементы с D0>0 И Q>0)
  D(T) = D0_avg·exp(−Q_avg/(R·T))            (pipe-ветка Q−63000 и
                                              (D0/DRatio)·exp(−(Q−63000)/(2RT))
                                              — только при флагах вызова)

Зарождение/рост:
  f(θ) = (2 − 3cosθ + cos³θ)/4               θрад = θ·π/180   (nucCalc)
  Y(T) = f(θ)·(16π/3)·α³·HM(T)³/DG(T)²                       (0x5152c0)
  Nr(T) = Nv·D(T)·exp(−Y/(R·T))/a0²·dNrRatio                 (0x5152cc)
  Gr(T) = k·D(T)·DG(T)/(R·T)                                 (growthCalc 0x437bce)
  dNrRatio = 50·(x_V + x_Ti + x_Nb);  <1e-12 → 1.0           (createIN 0x44038e)

Время (TTTCalc 0x43448e, GetNG 0x43397a, revN 0x433c20 = 1/x):
  K1 = Nr·Gr^(n−1)·L0^(4−n)/n;  K2 = Nv·Gr^(n−1)·L0^(4−n)
  t  = (−ln(1−X)/K1)^(1/n);      при Nr·t > n·Nv: t = (−ln(1−X)/K2)^(1/(n−1))
  X = percentage/(100·MF·Veq(T))          (доля от равновесного количества)
  Гварды: |T−Tst|<1 K; Veq=0; K1≤1e-60; X≥1  → HOLE = −1.0

Константы: R=8.3144 (0x50d6f0), a0=3.515e-10 м (0x50d6e8),
16π=50.26544 (0x50d6c8), 1e-60 (0x50d5a8), HOLE −1.0 (0x50d5a0),
dNrRatioConstant=50.0 (0x505048), элементы V/Ti/Nb (0x50db2c/2e/31).
```

### Отличия от документации (записаны в ttp_model.json.formulas.not_used и reverse_ttpcn.md §7)

1. Nr-префактор в TTP-пути — `Nv` из конфига, а не `(16π/3)·D·Xα·N·f(θ)/a0²`
   из eq.3 статьи; Xα и N в формулах отсутствуют; ведущего Y в префакторе нет.
2. `n=2.25` используется как есть: Gr^(n−1)=Gr^1.25, L0^(4−n)=L0^1.75;
   при n=4 формулы сводятся к eq.1/eq.2 статьи.
3. Двухрежимность (непрерывное зарождение → насыщение мест по
   `Nr·t ≤ n·Nv`) — встроенная реализация site-saturation перехода.
4. **IFE (уровень фазы) и DG-флаг модели в ttpcn.exe не читаются** —
   комментарии ttpconfig.def к кинетике TTP M(C,N) не относятся.
5. Деформационный N0=0.5·ρ^1.5 печатается в ttp_mcn.in, но в кинетике
   не используется; dNrRatio=50·(xV+xTi+xNb) в статье не описан.

## 4. Числа

Все числа — **расчёт ThermoGar по восстановленной модели, не выгрузка
JMatPro**. Демо: Fe–18Cr–12Ni–1.5Mn–0.5Mo–0.5Si–0.08C–0.02N–0.4Nb
(масс.%), Tst=1300 K; таблицы Veq/DG/HM — синтетический демо-вход
(solvus 1200 K, DG=8000·(1200−T)/300 Дж/моль, HM=30000 Дж/моль) —
закрытый createIN не восстановлен. Полный вывод —
`results/wave30_b/examples.txt|json`.

| T, K | GB t(0.1%), с | GB t(99%), с | Matrix t(0.1%), с | Matrix t(99%), с |
|---:|---:|---:|---:|---:|
| 1175 | 1882 | 2.218e6 | — | — |
| 1150 | 1693 | 1.995e6 | 1.579e6 | 8.030e7 |
| 1100 | 2975 | 3.506e6 | 9.728 | 7.612e3 |
| 1050 | 7875 | 9.280e6 | 17.10 | 2.015e4 |
| 1000 | 2.698e4 | 3.179e7 | 58.56 | 6.901e4 |
| 950 | 1.160e5 | 1.367e8 | 251.8 | 2.967e5 |
| 900 | 6.278e5 | 7.398e8 | 1363 | 1.606e6 |

Носы (0.1 %): **GB — 1150 K, 1693 с; Matrix — 1100 K, 9.73 с**.
C-форма нормальная (проверяется тестом по обеим ветвям). dNrRatio =
50·0.4 = 20; f(θ=10°)=1.72e-4, f(θ=35°)=2.31e-2; D(1000 °C, FCC-FE) =
1.44e-15 м²/с.

## 5. Тесты

Окружение: Python 3.11.9, pytest 9.1.1, `PYTHONHASHSEED=0`, `-B -X utf8`.
Запуск из `D:\Pets\ThermoGar-w30b`:

```powershell
& $py -B -X utf8 -m pytest tools\test_jmatpro_ttp.py -v
& $py -B -X utf8 -m pytest tools\test_tab_models.py tools\test_version_consistency.py -q
```

Итоговые строки:

* `tools/test_jmatpro_ttp.py` — **22 passed in 0.34s**
  (`results/wave30_b/test_jmatpro_ttp.txt`). Покрытие: ttp_model.json
  (схема/атрибуция/sha256/константы с адресами/адреса функций),
  манифест и побайтовый sha256 ttp_model.json, ttpconfig.json (18
  записей, 2 модели, IFE фазы); D0_avg/Q_avg тождественны creep-модулю
  27-В, D растёт с T, ошибки без данных; f(θ) контрольные числа и
  края 0/180°, (16π/3)α³; dNrRatio=50·(xV+xTi+xNb), кламп 1.0; Nr/Gr
  контрольные числа ручного расчёта; K1/K2 (GetNG); оба режима времени
  (непрерывный/насыщение); HOLE при X≥1 и K1≤1e-60; отказ при ΔG≤0;
  гварды кривой (Tst, Veq=0); C-образность и знаки ветвей; Matrix
  быстрее GB; ошибки входа (n∉(1,4), длины таблиц, dNrRatio без
  состава).
* `tools/test_tab_models.py` — **24 passed in 19.73s** (было 21):
  +3 для `build_ttp_report` (доступный блок с носами и качеством,
  несталь — недоступен, все точки пустые — честный отказ).
* `tools/test_version_consistency.py` — **184 passed in 0.97s**
  (`results/wave30_b/test_version_consistency.txt`); нагрузка 164 → 167
  (+1 модуль `app/`, +2 JSON `configs/jmatpro_ttp/`), счётчик и
  комментарий обновлены осознанно. Версия/тексты/установщик не менялись.

## 6. Неизвестно/осталось

1. `createIN`/`getKineticParams` (Veq, DG, HM, Tst) — закрытая
   термобиблиотека JMatPro, статически не восстановлена (то же, что
   ΔG reaus в 27-З/30-А). Адаптер `ttp_thermo_inputs_pycalphad` —
   эвристика-«оценка»; на JMatPro-базах решатель pycalphad для M(C,N)
   хрупок (нефизичные локальные минимумы, например Ni-богатые вершины в
   ss.tdb; в Fe.tdb физичные решения только в узких окнах T) — адаптер
   валидирует аффинность и честно возвращает «недоступно»/дырки.
2. `CCTCalc` (0x42ee0e, непрерывное охлаждение через
   dNucCalc/dGrowthCalc) не портирован; формулы задокументированы.
3. Pipe-ветка диффузии (Q−63000, DRatio) — при флагах вызова, которые в
   главном потоке `_main` не активны; не реализована.
4. Сверки с реальным запуском JMatPro (лицензия) не было; бинарь не
   запускался.

## 7. Соответствие правилам

* `tasks/RULES.md`: в `main` не слито; коммит и пуш — в `wave30-ttp`;
  `git log`/`git status` — §8; отчёт коммитится в ветку.
* Ничего не удалялось; `_to_delete/` не понадобился (временные файлы
  анализа — вне worktree, `D:\Pets\w30b_scratch`).
* Байты `databases/` не менялись: `git diff --stat main -- databases/`
  пуст.
* Тексты экрана, версия, установщик, UI, лицензии не трогались; в
  `configs/` добавлен только новый каталог `jmatpro_ttp/`, в `app/` —
  только новый модуль; счётчик нагрузки изменён осознанно.
* Источники: только разрешённые данные владельца (ttpconfig.def,
  diffusion.def, ttpcn.exe статически) и статья Guo & Miodownik;
  «общеизвестных» чисел не подставлялось; демо-таблицы Veq/DG/HM —
  явный синтетический вход, помеченный как таковой.
* Тяжёлых расчётов в тестах нет (<20 с — test_tab_models из-за
  импорта; pycalphad в тестах не вызывается).

## 8. Git (на момент оформления отчёта)

Код, конфиги, тесты и `results/wave30_b/` уже в ветке: `5a4ef90b`
(+ правка `13409da2`). Этот отчёт и строка реестра — последний
docs-коммит ветки.

```
$ git log --oneline -4
13409da2 fix(30-B): test expectations and payload counter 167
5a4ef90b feat(30-B): JMatPro 7 TTP M(C,N) from ttpcn.exe, configs, tab block, tests
d551b9b0 docs(25): вариант Б — волны 30-А…30-Г (ΔG reaus, TTP M(C,N), dTiStrength/γ′γ″/DDC, fcreep) до версии
```

## 9. Где смотреть

* `results/wave30_b/README.md` — опись, команды, ключевые числа;
* `results/wave30_b/reverse_ttpcn.md` — модель, адреса, формулы,
  расхождения, неизвестное;
* `results/wave30_b/evidence/` — ассемблер и псевдокод Ghidra 12.2
  (TTTCalc, nucCalc, growthCalc, dNucCalc, dGrowthCalc, diffCalc0,
  createIN, GetNG, revN, CCTCalc) + README;
* `results/wave30_b/examples.json|txt`,
  `scripts/demo_ttp.py`, `demo_ttp_console.txt`;
* `results/wave30_b/test_jmatpro_ttp.txt`, `test_tab_models.txt`,
  `test_version_consistency.txt`, `hashes.sha256`;
* `configs/jmatpro_ttp/` — ttp_model.json, _manifest.json;
* `app/thermogar_jmatpro_ttp.py`, `tools/test_jmatpro_ttp.py`.
