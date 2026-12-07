# WAVE17_V_REPORT — закрытие красного пункта 17-Б и сохранение ветки выпуска

**Итог: зелено. Красный пункт 17-Б закрыт — `pytest-timeout==2.4.0` установлен, все три файла
тестов прошли (24 + 2 + 39 passed), зависимости стенда заведены в `tools/requirements_tests.txt`,
правило внесено в `RULES.md`, коммит `d3f3d1c`, ветка `wave15-release` лежит на GitHub.**

Расчётов не запускал. Приложение не запускал. Ничего не удалял. `D:\Pets\Lilith` не открывался и
во все поиски не включался. `main` не трогал, теги не ставил.

---

## 1. Зависимости стенда тестов

### 1.1. Установка

```
.venv-windows\Scripts\python.exe -m pip install pytest-timeout==2.4.0
```

```
Collecting pytest-timeout==2.4.0
  Downloading pytest_timeout-2.4.0-py3-none-any.whl.metadata (20 kB)
Requirement already satisfied: pytest>=7.0.0 in .\.venv-windows\Lib\site-packages (from pytest-timeout==2.4.0) (9.1.1)
Downloading pytest_timeout-2.4.0-py3-none-any.whl (14 kB)
Installing collected packages: pytest-timeout
Successfully installed pytest-timeout-2.4.0
```

Ни один другой пакет не тронут: все зависимости плагина уже стояли (`Requirement already
satisfied` по `pytest`, `colorama`, `iniconfig`, `packaging`, `pluggy`, `pygments`). Сверка
восьми ключевых пакетов из 17-Б, п. 5.3 не нарушена — их установка не касалась.

Состояние стенда после установки (`pip list`, строки на `pytest`):

| Пакет | Версия |
|---|---|
| pytest | 9.1.1 |
| pytest-cov | 7.1.0 |
| pytest-timeout | 2.4.0 |

### 1.2. `tools/requirements_tests.txt` — заведён

```
# Стенд тестов; в runtime установщика не входит; conftest.py без pytest-timeout не загружается — 17-Б.
pytest==9.1.1
pytest-cov==7.1.0
pytest-timeout==2.4.0
```

4 строки, UTF-8, LF. Три версии — ровно те, что стоят в `.venv-windows` (таблица выше).

### 1.3. `tasks/RULES.md` — правило внесено

В раздел «Память и параллельность», последним пунктом (после абзаца 15-Т, перед разделом «Чего не
делаем»), строки 120–121:

```
* Окружение тестов ставится по `tools/requirements_tests.txt` поверх
  `requirements_thermogar.txt` (заведено 17-В, причина — 17-Б п. 6).
```

Больше в файле ничего не менялось: `git diff --cached --stat` дал `tasks/RULES.md | 3 +++`
(две строки правила и разделяющая пустая).

---

## 2. Тесты — все три зелёные

Команды даны дословно по заданию, интерпретатор — `.venv-windows\Scripts\python.exe -B -X utf8 -m`.

| Файл | Ожидалось | Получено | Время | Код возврата |
|---|---|---|---|---:|
| `tools/thermogar_verified_physical_test.py` | 24 passed | **24 passed** | 0,98 с | 0 |
| `tools/test_dropped_phases_text.py` | 2 passed | **2 passed** | 0,04 с | 0 |
| `tools/thermogar_verified_properties_test.py` | 39 passed | **39 passed, 5 subtests passed** | 4,19 с | 0 |

Красных нет, останавливаться не пришлось.

### 2.1. `thermogar_verified_physical_test.py` — тот самый файл, что был красным в 17-Б

```
.venv-windows\Scripts\python.exe -B -X utf8 -m pytest tools/thermogar_verified_physical_test.py -q -p no:cacheprovider
```

```
........................                                                 [100%]
24 passed in 0.98s
```

В 17-Б, п. 6 эта же команда давала `INTERNALERROR> pluggy._manager.PluginValidationError: unknown
hook 'pytest_timeout_set_timer'` и код возврата 3 — сбор падал до запуска тестов. Диагноз 17-Б
подтверждён полностью: причина была ровно одна — отсутствие плагина. После установки
`pytest-timeout==2.4.0` тот же файл, той же командой, в том же venv проходит целиком. Ни строки
кода, ни `tools/conftest.py` при этом не правились.

### 2.2. `test_dropped_phases_text.py`

```
..                                                                       [100%]
2 passed in 0.04s
```

### 2.3. `thermogar_verified_properties_test.py`

```
.......................................                             [100%]
39 passed, 5 subtests passed in 4.19s
```

39 тестов — как и ожидалось. Строка «5 subtests passed» — дополнительная к ожиданию, не
расхождение по существу: это подтесты внутри уже посчитанных 39 (см. п. 7.2).

---

## 3. `results/validation/stage13_2/` — перенесён, не коммитился

