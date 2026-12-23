# Отчёт руководителю — интеграция волны 30-В (`wave30-ti`) в `main`

Дата: 23.12.2026. Рабочий каталог: `D:\Pets\ThermoGar`.
Состояние на входе: незавершённый merge `wave30-ti` в `main` (`203db144`).

## 1. Итог

* Merge завершён: **`81edcd05750e5fa5192ae2e0bb7ae6ea992e424b`**
  (`Merge branch 'wave30-ti'`), родители — `203db144133bb9bd0ed73eec23428acf3f4c8c41`
  (`main`) и `8eac5d493721e3d5b350fe1e1ea5a7e94038314e` (`wave30-ti`).
* **Канон полной кривой — реализация 30-Г**: `creep_strain_point`,
  `creep_curve(structure, temperature_k, sigma_mpa, composition, ...)`,
  `time_to_strain(target_strain, rate_per_s, rupture_seconds, ...)`,
  `creep_is_ratio`, `elastic_strain`, `CreepStrainPoint`, `CreepCurveResult`,
  константы `FCREEP_*`. Старых creep-функций/констант 30-В в модуле и
  тестах не осталось.
* **Уникальное из 30-В сохранено**: `ti_strength` (`TiStrength`),
  `high_temperature_precipitate_strength` (`PrecipitateStrength`, γ′/γ″),
  их константы, отчёты `build_ti_strength_report` /
  `build_precipitate_strength_report`, flow-тесты и отчётные артефакты
  `results/wave30_v/`.
* Все четыре требуемых модуля зелёные при `PYTHONHASHSEED=0`:
  `test_jmatpro_flow` — **26 passed**, `test_jmatpro_creep` — **39 passed**,
  `test_tab_models` — **26 passed**, `test_version_consistency` — **183 passed**.
* Байты `databases/`, версия, установщик, тексты экрана не менялись; файлы
  не удалялись — убраны только дублирующие блоки кода в существующих файлах.

## 2. Как разрешён конфликт `app/thermogar_jmatpro_creep.py`

Конфликт снят **в пользу канона 30-Г**: файл взят в версии `main` (30-Г)
целиком. Сверка AST показала, что в файле 30-В, кроме своих дублирующих
определений, не было изменений канонических функций. Обе ветки описывают один
и тот же `fcreep.exe::strain_calc` (0x404b06), поэтому вторая реализация не
нужна.

Оставлен канонический API 30-Г:

* `creep_strain_point(rate_per_s, time_s, rupture_seconds, *, initial_strain=0.0, is_ratio=FCREEP_IS_RATIO_DEFAULT)`
  — ε инженерная/истинная, разложение на стадии, аналитические скорости;
* `creep_curve(structure, temperature_k, sigma_mpa, composition, ...)` —
  полная кривая через `creep_assessment` (27-В) + `creep_strain_point`;
* `time_to_strain(target_strain, rate_per_s, rupture_seconds, *, initial_strain=0.0, is_ratio=..., max_time_s=None)`;
* `creep_is_ratio(structure, *, data_dir=None)` — читает `Creep-ISRatio`
  структуры из `creep.json`; `elastic_strain(sigma_mpa, E_GPa)`;
* `CreepStrainPoint`, `CreepCurveResult`, `FCREEP_TAU_S`,
  `FCREEP_TERTIARY_FACTOR`, `FCREEP_TERTIARY_POWER`,
  `FCREEP_TERTIARY_PREFACTOR`, `FCREEP_IS_RATIO_DEFAULT`.

### Убрано как дубли 30-В (все — в `app/thermogar_jmatpro_creep.py`)

Константы и служебные величины:

* `PRIMARY_DECAY_RATE` (= `FCREEP_TAU_S`-эквивалент 30-В),
* `TERTIARY_TIME_FACTOR`, `TERTIARY_POWER`, `TERTIARY_PREFACTOR`,
* `CREEP_IS_RATIO_DEFAULT` (= `FCREEP_IS_RATIO_DEFAULT`),
* `_FINITE_DIFF_STEP`.

Функции/классы и старые сигнатуры:

