# Волна 30-Е — jm_ni по умолчанию для никеля: полный отчёт

Дата: 23.12.2026. Ветка `wave30-ni` (запушена), база — `main` = `d75df327`
(задание: `main = d75df327`), рабочее дерево `D:\Pets\ThermoGar-w30ni`.
В `main` не сливалось. Пока шла работа, локальная ветка `main` ушла вперёд
(её тронули другие волны) — ветка `wave30-ni` от этого не обновлялась и
остаётся от `d75df327`.

## Вердикт

Сделано: новый сеанс без сохранённого ключа открывается на `jm_ni`
(«Никелевые сплавы — база Ni»), выбор других баз и выбор пользователя в
сеансе сохранены; Кинетика на `jm_ni` отказывает понятными сообщениями, без
traceback; обязательные тесты зелёные. **Но** на `jm_ni` сломаны не только
разделы с mobility: «Одна температура» и четыре экрана «Свойств» падают
общим текстом из-за старых белых списков verified-слоя (`ni/al/fe`), а не
из-за mobility. Цифры — ниже; решение владельца не откатывалось.

## 0. Расхождение с предпосылкой задания (важно)

В задании сказано: «сейчас selectbox без index → первая в списке, ni = mc_ni».
**Фактически до правки новый сеанс был на `fe` (mc_fe 2.062), а не на `ni`.**
В `main` d75df327 строки `app/ThermoGar_app.py:4224–4231` при отсутствии
`thermogar_database_key` присваивали `"fe"` в `session_state`; selectbox с
`key` брал это значение, а не первый элемент списка.

Замер до правки (`results/wave30_ni/evidence/default_before.json`, AppTest,
временная папка состояния, 279.2 с): `database_key = "fe"`, подпись
«Стали и Fe-сплавы — mc_fe 2.062», 0 исключений. После правки
(`evidence/default_after.json`, 289.3 с): `database_key = "jm_ni"`, подпись
«Никелевые сплавы — база Ni», 0 исключений. То есть фактический переход —
**`fe` → `jm_ni`**, а не `ni` → `jm_ni`. Цель задания (jm_ni по умолчанию
для никеля) достигнута.

## 1. Что сделано

* `app/thermogar_app_texts.py`: добавлена константа
  `DEFAULT_DATABASE_KEY = "jm_ni"` (комментарий 30-Е). Сами
  `DATABASE_DEFINITIONS` и подписи не менялись.
* `app/ThermoGar_app.py`:
  * импорт `DEFAULT_DATABASE_KEY`;
  * в selectbox «База материалов» добавлен
    `index=list(DATABASE_DEFINITIONS).index(DEFAULT_DATABASE_KEY)`;
  * условие для отсутствующего/нераспознанного ключа больше не пишет `"fe"`:
    нераспознанный ключ удаляется из `session_state` с прежним текстом
    ошибки (подставляется подпись базы по умолчанию), затем выбор даёт
    `index`; `thermogar_fe_profile = FE_PROFILE_CANONICAL` сохранён;
  * когда ключ уже есть в `session_state`, ветка не выполняется — виджет
    сохраняет выбор пользователя; это проверено тестом (см. ниже).
  * Новых строк экрана нет. Существующее сообщение «Сохранённый выбор базы
    не распознан. Выбрана база …» теперь подставляет подпись `jm_ni` — это
    неизбежное следствие нового умолчания.
* Осознанно обновлены места, которые опирались на прежнее умолчание `fe`:
  * `tools/test_ui_h.py`: ожидание нового сеанса → `DEFAULT_DATABASE_KEY`
    (`jm_ni`); в `test_project_export_is_portable_and_imports_back` явно
    выбирается `fe` (сценарий про стальной проект и ключи `*_fe`);
    `test_history_records_events_exports_csv_and_clears` ожидает в истории
    базу по умолчанию `jm_ni`; в `FOREIGN_ERRORS` добавлены два штатных
    сообщения Кинетики, которые на `jm_ni` с пустым составом видны на каждом
    прогоне (это не ошибки раздела «Проекты и данные»).
  * `tools/tab_snapshot.py`: `h_start` теперь явно ставит `fe` — все
    снимки `h_*`, кроме `h_first_run`, сняты на `fe` и не должны незаметно
    поменяться. `h_first_run` намеренно остаётся без ключа и после 30-Е
    снимает `jm_ni` (это осознанное изменение эталона первого запуска).
  * `tools/test_wave21_u.py`: тест пустой ячейки пакета (не про умолчание)
    явно фиксирует прежнюю базу `fe`, чтобы не зависеть от нового умолчания.
  * `tools/test_sidebar_composition_error.py`: исправлен комментарий
    «Fe database is the default one» (тест и так явно ставит `fe`).
  * Других утверждений «по умолчанию ni» в коде, тестах и скриптах не
    найдено. Пользовательские руководства (`USER_GUIDE_THERMOGAR.md` и др.)
    не трогались: там нет утверждения об умолчании (в `QUICK_START` mc_ni
    предлагается выбрать вручную); их устаревшая фраза «одна из трёх» —
    давняя, не этой волны.
