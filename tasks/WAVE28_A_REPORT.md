# Волна 28-А — паспорта и каталог 11 термобаз JMatPro, подключение к выбору базы

Дата работы: 19.12.2026.  Worktree: `D:\Pets\ThermoGar-w28a`,
ветка `wave28-a`, база `main` = `c42e6add`.  Основной каталог не менялся,
в `main` ничего не сливалось.

## Коротко

* Заведены паспорта **11** термобаз JMatPro в `configs/databases/jm_*.json`
  по схеме `THERMOGAR-DATABASE-PASSPORT-1` (префикс `jm_`, `order` 4…14 после
  ni/al/fe).  Подписи — черновики **без слова «JMatPro»** (интерфейс чистый);
  источник и атрибуция — в `licenses/jmatpro-attribution.txt` и в руководстве
  пользователя, не в интерфейсе.
* Базы подключены к выбору: 11 записей в `DATABASE_DEFINITIONS`
  (`app/thermogar_app_texts.py`), подпись базы для проверяемого загрузчика —
  из паспорта (`_display_label`), быстрый набор фаз разрешил «база без записи
  в `phase_presets.json` = автонабор».  Видны все **14** баз (3 + 11).
* Равновесие считается на новых базах: Al–4Cu при 500 °C и Ni–15Al–10Cr при
  700 °C (числа в §4).
* `databases/jmatpro` включён в нагрузку установщика
  (`packaging/stage_payload.ps1`); счётчик `test_version_consistency.py`
  135 → 159.
* Тесты: `test_database_catalog` **14 passed**, `test_verified_manifest`
  **3 passed**, `test_ui_databases` **4 passed**, `test_version_consistency`
  **176 passed**; плюс `test_phase_preset`+`thermogar_verified_loaders_test`
  **26 passed** и `test_phase_presets -m "not slow"` **15 passed, 6 deselected**.

## 1. Паспорта 11 систем

Префикс `jm_` выбран потому, что: (а) не пересекается с существующими
`ni/al/fe`; (б) прозрачно читается как «JMatPro» в имени файла/идентификаторе,
не попадая в подпись интерфейса; (в) `database_key` нигде не совпадает со
служебным ключом стали `fe` (проверки `database_key == "fe"` остаются только
для прежней базы, JMatPro-стали идут как обычные базы без профиля).

Порядок (`order`) — после трёх существующих; внутри — по семействам: стали
(Fe, ss, gs, ci), затем металлы (Ni, Al, Mg, Ti, Zr, Co), затем припои.

| id | order | система | label (черновик) | элем. | фаз | байт | sha256 |
|---|---|---|---:|---:|---:|---:|---|
| `jm_fe` | 4 | Fe | Железо и сплавы — база Fe | 21 | 52 | 1 319 677 | `48d25e8d…a81dbb9d` |
| `jm_ss` | 5 | ss | Нержавеющие стали — база ss | 21 | 31 | 1 032 532 | `d3446c92…5cd362f2` |
| `jm_gs` | 6 | gs | Углеродистые стали — база gs | 21 | 35 | 784 581 | `9f3dfca3…52656fcb` |
| `jm_ci` | 7 | ci | Чугуны — база ci | 21 | 20 | 484 334 | `a9381407…25a1ea8d` |
| `jm_ni` | 8 | Ni | Никелевые сплавы — база Ni | 23 | 56 | 2 317 905 | `e9a8dce0…18618c2c` |
| `jm_al` | 9 | Al | Алюминиевые сплавы — база Al | 25 | 69 | 224 327 | `385c2011…cc42a482` |
| `jm_mg` | 10 | Mg | Магниевые сплавы — база Mg | 17 | 45 | 166 393 | `457c7416…c69ad82e` |
| `jm_ti` | 11 | Ti | Титановые сплавы — база Ti | 21 | 20 | 497 160 | `9c038e52…e8e682d6` |
| `jm_zr` | 12 | Zr | Циркониевые сплавы — база Zr | 12 | 17 | 79 863 | `b7f01f60…73770cd7` |
| `jm_co` | 13 | Co | Кобальтовые сплавы — база Co | 23 | 23 | 1 691 624 | `28494ace…43169c31` |
| `jm_solder` | 14 | Solder | Припои — база Solder | 11 | 91 | 221 868 | `ebba1b8d…b7250c0a` |

