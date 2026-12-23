# Волна 30-Е — отчёт руководителю проекта

Дата: 23.12.2026. Ветка **`wave30-ni`** (запушена), база — `main` = `d75df327`
(как в задании). Рабочее дерево — `D:\Pets\ThermoGar-w30ni`. В `main` не
сливалось. (Локальная ветка `main` за время работы ушла вперёд от других волн;
`wave30-ni` не обновлялась.)

## Вердикт одной строкой

**Сделано, но с серьёзной оговоркой:** новый сеанс открывается на `jm_ni`;
Кинетика на ней отказывает понятными сообщениями (0 параметров mobility), а
«Одна температура» и 4 экрана «Свойств» на `jm_ni` падают из-за прежних
белых списков verified-слоя `ni/al/fe` (не mobility) — цифры ниже; решение
владельца не откатывалось, обязательные тесты зелёные.

## Главное, что нужно знать руководителю

1. **Предпосылка задания не подтвердилась:** до правки новый сеанс был на
   **`fe` (mc_fe 2.062)**, а не на `ni` (mc_ni). Это измерено
   (`evidence/default_before.json`): `database_key="fe"`, подпись «Стали и
   Fe-сплавы — mc_fe 2.062». Строки 4224–4231 `app/ThermoGar_app.py` в
   `d75df327` присваивали `"fe"` при отсутствии ключа. После правки
   (`evidence/default_after.json`): `database_key="jm_ni"`, подпись
   «Никелевые сплавы — база Ni». Фактический переход — **`fe` → `jm_ni`**;
   цель задания достигнута.
2. **Mobility на `jm_ni` отсутствует:** в `databases/jmatpro/Ni.tdb` **0**
   параметров MQ/MF/DQ/DF (56 фаз, 23 элемента) против 181 у mc_ni, 358 у
   mc_fe, 147 у mc_al. Кинетика (диффузия и KWN) отказывает понятными
   русскими фразами, без traceback; кнопок расчёта нет либо они disabled;
   «Покрытие базы подвижностей»: элементов 0, фаз 0. Числа — ниже.
3. **Найдено шире mobility (главная находка):** на `jm_ni` не работает
   «Одна температура» (`DATABASE_KEY_REJECTED: Generic equilibrium accepts
   only ni or al`), не работают 4 экрана «Свойств» (`DATA_UNAVAILABLE`,
   verified-слой пускает только `ni/al/fe`), а «Модели → Ползучесть/ЭДУ» на
   чистом Ni дают `ValueError: Number of degrees of freedom is not zero`.
   На экране это **не traceback**, но общий текст «ThermoGar не завершил
   расчёт. Проверьте состав…», который не объясняет причину. Это было и
   раньше при ручном выборе `jm_*`, но теперь встречает каждого нового
   пользователя. **Не откатывал — нужна отдельная волна на verified-слой
   или ваше решение.**

## Ветка и хеш коммита

- Ветка **`wave30-ni`**, коммит кода/тестов/результатов — **`9c2604e7cf37a2211ea39ee67bb4e6cc855b2eda`**
  (`9c2604e7`)
  (полный хеш, `git log` и `git status` — в разделе «Git» ниже).
  Отчёты, строка реестра и этот раздел `Git` — docs-коммит
  `f86269ff54e8ff960c0daf355c6288fbdc82c4fd` (`f86269ff`) этой же ветки.
  Ветка запушена в `origin`; в `main` не сливалось.

## Что сделано

- `app/thermogar_app_texts.py`: `DEFAULT_DATABASE_KEY = "jm_ni"` (подписи и
  `DATABASE_DEFINITIONS` не менялись).
- `app/ThermoGar_app.py`: selectbox «База материалов» получил
  `index=list(DATABASE_DEFINITIONS).index(DEFAULT_DATABASE_KEY)`. Ветка для
  отсутствующего/нераспознанного ключа больше не пишет `"fe"`: нераспознанный
  ключ удаляется, прежний текст ошибки подставляет подпись новой базы по
  умолчанию, затем выбор даёт `index`. Если ключ уже в `session_state`, ветка
  не выполняется — выбор пользователя сохраняется. `thermogar_fe_profile`
  инициализируется как раньше. Новых строк экрана нет.