* Новые проверки «по умолчанию jm_ni»:
  * `tools/test_ui_databases.py::test_005_new_session_defaults_to_jm_ni` —
    лёгкая: константа, подпись/файл, AST-selectbox получает `index` по
    `DEFAULT_DATABASE_KEY`, а не первое значение списка.
  * `tools/test_ui_databases_jm.py::test_010_default_database_is_jm_ni` и
    `test_011_default_database_has_no_mobility_parameters` — ключ, подпись,
    путь и 0 параметров MQ/MF/DQ/DF в `Ni.tdb` против >0 у mc_ni; паспорт
    «Без mobility».
  * `tools/test_tab_models.py::test_default_database_is_jmatpro_and_models_tab_is_available`
    — база по умолчанию JMatPro, вкладка «Модели» доступна, никелевое
    семейство ползучести считается (`FCC-NI`, rate > 0).
  * `tools/test_wave21_m.py::test_fresh_session_defaults_to_jm_ni_and_mobility_refusals_are_readable`
    — AppTest нового сеанса: ключ и подпись `jm_ni`, 0 исключений, отказы
    mobility читаемы, кнопок диффузии/выделений нет; затем выбор `ni`
    сохраняется на rerun и диффузия снова доступна.
  * `tools/test_version_consistency.py::test_default_database_is_jm_ni_in_payload`
    — `DEFAULT_DATABASE_KEY == "jm_ni"`, подпись, путь
    `databases/jmatpro/Ni.tdb` входит в нагрузку.
* `results/wave30_ni/` — пробники, JSON-доказательства и журналы (см.
  `results/wave30_ni/README.md`, `evidence/summary_jm_ni.md`).

## 2. Последствия mobility на jm_ni (обязательная проверка)

### 2.1 Данные

В `databases/jmatpro/Ni.tdb` **0** параметров `MQ/MF/DQ/DF` (56 фаз, 23
элемента). Для сравнения: mc_ni — 181 параметр (99 фаз), mc_fe — 358 (132),
mc_al — 147 (195). Паспорт `configs/databases/jm_ni.json`: «Без mobility:
база содержит только G / L / TC / BMAGN, подвижность не конвертировалась
(диффузия и кинетика недоступны)». Проверено тестом `test_011`.

### 2.2 Что видит пользователь (AppTest, свежий сеанс, jm_ni, чистый Ni)

`evidence/jm_ni_probe.json`; `app.exception` пуст на каждом шаге.

| Место | Что происходит |
|---|---|
| Кинетика → Диффузия → Однофазная пара | `st.error`: «Для выбранных элементов в базе нет фазы с полным набором параметров подвижности.» Кнопки расчёта нет (`kin_single_run_jm_ni` отсутствует). |
| Кинетика → Выделения, добавки пусты | `st.error`: «Состав не принят. Укажите хотя бы одну добавку.» (штатная проверка ввода раньше mobility). |
| Кинетика → Выделения, введено `AL=15` | `st.error`: «Нет матричной фазы с полным набором параметров подвижности для состава.» Плюс та же ошибка диффузии; кнопки `precipitation_jm_ni_user_calculate` нет. |
| Кинетика → Многофазная гомогенизация | `kin_hom_run_jm_ni` disabled=True, список фаз пуст; предупреждения о «только одна фаза» нет (фаз ноль). |
| Кинетика → Покрытие базы подвижностей | метрики: Kawin 0.5.0; «Диффундирующих элементов» = **0**; «Фаз с параметрами подвижности» = **0**; info «В базе нет параметров подвижности для этих элементов.» |

Отказы mobility — понятные русские фразы, traceback в экран не выводится;
разделы не маскируют отсутствие данных числом. Кнопки расчёта не
показываются (диффузия/выделения) либо выключена (гомогенизация).

## 3. Что на jm_ni работает и что нет — цифры шире mobility