Из `D:\Pets\ThermoGar_arhiv_2026-09-17\results\validation\stage13_2\` в
`D:\Pets\ThermoGar\results\validation\stage13_2\`. Каталога-приёмника не существовало, создан.
Копирование с сохранением отметок времени; сверка sha256 после переноса:

| Файл | Байт | sha256 (совпал источник/приёмник) |
|---|---:|---|
| `high_temperature_liquidus_check.csv` | 291 | `f34a7d38…9ba45d9` |
| `mn_ni_si_c15_survival_check.csv` | 880 | `66fabffb…19a3de65` |
| `stage13_2_acceptance.json` | 4 428 | `25f8e3e9…c3079df7` |

3 файла, 5 599 B — состав и размеры совпали с таблицей 17-Б, п. 4.2. Все три хэша сошлись
побайтово. В архиве ничего не менялось и не удалялось.

Не коммитилось — и не могло бы попасть в индекс случайно: путь закрыт `.gitignore`.
`git check-ignore -v` на файл даёт `.gitignore:11:results/validation/`. Поэтому в
`git status --short` этих файлов нет вовсе (как было и раньше).

---

## 4. Коммит

```
d3f3d1c chore(17-В): зависимости стенда тестов (pytest-timeout), правило в RULES
```

Ровно два файла, как задано:

```
 tasks/RULES.md               | 3 +++
 tools/requirements_tests.txt | 4 ++++
 2 files changed, 7 insertions(+)
```

Ни отчёты, ни `results/`, ни перенесённое из архива в коммит не входят.

---

## 5. Push ветки выпуска

```
git push -u origin wave15-release
```

```
To https://github.com/gareginaslanyan/ThermoGar.git
 * [new branch]      wave15-release -> wave15-release
branch 'wave15-release' set up to track 'origin/wave15-release'.
```

Код возврата 0. Расхождение № 3 из 17-Б, п. 8 («на GitHub нет ветки `wave15-release`») закрыто.
`git ls-remote --heads origin` после push:

```
8c1458eb2bf8f491ed5dc32f342564758c33bda6	refs/heads/main
d3f3d1cca2a9943607778a3512cafe990c1db402	refs/heads/wave15-release
```

`main` на удалённом стоит там же, где стоял (`8c1458e`) — не трогался. Тегов не ставилось:
пушился один ref ветки, ключи `--tags` / `--follow-tags` не давались. Pull request не
открывался — GitHub предложил его ссылкой в ответе, ссылка не использована.

---

## 6. Состояние на конец работы

`git log --oneline -3`:

```
d3f3d1c chore(17-В): зависимости стенда тестов (pytest-timeout), правило в RULES
adeed14 restore(17-Б): волны 14–16 из рабочего дерева ThermoGar-w15e (ed8f989), история коммитов утрачена при переустановке
8c1458e docs(13-Ф2): решения мастера по BL-26, BL-19/BL-29, BL-28; строки 13-Е и 13-Ф2 в реестре
```

`git branch -vv`:

```
  main           8c1458e [origin/main] docs(13-Ф2): решения мастера по BL-26, BL-19/BL-29, BL-28; строки 13-Е и 13-Ф2 в реестре
* wave15-release d3f3d1c [origin/wave15-release] chore(17-В): зависимости стенда тестов (pytest-timeout), правило в RULES
```

`git status --short`:

```
?? "Claude outputs/"
?? PEREDACHA_MASTERA.md
?? PRAVILA_VZAIMODEYSTVIYA_VLADELEC_MASTER.md
?? results/wave17_b/
?? tasks/WAVE17_A_REPORT.md
?? tasks/WAVE17_B_REPORT.md
?? tasks/lilith_16A/
```

Рабочее дерево чистое по отслеживаемым файлам: изменений (`M`) нет, всё закоммичено. Семь
неотслеживаемых позиций — намеренные: пять были и в 17-Б, п. 7, плюс две новые в корне (см. п. 7.1).
Настоящий отчёт `tasks/WAVE17_V_REPORT.md` по заданию не коммитится и добавится в этот список
восьмой строкой.

---

## 7. Сводка расхождений с ожиданием

1. **В корне дерева появились `PEREDACHA_MASTERA.md` (28 267 B) и
   `PRAVILA_VZAIMODEYSTVIYA_VLADELEC_MASTER.md` (12 561 B).** В 17-Б, п. 4.2 они числились
   ненайденными нигде в архиве. Отметка времени обоих — 2026-09-17 23:59, то есть они легли в
   корень по ходу этой работы. Я их не создавал, не копировал и не открывал; заданием 17-В они не
   упоминаются. Оставлены как есть, неотслеживаемыми. Расхождение № 5 из 17-Б, п. 8 фактически
   снято, но не мной — довожу до сведения мастера.
2. **`thermogar_verified_properties_test.py` дал «39 passed, 5 subtests passed».** Ожидалось
   «39 passed». Число тестов совпало точно; пять подтестов считаются отдельной строкой и в 39 уже
   входят. Красным не считаю, но отмечаю, раз ожидание было сформулировано дословно.
3. **`git add` предупредил о концах строк:** `warning: in the working copy of
   'tools/requirements_tests.txt', LF will be replaced by CRLF the next time Git touches it`.
   Файл создан с LF; `.gitattributes` правила для `*.txt` не объявляет, а `core.autocrlf=true`.
   В репозиторий ушёл LF — предупреждение относится только к рабочей копии. На содержимое не
   влияет (ср. раздел «Концы строк» в `RULES.md`).

Ничего из задания не осталось невыполненным.
