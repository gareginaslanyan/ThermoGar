# ВОЛНА 28-Е — отчёт руководителю (читается первым)

**Вердикт одной строкой:** пустая Al-ячейка при 200 °C за 1 с — закономерный инкубационный транзиент модели (tau = 442,483 с >> 1 с), а не дефект кода; код KWN не менялся, `test_kwn_module` укреплён и теперь валит пустой расчёт, для Al добавлена обязательная ячейка 200 °C / 1000 с с ненулевой долей — все запущенные KWN-тесты и `test_version_consistency` зелёные.

**Ветка:** `wave28-e` (от `main` `f63bfa67`, в `main` не слита, запушена в `origin`).
**Рабочий коммит:** `0f5ea1e6717c69a2a38dc8051ded073add2a7205` (`0f5ea1e6 feat(28-Е): BL-28 — test_kwn_module ловит пустой расчёт; Al 200 °C/1000 с; results, docs`). Отчёт, отчёт руководителю и строка реестра — последующий docs-коммит ветки; его хеш — итоговый HEAD в `git log --oneline` ветки `wave28-e` и в ответе исполнителя.

## Что сделано

1. **Укреплён `tools/test_backend_calculations.py::test_kwn_module`** (единственная правка кода — тест):
   * добавлен `KwnModuleCell(temperature_c, duration_s=1.0, require_precipitation=False)`, у `Case` — поле `kwn_module_cells`;
   * для каждой ячейки по-прежнему проверяются `len(kinetics) >= 1` и качество; при `require_precipitation=True` дополнительно требуются итоговые **доля > 0**, **плотность частиц > 0**, **радиус > 0** (пустой расчёт с 97 строками, долей 0 и частиц 0 валит тест);
   * **Ni** 800 °C / 1 с — обязательна ненулевая доля; **Al** 200 °C / 1 с — оставлена без требования доли (законно пуста); **Al** 200 °C / 1000 с — новая обязательная ячейка; **Fe** 700 °C / 1 с — тоже измерен с ненулевой долей и тоже получил требование > 0.
2. **Разобрана Al-ячейка 200 °C.** Дефекта нет: движущая сила положительна, подвижности ненулевые, барьер и tau конечны; за 1 с зарождение гасит `exp(-tau/t)`. При той же 200 °C за 1000 с (> 2 tau) доля уже ненулевая. `app/thermogar_precipitation.py` не менялся, байты `databases/` не менялись.
3. **`origin/wave22-v` не вливалась**, её выводы уже есть в `main`: проверено `git merge-base --is-ancestor` (exit 1), 8/8 копий `results/wave27_rest/bl28/wave22v_*` побайтово совпали с оригиналами ветки, те же выводы — в `docs/DATABASES.md` §8.11, `docs/guide/08-ogranicheniya.md` §3.9, `tasks/WAVE27_REST_REPORT.md` §2.
4. **Оформление:** `results/wave28_e/` (скрипты, числа, кинетика, логи), `tasks/WAVE28_E_REPORT.md`, строка 28-Е в `tasks/REGISTER.md`, обновлены `tools/backend_reference.md`, `docs/DATABASES.md` §8.11, `docs/guide/08-ogranicheniya.md` §3.9.

## Доказательства (строки тестов и числа)

**Пустой расчёт валит тест** (`results/wave28_e/logs/empty_result_fails.txt`; подстановка 97 строк, доля 0, частиц 0, качество «пройдена»):
```
ni: ASSERTION ERROR (ожидаемо): KWN ni, 800 °C, 1 с: пустой расчёт — итоговая объёмная доля 0.0 % при 97 строках кинетики
al: ASSERTION ERROR (ожидаемо): KWN al, 200 °C, 1000 с: пустой расчёт — итоговая объёмная доля 0.0 % при 97 строках кинетики
ИТОГ: пустой расчёт валит обе обязательные ячейки
```

**Числа Ni и Al** (`results/wave28_e/backend_reference_after.json`, `test_kwn_module` после правки):
* **Ni** 800 °C, 1 с: **246 строк**, доля **6,59958 %**, R **1,547259 нм**, плотность частиц **3,568948e24 1/м3**, качество пройдено — требование > 0 включено.
* **Al** 200 °C, 1 с: **97 строк**, доля **0**, R 0, плотность 5,879e-188 1/м3, качество пройдено — **законно пусто**, ненулевой доли не требуем.
* **Al** 200 °C, 1000 с: **968 строк**, доля **1,042863e-14 %**, R **0,848756 нм**, плотность **3,586391e10 1/м3**, качество пройдено — требование > 0 включено.
* **Fe** 700 °C, 1 с: 1123 строки, доля 4,40097 %, R 4,27745 нм, плотность 1,11079e23 1/м3 — тоже требование > 0.