* `_primary_secondary_ratio`,
* `CreepCurvePoint` (дубль `CreepStrainPoint`),
* `_strain_components`,
* `creep_strain_at_time`,
* `creep_curve(secondary_rate_per_s, rupture_time_s, times_s, ...)` — старая
  сигнатура 30-В; имя `creep_curve` теперь принадлежит только канону 30-Г;
* `time_to_strain(secondary_rate_per_s, rupture_time_s, target_strain, ...)` —
  старая сигнатура 30-В; имя `time_to_strain` теперь принадлежит только
  канону 30-Г.

Из `__all__` убраны все старые имена и дубли; оставлен один набор
канонических экспортов. Математика `strain_calc` сохранена полностью:
канон 30-Г считает те же первичную/вторичную/третичную добавки, но
производные берёт аналитически (30-В — обратной конечной разностью с шагом
1e-6 с); контрольные числа совпадают в пределах допусков тестов.

`app/thermogar_tab_models.py` изменений не потребовал: в `main` уже стоит
UI 30-Г `_render_creep_curve`, который вызывает только канонические
`creep_strain_point` и `time_to_strain`. Старых вызовов/сигнатур 30-В в нём
нет.

## 3. Что сохранено из 30-В и что убрано в отчётах

### Сохранено (уникальное 30-В)

* `app/thermogar_jmatpro_flow.py`: `ti_strength`/`TiStrength` (dTiStrength,
  heist.exe 0x41f0fa), `high_temperature_precipitate_strength`/
  `PrecipitateStrength` (dHTSol-overload 0x42bb94, γ′/γ″), константы
  `GAMMA_PRIME_A/B`, `GAMMA_DOUBLE_PRIME_A/B`, `GAMMA_PRIME`,
  `GAMMA_DOUBLE_PRIME`, `PRECIP_STRENGTH_THRESHOLD_PA`,
  `PRECIP_LOW_STRENGTH_FACTOR`, `PRECIP_LOW_STRENGTH_ACTIVATION`; экспорт и
  flow-тесты (`tools/test_jmatpro_flow.py`, +5 тестов 30-В) — зелёные.
* `app/thermogar_jmatpro_models_report.py`: `build_ti_strength_report`,
  `build_precipitate_strength_report`, импорты/подписи качества `sigma_ti`,
  `ti_inputs`, `gamma_precip`, `precip_rt`; related tests — зелёные.
* Артефакты и отчёты 30-В: `results/wave30_v/` (README, evidence, examples,
  hashes, исторические логи), `tasks/WAVE30_V_REPORT.md`,
  `tasks/WAVE30_V_OTCHET_RUKOVODITELU.md` — оставлены без переписывания
  истории (в них упоминается API ветки до слияния).

### Убрано как дубль (в `app/thermogar_jmatpro_models_report.py`)

* `build_full_creep_curve_report(secondary_rate_per_s, rupture_time_s, times_s, ...)`
  и его экспорт из `__all__`;
* импорт `time_to_strain` в этом модуле (он был нужен только удалённому
  отчёту).

Причина: канонический отчёт 30-Г `build_creep_report` уже вызывает
канонический `creep_curve(structure, T, σ, состав, ...)`, возвращает полную
сетку ε(t) с разложением по стадиям, ε при разрушении и quality/sources;
UI 30-Г от него же строит кривую и отдельно вызывает канонический
`time_to_strain` для времени до цели. Отдельный отчёт 30-В дублировал ту же
кривую на «сырых» rate/t_r и не имел вызовов в приложении. Истинная
деформация и обращение времени остаются доступны через канонические
`creep_strain_point` (поле `strain_true`) и `time_to_strain`; они покрыты
тестами.

## 4. Тесты: что изменено и итоговые строки

### `tools/test_jmatpro_creep.py`

Оставлены все 33 канонических теста 30-Г. Пять тестов 30-В со старым API
убраны и **переписаны на канонические имена/сигнатуры** без ослабления
проверок (свойства сохранены):