- Обновлены места, опиравшиеся на прежнее умолчание `fe`:
  `tools/test_ui_h.py` (ожидание нового сеанса → `jm_ni`; явный `fe` там, где
  сценарий про стальной проект; история пишет базу по умолчанию; в
  `FOREIGN_ERRORS` добавлены 2 штатных сообщения Кинетики `jm_ni`);
  `tools/tab_snapshot.py::h_start` явно ставит `fe` для прежних снимков
  (`h_first_run` намеренно остаётся без ключа и теперь снимает `jm_ni`);
  `tools/test_wave21_u.py` (тест пакета явно фиксирует прежнюю `fe`);
  `tools/test_sidebar_composition_error.py` (исправлен комментарий «Fe —
  default»).
- Тесты «по умолчанию jm_ni» добавлены во все пять файлов задания:
  * `test_ui_databases.py::test_005_new_session_defaults_to_jm_ni` — лёгкая:
    константа, подпись/файл, selectbox получает `index` по `DEFAULT_DATABASE_KEY`.
  * `test_ui_databases_jm.py::test_010_default_database_is_jm_ni` и
    `test_011_default_database_has_no_mobility_parameters` — ключ/подпись/
    путь, 0 параметров mobility в `Ni.tdb` против >0 у mc_ni; паспорт.
  * `test_tab_models.py::test_default_database_is_jmatpro_and_models_tab_is_available`
    — `jm_ni` JMatPro, вкладка «Модели» доступна, никелевая ползучесть
    считается.
  * `test_wave21_m.py::test_fresh_session_defaults_to_jm_ni_and_mobility_refusals_are_readable`
    — AppTest нового сеанса: `jm_ni`, 0 исключений, отказы mobility
    читаемы, кнопок диффузии/выделений нет; затем выбор `ni` переживает
    rerun, и диффузия снова доступна.
  * `test_version_consistency.py::test_default_database_is_jm_ni_in_payload`
    — ключ, подпись, `databases/jmatpro/Ni.tdb` в нагрузке.
- `results/wave30_ni/` — сводка, JSON-доказательства, пробники, журналы.

## Доказательства «по умолчанию jm_ni»

- `results/wave30_ni/evidence/default_after.json`:
  `"database_key": "jm_ni"`, `"selected_value": "jm_ni"`,
  `"selected_label": "Никелевые сплавы — база Ni"`, `"exception": []`.
- `default_before.json` — то же до правки: `"fe"`, mc_fe, 0 исключений.
- Новый AppTest-тест проверяет `app.session_state["thermogar_database_key"]
  == "jm_ni"` и `selectbox.value == "jm_ni"`; после `set_value("ni")` и
  обычного `app.run()` снова `"ni"`, ошибок mobility на `ni` нет,
  `kin_single_run_ni` есть (выбор не сбрасывается).
- Полные тексты ошибок и чисел — `results/wave30_ni/evidence/summary_jm_ni.md`.

## Что на jm_ni работает / не работает (цифры)

Свежий AppTest-сеанс, временная папка состояния, чистый Ni (умолчание jm_ni).
Подробности и имена ключей — `summary_jm_ni.md`,
`jm_ni_probe.json`, `jm_ni_probe_more.json`, `jm_ni_confirm.json`.

### Mobility: 0 параметров, отказы понятные (traceback нет)

| Место | Что видит пользователь |
|---|---|
| Диффузия → Однофазная пара | error «Для выбранных элементов в базе нет фазы с полным набором параметров подвижности.»; кнопки `kin_single_run_jm_ni` нет |
| Выделения, добавки пусты | error «Состав не принят. Укажите хотя бы одну добавку.» (штатная проверка ввода до mobility) |
| Выделения, введено `AL=15` | error «Нет матричной фазы с полным набором параметров подвижности для состава.»; кнопки `precipitation_jm_ni_user_calculate` нет |
| Многофазная гомогенизация | `kin_hom_run_jm_ni` disabled=True, список фаз пуст |
| Покрытие базы подвижностей | Kawin 0.5.0; «Диффундирующих элементов» **0**; «Фаз с параметрами подвижности» **0**; info «В базе нет параметров подвижности для этих элементов.» |

`app.exception` пуст на каждом шаге; числа не маскируются: разделы честно
отказывают.

### Остальные основные кнопки (свежий сеанс, чистый Ni, умолчания)

