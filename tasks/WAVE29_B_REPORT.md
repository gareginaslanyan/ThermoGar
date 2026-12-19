# Волна 29-Б — отчёт (полный)

Дата: 19.12.2026. Ветка `wave29-b` (запушена), база `main` = `d2e33bc2`.
В `main` ничего не сливалось. Рабочее дерево — `D:\Pets\ThermoGar-w29b`.

## 1. Итог одной строкой

Критичный дефект 28-й волны устранён: для всех 11 баз `jm_*` во всех шести
словарях разделов заданы умолчания, проверенные по паспортам и реальным TDB;
все 84 обращения (14 баз × 6 словарей) проходят без `KeyError`; живой выбор
`jm_fe` в настоящем Streamlit-приложении открывает «Диаграммы»,
«Затвердевание», «Энергии» и «Модели» без исключений; нагрузка поставки
осталась 164 файла.

## 2. Диагноз и что было сделано

В `app/ThermoGar_app.py` было семь выражений `*_DEFAULTS[database_key]`.
Шесть индексировали словари без проверки:

| Строка (main d2e33bc2) | Словарь | Что падало на `jm_*` |
|---:|---|---|
| 5704 | `BINARY_DIAGRAM_DEFAULTS` | `KeyError` при выборе `jm_*` |
| 6085 | `ISOPLETH_DEFAULTS` | `KeyError` при выборе `jm_*` |
| 6598 | `TERNARY_DIAGRAM_DEFAULTS` | `KeyError` при выборе `jm_*` |
| 6993 | `TERNARY_PHASE_MAP_DEFAULTS` | `KeyError` при выборе `jm_*` |
| 7609 | `SOLIDIFICATION_DEFAULTS` | `KeyError` при выборе `jm_*` |
| 8456 | `ENERGY_DEFAULTS` | `KeyError` при выборе `jm_*` |

Седьмое обращение — строка 5312 `CONCENTRATION_SCAN_DEFAULTS[database_key]` —
охранено условием `CONCENTRATION_SCAN_DEFAULTS.get(database_key, {}).get("variable")
== variable_element` на строках 5313–5314, поэтому `jm_*` там не падали (и
этот словарь намеренно не менялся: для `jm_*` остаются прежние 0 / 20 / шаг 1).
Других `_DEFAULTS[` в `app/` нет (проверено `git grep -n '_DEFAULTS\[' -- app`).
Дополнительно просмотрены все `[database_key]` в `app/`: `DATABASE_DEFINITIONS`
и карты `RELEASE_DATABASE_*` уже содержат все 14 ключей (волна 28-А),
`PHASE_EXPLANATIONS` в карте фазы читается через `.get`.

Сделано:

1. В `app/thermogar_app_texts.py` в шесть словарей добавлено по 11 записей
   `jm_fe`, `jm_ss`, `jm_gs`, `jm_ci`, `jm_ni`, `jm_al`, `jm_mg`, `jm_ti`,
   `jm_zr`, `jm_co`, `jm_solder` (всего 66 значений-словарей). Существующие
   записи `ni`/`fe`/`al` и тексты подписей не менялись.
2. `ThermoGar_app.py` не менялся: после появления ключей шесть прежних
   обращений возвращают словарь и не бросают `KeyError`.
3. Добавлен регрессионный тест `tools/test_ui_databases_jm.py` — 14 баз ×
   6 словарей, плюс проверка значений по паспортам/TDB и AST-проверка того,
   что все `*_DEFAULTS[database_key]` приложения (кроме охранённого
   `CONCENTRATION_SCAN_DEFAULTS`) покрыты.
4. Живой прогон настоящего приложения (Playwright, headless Chromium) на
   `jm_fe` — см. раздел 6.
5. Пересняты снимки 29-Д на исправленном приложении — 9 состояний × 2 темы,
   18 кадров в `results/wave29_b/snimki/` — см. раздел 7.

