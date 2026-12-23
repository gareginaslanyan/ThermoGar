# Волна 30-И — рендер блоков Ti/γ′/γ″ в «Моделях» + слова Дизайн-30

Рендер чистого слоя 30-В + применение утверждённых слов. Ветка `wave30-ti-ui`
(worktree `D:\Pets\ThermoGar-w30i`), база `main` = `c0dbe047`. Интерпретатор
`.venv-windows`, `PYTHONHASHSEED=0`. В `main` не сливалось.

## Итог одной строкой

Два блока, портированные 30-В в `app/thermogar_jmatpro_flow.py` и
`app/thermogar_jmatpro_models_report.py`, выведены на экран вкладки «Модели» новой
подвкладкой «Прочность Ti и γ′/γ″»; утверждённые слова Дизайн-30 применены ровно по списку
задания; тесты зелёные.

## Что добавлено в `app/thermogar_tab_models.py`

### `_render_ti_strength_block`

- Заголовок «**Прочность Ti**», caption об оценке входов.
- 6 полей a..f (`st.number_input`, `format="%.4g"`, `help="Вход … — оценка"`) в 3 столбца.
- Кнопка «Рассчитать прочность Ti» → `mr.build_ti_strength_report(a..f)` → метрика «σ, МПа».
- `_render_quality` (sigma_ti «данные», ti_inputs «оценка»).

### `_render_precipitate_strength_block`

- Заголовок «**Прочность γ′/γ″**», caption об оценке X2.
- `st.radio` «Тип фазы» (γ′/γ″ → `mr.GAMMA_PRIME`/`mr.GAMMA_DOUBLE_PRIME`).
- Поля: «Температура, °C» (format %.0f), «Прочность твёрдого раствора X, МПа» (%.1f),
  «Прочность выделения X2, МПа» (%.1f), «Фаза» (default BCC-FE), «Элементы (через запятую)»
  (default Fe), «Доли (через запятую, мольн.)» (default 1.0).
- Кнопка «Рассчитать прочность γ′/γ″» → `mr.build_precipitate_strength_report(...)` →
  метрика «σ, МПа» + caption «вклад выделения … · член γ′/γ″ …».
- `_render_quality` (gamma_precip «данные», precip_rt «оценка»).

### Подключение

`render_models_tab` — подвкладок стало 8: добавлена «Прочность Ti и γ′/γ″» (два блока через
`st.divider()`). Оба блока вызываются с `services=services` (для `render_friendly_error`).

## Применённые слова Дизайн-30 (утверждено владельцем)

| Было | Стало | Файл |
|---|---|---|
| «f_P (перлит) при Ae1, %» | «Перлит при Ae1, %» | `thermogar_tab_models.py` |
| «f_F (феррит) при Ae1, %» | «Феррит при Ae1, %» | `thermogar_tab_models.py` |
| «f_A в конце нагрева» | «Аустенит в конце нагрева» | `thermogar_tab_models.py` |
| «Определение createIN: …» | «Движущие силы: …» | `thermogar_tab_models.py` |
| «физической PDB» (×2) | «физической базы» | `thermogar_tab_properties.py` |
| «Сгенерировать заново» | «Сгенерировать новый токен» | `ThermoGar_app.py` |
| `st.success` «Токен обновлён…» | `st.info` | `ThermoGar_app.py` |
| предупреждения MCP всегда | только при включённом доступе | `ThermoGar_app.py` |
| «Входы dTiStrength» | «Входы прочности Ti» | `thermogar_jmatpro_models_report.py` |

Ничего сверх утверждённого не менялось (в т.ч. «Время до ε» и «TTA по скоростям нагрева» —
их нет в списке задания).

## Тесты

`PYTHONHASHSEED=0`, `python -B -X utf8 -m pytest`:

| Набор | Итог |
|---|---|
| `test_tab_models` + `test_jmatpro_flow` + `test_jmatpro_creep` + `test_version_consistency` | **286 passed in 23.10s** |
| `test_mcp_access` + `test_wave30_zh` | 19 passed in 366.84s |

Новые тесты `tools/test_tab_models.py`:
`test_ti_strength_input_errors` (e=0, a·r+c=0 → `FlowModelError`),
`test_precipitate_strength_input_errors` (разная длина elements/fractions, T≤0, пустые элементы),
`test_ti_and_precip_blocks_wired_in_models_tab` (AST: функции и подвкладка подключены).

Контрольные числа (существующие тесты слоя 30-В, не менялись): σ Ti −10.857142857142854;
γ′ 87.26253625694125 МПа, γ″ 113.25726069012012 МПа (BCC-FE, T=1000 K, X=300, X2=200).

Нагрузка поставки — **170, не менялась** (новых файлов в `app/`, `configs/`, `databases/`,
`licenses/` нет; изменены только существующие файлы).

## Соответствие правилам

- `databases/` не менялись; версия/установщик не тронуты; расчётные числа 30-В не менялись
  (блоки только вызывают существующие `build_*_report`).
- Слова — только утверждённые (конституция V).
- В `main` не сливалось; коммит и пуш — в ветке `wave30-ti-ui`.

## Git

`git log --oneline c0dbe047..wave30-ti-ui` (до финального docs-коммита раздела Git):

```
cf1e4109 docs(30-I): Spec Kit 034, отчёты и строка реестра 30-И
4992d69e feat(30-I): рендер блоков Ti и γ′/γ″ в «Моделях» + утверждённые слова Дизайн-30
```

`git status --short` на конец работы — пусто. В `main` не сливалось.
