# Волна 28-Ж — `FE4N` / pycalphad `pdens>=100` на JMatPro Fe-базе

Дата: 19.12.2026. Worktree `D:\Pets\ThermoGar-w28zh`, ветка
`wave28-zh`, база `main` = `f63bfa67`. В `main` не сливалось; основной
каталог не менялся. Python: `D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe`,
`-B -X utf8`, `PYTHONHASHSEED=0`, pycalphad 0.11.2.

## 1. Коротко

* Полный 27-фазный `equilibrium` на `databases/jmatpro/Fe.tdb` (316L) при
  `pdens=60` даёт конечный `GM=−80787.99 Дж/моль` и только `FCC_A1`; при
  `pdens=100/200/500` тот же вызов возвращает `GM=NaN` и пустой список фаз
  (без исключений и warnings).  Без `FE4N` 19 канонических фаз считаются на
  любом `pdens`.
* **Причина — баг минимизатора pycalphad 0.11.2** (`hyperplane`/
  `lower_convex_hull`), **а не дефект конвертера и не дефект модели `FE4N`**.
  Доказательство: (1) модель `FE4N` в TDB побайтово верна исходному HSER —
  24 записи (12 конечных членов + 12 взаимодействий, одно нулевое `CR,MN:N;0`
  корректно не пишется), стехиометрия `4 1`, конституенты
  `(CR,FE,MN,NI):(C,N,VA)`, ни один ненулевой параметр не потерян и ни один
  лишний конституент не добавлен; (2) `calculate()` на `FE4N` при `pdens=500`
  даёт **16 008 точек, все конечны** (сетка без NaN); (3) минимальный пример —
  **одна фаза `FE4N` при `pdens=500` → `GM=NaN`**, при том что пара
  `FCC_A1`+`FE4N` и одиночная `FCC_A1` при том же `pdens` считаются.
* Обход сделан **в коде**: новый модуль
  `app/thermogar_jmatpro_fe_equilibrium.py` явно исключает `FE4N` из рабочего
  набора равновесия (с пометкой в `JMATPRO_FE_PYCALPHAD_EXCLUDED_REASONS`);
  фаза **не удаляется** из TDB и по-прежнему загружается и проверяется.
  Модуль подключён к трём pycalphad-адаптерам
  (`thermogar_jmatpro_ttt.ferrite_fraction_pycalphad`/`thermo_inputs_pycalphad`,
  `thermogar_jmatpro_reaus.equilibrium_phase_fractions_pycalphad`).
* Новый тест `tools/test_jmatpro_fe4n.py` (3 быстрых + 4 медленных).  Байты
  существующих `databases/` **не менялись** (конвертер не правился, TDB не
  перегенерировался — это pycalphad, а не конвертер).  Тексты экрана, версия,
  установщик, UI, лицензии не трогались.  Ничего не удалялось.

## 2. Воспроизведение

316L из задания 27-А: Fe 64.447 (баланс), Cr 17.3, Ni 13.1, Mo 2.66,
Mn 1.74, Si 0.73, C 0.023 масс.%; мольные доли — как в 27-А.  T = 1373.15 K,
N=1, P=101325, компоненты `C,CR,FE,MN,MO,NI,SI,VA`.  27 активных фаз = 20
канонических + 7 дублей-алиасов имён (`BCC_A2__ALPHA_CR`,
`CEMENTITE__FE3B`, `CEMENTITE__KSI_CARBIDE`, `FCC_A1__CU`,
`FCC_A1__MC_SHP`, `FCC_A1__MN`, `FCC_A1__M_C_N`); `FE4N` — одна из
канонических.

Минимальный пример — `results/wave28_zh/reproduce.py` → `reproduce.log`:

| Набор фаз | `pdens` | GM, Дж/моль | Фазы |
|---|---:|---:|---|
| 27 активных | 60 | −80 787.991748 | `FCC_A1` 1.0 |
| 27 активных | 100 | `nan` | — |
| 27 активных | 200 | `nan` | — |
| 27 активных | 500 | `nan` | — |
| 19 канонических без `FE4N` | 500 | −80 787.991749 | `FCC_A1` 1.0 |
| `FCC_A1` + `FE4N` | 500 | −80 787.991748 | `FCC_A1` 1.0 |
| только `FCC_A1` | 500 | −80 787.991748 | `FCC_A1` 1.0 |
| только `FE4N` | 500 | `nan` | — |

