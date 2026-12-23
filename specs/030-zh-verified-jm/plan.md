# Implementation Plan: verified-слой на jm_* — чинить отказы нового сеанса

**Branch**: `wave30-verified` | **Date**: 2026-12-23 | **Spec**: [spec.md](./spec.md)

## Summary

Починить отказы verified-слоя на `jm_*`, которые встречают нового пользователя
после перевода дефолта на `jm_ni` (30-Е). Четыре дефекта: (1) «Одна
температура» идёт через `execute_verified_equilibrium` с белым списком
`("ni","al")`; (2) четыре экрана «Свойств» идут через `verified_physical` /
`verified_properties` с белыми списками `("ni","al","fe")`; (3) `run_equilibrium`
для входов моделей добавляет баланс-элемент `FE` с нулевой долей в компоненты →
`ValueError: Number of degrees of freedom is not zero` на чистом элементе;
(4) общий текст ошибки маскирует причину. Решение — маршрутизация `jm_*` на
общий движок равновесия и на данные JMatPro 27-Б там, где они есть, честный
отказ+ссылка там, где их нет, и показ реальной причины.

## Technical Context

**Language/Version**: Python 3.x (venv `.venv-windows`), запуск `-B -X utf8`, `PYTHONHASHSEED=0`.

**Primary Dependencies**: Streamlit (AppTest), pycalphad 0.11.2, numpy, pandas, matplotlib; JMatPro-таблицы 27-Б (`configs/jmatpro_properties/`).

**Storage**: файлы (`databases/jmatpro/*.tdb`, `databases/physical/*.pdb`, `configs/databases/*.json`, `configs/jmatpro_properties/*.json`).

**Testing**: `pytest` в `tools/`; AppTest для UI; `test_version_consistency` для состава поставки.

**Target Platform**: Windows desktop (Streamlit-приложение ThermoGar).

**Project Type**: desktop-app (Streamlit GUI + расчётные модули без GUI).

**Performance Goals**: «Одна температура» и «Плотность, одна температура» — одна точка равновесия (десятки секунд, как у соседних кнопок); без новых тяжёлых прогонов.

**Constraints**: байты `databases/` не менять; новые тексты экрана — черновики; слово «JMatPro» на экран не выводить; тяжёлый расчётный поток один.

**Scale/Scope**: 14 баз (11 `jm_*`), 6 подвкладок «Свойств», 6 блоков «Моделей».

## Constitution Check

*GATE: пройдено.*

- **I (данные неприкосновенны)**: правки только в `app/*.py`; `databases/` не трогаем. Соблюдено.
- **II (ничего не удаляется)**: только правки/добавления в существующие файлы. Соблюдено.
- **III (число с доказательством)**: числа берутся из JMatPro 27-Б (таблицы) и из существующих путей; тесты численные. Соблюдено.
- **IV (ворота)**: тесты + реестр + отчёт. Соблюдено.
- **V (тексты экрана)**: новые подписи — черновики. Соблюдено.
- **VI (одна волна — одно дерево)**: worktree `D:\Pets\ThermoGar-w30zh`, ветка `wave30-verified`, в `main` не сливаем. Соблюдено.
- **Поставка**: новых файлов в нагрузке нет → счётчик `test_version_consistency` не растёт. Соблюдено.

## Project Structure

### Documentation (this feature)

```text
specs/030-zh-verified-jm/
├── spec.md
├── plan.md              # этот файл
├── research.md          # причины отказов и решения
├── quickstart.md        # сценарии проверки
└── tasks.md             # задачи
```

### Source Code (repository root)

```text
app/
├── ThermoGar_app.py                # маршрут «Одна температура» (US1)
├── thermogar_tab_properties.py     # экраны «Свойств» (US2)
├── thermogar_jmatpro_inputs.py     # run_equilibrium (US3)
├── thermogar_stage14.py            # friendly-текст ошибки (US4)
├── thermogar_jmatpro_properties.py # 27-Б (переиспользуется US2)
├── thermogar_jmatpro_report.py     # is_jmatpro_database, отчёт свойств
└── thermogar_properties.py         # vrh_homogenization (переиспользуется US2)

tools/
├── test_tab_models.py              # + тест ползучести на чистом Ni (US3)
├── test_ui_databases_jm.py         # + тесты jm_* экранов (US1/US2)
├── test_version_consistency.py     # счётчик нагрузки (без изменений)
├── test_wave21_m.py                # AppTest (без изменений/зелёные)
└── test_...                        # новые лёгкие unit-тесты при необходимости
```

**Structure Decision**: монорепо Streamlit-приложения; правки локальны (4 файла
`app/`), без новых модулей.

## Complexity Tracking

> Нарушений конституции нет — таблица не требуется.

## Design decisions (сводка research)

### US1 — «Одна температура» на jm_*

`app/ThermoGar_app.py` (строки ~4778) ветка `if database_key == "fe":` уже идёт
через общий движок (`prepare_calculation` + `pycalphad.equilibrium`), который
работает для `jm_*` («Температурный диапазон» и «Изменение состава» работают).
Расширить условие на `database_key == "fe" or database_key.startswith("jm_")`;
для `ni`/`al` остаётся verified-маршрут. `steel_mode` для `jm_*` — прежнее
значение по умолчанию `"metastable"` (радио стали только для `fe`).

### US2 — четыре экрана «Свойств» на jm_*

В `app/thermogar_tab_properties.py` `render_properties_tab` для
`is_jmatpro_database(database_key)` рендерить jm-варианты:
- «Плотность, одна температура» → новая `render_jmatpro_density_single`:
  равновесие одной точки (`run_equilibrium_points`) + `calculate_physical_properties`
  по общей базе плотностей элементов (тот же путь, что «Плотность по T»).
- «Покрытие физической базы» и «Проверка чтения физической базы» → новая
  `render_jmatpro_physical_not_applicable`: понятное сообщение + ссылка на
  «Термофизические свойства».
- «Упругие свойства — фазовые доли» → новая `render_jmatpro_elastic_properties`:
  фазовые доли из равновесия, объёмные доли из Vm (JMatPro 27-Б), E/ν из таблиц,
  VRH через `thermogar_properties.vrh_homogenization` (чистая функция).
- «Плотность по T» и «Термофизические свойства» — уже работают, не трогаем.

### US3 — ползучесть/ЭДУ на чистом Ni

`app/thermogar_jmatpro_inputs.py::run_equilibrium`:
`components = sorted(comp) + ["VA"]` включает `FE` с нулевой долей (заполнитель
баланса для стали) → лишняя степень свободы. Заменить на
`components = sorted(mole) + ["VA"]` (только элементы с ненулевой долей).
Причина подтверждена чтением `pycalphad/core/starting_point.py` (число степеней
свободы = «невакантных элементов − 1 − условий состава»).

### US4 — реальная причина ошибки

`app/thermogar_stage14.py::_friendly_error_text`: перед общими фолбэками добавить
ветку для ошибок с атрибутом `reason_code` (ThermoGar `VerifiedLoaderError`):
показывать код причины + деталь (это «своё» сообщение, не третьей библиотеки),
вместо общего «Проверьте состав…».

## Риски

- Маршрутизация «Одна температура» на общий движок для `jm_*` может отличаться
  от verified-маршрута таблицами/выгрузкой — проверяется существующими AppTest.
- JMatPro-плотность/упругость: если фазы равновесия не покрыты таблицами 27-Б —
  прочерк с причиной (как «Термофизические свойства»), не ошибка.
- Слова/подписи — черновики; владелец утверждает отдельно.