## 3. Что задано: база × 6 разделов

Полная сводка — `results/wave29_b/evidence/defaults_summary.md` и
`defaults_summary.json` (генерируются `summarize_defaults.py` из кода).
T в таблице — °C. «fixed» — постоянные добавки сечения (сечение задаётся в
ат.%, как и подписано в интерфейсе). «линии 1/5» — `tieline_every = 5`.

| База | Бинарная T–X | Многокомпонентное T–X | Тройная T=const | Карта доли фазы | Затвердевание | Энергии |
|---|---|---|---|---|---|---|
| `jm_fe` | FE–C, wt; C 0–6.7 (0.1); T 400–1600 (10) | C, fixed CR=18, NI=8; C 0–1.5 ат.% (0.25); T 600–1200 (25) | CR–NI–FE, 800; шаг 5; линии 1/5 | C–CR–FE, 800; CEMENTITE, wt; шаг 20; порог 0.1 | старт 1500, шаг 10 | BCC_A2, FCC_A1, LIQUID; движущая FCC_A1; T₀ BCC_A2/FCC_A1; C 0–2 wt (0.1); T 300–1700 (25); T₀ 200–950 |
| `jm_ss` | FE–CR, wt; C 0–30 (1); T 400–1600 (10) | C, fixed CR=18, NI=8; C 0–1.5 ат.% (0.25); T 600–1200 (25) | CR–NI–FE, 800; шаг 5; линии 1/5 | C–CR–FE, 800; M23C6, wt; шаг 20; порог 0.1 | старт 1500, шаг 10 | BCC_A2, FCC_A1, LIQUID, SIGMA; движущая FCC_A1; T₀ BCC_A2/FCC_A1; CR 10–30 wt (1); T 300–1600 (25); T₀ 600–1200 |
| `jm_gs` | FE–C, wt; C 0–6.7 (0.1); T 400–1600 (10) | C, fixed MN=1, SI=0.3; C 0–1.5 ат.% (0.25); T 600–1200 (25) | MN–SI–FE, 800; шаг 5; линии 1/5 | C–CR–FE, 800; CEMENTITE, wt; шаг 20; порог 0.1 | старт 1500, шаг 10 | BCC_A2, FCC_A1, LIQUID, CEMENTITE; движущая FCC_A1; T₀ BCC_A2/FCC_A1; C 0–2 wt (0.1); T 300–1700 (25); T₀ 200–950 |
| `jm_ci` | FE–C, wt; C 0–6.7 (0.1); T 400–1600 (10) | C, fixed SI=2.5, MN=0.7; C 2–4.5 ат.% (0.25); T 600–1300 (25) | C–SI–FE, 1000; шаг 5; линии 1/5 | C–SI–FE, 800; GRAPHITE, wt; шаг 20; порог 0.1 | старт 1400, шаг 10 | BCC_A2, FCC_A1, LIQUID, GRAPHITE; движущая FCC_A1; T₀ BCC_A2/FCC_A1; C 2–4.5 wt (0.1); T 300–1500 (25); T₀ 600–1100 |
| `jm_ni` | NI–AL, at; C 0–35 (1); T 400–1600 (10) | AL, fixed CR=8; C 0–30 ат.% (2); T 625–1625 (50) | AL–CR–NI, 1000; шаг 5; линии 1/5 | AL–CR–NI, 1000; GAMMA_PRIME, at; шаг 20; порог 0.1 | старт 1600, шаг 10 | FCC_A1, GAMMA_PRIME, LIQUID; движущая GAMMA_PRIME; T₀ FCC_A1/GAMMA_PRIME; AL 0–25 at (1); T 300–1700 (25); T₀ 300–1700 |
| `jm_al` | AL–CU, wt; C 0–55 (1); T 200–800 (10) | CU, fixed MG=1, SI=1; C 0–6 ат.% (0.5); T 300–700 (25) | CU–MG–AL, 500; шаг 10; линии 1/5 | CU–MG–AL, 500; AL2CU, at; шаг 20; порог 0.1 | старт 850, шаг 5 | FCC_A1, LIQUID, AL2CU; движущая LIQUID; T₀ FCC_A1/LIQUID; CU 0–15 at (0.5); T 100–1000 (10); T₀ 100–1000 |
| `jm_mg` | MG–AL, wt; C 0–35 (1); T 200–700 (10) | AL, fixed ZN=1, MN=0.3; C 0–10 ат.% (0.5); T 250–650 (25) | AL–ZN–MG, 350; шаг 5; линии 1/5 | AL–ZN–MG, 350; MG17AL12, wt; шаг 20; порог 0.1 | старт 700, шаг 5 | HCP_A3, LIQUID, MG17AL12; движущая LIQUID; T₀ HCP_A3/LIQUID; AL 0–12 wt (0.5); T 100–700 (10); T₀ 100–700 |
| `jm_ti` | TI–AL, wt; C 0–50 (1); T 400–1600 (10) | AL, fixed V=4; C 0–10 ат.% (0.5); T 400–1200 (25) | AL–V–TI, 800; шаг 5; линии 1/5 | AL–V–TI, 800; HCP_A3, wt; шаг 20; порог 0.1 | старт 1750, шаг 10 | HCP_A3, BCC_A2, LIQUID; движущая BCC_A2; T₀ HCP_A3/BCC_A2; AL 0–10 wt (0.5); T 300–1700 (25); T₀ 400–1200 |
| `jm_zr` | ZR–SN, wt; C 0–10 (0.25); T 400–1600 (10) | SN, fixed FE=0.2, CR=0.1; C 0–3 ат.% (0.1); T 400–1100 (25) | SN–FE–ZR, 800; шаг 5; линии 1/5 | SN–FE–ZR, 800; ZR3FE, wt; шаг 20; порог 0.1 | старт 1950, шаг 10 | HCP_A3, BCC_A2, LIQUID; движущая BCC_A2; T₀ HCP_A3/BCC_A2; SN 0–3 wt (0.1); T 300–1800 (25); T₀ 400–1200 |
| `jm_co` | CO–CR, wt; C 0–40 (1); T 400–1600 (10) | CR, fixed NI=10; C 0–30 ат.% (1); T 600–1500 (25) | CR–NI–CO, 1000; шаг 5; линии 1/5 | CR–NI–CO, 1000; FCC_A1, wt; шаг 20; порог 0.1 | старт 1600, шаг 10 | HCP_A3, FCC_A1, LIQUID, GAMMA_PRIME; движущая FCC_A1; T₀ HCP_A3/FCC_A1; CR 0–30 wt (1); T 300–1600 (25); T₀ 300–1200 |
| `jm_solder` | SN–AG, wt; C 0–10 (0.5); T 100–400 (10) | CU, fixed AG=3; C 0–2 ат.% (0.1); T 150–350 (10) | AG–CU–SN, 220; шаг 5; линии 1/5 | AG–CU–SN, 220; BCT_A5, wt; шаг 20; порог 0.1 | старт 300, шаг 5 | BCT_A5, LIQUID, CU41SN11; движущая LIQUID; T₀ BCT_A5/LIQUID; CU 0–5 wt (0.1); T 100–350 (10); T₀ 100–350 |

