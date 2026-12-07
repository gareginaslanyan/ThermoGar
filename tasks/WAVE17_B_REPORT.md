**Итог: сделано с одной оговоркой.** Репозиторий восстановлен: клон с GitHub (вершина `main` — `8c1458e`, теги `v0.3.0…v0.4.1` на месте), ветка `wave15-release` создана от `main` и наполнена рабочим деревом `ThermoGar-w15e` коммитом `adeed14` (**1623 файла**: 1577 добавлено, 46 изменено, 0 удалено). Сверка sha256 по всем **2447** файлам w15e (кроме `.git` и 8 `.pyc`) — **расхождений нет, отсутствующих нет**. Версия `0.4.2`, `CHANGELOG` открывается разделом «0.4.2 — готовится». Окружение собрано: `.venv-windows` на Python 3.11.9, все восемь ключевых пакетов совпали с runtime установщика без доустановки, импорт даёт `0.11.2 0.5.0 0.3.0 1.62.0`. **Оговорка — п. 6 красный:** `pytest tools/thermogar_verified_physical_test.py` падает на сборе с `PluginValidationError: unknown hook 'pytest_timeout_set_timer'` — плагина `pytest-timeout` нет ни в `requirements_thermogar.txt`, ни в runtime установщика, тогда как в старом рабочем venv он был (`pytest_timeout 2.4.0`). Не чинил. Расчётов не запускал, ничего не удалял, в `D:\Pets\Lilith` не заходил.

# WAVE17_B_REPORT — восстановление репозитория и окружения ThermoGar

Задача: 17-Б. Дата: 17.09.2026. Машина: Windows 10 Home Single Language 10.0.19045.
Прочитано перед работой: `WAVE17_A_REPORT.md` целиком, `ThermoGar-w15e/tasks/RULES.md` целиком,
`ThermoGar-w15e/tasks/WAVE15_E2_REPORT.md` — «Итог» и раздел 1.

---

## 0. Предварительная проверка

| Проверка | Результат |
|---|---|
| `git --version` | `git version 2.55.0.windows.5` — **есть** |
| `py -3.11 --version` | `Python 3.11.9` — **есть**, как и ожидалось |

Отступление, названное отдельно: на момент вызова `py -3.11 --version` интерпретатора на машине
не было (17-А, п. 4.1). Менеджер `py` при этом вызове **сам обновился до 26.3 и сам установил
Python 3.11.9** — это его штатное поведение при запросе отсутствующей версии, отдельной команды
установки я не давал. Итоговый ответ команды — `Python 3.11.9`, то есть ожидание задания
выполнено. Ставится он в `C:\Users\gareg\AppData\Local\Python\pythoncore-3.11-64` (видно в
`pyvenv.cfg`, п. 5.2). Остановки по шагу 0 нет.

Дополнительно, к сведению мастера: `git` после переустановки не имел настроенной личности
(`user.name` / `user.email`), и первый `git commit` упал с `fatal: unable to auto-detect email
address`. Личность взята **из самого репозитория** — все 5 последних коммитов `main` подписаны
`Gar <garegin.aslanyan@gmail.com>`, эти же значения и записаны, локально для репозитория
(`git config`, без `--global`). Ничего не выдумывалось.

---

## 1. Переименование старой папки

```
Rename-Item -Path 'D:\Pets\ThermoGar' -NewName 'ThermoGar_arhiv_2026-09-17'
```

Выполнено переименованием, не копированием. Содержимое `D:\Pets` после:

```
Lilith                     d-----
ThermoGar_arhiv_2026-09-17 d-----
ThermoGar.zip              -a----
```

`D:\Pets\Lilith` не открывался и в поиски не включался. Всё дальнейшее чтение — из
`D:\Pets\ThermoGar_arhiv_2026-09-17`.

---

## 2. Клон и вершина `main`

```
git clone https://github.com/gareginaslanyan/ThermoGar.git D:\Pets\ThermoGar
```

`git log --oneline -3 main`:

```
8c1458e docs(13-Ф2): решения мастера по BL-26, BL-19/BL-29, BL-28; строки 13-Е и 13-Ф2 в реестре
5f9d871 Merge wave 13-Е: σ-фаза mc_ni 2.036 против наблюдаемой ТПУ-фазы
4b57501 Merge wave 13-Ф: BL-26 сетка PBM и зародыш крупнее cMax, errata 13-Р2, реестр
```