| Раздел / кнопка | Итог | Время, с | Доказательство |
|---|---|---:|---|
| Одна температура (`single_calculate`) | **ОТКАЗ** | 5.2 | экран: общий «ThermoGar не завершил расчёт…»; журнал: `VerifiedLoaderError DATABASE_KEY_REJECTED: Generic equilibrium accepts only ni or al.` (`thermogar_verified_equilibrium.py:471`); результата нет |
| Температурный диапазон | работает | 76.2 | история «Скан по температуре», новых ошибок нет |
| Изменение состава | работает | 72.9 | история «Скан по составу» |
| Энергии фаз | работает | 10.0 | история «Энергии фаз» |
| Движущая сила | работает | 17.1 | история «Движущая сила» |
| T₀ | работает | 15.9 | история «Расчёт T0»; предупреждение: найдено в 9 точках из 26 |
| Плотность по T | работает | 108.2 | ключ результата `_thermogar_vlb_b4b_result_property_density_temperature`, **29 проекций**, первая плотность **8714.47 кг/м³**, покрытие **100 %** |
| Термофизические свойства JMatPro | работает | 16.8 | ключ `_thermogar_vlb_b4b_result_jmatpro_properties` |
| Плотность, одна температура | **ОТКАЗ** | 5.9 | журнал: `VerifiedLoaderError DATA_UNAVAILABLE: Canonical TDB and physical PDB must both be bound.`; результата нет |
| Покрытие физической базы | **ОТКАЗ** | 7.3 | тот же `DATA_UNAVAILABLE` |
| Проверка чтения физической базы | **ОТКАЗ** | 7.3 | тот же `DATA_UNAVAILABLE` |
| Упругие свойства — получить фазовые доли | **ОТКАЗ** | 7.0 | `VerifiedLoaderError DATA_UNAVAILABLE: Canonical TDB and PDB evidence are required.` |
| Вклады упрочнения | кнопка disabled | — | штатная проверка источника, не jm_ni |
| Модели → Ползучесть / ЭДУ (чистый Ni) | **ОТКАЗ** | 11.9 / 12.0 | журнал: `ValueError: Number of degrees of freedom is not zero`; на экране общий текст |
| Бинарная T–X, многокомпонентное T–X, тройная, карта, затвердевание | не запускались | — | см. риски |

**Итог по проверенным основным кнопкам (без mobility и без disabled
«Вклады»): работает 7, отказ 7.** Причины отказов — **не mobility**:
* «Одна температура» для любого ключа, кроме `fe`, идёт через
  `verified_equilibrium.execute_verified_equilibrium`, который пускает только
  `ni`/`al`; `jm_ni` отбивается. «Температурный диапазон» и «Изменение
  состава» уже переведены на прямой движок и работают — отстала только
  одиночная точка.
* «Свойства», кроме JMatPro-вкладки, идут через `verified_physical` /
  `verified_properties` с белыми списками `("ni","al","fe")`
  (`thermogar_verified_physical.py:585`,
  `thermogar_verified_properties.py:824`) → `DATA_UNAVAILABLE`.
* На экране — не traceback, но общий текст «Проверьте состав…», который
  маскирует настоящую причину; в отчёте она раскрыта.

## Тесты (все зелёные, журналы в results/wave30_ni/logs/)

| Набор | Итог |
|---|---|
| `tools/test_ui_databases.py` | **5 passed in 225.21s (0:03:45)** |
| `tools/test_wave21_m.py` | **23 passed in 606.45s (0:10:06)** |
| `tools/test_ui_databases_jm.py` + `tools/test_tab_models.py` + `tools/test_version_consistency.py` | **215 passed, 182 subtests passed in 24.49s** |
| `tools/test_ui_h.py` — затронутые 5 тестов | **3 passed** в первом прогоне; 2 упали из-за штатных ошибок Кинетики `jm_ni` в `section_errors` → дополнен `FOREIGN_ERRORS`; перепрогон этих 2 — **2 passed, 24 deselected in 939.43s (0:15:39)**. Итого 5 из 5 затронутых зелёные |

Новый AppTest-тест отдельно: **1 passed in 327.32s**. В лёгком прогоне
`test_ui_databases_jm` — 11 тестов (в т.ч. +2 новых, 182 subtests),
`test_tab_models` — +1 новый, `test_version_consistency` — +1 новый.
Первые прогоны двух изменённых тестов `test_ui_h` упали из-за штатных
ошибок Кинетики `jm_ni` в `section_errors`; фильтр `FOREIGN_ERRORS` дополнен
и оба теста перепрогнаны — итог в строке выше. Полная регрессия `test_ui_h`
и `test_ui_f -m slow` не запускалась.

