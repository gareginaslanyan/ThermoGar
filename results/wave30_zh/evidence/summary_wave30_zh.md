# 30-Ж — сводка починенных отказов verified-слоя на jm_*

Дата: 23.12.2026. Дерево `D:\Pets\ThermoGar-w30zh`, ветка `wave30-verified`
(от `main` a6c5693b, в котором 30-Е влита). Python
`D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe -B -X utf8`,
`PYTHONHASHSEED=0`.

## 1. Причины отказов (подтверждены кодом)

| Отказ | Причина | Файл:строка |
|---|---|---|
| «Одна температура» на jm_* — `DATABASE_KEY_REJECTED` | белый список `("ni","al")` в verified-маршруте | `app/thermogar_verified_equilibrium.py:471`; маршрут — `app/ThermoGar_app.py` |
| 4 экрана «Свойств» на jm_* — `DATA_UNAVAILABLE` | белые списки `("ni","al","fe")` | `app/thermogar_verified_physical.py:585`, `app/thermogar_verified_properties.py:824` |
| Ползучесть/ЭДУ на чистом Ni — `ValueError: Number of degrees of freedom is not zero` | `run_equilibrium` добавляет баланс-элемент `FE` с нулевой долей в компоненты | `app/thermogar_jmatpro_inputs.py` (`components = sorted(comp)`); корень — `pycalphad/core/starting_point.py:83` |
| Общий текст «Проверьте состав…» маскирует причину | `VerifiedLoaderError` без флага `user_message` не показывается на экране | `app/thermogar_stage14.py::_friendly_error_text` |

## 2. Правки

- `app/ThermoGar_app.py`: ветка общего движка равновесия расширена на `jm_*`
  (`if database_key == "fe" or database_key.startswith("jm_"):`); `ni`/`al` — на
  verified-маршруте, как раньше.
- `app/thermogar_tab_properties.py`: для `is_jmatpro_database(database_key)`
  добавлены `render_jmatpro_density_single`, `render_jmatpro_elastic_properties`,
  `render_jmatpro_physical_not_applicable` и `_jm_single_point_phases`; в
  `render_properties_tab` «Плотность», «Упругие свойства», «Покрытие физической
  базы» направлены на jm-варианты; `ni`/`al`/`fe` — прежние verified-функции.
- `app/thermogar_jmatpro_inputs.py`: `components = sorted(mole) + ["VA"]`
  (только элементы с ненулевой долей) вместо `sorted(comp)`.
- `app/thermogar_stage14.py`: в `_friendly_error_text` для ошибок с
  `reason_code` в `{DATABASE_KEY_REJECTED, DATA_UNAVAILABLE}` показывается
  русская причина; прочие коды сохраняют прежний текст.

## 3. Числа (jm_ni)

- `run_equilibrium({"NI": 100.0}, 1200 K)` → `{'FCC_A1': 1.0}` (раньше
  degrees-of-freedom).
- `equilibrium_inputs({"NI": 100.0}, 1200 K, compute_sfe=True)` → фазы
  `{'FCC_A1': 1.0}`, SFE `0.282179 Дж/м²`.
- Общий движок (одна температура): чистый Ni → `FCC_A1` (доля 1.0); сплав
  `AL=15` → `B2_BCC` (0.067) + `GAMMA_PRIME` (0.933).
- Плотность одной точки (общая база плотностей элементов): чистый Ni 1200 K →
  `8515.10 кг/м³`, покрытие по молям 100 %; сплав `AL=15` 1200 K →
  `6231.30 кг/м³`, покрытие 100 %. (Первая точка «Плотность по T» 30-Е —
  8714.47 кг/м³ при нижней температуре скана; плотность падает с ростом T.)
- Упругие свойства: VRH из JMatPro E/ν воспроизводит однофазные E и ν (тест).

## 4. Тесты

| Набор | Итог |
|---|---|
| `tools/test_wave30_zh.py` (новый) | **9 passed in 101.54s** |
| `tools/test_ui_databases_jm.py` + `test_tab_models.py` + `test_version_consistency.py` | **228 passed, 182 subtests passed in 27.64s** |
| `tools/test_wave15_z.py` + `test_user_errors_21zh.py` (регрессия friendly-текста) | **62 passed in 45.59s** |
| `tools/test_wave21_m.py` (AppTest) | **22 passed, 1 failed in 687.59s** — падение `test_no_line_chart_in_app` **предсуществующее** (на `main` a6c5693b `app/thermogar_tab_models.py` содержит `st.line_chart` от 30-Г; `git diff a6c5693b -- app/thermogar_tab_models.py` пуст), не вызвано 30-Ж |
| `tools/test_ui_databases.py` (AppTest) | **5 passed in 271.87s** |

`git diff a6c5693b -- databases` пуст; байты баз не менялись.
