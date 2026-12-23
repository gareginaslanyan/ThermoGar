# Волна 30-Ж — полный отчёт

Дата: 23.12.2026. Ветка **`wave30-verified`** от `main` = `a6c5693b` (30-Е влита).
Дерево `D:\Pets\ThermoGar-w30zh`. Python
`D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe -B -X utf8`, `PYTHONHASHSEED=0`.

## 1. Задача

После перевода базы по умолчанию на `jm_ni` (30-Е) починить отказы
verified-слоя на `jm_*`, чтобы новый пользователь не натыкался на непонятные
ошибки. Спецификация — `specs/030-zh-verified-jm/spec.md` (критерии SC-001…SC-006),
план — `plan.md`, задачи — `tasks.md`.

## 2. Причины (подтверждены кодом)

| Отказ | Причина | Место |
|---|---|---|
| «Одна температура» — `DATABASE_KEY_REJECTED` | `execute_verified_equilibrium` пускает только `("ni","al")` | `app/thermogar_verified_equilibrium.py:471`; маршрут `app/ThermoGar_app.py` |
| 4 экрана «Свойств» — `DATA_UNAVAILABLE` | белые списки `("ni","al","fe")` | `app/thermogar_verified_physical.py:585`, `app/thermogar_verified_properties.py:824` |
| Ползучесть/ЭДУ на чистом Ni — `ValueError: Number of degrees of freedom is not zero` | `run_equilibrium` добавлял `FE=0.0` в `components` | `app/thermogar_jmatpro_inputs.py`; корень `pycalphad/core/starting_point.py:83` |
| Общий текст «Проверьте состав…» маскирует причину | `VerifiedLoaderError` без `user_message` не показывается на экране | `app/thermogar_stage14.py::_friendly_error_text` |

## 3. Правки

- `app/ThermoGar_app.py`: условие ветки общего движка равновесия расширено на
  `jm_*`; `ni`/`al` остаются на verified-маршруте.
- `app/thermogar_tab_properties.py`: `render_jmatpro_density_single`,
  `render_jmatpro_elastic_properties`, `render_jmatpro_physical_not_applicable`,
  `_jm_single_point_phases`; в `render_properties_tab` jm-ветка для «Плотность»,
  «Упругие свойства», «Покрытие физической базы».
- `app/thermogar_jmatpro_inputs.py`: `components = sorted(mole) + ["VA"]`.
- `app/thermogar_stage14.py`: ветка `reason_code` для двух кодов белого списка.

## 4. Числа (jm_ni)

- `run_equilibrium({"NI": 100.0}, 1200 K)` → `{'FCC_A1': 1.0}`.
- `equilibrium_inputs({"NI": 100.0}, 1200 K, compute_sfe=True)` → SFE 0.282179 Дж/м².
- Общий движок (одна температура): чистый Ni → `FCC_A1`; `AL=15` → `B2_BCC`
  0.067 + `GAMMA_PRIME` 0.933.
- Плотность одной точки: чистый Ni 1200 K → 8515.10 кг/м³ (100 %); сплав
  `AL=15` 1200 K → 6231.30 кг/м³ (100 %). (Первая точка «Плотность по T» 30-Е —
  8714.47 кг/м³ при нижней температуре скана; плотность падает с ростом T.)
- End-to-end пробник `results/wave30_zh/evidence/jm_ni_ui_probe.json`: свежий
  сеанс `jm_ni`, 5 кнопок, 0 traceback, флаги `no_data_unavailable`,
  `no_database_key_rejected`, `no_dof_error`, `no_generic_fail` — все `true`,
  старые verified-кнопки `absent_verified_buttons` — все `true`.

## 5. Тесты

| Набор | Итог |
|---|---|
| `tools/test_wave30_zh.py` (новый) | **9 passed in 101.54s** |
| `tools/test_ui_databases_jm.py` + `test_tab_models.py` + `test_version_consistency.py` | **228 passed, 182 subtests passed in 27.64s** |
| `tools/test_ui_databases.py` | **5 passed in 271.87s** |
| `tools/test_wave15_z.py` + `test_user_errors_21zh.py` | **62 passed in 45.59s** |
| `tools/test_wave21_m.py` | **22 passed, 1 failed in 687.59s** — см. §7 |

## 6. Правила

- Байты `databases/` не менялись: `git diff a6c5693b -- databases` пуст.
- Ничего не удалялось; `_to_delete/` не создавался.
- Новые подписи/тексты экрана — черновики (правило V); слово «JMatPro» на
  экран не выводится (в jm-ветке упругости/плотности упоминается «общая база
  плотностей элементов» и «таблицы свойств», не «JMatPro»).
- Версия/установщик/нагрузка не менялись; новых файлов поставки нет —
  `test_version_consistency` в составе 228 passed (счётчик нагрузки 164).
- Spec Kit: `specs/030-zh-verified-jm/` (spec/plan/tasks/research/quickstart/checklist).
- В `main` не сливалось; ветка `wave30-verified` запушена.

## 7. Предсуществующее падение `test_wave21_m` (не 30-Ж)

`test_no_line_chart_in_app` падает на `app/thermogar_tab_models.py`: волна 30-Г
добавила `st.line_chart(frame[["Деформация ε"]])` для кривой ползучести и не
обновила policy-тест, запрещающий `line_chart`. Доказательство, что это не 30-Ж:
`git diff a6c5693b -- app/thermogar_tab_models.py` пуст;
`git show a6c5693b:app/thermogar_tab_models.py` содержит `st.line_chart`.
Не правил: чужой рендер кривой (30-Г) и policy-тест — вне владения 30-Ж.

## 8. Что осталось (риски)

- Полная регрессия `test_ui_h`/`test_ui_f -m slow` не запускалась.
- Другие 10 `jm_*` баз прогоном приложения не проверялись (логика общая).
- Кнопка «Рассчитать Voigt–Reuss–Hill» на jm-экране — чистым тестом
  `vrh_homogenization`, не AppTest.
- Прочие белые списки `ni/al/fe` (`normalize_database_key`, `thermogar_verified_state`)
  не трогались.

## 9. Пути

- Spec Kit: `specs/030-zh-verified-jm/`.
- Код: `app/ThermoGar_app.py`, `app/thermogar_tab_properties.py`,
  `app/thermogar_jmatpro_inputs.py`, `app/thermogar_stage14.py`.
- Тест: `tools/test_wave30_zh.py`.
- Результаты: `results/wave30_zh/` (сводка `evidence/summary_wave30_zh.md`,
  пробник `evidence/jm_ni_ui_probe.json`, `scripts/`, `logs/`).
- Отчёт руководителю: `tasks/WAVE30_ZH_OTCHET_RUKOVODITELU.md`.

## 10. Git

`git log --oneline a6c5693b..wave30-verified` (docs-коммит этого отчёта — поверх,
в списке ниже ещё нет):

```
5e8cdaf8 feat(30-Ж): verified-слой на jm_* — одна температура, 4 экрана свойств, ползучесть/ЭДУ на чистом Ni, причина ошибки
```

`git status --short` на конец работы (после docs-коммита) — пусто.