Это **главная находка** обязательной проверки. `jm_*` можно было выбрать
вручную и раньше, но с 30-Е `jm_ni` стала базой нового сеанса, поэтому всё
ниже встречает пользователя сразу. Решения владельца не откатываем, цифры
показываем.

`evidence/jm_ni_probe_more.json` (свежий сеанс, чистый Ni, кнопки по одной),
`evidence/jm_ni_confirm.json` (подтверждение ключей результата),
`evidence/jm_ni_probe.json` (одна температура и Кинетика).
Время — по секундомеру AppTest на этом ноутбуке; не аттестация скорости.

| Раздел / кнопка | Итог | Время, с | Доказательство |
|---|---|---:|---|
| Одна температура (`single_calculate`) | **ОТКАЗ** | 5.2 | На экране общий текст «ThermoGar не завершил расчёт. Проверьте состав, диапазон и набор фаз…»; в `logs/stage14/errors.jsonl`: `VerifiedLoaderError DATABASE_KEY_REJECTED: Generic equilibrium accepts only ni or al.` (`app/thermogar_verified_equilibrium.py:471`). Результата нет. |
| Температурный диапазон | работает | 76.2 | История: «Скан по температуре»; новых ошибок нет. |
| Изменение состава | работает | 72.9 | История: «Скан по составу». |
| Энергии фаз | работает | 10.0 | История: «Энергии фаз». |
| Движущая сила | работает | 17.1 | История: «Движущая сила». |
| T₀ | работает | 15.9 | История: «Расчёт T0»; предупреждение «T₀ найдено в 9 точках из 26…». |
| Плотность по T (`physical_scan_calculate`) | работает | 108.2 | Ключ результата `_thermogar_vlb_b4b_result_property_density_temperature`, **29 проекций**; первая плотность **8714.47 кг/м³**, покрытие **100 %**. |
| Термофизические свойства JMatPro (`jmatpro_props_calculate`) | работает | 16.8 | Ключ результата `_thermogar_vlb_b4b_result_jmatpro_properties`. |
| Плотность, одна температура (`physical_single_calculate`) | **ОТКАЗ** | 5.9 | Экран — общий текст; журнал: `VerifiedLoaderError DATA_UNAVAILABLE: Canonical TDB and physical PDB must both be bound.` (`app/thermogar_verified_physical.py:585`: `database_key not in ("ni","al","fe")`). Ключа результата нет. |
| Покрытие физической базы (`physical_coverage_view`) | **ОТКАЗ** | 7.3 | тот же `DATA_UNAVAILABLE`. |
| Проверка чтения физической базы (`physical_database_self_test`) | **ОТКАЗ** | 7.3 | тот же `DATA_UNAVAILABLE`. |
| Упругие свойства — получить фазовые доли (`b4b2_elastic_prepare_calculate`) | **ОТКАЗ** | 7.0 | `VerifiedLoaderError DATA_UNAVAILABLE: Canonical TDB and PDB evidence are required.` (verified_properties, белый список `ni/al/fe`). |
| Вклады упрочнения | кнопка disabled | — | штатная проверка источника/подтверждения, не jm_ni. |
| Модели → Ползучесть / ЭДУ на чистом Ni | **ОТКАЗ** | 11.9 / 12.0 | Журнал: `ValueError: Number of degrees of freedom is not zero` (контексты «ползучесть» / «SFE»), на экране общий текст. На чистом Ni без добавок; на составе с добавками не проверялось. |
| Бинарная T–X, многокомпонентное T–X, тройная, карта доли, затвердевание | не запускались | — | см. «Что осталось». |
| Диффузия / KWN | **ОТКАЗ по mobility** | — | см. раздел 2; без traceback. |

Итого по проверенным основным кнопкам (не считая mobility-разделов и
disabled «Вклады»): **работает 7** (температурный диапазон, изменение
состава, энергии фаз, движущая сила, T₀, плотность по T, термофизические
свойства JMatPro), **отказ 7** (одна температура; плотность-точка,
покрытие физбазы, самопроверка физбазы, упругие свойства-подготовка —
4 экрана; ползучесть и ЭДУ — 2 кнопки на чистом Ni).

Причины отказов не mobility:
* «Одна температура» для любого ключа, кроме `fe`, идёт через
  `verified_equilibrium.execute_verified_equilibrium`, а он пускает только
  `ni` и `al` (mc_ni/mc_al). `fe` имеет свою ветку, `jm_ni` — нет.
  Это видно по `app/ThermoGar_app.py:4778–4836` и
  `app/thermogar_verified_equilibrium.py:471`.
  Показательно: «Температурный диапазон» и «Изменение состава» для `jm_ni`
  уже переведены на прямой движок `direct_equilibrium_scan` и работают;
  отстала только одиночная точка. «Одна температура» была бы починена
  переводом на прямой маршрут или расширением белого списка (отдельная
  задача: менять verified-границы в 30-Е не поручалось).
