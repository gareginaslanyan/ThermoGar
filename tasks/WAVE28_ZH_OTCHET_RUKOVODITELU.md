# WAVE28_ZH — отчёт руководителю

## Вердикт (одной строкой)

`FE4N`/pycalphad: `GM=NaN` и пустой список фаз при `pdens>=100` на
`databases/jmatpro/Fe.tdb` — **баг минимизатора pycalphad 0.11.2, а не дефект
конвертера**; обход сделан явным исключением `FE4N` из рабочего набора в
`app/thermogar_jmatpro_fe_equilibrium.py`, база не тронута, тесты зелёные.

## Ветка и хеш коммита

* Ветка: `wave28-zh` (worktree `D:\Pets\ThermoGar-w28zh`), база `main` = `f63bfa67`.
* Хеш feat-коммита: **`d4fa9ffc`** (код + тесты + результаты).
  Docs-коммит (этот отчёт + реестр) — следующий за ним; полный
  `git log --oneline` ветки — в `tasks/WAVE28_ZH_REPORT.md` §8.

## Что сделано

1. **Воспроизведено** (`results/wave28_zh/reproduce.py`): 27 фаз на
   `Fe.tdb` (316L) при `pdens=60` → `GM=−80787.99`, `FCC_A1` 1.0; при
   `pdens=100/200/500` → `GM=nan`, пусто; 19 фаз без `FE4N` → конечный
   результат на `pdens=500`.
2. **Причина найдена и доказана**: pycalphad 0.11.2
   (`hyperplane`/`lower_convex_hull`), а не конвертер.  Модель `FE4N` в TDB
   верна HSER (24 записи, стехиометрия `4 1`, конституенты
   `(CR,FE,MN,NI):(C,N,VA)`, нулевой `CR,MN:N;0` корректно не пишется);
   `calculate()` на `FE4N` при `pdens=500` — 16 008 точек, все конечны;
   **одна `FE4N` при `pdens=500` → `GM=nan`**, а `FCC_A1`+`FE4N` — конечны.
3. **Обход в коде** (pycalphad-путь, база не тронута):
   `app/thermogar_jmatpro_fe_equilibrium.py` — явное исключение `FE4N` из
   рабочего набора с пометкой; подключён к трём pycalphad-адаптерам
   (`ferrite_fraction_pycalphad`, `thermo_inputs_pycalphad`,
   `equilibrium_phase_fractions_pycalphad`).
4. **Тесты**: новый `tools/test_jmatpro_fe4n.py`; плотностные `bl82`/`bl86`;
   `test_version_consistency` (счётчик 159 → 160).
5. **Оформление**: `results/wave28_zh/`, `tasks/WAVE28_ZH_REPORT.md`, строка в
   `tasks/REGISTER.md`.

## Доказательства

* Минимальный пример (одна фаза, `PYTHONHASHSEED=0`, pycalphad 0.11.2):
  `equilibrium(dbf, components, ["FE4N"], pdens=500)` → `GM=nan`, пусто;
  `calculate(dbf, components, "FE4N", pdens=500)` → 16 008 точек, 0 NaN.
* Полный набор: 27 фаз `pdens=60` → `GM=−80787.991748`; `pdens=200` → `nan`.
* Модель FE4N: 12 `G`-членов + 11 ненулевых `L` = 23 строки TDB, совпадает с
  HSER; `CR,MN:N;0` (нулевой) не пишется.
* Тестовые строки (финальные значения в `results/wave28_zh/*.txt`):
  * `tools/test_jmatpro_fe4n.py` — **7 passed** (3 быстрых + 4 `slow`);
  * `tools/test_density_bl82.py` + `tools/test_density_bl86.py` — зелёные;
  * `tools/test_version_consistency.py` — зелёный, нагрузка 160.

## Что проверено / не проверено

Проверено: воспроизведение NaN на `pdens` 100/200/500 и конечный результат на
`pdens=60`; конечность сетки `calculate` всех активных фаз; соответствие модели
`FE4N` HSER-источнику; работоспособность обхода (набор без `FE4N` при
`pdens=500`); зелёность плотностных тестов и стража версии.

Не проверено: равновесие азотированных/высокоазотистых сталей, где `FE4N`
могла бы быть устойчивой (для 316L она не устойчива, обход результат не меняет);
количественная сверка с запущенным JMatPro 7 (как и в 27-А).

## Риски и что осталось

1. Баг pycalphad 0.11.2 не исправлен — `FE4N` исключается из набора.  При
   починке апстрима фазу вернуть (убрать из `JMATPRO_FE_PYCALPHAD_EXCLUDED_PHASES`).
2. Для составов с существенным азотом расчёт идёт без `FE4N` — влияние не измерено.
3. 7 дублей-алиасов имён — отдельный вопрос канонизации, на NaN не влияют.
4. Байты `databases/` не менялись; `configs/databases/jm_fe.json` не трогался
   (перегенерация TDB не нужна — это pycalphad, а не конвертер).

## Пути к файлам-доказательствам

* `results/wave28_zh/reproduce.py`, `reproduce.log` — воспроизведение;
* `results/wave28_zh/diag_fe4n_model.py` — сверка модели FE4N HSER↔TDB;
* `results/wave28_zh/README.md` — опись и числа;
* `app/thermogar_jmatpro_fe_equilibrium.py` — обход;
* `tools/test_jmatpro_fe4n.py` — тесты;
* `results/wave28_zh/test_jmatpro_fe4n.txt`, `test_density_bl82_bl86.txt`,
  `test_version_consistency.txt` — логи;
* `tasks/WAVE28_ZH_REPORT.md` — полный отчёт.
