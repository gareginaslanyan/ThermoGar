# Волна 30-Ж — отчёт руководителю проекта

Дата: 23.12.2026. Ветка **`wave30-verified`** (запушена), база — `main` =
`a6c5693b` (в нём 30-Е влита, `DEFAULT_DATABASE_KEY = "jm_ni"`). Рабочее дерево —
`D:\Pets\ThermoGar-w30zh`. В `main` не сливалось.

## Вердикт одной строкой

**Сделано:** четыре отказа verified-слоя на `jm_*`, вскрытые волной 30-Е,
починены — «Одна температура» идёт через общий движок, четыре экрана «Свойств»
дают данные JMatPro/общей базы плотностей или понятное сообщение со ссылкой
(ноль `DATA_UNAVAILABLE` с общим текстом), ползучесть/ЭДУ на чистом Ni считаются
(ноль `degrees of freedom`), а отказ с кодом причины показывает причину на
экране; обязательные тесты зелёные (одно предсуществующее падение `test_wave21_m`
названо отдельно).

## Ветка и хеш коммита

- Ветка **`wave30-verified`**. Коммит кода/тестов/результатов — **`5e8cdaf8`**
  (`5e8cdaf8d6cc094d4e57cbac684be895709dc637`); отчёты и строка реестра —
  docs-коммит этой же ветки (его хеш — в `git log` ниже). Ветка запушена в
  `origin`; в `main` не сливалось.

## Что сделано

- `app/ThermoGar_app.py`: ветка общего движка равновесия расширена на `jm_*`
  (`if database_key == "fe" or database_key.startswith("jm_"):`); `ni`/`al`
  остаются на verified-маршруте, `fe` — как раньше.
- `app/thermogar_tab_properties.py`: для `is_jmatpro_database(database_key)`
  добавлены `_jm_single_point_phases`, `render_jmatpro_density_single` (плотность
  по общей базе плотностей элементов, тот же путь, что «Плотность по T»),
  `render_jmatpro_elastic_properties` (фазовые доли + E/ν/Vm из JMatPro 27-Б +
  VRH через `vrh_homogenization`), `render_jmatpro_physical_not_applicable`
  (покрытие/самотест — понятное сообщение + ссылка на «Термофизические
  свойства»). В `render_properties_tab` «Плотность», «Упругие свойства» и
  «Покрытие физической базы» на `jm_*` направлены на jm-варианты; `ni`/`al`/`fe`
  — прежние verified-функции.
- `app/thermogar_jmatpro_inputs.py::run_equilibrium`:
  `components = sorted(mole) + ["VA"]` вместо `sorted(comp)` — баланс-элемент
  `FE` с нулевой долей больше не попадает в компоненты (причина
  `ValueError: Number of degrees of freedom is not zero` для чистого элемента).
- `app/thermogar_stage14.py::_friendly_error_text`: для ошибок verified-слоя с
  `reason_code` в `{DATABASE_KEY_REJECTED, DATA_UNAVAILABLE}` показывается
  русская причина; прочие коды сохраняют прежний текст (регрессия
  `test_wave15_z`/`test_user_errors_21zh` — зелёная).
- `tools/test_wave30_zh.py` (новый, 9 тестов) + `results/wave30_zh/` (сводка,
  пробники, журналы) + `specs/030-zh-verified-jm/` (spec/plan/tasks).

## Доказательства по критериям спецификации

Спецификация: `specs/030-zh-verified-jm/spec.md` (критерии SC-001…SC-006).

| Критерий | Итог | Чем доказано |
|---|---|---|
| SC-001 «Одна температура» на jm_ni (чистый Ni и сплав), 0 `DATABASE_KEY_REJECTED` | **да** | `tools/test_wave30_zh.py::test_single_point_direct_engine_pure_nickel` / `_alloy` (чистый Ni → `FCC_A1` доля 1.0; `AL=15` → `B2_BCC` 0.067 + `GAMMA_PRIME` 0.933); UI-пробник `results/wave30_zh/evidence/jm_ni_ui_probe.json` → `"no_database_key_rejected": true`, кнопка `single_calculate` `exception: []` |
| SC-002 4 экрана «Свойств» на jm_ni, 0 `DATA_UNAVAILABLE`, плотность — число | **да** | `test_jm_ni_density_single_point_via_physical_database` (8515.10 кг/м³, покрытие 100 %); `test_jmatpro_elastic_vrh_from_e_and_nu`; `test_jmatpro_database_routes_all_jm_keys`; пробник → `"no_data_unavailable": true`, `absent_verified_buttons` все `true`, в `infos` оба сообщения «Для этой базы отдельной физической PDB нет… Термофизические свойства» |
| SC-003 ползучесть/ЭДУ на чистом Ni, 0 `degrees of freedom` | **да** | `test_run_equilibrium_pure_nickel_no_dof_error` (`{'FCC_A1': 1.0}`), `test_equilibrium_inputs_pure_nickel_computes_sfe` (SFE 0.282179 Дж/м²); пробник → `"no_dof_error": true` |
| SC-004 причина ошибки на экране, а не общий текст | **да** | `test_friendly_error_shows_verified_reason`, `test_friendly_error_data_unavailable_reason` (код → русская причина); пробник → `"no_generic_fail": true` |
| SC-005 существующие тесты зелёные | **да, с оговоркой** | `test_ui_databases_jm`+`test_tab_models`+`test_version_consistency` **228 passed** (27.64s); `test_ui_databases` **5 passed** (271.87s); `test_wave15_z`+`test_user_errors_21zh` **62 passed** (45.59s); `test_wave21_m` **22 passed, 1 failed** — падение **предсуществующее** (см. «Что не проверено/риски») |
| SC-006 базы не изменены, счётчик нагрузки не вырос | **да** | `git diff a6c5693b -- databases` пуст; `test_version_consistency` в составе 228 passed (счётчик нагрузки 164, новых файлов поставки нет) |

