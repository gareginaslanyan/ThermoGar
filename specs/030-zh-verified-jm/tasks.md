# Tasks: verified-слой на jm_* — чинить отказы нового сеанса

**Input**: Design documents from `/specs/030-zh-verified-jm/`
**Prerequisites**: plan.md, spec.md, research.md, quickstart.md

**Tests**: запрошены (пункт 5 задания) — тесты идут в каждом user story.

## Format: `[ID] [P?] [Story] Description`

- **[P]**: parallel (разные файлы, без зависимостей)
- **[Story]**: US1..US4

---

## Phase 1: Setup

**Purpose**: подтвердить дерево и окружение.

- [ ] T001 Подтвердить worktree `D:\Pets\ThermoGar-w30zh` (ветка `wave30-verified` от `main` a6c5693b), venv `D:\Pets\ThermoGar\.venv-windows`, `PYTHONHASHSEED=0`; записать `git status --short` в `results/wave30_zh/`

---

## Phase 2: User Story 1 — «Одна температура» на jm_* (Priority: P1) 🎯 MVP

**Goal**: `single_calculate` на `jm_*` даёт результат через общий движок.

**Independent Test**: на `jm_ni` (чистый Ni и `AL=15`) кнопка даёт результат; в журнале нет `DATABASE_KEY_REJECTED`.

### Tests for US1

- [ ] T002 [P] [US1] Добавить лёгкий тест «одна температура на jm_ni» (маршрут общего движка даёт фазы для чистого Ni и сплава) в `tools/test_ui_databases_jm.py` (или новый `tools/test_wave30_zh.py`)

### Implementation for US1

- [ ] T003 [US1] В `app/ThermoGar_app.py` расширить условие ветки общего движка равновесия `if database_key == "fe":` на `if database_key == "fe" or database_key.startswith("jm_"):` (строки ~4778), чтобы `jm_*` шли через `prepare_calculation` + `pycalphad.equilibrium`, а `ni`/`al` оставались на verified-маршруте

**Checkpoint**: «Одна температура» работает на jm_ni (чистый Ni + сплав), ni/al/fe не сломаны.

---

## Phase 3: User Story 2 — Четыре экрана «Свойств» на jm_* (Priority: P1)

**Goal**: на `jm_*` экраны «Свойств» показывают данные JMatPro 27-Б или понятное сообщение+ссылку; ни одного `DATA_UNAVAILABLE` с общим текстом.

**Independent Test**: на `jm_ni` четыре экрана не показывают `DATA_UNAVAILABLE`.

### Implementation for US2

- [ ] T004 [US2] В `app/thermogar_tab_properties.py` добавить `render_jmatpro_density_single(...)`: равновесие одной точки через `run_equilibrium_points` + `verified_physical.composition_fractions` + `verified_physical.buildable_phases`, плотность через `calculate_physical_properties` по общей базе плотностей элементов (тот же путь, что `render_b4b_density_temperature`); показать плотность и объёмные доли
- [ ] T005 [US2] В `app/thermogar_tab_properties.py` добавить `render_jmatpro_physical_not_applicable(...)`: понятное сообщение «для jm-баз отдельной физической PDB нет» + ссылка на «Термофизические свойства» (для «Покрытие физической базы» и «Проверка чтения физической базы»)
- [ ] T006 [US2] В `app/thermogar_tab_properties.py` добавить `render_jmatpro_elastic_properties(...)`: фазовые доли из равновесия (`jp.phases_from_pycalphad`), объёмные доли из `jp.phase_property("molar_volume", ...)`, E/ν из таблиц 27-Б, VRH через `thermogar_properties.vrh_homogenization`; показать фазовые доли и VRH-итог
- [ ] T007 [US2] В `app/thermogar_tab_properties.py` в `render_properties_tab` для `is_jmatpro_database(database_key)` направить «Плотность», «Упругие свойства», «Покрытие физической базы» (+«Проверка чтения») на jm-варианты T004–T006; `ni`/`al`/`fe` остаются на прежних verified-функциях

### Tests for US2

- [ ] T008 [P] [US2] Добавить тест экранов свойств на jm_* (плотность даёт число, покрытие/самотест — сообщение+ссылка, упругость — фазовые доли) в `tools/test_ui_databases_jm.py` или новый `tools/test_wave30_zh.py`