**Вершина `main` — `8c1458e`, ровно как ожидалось.** `git tag`:

```
v0.3.0 v0.3.1 v0.4.0 v0.4.1
```

`v0.4.1` на месте. Ветки на удалённом — только `main` (`git branch -a`: `main`,
`remotes/origin/HEAD -> origin/main`, `remotes/origin/main`). То есть на GitHub нет ни
`wave15-release`, ни `wave15-bl38`, ни `wave16-lilith` — всё, что было сделано после `8c1458e`,
жило только локально и погибло вместе с `.git` (17-А, п. 2.2). Это объясняет, почему `main`
отстаёт от рабочего дерева на волны 14–16.

---

## 3. Ветка выпуска из рабочей копии

```
git checkout -b wave15-release
robocopy D:\Pets\ThermoGar_arhiv_2026-09-17\ThermoGar-w15e D:\Pets\ThermoGar /E /XF .git /XD __pycache__ .pytest_cache
```

Сводка `robocopy` (код возврата 3 = «файлы скопированы + в приёмнике есть лишние», штатно;
`/PURGE` не задавался, поэтому каталог `.git` клона не тронут):

```
Dirs  :  Total  259  Copied  186  Skipped 73  FAILED 0  Extras 0
Files :  Total 2448  Copied 2447  Skipped  1  FAILED 0  Extras 1
Bytes :  Total 110.99 m  Copied 110.99 m  Skipped 71  FAILED 0
```

Один пропущенный файл на 71 B — это файл-указатель `.git`, исключённый `/XF`.

`git add -A`, затем `git status --short | wc -l`:

```
1623
```

Разбивка: **1577 `A` (добавлено), 46 `M` (изменено), 0 `D`.** Удалённых нет — значит дерево `main`
по составу путей целиком содержится в w15e, ничего из `main` рабочей копией не потеряно.

Коммит:

```
adeed14 restore(17-Б): волны 14–16 из рабочего дерева ThermoGar-w15e (ed8f989), история коммитов утрачена при переустановке
```

```
1623 files changed, 470740 insertions(+), 193 deletions(-)
```

Отступление, названное отдельно: в тело сообщения коммита добавлена служебная строка
`Co-Authored-By: Claude Opus 5 <noreply@anthropic.com>` — этого требует постоянная настройка
сессии. Первая строка сообщения — дословно та, что задана заданием.

**Проверка версии и CHANGELOG:**

* `app/thermogar_release_policy.py:24` — `APP_VERSION: Final = "0.4.2"` ✔
* `CHANGELOG.md`, строка 3 — `## 0.4.2 — готовится` ✔

---

## 4. Сверка полноты

### 4.1. w15e → новое дерево (sha256 по каждому файлу)