### Откуда значения

- Элементы — из `elements` паспорта `configs/databases/<id>.json` (проверено
  тестом для каждой базы, каждой вершины/добавки).
- Имена фаз — из фактического `pycalphad Database(...).phases.keys()` для
  каждого из 11 TDB; снимок списков — `results/wave29_b/evidence/phases_jm.json`
  (скрипт `collect_phases.py`; 52/31/35/20/56/69/45/20/17/23/91 фаз).
  Например, в `Fe.tdb` нет `BCC_B2` (есть `BCC_A2` и `B2_BCC`), в `Al.tdb`
  нет `GP_MAT`/`THETA_AL2CU` (есть `FCC_A1`/`AL2CU`), поэтому старые имена
  `ni`/`fe`/`al` не копировались — каждая фаза проверена по своей базе.
- Числа — стартовые рабочие окна интерфейса, а не аттестованные границы
  диаграмм и не физические константы. Они не подменяют расчёт: пользователь
  может изменить каждое поле. Для `jm_*` это первые умолчания; полной
  аттестации по литературе/эксперименту они не проходили.

## 4. Проверка значений (что именно утверждает регрессия)

`tools/test_ui_databases_jm.py`, unittest/pytest (лёгкий, без расчёта
равновесий):

- `test_001` — в `DATABASE_DEFINITIONS` 14 баз; у каждого из шести словарей
  ровно те же 14 ключей; каждое обращение `mapping[key]` возвращает dict.
