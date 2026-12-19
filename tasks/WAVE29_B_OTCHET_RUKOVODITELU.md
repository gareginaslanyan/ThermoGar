# Волна 29-Б — отчёт руководителю проекта

Дата: 19.12.2026. Ветка `wave29-b` (запушена), база `main` = `d2e33bc2`.
Рабочее дерево — `D:\Pets\ThermoGar-w29b`; в `main` ничего не сливалось.

## Вердикт одной строкой

Критичный дефект устранён: для всех 11 баз `jm_*` во всех шести словарях
разделов заданы проверенные умолчания, 84 обращения (14 баз × 6 словарей)
проходят без `KeyError`, живой выбор `jm_fe` открывает вкладки «Диаграммы»,
«Затвердевание», «Энергии» и «Модели» без исключений, тесты зелёные,
нагрузка поставки осталась 164.

## Ветка и хеш коммита

- Ветка **`wave29-b`**, коммит кода/теста/результатов — **`2cb8b169`**
  (полный хеш и `git log` — в разделе «Git» ниже). Отчёт, строка реестра и раздел
  «Git» — последующие docs-коммиты этой же ветки. В `main` не сливалось.

## Что сделано

- В `app/thermogar_app_texts.py` в шесть словарей добавлено по 11 записей
  `jm_fe`, `jm_ss`, `jm_gs`, `jm_ci`, `jm_ni`, `jm_al`, `jm_mg`, `jm_ti`,
  `jm_zr`, `jm_co`, `jm_solder`. Записи старых `ni`/`fe`/`al`, подписи и
  тексты экрана не трогались; `ThermoGar_app.py` не менялся.
- Разбор исходника: `git grep -n '_DEFAULTS\[' -- app` даёт ровно 7 мест в
  `ThermoGar_app.py` — шесть неохранённых (5704/6085/6598/6993/7609/8456 в
  `main` d2e33bc2) и одно охранённое `CONCENTRATION_SCAN_DEFAULTS` (5312,
  условие с `.get(database_key, {})` на 5313–5314). Других `_DEFAULTS[` нет;
  остальные `[database_key]` — `DATABASE_DEFINITIONS` и карты
  `RELEASE_DATABASE_*`, в них все 14 ключей уже есть с 28-А.
- Добавлен лёгкий регрессионный тест `tools/test_ui_databases_jm.py`:
  14 баз × 6 обращений + проверки значений по паспортам/TDB + AST-проверка
  покрытия всех `*_DEFAULTS[database_key]` приложения.
- Имена фаз взяты из фактического `pycalphad Database(...).phases.keys()`
  для каждого из 11 TDB (`results/wave29_b/evidence/phases_jm.json`);
  элементы — из `elements` паспортов `configs/databases/jm_*.json`.
- Живой Playwright-прогон настоящего Streamlit на `jm_fe` и пересъёмка
  29-Д (`results/wave29_b/snimki/`, 18 PNG) — см. ниже.

## Что задано: база × 6 разделов

T — °C; в скобках шаг. «fixed» — постоянные добавки сечения (сечение в
ат.%); «линии 1/5» — `tieline_every=5`. Полная сводка со всеми полями —
`results/wave29_b/evidence/defaults_summary.md` и `defaults_summary.json`.
Все фазы ниже реально есть в TDB своей базы (проверено тестом).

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

Числа — рабочие стартовые окна интерфейса, не аттестованные границы диаграмм
и не физические константы; пользователь меняет их в полях. Все значения
валидны по структуре: элементы есть в паспорте, единицы `at`/`wt`,
`c_min < c_max`, `t_min < t_max`, фазы существуют в своей TDB.

## Доказательства

### KeyError до / успех после

До правки, исходный `main` d2e33bc2 (`results/wave29_b/evidence/before_keyerror.txt`):

```
app=D:\Pets\ThermoGar\app databases=14 dictionaries=6 accesses=84 failing_databases=['jm_fe', 'jm_ss', 'jm_gs', 'jm_ci', 'jm_ni', 'jm_al', 'jm_mg', 'jm_ti', 'jm_zr', 'jm_co', 'jm_solder'] missing_pairs=66
Traceback (most recent call last):
  File "...\check_defaults.py", line 76, in main
    t.ENERGY_DEFAULTS["jm_fe"]
    ~~~~~~~~~~~~~~~~~^^^^^^^^^
KeyError: 'jm_fe'
```

После правки (`results/wave29_b/evidence/after_success.txt`):

```
app=D:\Pets\ThermoGar-w29b\app databases=14 dictionaries=6 accesses=84 failing_databases=[] missing_pairs=0
EXIT=0
```

### Тесты