Полные sha256/size/elements — в самих паспортах и в
`results/wave28_a/catalog_facts.json`.  Элементы взяты из TDB (строки
`ELEMENT <SYM> SER`), без вакансии `VA`; число фаз — то, что видит pycalphad
(`Database.phases`), совпадает с манифестом 27-А.  Число элементов и фаз
совпадает с отчётом 27-А (Al 25/69, ci 21/20, Co 23/23, Fe 21/52, gs 21/35,
Mg 17/45, Ni 23/56, Solder 11/91, ss 21/31, Ti 21/20, Zr 12/17).

### Паспорт (единая схема для всех 11)

* `schema_version` — `THERMOGAR-DATABASE-PASSPORT-1`.
* `database_filename` = `<Sys>.tdb`; `relative_path` = `databases/jmatpro/<Sys>.tdb`.
* `sha256` и `size_bytes` — из байтов файла (проверено тестом, §6).
* `licenses` — `[{"name": "JMatPro 7 attribution", "relative_path":
  "licenses/jmatpro-attribution.txt"}]`.  Это честная атрибуция, а не
  выдуманная лицензия: отдельной лицензии на данные проект не получал.
* `provenance` — `upstream` = «JMatPro 7 (Sente Software)», `version` = «7»,
  `converted_by` = «tools/hser_to_tdb.py», `note` о разрешении владельца
  16.12.2026 и атрибуции в руководстве.
* `restrictions` — без mobility (G/L/TC/BMAGN только, диффузия/кинетика
  недоступны); H298/S298 = 0 (на равновесие не влияет); данные JMatPro 7
  разрешены владельцем, атрибуция в руководстве.
* `patches` = `[]`, `excluded_phases` = `[]` (исключений по факту нет;
  ограничение `FE4N` у Fe — дефект решателя pycalphad, а не исключение фазы,
  см. 27-А §5.2 и дорожную карту 28-Ж).

## 2. Лицензия / атрибуция

`licenses/jmatpro-attribution.txt` — текст-атрибуция: источник JMatPro 7
(Sente Software), разрешение владельца 16.12.2026, атрибуция в руководстве,
отсутствие отдельной лицензии, ограничения перенесённых данных (нет mobility,
H298/S298 = 0).  Текст не выдумывает лицензию, которой нет.

## 3. Подключение к выбору базы

* **UI (боковая панель).** `app/thermogar_app_texts.py` `DATABASE_DEFINITIONS`:
  11 записей `jm_*` с `label` (равен `passport.label` — это проверяет
  `load_database`), `relative_path` (= `passport.relative_path`), балансом,
  единицами и умолчаниями температуры.  `default_composition` = "" (чистый
  элемент-основа; примеры составов не выдумываются).  Боковой `selectbox`
  «База материалов» показывает все 14 баз.
* **Загрузчик.** `app/thermogar_verified_loaders.py`: добавлен `_display_label`
  (подпись ни/al/fe — прежние английские, у новых — из `passport.label`);
  `canonical_release_manifest()`, `bind_selected_database()` и
  `BoundDatabaseContext.__post_init__` переведены на него.  Тексты отказов
  `_validate_database_selection` сделаны общими («outside the catalog
  allowlist», «Only Fe admits a profile key») вместо «ni/al/fe».  Привязка
  новой базы проверена (`results/wave28_a/scripts/verify_binding.py`):
  `jm_al`/`jm_ni`/`jm_fe` привязываются, фазовая политика строится (69/56/52
  фаз), без KeyError.