* «Свойства» (кроме JMatPro-вкладки) идут через `verified_physical` /
  `verified_properties`, где белые списки `("ni","al","fe")`
  (`app/thermogar_verified_physical.py:585`,
  `app/thermogar_verified_properties.py:824`), поэтому `jm_ni` получает
  `DATA_UNAVAILABLE`. Плотность по T уже переведена на прямой движок и
  работает; одиночная плотность, покрытие, самопроверка и упругая
  подготовка — нет.
* Эти отказы **не являются traceback** (исключение ловится, показывается
  общий текст, подробности — в «Технических сведениях» и отчёте), но текст
  на экране **не объясняет причину** — он говорит «проверьте состав».
  Это маскирует реальную причину; ограничение зафиксировано в отчёте, не
  скрыто. Для mobility-отказов, наоборот, текст точный (раздел 2).

Вывод для руководителя: по объёму это ломает **не один, а восемь**
проверенных входов нового пользователя (одна температура + 4 свойства +
2 модельных на чистом Ni + mobility-разделы). Если это слишком много,
нужна отдельная волна на перевод/расширение verified-маршрутов под jm_*;
молча откатывать `jm_ni` запрещено заданием, чего и не сделано.

## 4. Тесты

Все обязательные файлы прогнаны на этом дереве, `PYTHONHASHSEED=0`,
`python -B -X utf8 -m pytest … -q -p no:cacheprovider`.

| Файл | Итог | Журнал |
|---|---|---|
| `tools/test_ui_databases.py` | **5 passed in 225.21s (0:03:45)** | `results/wave30_ni/logs/pytest_ui_databases.log.txt` |
| `tools/test_wave21_m.py` | **23 passed in 606.45s (0:10:06)** | `results/wave30_ni/logs/pytest_wave21_m.log.txt` |
| `tools/test_ui_databases_jm.py` + `tools/test_tab_models.py` + `tools/test_version_consistency.py` | **215 passed, 182 subtests passed in 24.49s** | `results/wave30_ni/logs/pytest_light.log.txt` |
| `tools/test_ui_h.py` — затронутые 5 тестов (`-k project_saves… or project_export… or history_records…`) | **3 passed** в первом прогоне; 2 упали из-за штатных ошибок Кинетики `jm_ni` в `section_errors` → дополнен `FOREIGN_ERRORS`, перепрогон этих 2: **2 passed, 24 deselected in 939.43s (0:15:39)**. Итого все 5 затронутых — зелёные | `results/wave30_ni/logs/pytest_ui_h_affected.log.txt`, `pytest_ui_h_affected_rerun.log.txt` |

Новый AppTest-тест `test_fresh_session_defaults_to_jm_ni_and_mobility_refusals_are_readable`
отдельно: **1 passed in 327.32s** (`logs/pytest_wave21_m_new_test.log.txt`).
В лёгком прогоне `test_ui_databases_jm` — 11 тестов (+2 новых, 182
subtests), `test_tab_models` — +1 новый, `test_version_consistency` — +1
новый; общий счёт 215 включает все три файла.

Строки доказательства «по умолчанию jm_ni»:
* `evidence/default_after.json`: `"database_key": "jm_ni"`,
  `"selected_value": "jm_ni"`, `"selected_label": "Никелевые сплавы — база Ni"`.
* Новый AppTest-тест: `app.session_state["thermogar_database_key"] == "jm_ni"`,
  `selectbox.value == "jm_ni"`, затем после `set_value("ni")` и обычного
  `app.run()` — снова `"ni"` (выбор не сбрасывается), ошибок mobility на
  `ni` нет, `kin_single_run_ni` есть.
* `evidence/jm_ni_probe.json`: fresh `errors` — только две фразы Кинетики,
  `exception` пуст.

## 5. Правила `tasks/RULES.md`

* **Байты `databases/` не менялись**: `git diff d75df327 -- databases` пуст,
  `git status --short databases` пуст. Паспорта/конфиги не менялись.
* **Ничего не удалялось**; `_to_delete/wave30_ni/` не создавался
  (удалять было нечего; временные папки пробников — в `%TEMP%`, вне дерева).
* **Тексты экрана не менялись** (новых строк нет; подстановка подписи в
  существующем сообщении о нераспознанном ключе — необходимое следствие
  нового умолчания; см. п. 1).