**Checkpoint**: четыре экрана на jm_ni без `DATA_UNAVAILABLE`; ni/al/fe не сломаны.

---

## Phase 4: User Story 3 — Ползучесть/ЭДУ на чистом Ni (Priority: P1)

**Goal**: чистый Ni на `jm_ni` считает ползучесть и ЭДУ без `degrees of freedom`.

**Independent Test**: `equilibrium_inputs`/ползучесть/ЭДУ на чистом Ni дают результат.

### Implementation for US3

- [ ] T009 [US3] В `app/thermogar_jmatpro_inputs.py::run_equilibrium` заменить `components = sorted(comp) + ["VA"]` на `components = sorted(mole) + ["VA"]` (компоненты — только элементы с ненулевой долей; баланс-элемент `FE=0.0` не попадает в компоненты)

### Tests for US3

- [ ] T010 [P] [US3] Добавить тест ползучести/ЭДУ на чистом Ni (`equilibrium_inputs({"NI": 100.0}, ...)` не поднимает `degrees of freedom`, даёт фазы) в `tools/test_tab_models.py` (или `tools/test_wave30_zh.py`)

**Checkpoint**: ползучесть и ЭДУ на чистом Ni работают; сплав не сломан.

---

## Phase 5: User Story 4 — Реальная причина вместо общего текста (Priority: P2)

**Goal**: ошибка verified-слоя с `reason_code` показывает на экране причину.

**Independent Test**: `_friendly_error_text` для `VerifiedLoaderError(reason_code=...)` возвращает причину.

### Implementation for US4

- [ ] T011 [US4] В `app/thermogar_stage14.py::_friendly_error_text` перед общими фолбэками добавить ветку для ошибок с атрибутом `reason_code`: показывать код причины + деталь (своя ошибка ThermoGar), вместо общего «Проверьте состав…»

### Tests for US4

- [ ] T012 [P] [US4] Добавить тест friendly-текста: `_friendly_error_text` для ошибки с `reason_code` содержит причину (код + деталь) в `tools/` (новый `tools/test_wave30_zh.py` или существующий файл ошибок)

**Checkpoint**: реальная причина видна на экране.

---

## Phase 6: Polish & Cross-Cutting Concerns

- [ ] T013 [P] Прогнать обязательные наборы: `test_ui_databases_jm.py`, `test_tab_models.py`, `test_version_consistency.py`, `test_wave21_m.py` (и затронутые `test_ui_*`) — зелёные; журналы в `results/wave30_zh/logs/`
- [ ] T014 Убедиться `git diff a6c5693b -- databases` пуст и счётчик нагрузки `test_version_consistency` не вырос (новых файлов поставки нет); осознанно зафиксировать
- [ ] T015 Оформить `results/wave30_zh/` (сводка, evidence-пробники, журналы)
- [ ] T016 Написать `tasks/WAVE30_ZH_REPORT.md` и `tasks/WAVE30_ZH_OTCHET_RUKOVODITELU.md` (вердикт, критерии «да/нет + чем доказано», git log/status дословно)
- [ ] T017 Добавить строку 30-Ж в `tasks/REGISTER.md` (раздел «Волна 30»)
- [ ] T018 Закоммитить в `wave30-verified` и запушить; в `main` не сливать

---

## Dependencies & Execution Order

- **Setup (T001)** → всё.
- **US1 (T002–T003)**: после T001; MVP.
- **US2 (T004–T008)**: после T001; независим от US1.
- **US3 (T009–T010)**: после T001; независим.
- **US4 (T011–T012)**: после T001; независим.
- **Polish (T013–T018)**: после US1–US4.

## Parallel Opportunities

- US1, US2, US3, US4 независимы между собой (разные файлы, кроме `thermogar_tab_properties.py` — только US2).
- T002/T008/T010/T012 (тесты) параллельны; T003/T009/T011 (правки) параллельны; T004–T007 внутри US2 последовательны.

## Implementation Strategy

MVP = US1 (T001–T003), затем US2/US3/US4, затем тесты и оформление (T013–T018).
