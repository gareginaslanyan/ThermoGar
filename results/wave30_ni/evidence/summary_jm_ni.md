# 30-Е — сводка замеров на jm_ni (база по умолчанию)

Дата замеров: 19–23.12.2026. Дерево `D:\Pets\ThermoGar-w30ni`, ветка `wave30-ni`
(от `main` d75df327). Все прогоны — `AppTest` (Streamlit) в временной папке
состояния, установленная программа не трогалась.

## 1. База по умолчанию до и после правки

| | до правки | после правки |
|---|---|---|
| `thermogar_database_key` нового сеанса | `fe` | `jm_ni` |
| подпись в selectbox | «Стали и Fe-сплавы — mc_fe 2.062» | «Никелевые сплавы — база Ni» |
| исключений AppTest | 0 | 0 |
| файл-источник | `evidence/default_before.json` | `evidence/default_after.json` |

**Важно:** до правки новый сеанс открывался на `fe` (mc_fe), а не на `ni`
(mc_ni): строки 4224–4231 `app/ThermoGar_app.py` в `main` d75df327 присваивали
`"fe"` при отсутствии ключа. Задание исходило из «сейчас первая в списке ni» —
это не подтвердилось; фактический переход — `fe` → `jm_ni`.

## 2. Параметры подвижности в TDB (счёт по регулярке теста)

| база | параметров MQ/MF/DQ/DF | фаз (PHASE) | подвижность |
|---|---:|---:|---|
| `jm_ni` (`databases/jmatpro/Ni.tdb`) | **0** | 56 | нет |
| `ni` (`mc_ni ... with_mobility`) | 181 | 99 | есть |
| `fe` (`mc_fe ... with_mobility`) | 358 | 132 | есть |
| `al` (`mc_al ... with_mobility`) | 147 | 195 | есть |

Паспорт `configs/databases/jm_ni.json`: «Без mobility: база содержит только
G / L / TC / BMAGN, подвижность не конвертировалась (диффузия и кинетика
недоступны)». Проверка — `tools/test_ui_databases_jm.py::test_011`.

## 3. Кинетика на jm_ni — понятные отказы, без traceback

Экран `evidence/jm_ni_probe.json` (свежий сеанс, состав по умолчанию — чистый Ni):

* «Диффузия и гомогенизация → Однофазная пара»:
  `st.error` «Для выбранных элементов в базе нет фазы с полным набором
  параметров подвижности.»
* «Выделения» на пустых добавках: `st.error` «Состав не принят.
  Укажите хотя бы одну добавку.» (проверка ввода до mobility).
* После ввода `AL=15` в боковой панели `jm_ni`:
  * диффузия — то же сообщение о подвижности;
  * выделения — `st.error` «Нет матричной фазы с полным набором параметров
    подвижности для состава.»
* Кнопок расчёта нет: в session_state/экране отсутствуют
  `kin_single_run_jm_ni`, `precipitation_jm_ni_user_calculate`.
* «Многофазная гомогенизация»: `kin_hom_run_jm_ni` disabled=True, список фаз пуст.
* «Покрытие базы подвижностей»: Kawin 0.5.0; «Диффундирующих элементов» = **0**;
  «Фаз с параметрами подвижности» = **0**; info «В базе нет параметров
  подвижности для этих элементов.»
* `app.exception` пуст на каждом шаге — traceback пользователю не показывается.

## 4. Остальные основные кнопки на jm_ni (свежий сеанс, чистый Ni, умолчания)

`evidence/jm_ni_probe_more.json` (кнопки нажимались по одной в одном сеансе;
после каждого шага фиксировались текст ошибок на экране и новые строки
`logs/stage14/errors.jsonl`) и `evidence/jm_ni_confirm.json`.

| Кнопка / раздел | итог | время, с | доказательство |
|---|---|---:|---|
| Одна температура (`single_calculate`) | **отказ** | 5.2 | экран: «ThermoGar не завершил расчёт. Проверьте состав…»; журнал: `VerifiedLoaderError DATABASE_KEY_REJECTED: Generic equilibrium accepts only ni or al.`; результата нет |
| Температурный диапазон (`temperature_calculate`) | работает | 76.2 | запись истории «Скан по температуре», новых ошибок нет |
| Изменение состава (`concentration_calculate`) | работает | 72.9 | запись истории «Скан по составу» |
| Энергии фаз (`energy_curve_calculate`) | работает | 10.0 | запись истории «Энергии фаз» |
| Движущая сила (`driving_force_calculate`) | работает | 17.1 | запись истории «Движущая сила» |
| T₀ (`tzero_calculate`) | работает | 15.9 | запись истории «Расчёт T0»; предупреждение: T₀ найдено в 9 точках из 26 |
| Плотность по T (`physical_scan_calculate`) | работает | 108.2 | ключ результата `_thermogar_vlb_b4b_result_property_density_temperature`, 29 проекций; первая плотность 8714.47 кг/м³, покрытие 100 % |
| Термофизические свойства JMatPro (`jmatpro_props_calculate`) | работает | 16.8 | ключ результата `_thermogar_vlb_b4b_result_jmatpro_properties` |
| Плотность, одна температура (`physical_single_calculate`) | **отказ** | 5.9 | экран: «ThermoGar не завершил расчёт…»; журнал: `VerifiedLoaderError DATA_UNAVAILABLE: Canonical TDB and physical PDB must both be bound.`; ключа результата нет |
| Покрытие физической базы (`physical_coverage_view`) | **отказ** | 7.3 | тот же `DATA_UNAVAILABLE: Canonical TDB and physical PDB must both be bound.` |
| Проверка чтения физической базы (`physical_database_self_test`) | **отказ** | 7.3 | тот же `DATA_UNAVAILABLE` |
| Упругие свойства — получить фазовые доли (`b4b2_elastic_prepare_calculate`) | **отказ** | 7.0 | `VerifiedLoaderError DATA_UNAVAILABLE: Canonical TDB and PDB evidence are required.` |
| Вклады упрочнения (`b4b2_strengthening_calculate`) | кнопка disabled | — | штатная проверка «Укажите источник…» (не связано с jm_ni) |
| Ползучесть (`models_creep_calc`), ЭДУ (`models_sfe_calc`) на чистом Ni | **отказ** | 11.9 / 12.0 | журнал: `ValueError: Number of degrees of freedom is not zero` под контекстами «ползучесть» / «SFE»; на экране общий текст ошибки |
| Бинарная T–X, многокомпонентное T–X, тройная, карта, затвердевание | не запускались | — | см. риски отчёта |

Примечание к `jm_ni_probe_more.json`: поле `probe_error` в шагах — дефект
самого пробника (обход `app.session_state` после сохранения данных шага), не
приложения; `exception` приложения пуст. В `scripts/probe_jm_ni_more.py`
обход исправлен на `filtered_state.keys()`.

## 5. Тесты и версии

Финальные журналы — в `results/wave30_ni/logs/`. Нагрузка и версия не
менялись: `app/thermogar_app_texts.py` + одна константа, новых файлов нагрузки
нет. `databases/` не изменялись (`git diff main -- databases` пуст).