## Правила

- Байты `databases/` не менялись: `git diff d75df327 -- databases` пуст;
  `git status --short databases` пуст.
- Ничего не удалялось; `_to_delete/wave30_ni/` не создавался (нечего было).
- Новых текстов экрана нет; в существующем сообщении о нераспознанном
  сохранённом ключе подставляется подпись `jm_ni` (следствие нового
  умолчания). Пользовательские руководства не правились.
- Версия/установщик/нагрузка не менялись; `test_version_consistency` — в
  составе 215 passed, `len(payload) == 164` прошло.
- В `main` не сливалось; ветка `wave30-ni` запушена.

## Риски и что осталось

1. **Главное:** «Одна температура» + 4 экрана «Свойств» на `jm_ni` падают
   общим текстом из-за старых белых списков verified-слоя (не mobility).
   Нужна отдельная волна: перевести на прямой движок или расширить
   проверенные границы (с тестами/приёмкой). Дефолт `jm_ni` не откатывался.
2. Mobility на `jm_ni` отсутствует по данным JMatPro HSER (0 параметров) —
   Кинетика отказывает понятно; это свойство базы, не дефект кода.
3. «Модели» на чистом Ni (ползучесть, ЭДУ) дают
   `ValueError: Number of degrees of freedom is not zero`; с добавками не
   проверялось. Кривая течения, отпуск, реаустенитизация, SFE, LSW,
   усталость и тяжёлые разделы диаграмм/затвердевания на `jm_ni` не
   запускались — полная матрица расчётов не прогонялась.
4. `jm_*` имеет и другие белые списки `ni/al/fe` (например
   `normalize_database_key` для пакетного CSV, `thermogar_verified_state`
   для импорта проекта) — в 30-Е не проверялись и не расширялись.
5. Документация пользователя по-прежнему описывает три базы и не говорит
   про умолчание `jm_ni`; тексты руководств в этой волне не правились.
6. `tab_snapshot.py::case_h_first_run` после 30-Е осознанно снимает `jm_ni`
   вместо `fe` (эталон первого запуска изменится); остальные `h_*` явно
   привязаны к `fe`.

## Пути к файлам

- Код: `app/ThermoGar_app.py`, `app/thermogar_app_texts.py`.
- Полный отчёт: `tasks/WAVE30_E_REPORT.md`.
- Сводка замеров: `results/wave30_ni/evidence/summary_jm_ni.md`.
- До/после умолчания: `results/wave30_ni/evidence/default_before.json`,
  `default_after.json`.
- Поведение jm_ni: `results/wave30_ni/evidence/jm_ni_probe.json`,
  `jm_ni_probe_more.json`, `jm_ni_confirm.json`.
- Пробники: `results/wave30_ni/scripts/` (`probe_default.py`,
  `probe_jm_ni.py`, `probe_jm_ni_more.py`, `probe_jm_ni_confirm.py`).
- Журналы тестов: `results/wave30_ni/logs/` (`pytest_ui_databases.log.txt`,
  `pytest_wave21_m.log.txt`, `pytest_light.log.txt`,
  `pytest_wave21_m_new_test.log.txt`, `pytest_ui_h_affected*.log.txt`).
- Строка реестра: `tasks/REGISTER.md`, раздел «Волна 30», строка `30-Е`.

## Git

Коммит кода, тестов и результатов — `9c2604e7cf37a2211ea39ee67bb4e6cc855b2eda`
(`9c2604e7`). `git log --oneline d75df327..wave30-ni` на момент
этого раздела (следующий docs-коммит добавляет в отчёт этот раздел и его
самого в списке выше ещё нет):

```
9c2604e7 feat(30-Е): новый сеанс открывается на jm_ni; отказы mobility и тесты
f86269ff docs(30-Е): отчёт руководителю, полный отчёт, строка реестра
```

`git status --short` на конец работы (перед docs-коммитом этого раздела):

```
(пусто)
```

Этот раздел обновлён следующим docs-коммитом, поэтому в `git log` выше его
ещё нет; итоговый журнал ветки после пуша — в сообщении о сдаче. В `main` ничего не
сливалось; ветка `wave30-ni` запушена в `origin`.