* **Политика.** `app/thermogar_release_policy.py`: `_read_phase_presets`
  перебирает ключи файла, а не все `RELEASE_DATABASE_KEYS` — база без записи
  в `configs/phase_presets.json` получает автонабор (24-А), как и было
  задумано.  `RELEASE_DATABASE_*` и `_TDB_SPECS` — уже производные от каталога,
  правка не потребовалась.
* **Раздел «Базы».** `thermogar_tab_databases.py` не менялся: таблица строится
  из `catalog.overview`, поэтому 11 новых баз появились в ней сами (тест
  `test_ui_databases` держит 14 строк).

Быстрые наборы для 11 новых баз **не задавались** (автонабор): рукописный набор —
инженерный выбор, который владелец/дизайн сделает позже.

## 4. Равновесие на новых базах (pdens=500, PYTHONHASHSEED=0)

Скрипт `results/wave28_a/scripts/run_equilibrium_new_base.py` (составы —
демонстрационные входы, не промышленные марки):

| База | Состав (ат.%) | T, °C | GM, Дж/моль | Фазы (NP) |
|---|---|---|---:|---|
| jm_al | Al–4Cu | 500 | −30 631.867802 | FCC_A1 0.921997; AL2CU 0.078003 |
| jm_ni | Ni–15Al–10Cr | 700 | −67 018.509838 | GAMMA_PRIME 0.880296; FCC_A1 0.119704 |

Составы фаз (мольные доли):

* jm_al, 500 °C: `FCC_A1` = Al 98.378 / Cu 1.622 ат.%; `AL2CU` = Al 67.887 /
  Cu 32.113 ат.% (близко к стехиометрии Al₂Cu).
* jm_ni, 700 °C: `GAMMA_PRIME` = Al 16.407 / Cr 9.012 / Ni 74.581 ат.%;
  `FCC_A1` = Al 4.650 / Cr 17.267 / Ni 78.083 ат.% (γ′ богата Al, γ богата
  Cr — классическая пара γ/γ′).

Суммы NP сходятся к 1 в пределах 1e-12.  Это проверка работоспособности, не
количественная валидация против JMatPro/эксперимента.

## 5. Поставка

`packaging/stage_payload.ps1` **не включал** `databases/jmatpro` — добавлен
набор `@{ Source='databases\jmatpro'; … Include='*'; Recurse=$true;
Required=$true }` рядом с `databases\converted`.  `licenses/` копируется
рекурсивно, поэтому `jmatpro-attribution.txt` попал в нагрузку автоматически;
11 паспортов — через `configs` (тоже рекурсивно).

`tools/test_version_consistency.py`: `PAYLOAD_TREES` дополнен
`databases/jmatpro`; счётчик нагрузки 135 → **159** (+12 файлов
`databases/jmatpro/`: 11 TDB + `_manifest.json`; +11 паспортов
`configs/databases/jm_*.json`; +1 `licenses/jmatpro-attribution.txt`).
Комментарий-история счётчика дополнен строкой 28-А.

## 6. Тесты

Запуск из `D:\Pets\ThermoGar-w28a`, `PYTHONHASHSEED=0`,
`python -B -X utf8 -m pytest`.

| Набор | Итог |
|---|---|
| `tools/test_database_catalog.py` | **14 passed in 228.73s** (лог `results/wave28_a/test_database_catalog.txt`) |
| `tools/test_verified_manifest.py` | **3 passed in 0.18s** |
| `tools/test_ui_databases.py` | **4 passed in 229.04s** |
| `tools/test_version_consistency.py` | **176 passed in 2.51s** |
| `tools/test_phase_preset.py` + `tools/thermogar_verified_loaders_test.py` | **26 passed in 45.90s** |
| `tools/test_phase_presets.py -m "not slow"` | **15 passed, 6 deselected in 69.31s** |

Что обновлено:

* `test_database_catalog.py` — 14 баз в порядке каталога; `overview` держит
  числа фаз/элементов всех 14; лицензии: у ni/al/fe — ODbL+DbCL, у `jm_*` —
  «JMatPro 7 attribution»; новые проверки: элементы `jm_*` из TDB без `VA`
  (test_013), sha256/size/database_filename из файлов (test_014).