- `test_002` — бинарная T–X: вершины в паспорте, разные, левая = основа;
  единицы `at`/`wt`; `0 ≤ c_min < c_max ≤ 100`, `c_step > 0` и не больше
  диапазона; `t_min < t_max`, `t_step > 0`.
- `test_003` — сечение: `variable` в паспорте и не основа; `fixed`
  разбирается штатным `parse_composition`; все элементы фиксированных
  добавок в паспорте, положительны, не основа и не переменный; диапазоны и
  шаги положительны/упорядочены.
- `test_004` — тройная: x/y/dependent — три разных элемента паспорта;
  температура и шаг числа; `0.5 ≤ step ≤ 10`; `tieline_every` целое 1–50.
- `test_005` — карта доли фазы: три разных элемента паспорта; фаза входит в
  канонические `PHASE`-объявления TDB; единицы `at`/`wt`; `2 ≤ step ≤ 20`;
  порог 0–100.
- `test_006` — затвердевание: старт и шаг числа, шаг > 0, старт > шага,
  старт выше `default_temperature` базы и не выше 3000.
- `test_007` — энергии: 2–8 уникальных фаз, все существуют в TDB;
  `driving_phase` в списке; `tzero_phases` ≥2 уникальных, все в списке;
  переменный элемент в паспорте и не основа; единицы `at`/`wt`; диапазоны
  и шаги состава/температуры упорядочены; окно T₀ упорядочено.
- `test_008` — число объявлений `PHASE` в TDB совпадает с каталогом
  (ni=99, fe=132, al=195; для `jm_*` — 11 чисел выше), чтобы разбор не
  потерял фазу молча.
- `test_009` — AST по `app/ThermoGar_app.py`: найдены ровно семь
  `*_DEFAULTS[database_key]`; шесть покрыты словарями с полным набором 14
  ключей, седьмое — охранённый `CONCENTRATION_SCAN_DEFAULTS`.

## 5. Доказательства: до / после

До правки (исходный `main` d2e33bc2, `check_defaults.py --app D:\Pets\ThermoGar\app`):
`missing_pairs=66` — все 11 `jm_*` падают `KeyError` во всех шести словарях.
Файл: `results/wave29_b/evidence/before_keyerror.txt` (там же traceback):

```
app=D:\Pets\ThermoGar\app databases=14 dictionaries=6 accesses=84
failing_databases=['jm_fe', 'jm_ss', 'jm_gs', 'jm_ci', 'jm_ni', 'jm_al', 'jm_mg', 'jm_ti', 'jm_zr', 'jm_co', 'jm_solder'] missing_pairs=66
Traceback (most recent call last):
  File ".../check_defaults.py", line 76, in main
    t.ENERGY_DEFAULTS["jm_fe"]
    ~~~~~~~~~~~~~~~~~^^^^^^^^^
KeyError: 'jm_fe'
```

После правки (`--app app`):
`missing_pairs=0`, `failing_databases=[]`, exit 0. Файл:
`results/wave29_b/evidence/after_success.txt`.
Машинная опись до/после — `defaults_before.json` / `defaults_after.json`.