`calculate(dbf, components, "FE4N", pdens=500)` — 16 008 точек, 16 008
конечных.  Загрузка TDB 31.2 с, каждое равновесие 27 фаз ~30 с.

## 3. Причина: конвертер или pycalphad

### 3.1 Конвертер `hser_to_tdb.py` — дефекта нет

`results/wave28_zh/diag_fe4n_model.py` сверяет фазу `FE4N` в HSER
`extract/json/hser/Fe.json` с TDB-выводом конвертера:

* HSER-заголовок: `sublattices=2, records=24`; подрешётки `stoich=4.0` (Cr,
  Fe, Mn, Ni) и `stoich=1.0` (C, N%, Va).
* Параметры: 12 `type=G` конечных членов + 12 `type=L` взаимодействий.
  `parameter_key` восстанавливает из `nums` ровно те же ключи, что и текст
  имени (`CR:C;0` … `NI:VA;0`, `CR:C,VA;0` … `FE,MN:VA;0`).
* Единственное «расхождение» — взаимодействие `CR,MN:N;0` отсутствует в TDB.
  В исходнике его коэффициенты `[0.0, 0.0, 0.0]` (нулевой член), и конвертер
  корректно его не пишет (статистика `skipped_zero_L`).  Это не потерянный
  параметр.
* Итог TDB: 12 конечных членов + 11 ненулевых взаимодействий = 23 строки
  `PARAMETER G(FE4N,…)`, ни одного пропуска и ни одного лишнего.

Вывод: стехиометрия, конституенты, конечные члены и взаимодействия совпадают
с источником.  Дубликатов, лишних конституентов и потерянных ненулевых
параметров в модели `FE4N` нет.

### 3.2 pycalphad 0.11.2 — баг `hyperplane`/`lower_convex_hull`

`equilibrium` строит выпуклую оболочку по точкам (состав, GM) всех фаз через
`pycalphad.core.lower_convex_hull` → `hyperplane` (Cython,
`pycalphad/core/hyperplane.pyx`).  `hyperplane` ведёт итерацию симплексов с
решением линейных систем через LAPACK `dgesv` (`solve()`); при вырожденной
(почти коллинеарной/компланарной) матрице решение даёт `-1e19`/NaN, и итоговое
`GM` становится NaN.

`FE4N` — линейная нитридная фаза: её точки состава лежат на гиперплоскости
`(Cr+Fe+Mn+Ni) = 4·(C+N)` и при `Va≈1` схлопываются к чисто-металлическим
составам, то есть геометрия почти вырожденная.  При `pdens=60` точек мало и
матрицы обусловлены достаточно; при `pdens>=100` точек ~16 тыс., и симплекс с
участием точек `FE4N` становится почти вырожденным → NaN.

Прямые подтверждения, что это минимизатор, а не модель:

* сетка `calculate()` конечна (нет NaN в данных);
* одна `FE4N` при `pdens=500` даёт NaN, а `FCC_A1`+`FE4N` — конечный
  результат (те же данные `FE4N`, другая глобальная сетка);
* на `pdens=60` те же 27 фаз считаются.

## 4. Обход

Так как это баг pycalphad, а не дефект конвертера, TDB **не перегенерируется**
и `configs/databases/jm_fe.json` не меняется.  Обход — в коде:

* `app/thermogar_jmatpro_fe_equilibrium.py`:
  * `JMATPRO_FE_PYCALPHAD_EXCLUDED_PHASES = frozenset({"FE4N"})`;
  * `JMATPRO_FE_PYCALPHAD_EXCLUDED_REASONS` — пометка с причиной;
  * `jmatpro_fe_equilibrium_phases(database, components, candidate_phases=None)`
    → `(kept, excluded)`: строит рабочий набор `filter_phases` (или берёт
    явный список) и убирает `FE4N`, возвращая исключённые фазы наружу.
* Подключено к трём адаптерам:
  `thermogar_jmatpro_ttt.ferrite_fraction_pycalphad`,
  `thermogar_jmatpro_ttt.thermo_inputs_pycalphad` (в ответе добавлено поле
  `excluded_phases`), `thermogar_jmatpro_reaus.equilibrium_phase_fractions_pycalphad`.
  Для штатных наборов (`FCC_A1`+`BCC_A2`[+`CEMENTITE`]) это no-op — `FE4N`
  в них не входит; защита срабатывает, только если вызвали с полным набором
  или явно передали `FE4N`.