* `test_ui_databases.py` — таблица раздела «Базы» из 14 строк; лицензии по
  группам; таймаут AppTest 180 → 900 с (загрузка 14 баз дольше).
* `test_verified_manifest.py` — пин манифеста пересчитан
  `7387735e…` → `eaea7862…` (в манифест вошли 11 баз; прежние три не менялись).
* `test_version_consistency.py` — счётчик 135 → 159.
* `test_phase_presets.py` — `test_preset_file_shape`: ключи файла теперь
  **подмножество** баз выпуска (ровно ni/al/fe), а не все 14; остальные базы
  — автонабор.

Не тронуты счётчики, которые эта волна не меняет: `test_wave21_u.py`
(65 вызовов `st.dataframe`/`st.data_editor` в `app/*.py`) — новых вызовов
таблиц не добавлялось; `test_version_consistency` и пин манифеста
(`test_verified_manifest`) обновлены выше осознанно.

## 7. Что осталось не сделано / ограничения

* **Умолчания разделов «Затвердевание», «Энергии», диаграмм** для 11 новых баз
  не задавались: `SOLIDIFICATION_DEFAULTS`, `ENERGY_DEFAULTS`,
  `BINARY_DIAGRAM_DEFAULTS`, `ISOPLETH_DEFAULTS`, `TERNARY_DIAGRAM_DEFAULTS`,
  `TERNARY_PHASE_MAP_DEFAULTS` индексируются `[database_key]` и для `jm_*`
  дадут KeyError.  Это экраны моделей, их подключение — волны 28-Б/28-В/28-Г
  и дизайн; в 28-А задача — каталог и **выбор базы с расчётом равновесия**,
  что сделано.  Равновесный раздел («Одна температура») на новых базах работает.
* **Подпись раздела «Базы»** «Базы распространяются по лицензиям ODbL-1.0 и
  DbCL-1.0» теперь неточна для JMatPro-баз (у них атрибуция, не ODbL).  Текст
  экрана без «да» владельца не менялся — оставлено, снято в отчёт.
* Быстрые наборы 11 баз не заданы (автонабор) — осознанно.
* Нет количественной сверки равновесий с JMatPro/экспериментом; `FE4N` у
  Fe-базы при `pdens>=100` — известный дефект решателя (27-А §5.2, дорожная
  карта 28-Ж); в TDB фаза остаётся.

## 8. Git

Ветка `wave28-a` — два коммита: `3ca6e576` (feat: паспорта, каталог,
интеграция, поставка, тесты) и docs-коммит этого отчёта (отчёт, строка
реестра, проверка привязки, лог теста).  Ниже — `git log --oneline` до
docs-коммита и `git status --short` на конец работы:

```
$ git log --oneline -3
3ca6e576 feat(28-A): 11 JMatPro passports, catalog integration, payload and tests
c42e6add docs(25): план 0.7.0 с интеграцией JMatPro-библиотек в интерфейс (28-А…28-З), дизайн, версия, выпуск, BL-81
cdee867b docs(27-rest): отчёт WAVE27_REST_REPORT, строки BL-85/BL-28/27-REST в реестре

$ git status --short
(чисто, после docs-коммита)
```

## 9. Где смотреть

* паспорта: `configs/databases/jm_*.json`;
* атрибуция: `licenses/jmatpro-attribution.txt`;
* результаты и скрипты: `results/wave28_a/` (`README.md`, `catalog_facts.json`,
  `equilibrium_new_base.json`, `scripts/{extract_catalog_facts,build_catalog,
  run_equilibrium_new_base,verify_binding}.py`, `test_database_catalog.txt`);
* код: `app/thermogar_app_texts.py`, `app/thermogar_verified_loaders.py`,
  `app/thermogar_release_policy.py`, `packaging/stage_payload.ps1`.