* Версия, установщик, нагрузка не менялись. `test_version_consistency` —
  215 passed (в общем лёгком прогоне), включая `len(payload) == 164`.
* Полная регрессия `test_ui_f -m slow` не запускалась (не входила в задание;
  тяжёлый поток — один; см. риски).
* В `main` ничего не сливалось; ветка `wave30-ni` пушится.

## 6. Файлы и доказательства

* Код: `app/ThermoGar_app.py`, `app/thermogar_app_texts.py`.
* Тесты: `tools/test_ui_databases.py`, `tools/test_ui_databases_jm.py`,
  `tools/test_tab_models.py`, `tools/test_wave21_m.py`,
  `tools/test_version_consistency.py`; попутно
  `tools/test_ui_h.py`, `tools/tab_snapshot.py`, `tools/test_wave21_u.py`,
  `tools/test_sidebar_composition_error.py`.
* Сводка замеров: `results/wave30_ni/evidence/summary_jm_ni.md`.
* JSON: `default_before.json`, `default_after.json`, `jm_ni_probe.json`,
  `jm_ni_probe_more.json`, `jm_ni_confirm.json` (плюс `*.log.txt`).
* Пробники: `results/wave30_ni/scripts/probe_default.py`,
  `probe_jm_ni.py`, `probe_jm_ni_more.py`, `probe_jm_ni_confirm.py`.
* Журналы тестов: `results/wave30_ni/logs/` (`pytest_ui_databases.log.txt`,
  `pytest_wave21_m.log.txt`, `pytest_light.log.txt`,
  `pytest_wave21_m_new_test.log.txt`, `pytest_ui_h_affected.log.txt`).
* Отчёт руководителю: `tasks/WAVE30_E_OTCHET_RUKOVODITELU.md`.
* Строка реестра: `tasks/REGISTER.md`, раздел «Волна 30», строка `30-Е`.

## 7. Риски и что осталось

1. **Главное:** «Одна температура» и 4 экрана «Свойств» на `jm_ni` падают
   общим текстом из-за белых списков verified-слоя (не mobility). Нужна
   отдельная задача: перевести на прямой движок или расширить проверенные
   границы (с тестами и приёмкой мастера). Дефолт `jm_ni` не откатывался.
2. Mobility на `jm_ni` нет по данным (0 параметров) — Кинетика отказывает
   понятно; это не дефект кода, а свойство JMatPro HSER-базы.
3. «Модели» на чистом Ni (ползучесть/ЭДУ) дают `ValueError: Number of degrees
   of freedom is not zero`; на составе с добавками не проверялось. Прочие
   модельные кнопки (кривая течения, отпуск, реаустенитизация, SFE, LSW,
   усталость) и тяжёлые разделы диаграмм/затвердевания на `jm_ni` не
   запускались — полная матрица расчётов не прогонялась.
4. Документация пользователя (`USER_GUIDE_THERMOGAR.md`, `docs/guide/…`)
   по-прежнему описывает три базы и не говорит про умолчание `jm_ni`;
   тексты экрана и руководства в этой волне не правились осознанно.
5. `jm_*` в другие проверки/пакеты (например `normalize_database_key` для
   пакетного CSV, `thermogar_verified_state` для импорта проекта) имеют
   собственные белые списки `ni/al/fe`; в 30-Е не проверялись и не
   расширялись — риск для будущих волн.
6. `tab_snapshot.py::case_h_first_run` после правки снимет первый запуск на
   `jm_ni` (эталон изменится осознанно); остальные `h_*` явно привязаны к
   `fe` и должны совпадать со старым эталоном.

## Git

Коммит кода, тестов и результатов — `9c2604e7cf37a2211ea39ee67bb4e6cc855b2eda` (`9c2604e7`; полный хеш — в
`git log wave30-ni`). Отчёты, реестр и раздел Git — docs-коммит
`f86269ff54e8ff960c0daf355c6288fbdc82c4fd` (`f86269ff`) этой же ветки;
следующим docs-коммитом раздел Git дополнен его хешем и итоговым `status`.
В `main` не сливалось; ветка `wave30-ni` запушена в `origin`.

`git log --oneline d75df327..wave30-ni` на момент написания раздела:

```
9c2604e7 feat(30-Е): новый сеанс открывается на jm_ni; отказы mobility и тесты
f86269ff docs(30-Е): отчёт руководителю, полный отчёт, строка реестра
```

`git status --short` на конец работы (после docs-коммита, обновившего этот
раздел):

```
(пусто)
```