| Убранный тест 30-В (старая сигнатура) | Каноническая замена |
|---|---|
| `test_full_ddc_curve_control_numbers` | `test_creep_strain_point_control_numbers_at_zero_initial_strain` |
| `test_full_ddc_curve_initial_strain_and_ps_ratio` | `test_creep_strain_point_initial_strain_and_is_ratio` |
| `test_full_ddc_curve_monotonic_and_strain_rate` | `test_creep_strain_point_monotonic_and_analytic_rate` |
| `test_time_to_strain_is_inverse_of_curve` | `test_time_to_strain_round_trip_canonical_arguments` |
| `test_full_ddc_curve_errors` | `test_creep_strain_point_and_time_to_strain_input_errors` |

Сохранённые свойства: контрольные числа ε_инж/ε_ист/стадий при
rate=1e-8, t=1e6 с, t_r=1e7 с, IS=3; независимая формула первичной добавки;
сдвиг на ε0; зависимость от IS (IS=1 → первичной добавки нет; рост IS ↑);
монотонность инженерной и истинной деформации; положительность и поведение
скорости у t_r; истинная скорость = ε̇/(1+ε); обратимость
`time_to_strain`↔`creep_strain_point` для 0.005/0.01/0.02/0.05 и с ε0=0.005;
отказы при rate≤0, t<0, t_r≤0, цели ниже ε0 и недостижимой за t_r. Добавлен
регрессионный тест `test_only_canonical_fcreep_curve_api_is_exported`:
проверяет сигнатуры `creep_curve(structure, temperature_k, sigma_mpa, composition, ...)` и
`time_to_strain(target...)`, отсутствие старых имён/констант и наличие
канонических экспортов в `__all__`.

Приведение к канону (не ослабление): аналитическая производная в t=0 даёт
точно `IS·α` (вместо приближения конечной разностью); `time_to_strain` по
контракту 30-Г при цели, равной ε0, возвращает 0.0, при цели ниже ε0 —
ошибка; по умолчанию поиск идёт в пределах t_r (большее время — явный
`max_time_s`). Эти краевые случаи проверены явно.

Итог: `tools/test_jmatpro_creep.py` — **39 passed in 1.14s**
(33 канона + 5 переписанных + 1 регрессионный).

### `tools/test_tab_models.py`

* Сохранены и зелёные тесты 30-В `test_ti_strength_report`,
  `test_precipitate_strength_report_gamma_prime_and_double_prime`; тест
  quality/sources проверяет блоки Ti и γ′/γ″.
* Убран дублирующий `test_full_creep_curve_report`: он вызывал удалённый
  отчёт 30-В, а те же свойства кривой в каноническом отчёте уже проверяет
  существующий тест 30-Г `test_creep_report_curve_present_and_monotonic`
  (`build_creep_report`: 101 точка, монотонность, сумма стадий, ε при
  разрушении, quality). Контрольные числа/истинная деформация и обращение
  времени перенесены в переписанные тесты канона выше.
* Удалён неиспользуемый импорт `math`.

Итог: `tools/test_tab_models.py` — **26 passed in 18.35s**.

### `tools/test_jmatpro_flow.py`

Все тесты 30-В (Ti, γ′/γ″) и прежние flow-тесты сохранены без изменений.
Итог: **26 passed in 2.09s**.

### Итоговый прогон (последовательно, один и тот же env)

```powershell
$env:PYTHONHASHSEED = '0'
& 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe' -B -X utf8 -m pytest tools/test_jmatpro_flow.py -q
& 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe' -B -X utf8 -m pytest tools/test_jmatpro_creep.py -q
& 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe' -B -X utf8 -m pytest tools/test_tab_models.py -q
& 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe' -B -X utf8 -m pytest tools/test_version_consistency.py -q
```

| Модуль | Итоговая строка | Код возврата |
|---|---|---:|
| `tools/test_jmatpro_flow.py` | **26 passed in 2.09s** | 0 |
| `tools/test_jmatpro_creep.py` | **39 passed in 1.14s** | 0 |
| `tools/test_tab_models.py` | **26 passed in 18.35s** | 0 |
| `tools/test_version_consistency.py` | **183 passed in 1.06s** | 0 |

Полные логи: `results/wave30_vg/test_jmatpro_flow.log`,
`results/wave30_vg/test_jmatpro_creep.log`,
`results/wave30_vg/test_tab_models.log`,
`results/wave30_vg/test_version_consistency.log`.