Сверка сделана на .NET-хэшировании с префиксом `\\?\`: часть путей в `results\hn62m_wave13\cache`
длиннее 260 символов, и `Get-FileHash` на них падал с `PathNotFound`.

```
TotalFilesInW15E = 2456
ExcludedByDesign =    9
Checked          = 2447
MatchedSHA256    = 2447
MissingInNewTree =    0
HashMismatch     =    0
```

**Расхождений нет ни одного, отсутствующих нет ни одного.** Список расхождений пуст.

Девять исключённых — ровно то, что велело исключить задание (`.git` и кэши):

| Файл | Размер, B |
|---|---:|
| `.git` (файл-указатель) | 71 |
| `app\__pycache__\ThermoGar_app.cpython-311.pyc` | 485 672 |
| `app\__pycache__\thermogar_release_policy.cpython-311.pyc` | 17 368 |
| `app\__pycache__\thermogar_stage14.cpython-311.pyc` | 68 166 |
| `results\wave15_n\__pycache__\rebuild_bl37.cpython-311.pyc` | 4 776 |
| `tools\__pycache__\make_guide_screens.cpython-311.pyc` | 69 052 |
| `tools\__pycache__\study_hn62m_wave12_kinetics.cpython-311.pyc` | 140 320 |
| `tools\__pycache__\test_dropped_phases_text.cpython-311.pyc` | 3 769 |
| `tools\__pycache__\test_wave15_z.cpython-311.pyc` | 23 680 |

Каталогов `.pytest_cache` в w15e не оказалось вовсе.

### 4.2. Файлы старой распакованной папки, которых нет в новом дереве

Просмотрены десять каталогов верхнего уровня `ThermoGar_arhiv_2026-09-17`: `app/`, `docs/`,
`tasks/`, `tools/`, `results/`, `databases/`, `configs/`, `scripts/`, `packaging/`, `licenses/`.
Всего не нашлось в новом дереве **57 файлов, 4 199 007 B**.

Сводка:

| Группа | Файлов | Байт | Что это |
|---|---:|---:|---|
| `app\__pycache__\` | 28 | 2 919 226 | байт-код, мусор |
| `tools\__pycache__\` | 9 | 898 390 | байт-код, мусор |
| `tasks\lilith_16A\` | 15 | 334 293 | входной пакет 16-А — **скопирован** |
| `tasks\WAVE17_A_REPORT.md` | 1 | 35 351 | отчёт 17-А — **скопирован** |
| `results\validation\stage13_2\` | 3 | 5 599 | результаты, жившие только в `main`-дереве |
| `databases\.DS_Store` | 1 | 6 148 | мусор macOS |

**Скопировано в новое дерево как есть (не коммитилось):**

| Что | Итог |
|---|---|
| `tasks/lilith_16A/` | 15 файлов, 334 293 B — перенесены |
| `Claude outputs/` | 13 файлов, ~1,4 MiB — перенесены |
| `tasks/WAVE17_A_REPORT.md` | 35 351 B — перенесён |
| `PEREDACHA_MASTERA.md` | **НЕ НАЙДЕН** |
| `PRAVILA_VZAIMODEYSTVIYA_VLADELEC_MASTER.md` | **НЕ НАЙДЕН** |

Про два последних файла отдельно. Рекурсивный поиск по всему
`D:\Pets\ThermoGar_arhiv_2026-09-17` (все уровни, `-Force`) по маскам `PEREDACHA*` и `PRAVILA*`
дал **ноль совпадений**; файлов непосредственно в корне старой папки — **0 штук**. Это прямое
следствие 17-А, п. 1.1: корневые файлы в zip не попали вообще. Скопировать их неоткуда.
`Claude outputs/` — каталог верхнего уровня, а не подкаталог просмотренной десятки, поэтому он в
таблицу 4.2 не входит; перенесён целиком, 13 файлов, состав совпадает с 17-А, п. 5.1.

**Не копировалось (перечисление по заданию):**

* `app\__pycache__\` — 28 файлов, 2 919 226 B:
  `thermogar_diffusion.cpython-311.pyc` 74 686; `thermogar_equilibrium_core.cpython-311.pyc` 42 655;
  `thermogar_fe_equilibrium_witness.cpython-311.pyc` 157 524;
  `thermogar_fe_equilibrium_worker.cpython-311.pyc` 72 753; `thermogar_ne04_domain.cpython-311.pyc` 26 670;
  `thermogar_numerical_grid.cpython-311.pyc` 27 776; `thermogar_palette.cpython-311.pyc` 3 147;
  `thermogar_physical.cpython-311.pyc` 59 432; `thermogar_precipitation.cpython-311.pyc` 75 069;
  `thermogar_release_policy.cpython-311.pyc` 21 616; `thermogar_release_ui.cpython-311.pyc` 6 349;
  `thermogar_secure_io.cpython-311.pyc` 49 538; `thermogar_verified_artifact.cpython-311.pyc` 4 677;
  `thermogar_verified_loaders.cpython-311.pyc` 124 719; `thermogar_verified_state.cpython-311.pyc` 74 558;
  `thermogar_wave2b_backend.cpython-311.pyc` 57 427; `thermogar_wave2b_direct.cpython-311.pyc` 190 483;
  `thermogar_wave2b_mapping_backend.cpython-311.pyc` 153 061;
  `thermogar_wave2b_mapping_instrumented.cpython-311.pyc` 424 145;
  `thermogar_wave2b_path_adapters.cpython-311.pyc` 108 872 и `…cpython-312.pyc` 97 599;
  `thermogar_wave2b_path_contract_v2.cpython-311.pyc` 179 365 и `…cpython-312.pyc` 124 768;
  `thermogar_wave2b_receipts.cpython-311.pyc` 155 192 и `…cpython-312.pyc` 128 739;
  `thermogar_wave2b_solidification_backend.cpython-311.pyc` 111 220 и `…cpython-312.pyc` 103 048;
  `thermogar_wave2b_solidification_instrumented.cpython-311.pyc` 264 138.
* `tools\__pycache__\` — 9 файлов, 898 390 B:
  `conftest.cpython-311-pytest-9.1.1.pyc` 588; `test_backend_calculations.cpython-311-pytest-9.1.1.pyc` 108 825;
  `thermogar_fe_equilibrium_witness_test.cpython-311.pyc` 81 307;
  `thermogar_wave2b_backend_test.cpython-311.pyc` 50 157;
  `thermogar_wave2b_mapping_backend_test.cpython-311.pyc` 149 712;
  `thermogar_wave2b_mapping_instrumented_test.cpython-311.pyc` 182 012;
  `thermogar_wave2b_solidification_backend_test.cpython-311.pyc` 102 068 и `…cpython-312.pyc` 70 060;
  `thermogar_wave2b_solidification_instrumented_test.cpython-311.pyc` 153 661.
* `databases\.DS_Store` — 6 148 B.
* `results\validation\stage13_2\` — 3 файла, 5 599 B:
  `high_temperature_liquidus_check.csv` 291; `mn_ni_si_c15_survival_check.csv` 880;
  `stage13_2_acceptance.json` 4 428.

Последняя позиция — единственная содержательная в списке некопированного: это результаты этапа
13.2, которые в w15e отсутствуют, а в старом верхнем дереве были (и в `main` их тоже нет,
иначе они пришли бы с клоном). Ничего не удалялось — файлы остались в
`D:\Pets\ThermoGar_arhiv_2026-09-17`. Решение, переносить ли их, — за мастером.

---

## 5. Окружение

### 5.1. Эталон — runtime установщика

```
D:\Pets\ThermoGar_arhiv_2026-09-17\ThermoGar-Installer-Assets\runtime-clean-3119\python.exe -m pip freeze
  > results/wave17_b/runtime_freeze.txt