## 6. Тесты

Все запуски — `D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe -B -X utf8`
с `PYTHONHASHSEED=0`, из `D:\Pets\ThermoGar-w29b`.

| Набор | Итог | Журнал |
|---|---|---|
| `tools/test_ui_databases_jm.py` (новый) | **9 passed, 182 subtests passed in 7.54s** | `results/wave29_b/logs/pytest_ui_databases_jm.log` |
| `tools/test_version_consistency.py` | **181 passed in 2.08s** (нагрузка поставки = 164, assert прошёл) | `results/wave29_b/logs/pytest_version_consistency.log` |
| `tools/test_ui_databases.py` (существующий) | **4 passed in 243.49s (0:04:03)** | `results/wave29_b/logs/pytest_ui_databases.log` |
| `tools/test_wave21_m.py` (существующий) | **22 passed in 312.51s (0:05:12)** | `results/wave29_b/logs/pytest_wave21_m.log` |
| живой UI-прогон `live_check.py` | **ok=true**, 5 снимков состояния, 0 исключений/KeyError, exit 0 | `results/wave29_b/logs/live_check.log`, `evidence/live_check.json` |
| пересъёмка `snimki.py` | **9 состояний × 2 темы = 18 PNG**, exit 0 | `results/wave29_b/logs/snimki_run2.log`, `results/wave29_b/snimki/` |

### Живой UI

`results/wave29_b/scripts/live_check.py` сам поднял настоящий Streamlit на
порту 8643 с отдельным `THERMOGAR_STATE_ROOT`, открыл страницу в headless
Chromium, выбрал в боковой панели «Железо и сплавы — база Fe» (`jm_fe`) и
прошёл вкладки. В каждом из пяти снимков (`after_select_jm_fe`, затем
открытие «Диаграммы», «Затвердевание», «Энергии», «Модели»):
`exception_count=0`, `keyerror_in_body=false`, `traceback_in_body=false`.
В списке вкладок присутствуют все восемь верхних вкладок, включая «Модели»;
у «Модели» доступны все шесть подвкладок: `TTT/CCT`, «Ползучесть», «Кривая
течения», «Отпуск», «Реаустенитизация», «SFE, укрупнение и усталость».
Единственные console-errors — служебные сообщения Streamlit о недоступной
телеметрии (`Failed to fetch metrics config...`), к приложению не относятся.

Живой прогон проверял выбор/открытие вкладок, **не** нажимал кнопки
расчётов на старых разделах («Диаграммы»/«Затвердевание»/«Энергии»).
Отдельно пересъёмка `snimki.py` на `jm_fe` с составом 5140 успешно
отработала кнопки «Рассчитать ЭДУ» и «Рассчитать свойства» и сняла их
результаты; это подтверждает, что выбранная база доходит до модельных
разделов.

### Снимки 29-Б

`results/wave29_b/snimki/` — 18 PNG: `01`–`06` — формы шести подвкладок
«Модели», `07` — SFE/ЭДУ результат с раскрытыми источниками, `08` — форма
«Термофизические свойства», `09` — результат. Каждый кадр в светлой и
тёмной теме (`_svet.png`, `_tyomn.png`). Скрипт — копия
`results/wave29_d/scripts/snimki.py` с двумя отличиями: вывод в
`results/wave29_b/snimki/` и актуальная подпись кнопки «Рассчитать ЭДУ»
(тексты 29-Д применены после исходных снимков; старый скрипт искал
«Рассчитать SFE»). Первый прогон 29-Б упал на этой устаревшей подписи
после 8 из 9 состояний; его кадры не удалены, а перенесены в
`_to_delete/wave29_b/snimki_pervyy_progon/` с описью sha256
(`_to_delete/wave29_b/snimki_pervyy_progon_sha256.txt`). Затем подпись в
нашем скрипте исправлена, прогон повторён целиком — 9/9 состояний.