**Почему Al 200 °C / 1 с пуст** (`al_current_beta.json` волны 27, скан 25…500 °C и прогоны 28-Е):
* G*/kT = **47,4526**, R* = **0,702383 нм**, G* = 3,09976e-19 Дж; ΔG_v = 4,27117e8 Дж/м3 > 0;
* D(Cu) = 9,7795e-20, D(Mg) = 2,4572e-19, D(Al) = 1,6531e-18 м2/с — не нулевые, без провала в ~870 раз, как у Ni до `6ee93bf`; 214 строк MQ/MF FCC_A1;
* beta = **1,71470 1/с**, Z = 0,0256710, theta = 2,0, **tau = 1/(theta*beta*Z^2) = 442,483 с**, Jss = N0*Z*beta*exp(-G*/kT) = 1,08535e8 1/(м3·с);
* kawin: J(t) = N0·Z·beta·exp(-G*/kT)·exp(-tau/t). При t = 1 с exp(-442,483) ≈ 1,3e-192 — J ≤ 7,37e-185 1/(м3·с), доля 0.
* При t = 1000 с exp(-0,442483) = 0,6426 — J ≈ 6,97e7 1/(м3·с) (совпало с фактическим `nuc_rate_max = 6,96740e7`), доля 1,042863e-14 %. Это транзиент, а не обрыв.
* Скан T: ниже 200 °C барьер меньше, но tau растёт до 4,47e12 с при 25 °C; выше 200 °C G*/kT растёт (300 °C — 85,93, tau 0,808 с, Jss 2,8e-6 1/(м3·с), доля за 1 с лишь 1,93e-33 %). 200 °C / 1 с — закономерно пустая ячейка.

**Тесты (все exit 0):**
* `test_version_consistency.py` — **176 passed in 2.47s**;
* `test_backend_calculations.py -k "kwn"` — **6 passed in 181.92s** (до правки `test_kwn_module` 3 passed in 110.29s, после — 3 passed in 161.25s);
* `test_kwn_step_cap_22b.py` — **9 passed in 31.10s**;
* `test_precipitation_grid.py` — **32 passed in 256.03s**;
* `test_precipitation_bl35.py` — **11 passed in 46.30s**;
* `test_database_repair.py` — **44 passed in 489.90s**;
* `test_wave15_z.py` — **15 passed in 147.29s**; `test_wave21_x.py` — **6 passed in 46.98s**;
* `test_ui_g.py -k "kwn"` — **10 passed in 654.33s**; `test_wave21_o.py::test_precipitation_excel_ni` — **1 passed in 284.03s**.

## Что проверено / не проверено

**Проверено:** исходный main (3 passed 110.29s); новые обязательные ячейки Ni/Fe/Al 1000 с; подстановка пустого результата валит Ni и Al 1000 с; полный разбор Al 200 °C (D, ΔG, R*, G*, G*/kT, beta, Z, tau, Jss), скан T 25…500 °C, фактические прогоны 200/225/250/265 °C на 1000 с и 265 °C на 1/10/100 с, 280/300 °C на 1 с; выводы `origin/wave22-v` уже в main, ветка не влита; KWN-тесты и `test_version_consistency` зелёные.

**Не проверено:** полная регрессия всех `tools/test_*.py` (запускались только KWN-связанные файлы и `test_version_consistency`); физическая аттестация входов Al-ячейки (gamma = 0,15 Дж/м2, Vm = 10 см3/моль, BULK, N0 = 1e30, THETA_AL2CU — синтетическая регрессионная ячейка, `SYNTHETIC_BACKEND_REGRESSION_NOT_MATERIAL_INPUT`); сверка с JMatPro/внешним эталоном для Al.

## Риски и что осталось

* Доля Al при 1000 с — **1,04e-14 %**: это только начало зарождения, а не макроскопическое выделение; тест ловит именно нулевой «пустой» расчёт, а не физически малую долю. Для макроскопической доли нужны иные входы/существенно большее время — вне рамок «T/время» этой волны.
* Al 200 °C / 1 с намеренно оставлена без требования доли: если параметры модели изменятся и она перестанет быть пустой, тест это не завалит (контроль качества остаётся).
* Ячейка Al 1000 с добавила ~47 с к `test_kwn_module[al]` (весь `-k kwn` — 181.92 с); время wall зависит от машины, физические числа детерминированы.
* Обязательных остатков по BL-28 нет. Байты `databases/`, тексты экрана, версия и установщик не менялись; удалений нет (сгенерированные кэши — в `_to_delete/wave28_e/` с описью sha256).

## Пути к файлам-доказательствам

* `tasks/WAVE28_E_REPORT.md` — полный отчёт волны;
* `results/wave28_e/README.md` — опись, команды, таблица тестов;
* `results/wave28_e/backend_reference_after.json` — числа ni/al/fe после правки;
* `results/wave28_e/logs/test_final_backend_kwn.txt`, `logs/test_version_consistency.txt`, `logs/test_final_ui_g_kwn.txt`, `logs/empty_result_fails.txt`, `logs/kwn_module_after.txt`, `logs/baseline_kwn_module.txt`;
* `results/wave28_e/tables/al_nucleation_vs_T.json` — барьер/tau/Jss по T;
* `results/wave28_e/cells/al_T200_1000s_summary.json` (+ `_kinetics.csv`) и остальные `cells/*_summary.json`;
* `results/wave28_e/scripts/` — `run_kwn_cell.py`, `scan_al_nucleation.py`, `predict_al_time.py`, `check_empty_result_fails.py`;
* `results/wave28_e/verify_wave22v.txt` — сверка `origin/wave22-v`;
* `tools/test_backend_calculations.py` — правка теста; `tools/backend_reference.md` — обновлённая таблица;
* `docs/DATABASES.md` §8.11, `docs/guide/08-ogranicheniya.md` §3.9; `tasks/REGISTER.md` — строка 28-Е.