| Набор | Итог |
|---|---|
| `tools/test_ui_databases_jm.py` (новый) | **9 passed, 182 subtests passed in 7.54s** |
| `tools/test_version_consistency.py` | **181 passed in 2.08s**; assert нагрузки `len(payload) == 164` прошёл |
| `tools/test_ui_databases.py` (существующий, 14 баз) | **4 passed in 243.49s (0:04:03)** |
| `tools/test_wave21_m.py` (существующий, точные умолчания) | **22 passed in 312.51s (0:05:12)** |

Журналы: `results/wave29_b/logs/pytest_ui_databases_jm.log`,
`results/wave29_b/logs/pytest_version_consistency.log`,
`results/wave29_b/logs/pytest_ui_databases.log`,
`results/wave29_b/logs/pytest_wave21_m.log`.

### Живой UI

`results/wave29_b/scripts/live_check.py` поднял настоящий Streamlit на порту
8643 с отдельным state root, открыл его headless Chromium, выбрал в боковой
панели `jm_fe` («Железо и сплавы — база Fe») и открыл вкладки. Итог
`evidence/live_check.json`: **`ok: true`**; все 5 снимков состояния
(`after_select_jm_fe` и открытие «Диаграммы», «Затвердевание», «Энергии»,
«Модели») — `exception_count=0`, `keyerror_in_body=false`,
`traceback_in_body=false`; вкладка «Модели» присутствует среди восьми
верхних, все 6 её подвкладок доступны. Журнал — `logs/live_check.log`.

Дополнительно `results/wave29_b/scripts/snimki.py` на исправленном
приложении снял **18 PNG (9 состояний × 2 темы)** в
`results/wave29_b/snimki/`: формы шести подвкладок «Модели», результат
ЭДУ/SFE с раскрытыми источниками, форма и результат «Термофизических
свойств». Это живой прогон с нажатием «Рассчитать ЭДУ» и «Рассчитать
свойства» на `jm_fe` с составом 5140. В скрипте 29-Б обновлена устаревшая
подпись кнопки (`Рассчитать SFE` → `Рассчитать ЭДУ`, тексты 29-Д уже
применены); первый неполный прогон (8/9) перенесён в
`_to_delete/wave29_b/snimki_pervyy_progon/` с sha256.

### Что проверено / не проверено

**Проверено:** все 14 баз × 6 словарей на отсутствие `KeyError` и валидность
значений (тест); фазы — по фактическим TDB (`phases_jm.json`); живой рендер
и доступность вкладок на `jm_fe`; два модельных расчёта на `jm_fe` в
снимках; неизменность байтов `databases/` (sha256 11 `.tdb` до/после
совпали), неизменность версии/установщика/текстов, нагрузка 164;
существующие `test_ui_databases.py` (4 passed) и `test_wave21_m.py`
(22 passed) остались зелёными.

**Не проверено:** полная матрица расчётов старых разделов
(«Диаграммы»/«Затвердевание»/«Энергии») на всех 11 новых базах не
прогонялась — живой прогон только открывал вкладки, не нажимал их кнопки
расчёта. Полная регрессия `test_ui_f -m slow` не запускалась. Числа
умолчаний не аттестованы как физические границы; на части окон возможны
медленный расчёт/несходимость, пользователь меняет поля.

## Риски и что осталось

- Умолчания `jm_*` — стартовые рабочие окна; при необходимости уточнять
  их по мере реальных расчётов/пожеланий владельца.
- `CONCENTRATION_SCAN_DEFAULTS` для `jm_*` намеренно без записей: обращение
  охранено `.get`, действуют прежние 0 / 20 / шаг 1 (словарь не входил в
  шесть неохранённых и зафиксирован тестом `test_wave21_m`).
- Других известных дефектов в рамках диагноза нет; полная регрессия
  выпуска — на усмотрение мастера.

## Пути к доказательствам

- Код: `app/thermogar_app_texts.py`; тест: `tools/test_ui_databases_jm.py`.
- До/после: `results/wave29_b/evidence/before_keyerror.txt`,
  `after_success.txt`, `defaults_before.json`, `defaults_after.json`.
- Фазы и сводка: `evidence/phases_jm.json`, `evidence/defaults_summary.md`,
  `defaults_summary.json`, `evidence/pycalphad_crosscheck.json`.
- Живой UI: `evidence/live_check.json`, `logs/live_check.log`,
  `scripts/live_check.py`.
- Снимки: `results/wave29_b/snimki/` (18 PNG), `logs/snimki_run2.log`,
  `scripts/snimki.py`, `scripts/run_snimki.py`.
- Хеши баз: `evidence/databases_sha256_before.txt`,
  `..._after.txt`.
- Журналы тестов: `results/wave29_b/logs/pytest_ui_databases_jm.log`,
  `pytest_version_consistency.log`, `pytest_ui_databases.log`,
  `pytest_wave21_m.log`.
- Полный отчёт: `tasks/WAVE29_B_REPORT.md`.

## Git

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