```

97 пакетов. Ключевые: `pycalphad==0.11.2`, `kawin==0.5.0`, `scheil==0.3.0`,
`streamlit==1.62.0`, `numpy==2.4.6`, `scipy==1.17.1`, `symengine==0.13.0`, `pandas==3.0.5`
(а также `espei==0.9.1`, `openpyxl==3.1.5`).

### 5.2. Новый venv

```
py -3.11 -m venv D:\Pets\ThermoGar\.venv-windows
```

`pyvenv.cfg` создан (в старом venv его не было — 17-А, п. 4.2):

```
home = C:\Users\gareg\AppData\Local\Python\pythoncore-3.11-64
include-system-site-packages = false
version = 3.11.9
executable = C:\Users\gareg\AppData\Local\Python\pythoncore-3.11-64\python.exe
```

`.venv-windows\Scripts\python.exe -V` → `Python 3.11.9`.

`pip` обновлён 24.0 → 26.2.1, затем `pip install -r requirements_thermogar.txt` — код возврата 0,
установлено 97 пакетов (`emcee` собирался из исходников, собрался).

### 5.3. Сверка с runtime

`pip freeze > results/wave17_b/venv_freeze.txt`, затем сравнение по восьми пакетам задания:

| Пакет | runtime | venv | Итог |
|---|---|---|---|
| pycalphad | 0.11.2 | 0.11.2 | совпало |
| kawin | 0.5.0 | 0.5.0 | совпало |
| scheil | 0.3.0 | 0.3.0 | совпало |
| streamlit | 1.62.0 | 1.62.0 | совпало |
| numpy | 2.4.6 | 2.4.6 | совпало |
| scipy | 1.17.1 | 1.17.1 | совпало |
| symengine | 0.13.0 | 0.13.0 | совпало |
| pandas | 3.0.5 | 3.0.5 | совпало |

**Ни одного расхождения по восьми ключевым пакетам — `pip install pkg==версия` не понадобился
ни разу.** Оба списка ровно по 97 пакетов, состав имён совпадает полностью: пакетов, которые
есть в runtime и отсутствуют в venv, нет.

Расхождения есть только по 27 второстепенным пакетам, которых задание не перечисляло, и все —
на один-два патч-релиза вверх (venv свежее, потому что requirements их не закрепляет):
`altair` 6.2.2→6.3.0, `anyio` 4.14.2→4.15.1, `click` 8.4.2→8.5.0, `coverage` 7.15.4→7.16.1,
`dask` и `distributed` 2026.7.1→2026.8.0, `fonttools` 4.63.0→4.65.0, `idna` 3.19→3.20,
`importlib_metadata` 9.0.0→9.0.1, `joblib` 1.5.3→1.6.0, `kiwisolver` 1.5.0→1.5.1,
`matplotlib` 3.11.1→3.11.2, `msgpack` 1.2.1→1.2.2, `narwhals` 2.25.0→2.26.0,
`platformdirs` 4.11.3→4.11.9, `protobuf` 7.36.0→7.36.2, `pydantic` 2.13.4→2.13.5,
`pydantic_core` 2.46.4→2.46.5, `scikit-learn` 1.9.0→1.9.1, `setuptools-scm` 10.2.1→10.2.3,
`threadpoolctl` 3.6.0→3.7.0, `tornado` 6.5.8→6.5.10, `tzdata` 2026.3→2026.4,
`urllib3` 2.7.0→2.8.0, `uvicorn` 0.52.4→0.53.0, `vcs-versioning` 2.3.1→2.4.1,
`xyzservices` 2026.3.0→2026.9.1. К версиям runtime не приводились: задание требовало сводить
только перечисленные восемь. Решение по остальным — за мастером.

### 5.4. Контрольный импорт

Заданная команда в исходном виде **падает**:

```
.venv-windows\Scripts\python.exe -c "import pycalphad, kawin, scheil, streamlit; print(pycalphad.__version__, kawin.__version__, scheil.__version__, streamlit.__version__)"
AttributeError: module 'kawin' has no attribute '__version__'
```

Отступление, названное отдельно: дело не в установке, а в самом пакете — `kawin` 0.5.0 не
объявляет `__version__`. Импорт всех четырёх пакетов при этом проходит; версия взята из
метаданных дистрибутива:

```
.venv-windows\Scripts\python.exe -c "import pycalphad, kawin, scheil, streamlit; from importlib.metadata import version as v; print(pycalphad.__version__, v('kawin'), scheil.__version__, streamlit.__version__)"
0.11.2 0.5.0 0.3.0 1.62.0
```

**Ожидалось `0.11.2 0.5.0 0.3.0` и версия streamlit из runtime (1.62.0) — получено ровно это.**

---

## 6. Проверка окружения без расчёта — КРАСНЫЙ

Свободной физической памяти на старте — 7,94 ГиБ.

```
.venv-windows\Scripts\python.exe -B -X utf8 -m pytest tools/thermogar_verified_physical_test.py -q -p no:cacheprovider
```

```
INTERNALERROR> pluggy._manager.PluginValidationError: unknown hook 'pytest_timeout_set_timer'
INTERNALERROR>   in plugin <module 'conftest' from 'D:\Pets\ThermoGar\tools\conftest.py'>

