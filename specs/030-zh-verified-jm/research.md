# Research: причины отказов verified-слоя на jm_* и решения

## Причины (подтверждены чтением кода и измерений 30-Е)

### 1. «Одна температура» — `DATABASE_KEY_REJECTED`

`app/thermogar_verified_equilibrium.py:471`:
`execute_verified_equilibrium` пускает только `context.database_key in ("ni","al")`.
В `app/ThermoGar_app.py` (~4778) ветка `if database_key == "fe":` уже идёт через
общий движок (`prepare_calculation` + `pycalphad.equilibrium`); все остальные
ключи (включая `jm_*`) уходят в verified-маршрут и отбиваются.

**Решение**: расширить условие `fe`-ветки на `jm_*`; `ni`/`al` остаются на
verified-маршруте. Общий движок для `jm_*` уже проверен («Температурный
диапазон» и «Изменение состава» работают на `jm_ni`).

### 2. Четыре экрана «Свойств» — `DATA_UNAVAILABLE`

- `app/thermogar_verified_physical.py:585` и `app/thermogar_verified_properties.py:824`
  белые списки `("ni","al","fe")`; для `jm_*` `physical_pdb is None`.
- `bind_b4b_physical_context` (`thermogar_tab_properties.py:227`) для `jm_*`
  связывает контекст (TDB есть, `physical_pdb=None`), поэтому отказ случается в
  `execute_verified_*`, а не в привязке.
- Данные JMatPro 27-Б есть в `app/thermogar_jmatpro_properties.py`
  (`λ, E/K/ν, Vm, Hall–Petch, η, σ`), и «Термофизические свойства»
  (`render_b4b_jmatpro_properties`) уже работают на `jm_*`.
- «Плотность по T» (`render_b4b_density_temperature`) работает на `jm_ni`,
  потому что идёт через `run_equilibrium_points` + `calculate_physical_properties`
  по общей базе плотностей элементов (`physical_data_v103.pdb`), а не через
  verified-бэкенд.

**Решение**: для `jm_*` рендерить jm-варианты (см. plan.md US2); `ni`/`al`/`fe`
остаются на verified B4B/B4B2.

### 3. Ползучесть/ЭДУ на чистом Ni — `ValueError: Number of degrees of freedom is not zero`

`app/thermogar_jmatpro_inputs.py::run_equilibrium`:

```python
if "FE" not in comp:
    known = math.fsum(comp.values())
    if known > 100.0 + 1e-9: raise ...
    comp["FE"] = 100.0 - known        # для чистого Ni: FE = 0.0
mole = mass_to_mole(comp, database)   # FE с 0.0 отбрасывается
components = sorted(comp) + ["VA"]    # ← FE остаётся в компонентах!
```

`pycalphad/core/starting_point.py:83` вычисляет
`number_dof = len(nonvacant_elements) - 1 - (# условий состава)`.
Для чистого Ni с компонентами `["FE","NI","VA"]` и без `X(FE)` получается
`dof = 2 - 1 - 0 = 1` → `ValueError`. С компонентами `["NI","VA"]` → `dof = 0`.

**Решение**: `components = sorted(mole) + ["VA"]` (только элементы с ненулевой
долей). Поведение для Fe-составов не меняется (Fe в `mole`, когда > 0).

### 4. Общий текст маскирует причину

`app/thermogar_stage14.py::_friendly_error_text`: `own = user_message_text(error)`
пуст для `VerifiedLoaderError` без флага `user_message`; `raw = str(error)` =
`"CODE: detail"` уходит только в технический отчёт, на экране — общий
«ThermoGar не завершил расчёт. Проверьте состав…».

**Решение**: в `_friendly_error_text` добавить ветку для ошибок с
`reason_code` (своя ошибка ThermoGar): показывать код + деталь на экране.

## Решения приняты

| Вопрос | Решение | Обоснование |
|---|---|---|
| Маршрут «Одна температура» на jm_* | общий движок (`fe`-ветка) | уже работает для сканов; меньше нового кода |
| Плотность на jm_* | общая база плотностей элементов (как «Плотность по T») | согласовано с первой точкой скана |
| Упругость на jm_* | JMatPro 27-Б E/ν/Vm + `vrh_homogenization` | данные есть; чистая функция переиспользуется |
| Покрытие/самотест на jm_* | сообщение + ссылка | экран про отдельную физическую PDB, которой нет |
| Причина ошибки | ветка `reason_code` в friendly-тексте | своя ошибка, честно показывается |