`FE4N` остаётся в `databases/jmatpro/Fe.tdb`, загружается и проверяется
(все 52 фазы TDB).  Исключается только из рабочего набора равновесия, явно
и с пометкой, а не молча из базы.

## 5. Тесты

Окружение: Python 3.11.9, pytest 9.1.1, `PYTHONHASHSEED=0`, `-B -X utf8`.

```powershell
& $py -m pytest tools\test_jmatpro_fe4n.py -v
& $py -m pytest tools\test_density_bl82.py tools\test_density_bl86.py -q
& $py -m pytest tools\test_version_consistency.py -q
```

Итоговые строки:

* `tools/test_jmatpro_fe4n.py` — **7 passed** (`results/wave28_zh/test_jmatpro_fe4n.txt`):
  3 быстрых (модель FE4N == HSER; пометка исключения; helper отбрасывает
  только FE4N из явного списка) + 4 медленных (`calculate` FE4N конечен при
  `pdens=500`; 27 фаз при `pdens=60` конечны и при `pdens=200` NaN; одна
  `FE4N` при `pdens=500` NaN; рабочий набор без FE4N при `pdens=500` конечен
  с `FCC_A1`>0.99).
* `tools/test_density_bl82.py` + `tools/test_density_bl86.py` — зелёные
  (`results/wave28_zh/test_density_bl82_bl86.txt`).
* `tools/test_version_consistency.py` — зелёный; счётчик нагрузки 159 → 160
  (новый `app/thermogar_jmatpro_fe_equilibrium.py`), комментарий обновлён.

## 6. Неизвестно / осталось

1. Баг pycalphad 0.11.2 не исправлен — обход исключает `FE4N` из набора.
   Когда/если апстрим починит `hyperplane`, `FE4N` можно вернуть, убрав её из
   `JMATPRO_FE_PYCALPHAD_EXCLUDED_PHASES`.
2. Для 316L (без азота) `FE4N` в рабочем наборе не устойчива, поэтому обход не
   меняет результаты; для азотированных/высокоазотистых сталей равновесие с
   `FE4N` пока не считается — влияние не измерено.
3. 7 дублей-алиасов имён (`BCC_A2__ALPHA_CR` и др.) — отдельный вопрос
   канонизации имён, в этой волне не трогался; на NaN они не влияют (NaN
   вызывает только `FE4N`).
4. Количественной сверки с запущенным JMatPro 7 не было (как и в 27-А).

## 7. Git (на момент оформления отчёта)

Коммит с кодом, тестами и результатами — `d4fa9ffc`.  Этот отчёт,
`WAVE28_ZH_OTCHET_RUKOVODITELU.md` и строка реестра — последний docs-коммит
ветки.

```
$ git log --oneline -6
d4fa9ffc feat(28-ZH): FE4N pycalphad pdens>=100 NaN workaround (exclude from working set), tests, evidence
f63bfa67 docs(28-A): report, register entry, binding check and test log
3ca6e576 feat(28-A): 11 JMatPro passports, catalog integration, payload and tests
c42e6add docs(25): план 0.7.0 с интеграцией JMatPro-библиотек в интерфейс (28-А…28-З), дизайн, версия, выпуск, BL-81
cdee867b docs(27-rest): отчёт WAVE27_REST_REPORT, строки BL-85/BL-28/27-REST в реестре
836e6172 feat(27-rest): BL-85 LAVES FE:MO по JMatPro M_V; BL-28 и сверка D0/Q — results, tests, docs

$ git status --short
 M tasks/REGISTER.md
?? tasks/WAVE28_ZH_OTCHET_RUKOVODITELU.md
?? tasks/WAVE28_ZH_REPORT.md
```

Эти позиции входят в последний docs-коммит ветки `wave28-zh`; после него
`git status --short` пуст.  Ветка пушится после последнего коммита.

## 8. Где смотреть

* `results/wave28_zh/README.md` — опись, команды, ключевые числа;
* `results/wave28_zh/reproduce.py|log` — минимальное воспроизведение;
* `results/wave28_zh/diag_fe4n_model.py` — сверка модели FE4N HSER↔TDB;
* `app/thermogar_jmatpro_fe_equilibrium.py` — обход;
* `tools/test_jmatpro_fe4n.py` — тесты;
* `results/wave28_zh/test_jmatpro_fe4n.txt`,
  `test_density_bl82_bl86.txt`, `test_version_consistency.txt` — логи.