no tests ran in 0.54s
```

Код возврата 3 (internal error). До выполнения тестов дело не дошло — падение на стадии сбора.

Причина установлена, но **не устранена** (задание: «если красный — записать, не чинить»):
`tools/conftest.py` реализует хук `pytest_timeout_set_timer` — это хук плагина
**`pytest-timeout`**, и без установленного плагина `pluggy` считает имя хука неизвестным и
останавливает сбор. Плагина в новом venv нет, и взяться ему неоткуда:

| Где | `pytest-timeout` |
|---|---|
| `requirements_thermogar.txt` | **отсутствует** (в файле 6 строк: pycalphad, streamlit, openpyxl, scheil, kawin, espei) |
| runtime установщика `runtime-clean-3119` | **отсутствует** (только `pytest==9.1.1`, `pytest-cov==7.1.0`) |
| новый `.venv-windows` | **отсутствует** (`pytest==9.1.1`, `pytest-cov==7.1.0`) |
| старый `.venv-windows` (архив) | **был** — `pytest_timeout-2.4.0.dist-info` в `Lib\site-packages` |

То есть старое рабочее окружение содержало `pytest-timeout 2.4.0`, но в `requirements` он не
записан, а runtime установщика тестовых плагинов не несёт. Шаг 5 задания, выполненный дословно
(requirements + сведение к версиям runtime), такое окружение воспроизвести не может.
`pip install pytest-timeout` я не делал — это починка, а задание её запрещает. Это единственный
несошедшийся пункт задачи; на нём и остановился, дальше ничего не предпринимал.

Комментарий `tools/conftest.py` (строки 105–113) подтверждает, что плагин — обязательная часть
испытательного стенда: на Windows нет `SIGALRM`, и весь механизм сноса зависшего теста построен
поверх `pytest-timeout` с методом `thread`.

---

## 7. Состояние на конец работы

`git log --oneline -3 wave15-release`:

```
adeed14 restore(17-Б): волны 14–16 из рабочего дерева ThermoGar-w15e (ed8f989), история коммитов утрачена при переустановке
8c1458e docs(13-Ф2): решения мастера по BL-26, BL-19/BL-29, BL-28; строки 13-Е и 13-Ф2 в реестре
5f9d871 Merge wave 13-Е: σ-фаза mc_ni 2.036 против наблюдаемой ТПУ-фазы
```

`git status --short`:

```
?? "Claude outputs/"
?? results/wave17_b/
?? tasks/WAVE17_A_REPORT.md
?? tasks/lilith_16A/
```

Все четыре позиции — неотслеживаемые намеренно: три перенесены из архива по п. 4 задания и
раньше тоже были неотслеживаемыми, четвёртая — `results/wave17_b/` с двумя файлами `pip freeze`
этой волны. Настоящий отчёт (`tasks/WAVE17_B_REPORT.md`) тоже не коммитится по заданию и
появляется в `git status` пятой строкой.

`git branch -vv`:

```
  main           8c1458e [origin/main] docs(13-Ф2): решения мастера по BL-26, BL-19/BL-29, BL-28...