## Что проверено / не проверено

**Проверено:** один пробник равновесия на jm_ni (чистый Ni и `AL=15`), плотность
одной точки (число), VRH из E/ν, end-to-end AppTest-пробник пяти кнопок
(`single_calculate`, `jm_density_single_calculate`, `jm_elastic_prepare_calculate`,
`models_creep_calc`, `models_sfe_calc`) — 0 traceback, 0 `DATA_UNAVAILABLE`/
`DATABASE_KEY_REJECTED`/`degrees of freedom`/общего текста; наборы тестов выше.

**Не проверено:** другие 10 `jm_*` баз прогоном приложения (логика общая —
`is_jmatpro_database` покрывает все 11, тест `test_jmatpro_database_routes_all_jm_keys`);
полная регрессия `test_ui_h`/`test_ui_f -m slow`; кнопка «Рассчитать
Voigt–Reuss–Hill» на jm-экране упругости (в пробнике нажат только «Получить
фазовые доли»; VRH проверен чистым тестом `vrh_homogenization`).

## Риски и что осталось

1. **Предсуществующее падение `test_wave21_m`** (не 30-Ж):
   `test_no_line_chart_in_app` падает на `app/thermogar_tab_models.py`, где 30-Г
   добавила `st.line_chart(frame[["Деформация ε"]])` для кривой ползучести.
   Доказательство: `git diff a6c5693b -- app/thermogar_tab_models.py` пуст;
   `git show a6c5693b:app/thermogar_tab_models.py` содержит `st.line_chart`.
   Это дефект слияния 30-Г (не обновлён policy-тест), вне владения 30-Ж — не
   правил, чтобы не трогать чужой рендер кривой и не ослаблять policy-тест.
2. Новые подписи/тексты экрана (jm-плотность, jm-упругость, «отдельной
   физической PDB нет») — черновики до «да» владельца (правило V).
3. Объёмная доля в jm-упругости считается через Vm «на формульную единицу»
   (для многоатомных фаз вроде M23C6 — приближение); это честно названо на
   экране. Полная сверка VRH jm-баз с запущенным JMatPro не выполнялась.
4. Mobility на `jm_ni` отсутствует по данным 30-Е (0 параметров) — Кинетика
   отказывает понятно, это свойство базы, не код.
5. `jm_*` может иметь и другие белые списки `ni/al/fe` (например
   `normalize_database_key` для CSV, `thermogar_verified_state` для импорта) —
   в 30-Ж не трогались (вне четырёх названных экранов).

## Пути к файлам

- Спецификация: `specs/030-zh-verified-jm/spec.md` (+ `plan.md`, `research.md`,
  `tasks.md`, `quickstart.md`, `checklists/requirements.md`).
- Код: `app/ThermoGar_app.py`, `app/thermogar_tab_properties.py`,
  `app/thermogar_jmatpro_inputs.py`, `app/thermogar_stage14.py`.
- Тесты: `tools/test_wave30_zh.py` (новый).
- Сводка: `results/wave30_zh/evidence/summary_wave30_zh.md`; пробник
  `results/wave30_zh/evidence/jm_ni_ui_probe.json`; пробники
  `results/wave30_zh/scripts/`; журналы `results/wave30_zh/logs/`.
- Строка реестра: `tasks/REGISTER.md`, раздел «Волна 30», строка `30-Ж`.

## Git

`git log --oneline a6c5693b..wave30-verified` (docs-коммит этого отчёта — поверх,
в списке ниже ещё нет):

```
5e8cdaf8 feat(30-Ж): verified-слой на jm_* — одна температура, 4 экрана свойств, ползучесть/ЭДУ на чистом Ni, причина ошибки
```

`git status --short` на конец работы (после docs-коммита) — пусто. В `main`
ничего не сливалось; ветка `wave30-verified` запушена в `origin`.