## 7. Правила проекта, границы, риски

- Байты `databases/` не менялись: sha256 11 `.tdb` до и после совпадают
  (`evidence/databases_sha256_before.txt`, `..._after.txt`, сравнение
  `identical: True`). `configs/`, версия, установщик, лицензии, тексты
  экрана не менялись.
- Новых `app/*.py` нет: изменён только существующий
  `app/thermogar_app_texts.py`; `test_version_consistency.py` — 181 passed,
  нагрузка 164.
- Умолчания — данные, а не новые подписи; слова экрана не тронуты.
- Ничего не удалено: промежуточный прогон снимков и байткод Python
  перенесены в `_to_delete/wave29_b/` с `inventar_sha256.txt`.
- Риски/остаток:
  - значения для `jm_*` — рабочие стартовые окна, не аттестованные
    фазовые диаграммы; конкретный расчёт на некоторых окнах может не
    сойтись/быть медленным, пользователь меняет поля;
  - для `jm_*` проверены существование и согласованность умолчаний, рендер
    вкладок и два модельных расчёта на `jm_fe`; полная матрица расчётов
    старых разделов на всех 11 новых базах не прогонялась;
  - `CONCENTRATION_SCAN_DEFAULTS` для `jm_*` остался без записи намеренно:
    его обращение охранено `.get`, действуют прежние 0 / 20 / шаг 1;
  - полная регрессия `test_ui_f -m slow` не запускалась (задача — умолчания
    и точечная проверка; тяжёлые расчёты старых баз не затронуты).

## 8. Файлы-доказательства

Код/тест:
- `app/thermogar_app_texts.py` — шесть словарей, +11 записей в каждом.
- `tools/test_ui_databases_jm.py` — новый регрессионный тест.

Результаты (`results/wave29_b/`):
- `evidence/defaults_before.json`, `defaults_after.json` — полный перебор
  84 обращений до/после;
- `evidence/before_keyerror.txt`, `after_success.txt` — вывод с KeyError и
  успешный вывод;
- `evidence/phases_jm.json` — реальные фазы 11 TDB (pycalphad);
- `evidence/pycalphad_crosscheck.json` — сверка всех фаз/элементов умолчаний
  с фактическими списками pycalphad (0 пропусков на 11 базах);
- `evidence/defaults_summary.json`, `defaults_summary.md` — сводка значений;
- `evidence/live_check.json` — живой Playwright-прогон;
- `evidence/databases_sha256_before.txt`, `..._after.txt`;
- `logs/` — журналы `pytest_ui_databases_jm.log`,
  `pytest_version_consistency.log`, `pytest_ui_databases.log`,
  `pytest_wave21_m.log`, `collect_phases.log`, `live_check.log`,
  `snimki_run2.log` и журналы Streamlit;
- `snimki/` — 18 PNG пересъёмки;
- `scripts/check_defaults.py`, `collect_phases.py`, `summarize_defaults.py`,
  `live_check.py`, `run_snimki.py`, `run_app.cmd`, `snimki.py`.

## 9. Git

Коммит кода, теста, снимков и доказательств:
`2cb8b1690d0914a3ea9e20091c3de8a711edaf52` (`2cb8b169`).
`git log --oneline d2e33bc2..wave29-b` на момент этого docs-коммита:

```
2cb8b169 fix(29-Б): умолчания шести разделов для 11 баз jm_* — без KeyError в старых вкладках
0eedbe4f docs(29-Б): отчёт руководителю, полный отчёт и раздел Git
```

`git status --short` на конец работы (перед docs-коммитом этого раздела):

```
(пусто)
```

Этот раздел записан в следующем docs-коммите, поэтому в выводе выше его ещё
нет; итоговый журнал с ним — в сообщении о сдаче задания (`git log` ветки
после пуша). В `main` ничего не сливалось; ветка `wave29-b` запушена в
`origin`.