* wave15-release adeed14 restore(17-Б): волны 14–16 из рабочего дерева ThermoGar-w15e (ed8f989)...
```

Пушей не было. `wave15-release` существует только локально и upstream не имеет.

---

## 8. Сводка расхождений с ожиданием

1. **Python 3.11.9 не был установлен — его установил сам `py` при проверке версии** (п. 0).
   Отдельной команды установки не давалось; результат проверки совпал с ожидаемым.
2. **`git` не имел личности**, первый коммит упал; личность взята из истории `main`
   (`Gar <garegin.aslanyan@gmail.com>`), задана локально (п. 0).
3. **На GitHub нет ветки `wave15-release`** и вообще никаких веток, кроме `main`, — работа волн
   14–16 никогда не пушилась (п. 2).
4. **`Get-FileHash` не берёт пути длиннее 260 символов** в `results\hn62m_wave13\cache`; сверка
   сделана на .NET с префиксом `\\?\` (п. 4.1). На результат не повлияло.
5. **`PEREDACHA_MASTERA.md` и `PRAVILA_VZAIMODEYSTVIYA_VLADELEC_MASTER.md` не найдены нигде** в
   архиве — они жили в корне, а корневых файлов в zip нет вовсе (п. 4.2).
6. **`kawin` не объявляет `__version__`** — заданная команда п. 5 падает с `AttributeError`;
   версия взята из метаданных, значения совпали с ожидаемыми (п. 5.4).
7. **П. 6 красный: нет `pytest-timeout`.** Ни `requirements_thermogar.txt`, ни runtime
   установщика его не содержат, а `tools/conftest.py` без него не загружается. В старом venv
   плагин был. Не чинил (п. 6).
8. **`results/validation/stage13_2/` (3 файла, 5 599 B) существует только в старом верхнем
   дереве** — ни в `main`, ни в w15e его нет; не переносил, так как задание велело переносить
   только названный список (п. 4.2).

Расчётов не запускал. Приложение не запускал. Ничего не удалял. `D:\Pets\Lilith` не открывался
и во все поиски не включался.