## 5. Конфликт `tasks/REGISTER.md`

Сведён в один раздел «Волна 30 — вариант Б: ΔG reaus, TTP M(C,N),
dTiStrength/γ′γ″/DDC, fcreep» с одной шапкой таблицы и всеми четырьмя
строками в порядке слияния: **30-А, 30-Д, 30-Г, 30-В**. Строки 30-А, 30-Д,
30-Г сохранены из `main`; строка 30-В — из `wave30-ti`. В строке 30-В
состояние приведено к итогу слияния: канон кривой 30-Г, перечень убранных
дублей, ссылка на этот отчёт и итоговые счётчики тестов
(`26 / 39 / 26 / 183`). Дублирующийся заголовок/шапка из ветки 30-В не
продублированы; ни одна из строк уже влитых волн не потеряна.

## 6. Git и границы изменений

* Merge-коммит: **`81edcd05750e5fa5192ae2e0bb7ae6ea992e424b`**
  (`Merge branch 'wave30-ti'`, `git commit --no-edit`).
* Настоящий отчёт и логи `results/wave30_vg/` добавляются обычным
  docs-коммитом поверх merge; затем выполнен `git push origin main`.
* Код менялся только в разрешаемых файлах merge и в исключительно
  конфликтных местах/дублях; сторонняя логика flow и канон 30-Г не
  переписывались.
* `databases/`, версия, установщик, `app/thermogar_app_texts.py` не
  затронуты; `app/thermogar_tab_models.py` остался канонической версией
  `main` и в diff относительно `main` не входит. Файлы не удалялись.

## 7. Риски, остаток, что не проверено

1. **Публичный API 30-В для кривой удалён без адаптеров.** Внутри
   репозитория потребителей не осталось (поиск по `app/`, `tools/`;
   `test_jmatpro_creep.py` переписан, UI и отчёт используют канон 30-Г).
   Внешний код, если он вызывал `creep_strain_at_time` или старую
   `creep_curve(rate, t_r, times)` / `time_to_strain(rate, t_r, target)`,
   получит `AttributeError`/`TypeError` — нужна миграция на сигнатуры 30-Г.
   Совместительных алиасов намеренно не оставлено (условие «ни одной
   функции/теста со старой сигнатурой»).
2. **Покрытие кривой 30-В теперь идёт через API 30-Г.** Контрольные числа,
   сдвиг ε0, зависимость от IS, монотонность, истинная скорость, обратимость
   и отказы сохранены в переписанных тестах; но они проверяют канон
   30-Г, а не удалённый код 30-В. Производные в каноне аналитические, а не
   конечная разность 1e-6 с, как в исходной записи 30-В: в обычных точках
   числа совпадают, в t=0 канон даёт точное `IS·α` (у 30-В была
   аппроксимация). Внешнего эталона JMatPro по-прежнему нет — exe не
   запускался, обе ветки восстановлены статически.
3. **`build_full_creep_curve_report` удалён.** Это была тонкая обёртка без
   вызовов в приложении; канонический `build_creep_report` + UI закрывают
   кривую и время до цели. Если понадобится чистое (без Streamlit) API
   именно для `strain_true`/`time_to_strain_s` одним отчётом, его следует
   добавить поверх канонических `creep_curve`/`time_to_strain`, не возвращая
   старую сигнатуру.
4. **Исторические документы 30-В** (`tasks/WAVE30_V_REPORT.md`,
   `tasks/WAVE30_V_OTCHET_RUKOVODITELU.md`, `results/wave30_v/README.md`)
   описывают состояние ветки до слияния и содержат старые имена API как
   след проделанной работы. Актуальный источник истины по интегрированному
   коду — этот отчёт и строка 30-В в `tasks/REGISTER.md`.
5. **Унаследованные ограничения моделей не устранены этой интеграцией**:
   нет независимого эталона JMatPro/fcreep; цепочка шести входов
   `dTiStrength` и RT-прочность выделения γ′/γ″ не портированы (30-В,
   отмечено `оценка`); многоматричное усреднение скорости и кривая за t_r
   остаются за рамками канона 30-Г. Живой UI/Streamlit и `test_ui_*` не
   запускались; проверены четыре указанных набора тестов.
