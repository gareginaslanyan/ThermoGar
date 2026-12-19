# Волна 28-В — экраны моделей JMatPro 7 (вкладка «Модели»)

Дата: 19.12.2026. Worktree `D:\Pets\ThermoGar-w28v`, ветка `wave28-v`,
база `main` = `80a27b2a`. В `main` не сливалось; основной каталог не менялся.
Python: `D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe`, `-B -X utf8`,
`PYTHONHASHSEED=0`.

## 1. Коротко

* Новая верхняя вкладка **«Модели»** в `app/ThermoGar_app.py` (между
  «Кинетика» и «Проекты и данные») с шестью подвкладками: TTT/CCT,
  Ползучесть, Кривая течения, Отпуск, Реаустенитизация, SFE/укрупнение/
  усталость. Интерфейс без слова «JMatPro» — атрибуция в руководстве
  пользователя (решение владельца 16.12.2026).
* Чистый слой `app/thermogar_jmatpro_models_report.py` (без Streamlit и
  pycalphad на верхнем уровне) готовит числа шести блоков и метки
  `quality` («данные»/«оценка») и `sources`; вкладка `app/thermogar_tab_models.py`
  только формата и показывает их.
* Все входы моделей — через `app/thermogar_jmatpro_inputs.py` (равновесие
  pycalphad по составу и T, слой 28-Г): E/ν/G (27-Б), σ_y (27-Д), σp (27-В),
  SFE/ΔG (27-Е [В]), Aeq(T)/Ae1/TMs (27-З); TFs/TPs/VeqF TTT — адаптер
  `thermo_inputs_pycalphad` (27-Г).
* Ограничения показаны честно: TTT/CCT и реаустенитизация — стали (нужны
  Fe и C); ползучесть — структуры creep.def; усталость b/c — пользовательские;
  ΔG реаустенитизации не восстановлены (createIN) — кинетика только при
  ручных ΔG; σp=0 — нижняя оценка; SFE — оценка [В].
* Тесты `tools/test_tab_models.py` — **21 passed in 18.77s**;
  `tools/test_version_consistency.py` — **181 passed in 0.98s**
  (нагрузка 162 → 164: +2 файла `app/`). Существующие тесты не сломаны
  (186 passed по 28-Б и восьми моделям; `test_jmatpro_inputs` 15 passed).
* Байты `databases/` не менялись; версия/установщик/тексты экрана не
  трогались; ничего не удалялось. Коммит кода и результатов — **`223455ce`**.

## 2. Что сделано и как устроено

### 2.1 Архитектура

Три слоя, как в 28-Б:

* **расчётные модули 27-Б…27-З** — не менялись;
* **`app/thermogar_jmatpro_models_report.py`** (новый, ~560 строк) — функции
  `build_ttt_report`, `build_creep_report`, `build_flow_report`,
  `build_temper_report`, `build_reaus_report`, `sfe_summary`,
  `build_coarsen_report`, `build_fatigue_report`.  Каждая возвращает словарь
  `{available, reason, quality, sources, values, note}` (+ специфичные ключи:
  `ttt_nose`, `cct`, `a_eq`, `kinetic`).  Здесь живёт правило честности: метка
  «данные» только у чисел, прямо транскрибированных из конфигов JMatPro 7 или
  посчитанных равновесием; «оценка» — у эвристик и некалиброванных моделей.
* **`app/thermogar_tab_models.py`** (новый, ~560 строк) — вкладка Streamlit:
  читает состав боковой панели (`build_input` → масс.%), для каждой подвкладки
  считает входы равновесия 28-Г на «Рассчитать» и рендерит метрики + таблицу
  «Качество входов» + раскрывающийся «Источники и ограничения».  Ошибки —
  через `services.render_friendly_error`.

Состав в масс.% берётся из боковой панели тем же путём, что и в приложении:
`build_input(db, available_elements, parse_composition(text), units, balance)`
→ `overall_w` (массовые доли) ×100.  Фазы равновесия — пересечение кандидатов
(FCC_A1, BCC_A2, HCP_A3, GAMMA_PRIME, M23C6, CHI_A12, CEMENTITE) с фазами
базы; `FE4N` намеренно не входит (обход 28-Ж).

### 2.2 Блоки

1. **TTT/CCT** — `thermo_inputs_pycalphad` на `databases/jmatpro/Fe.tdb`
   (TFs/TPs/VeqF), `calculate_ttt`/`calculate_cct`, `martensite_start_C`,
   `bainite_start_K`.  Показывает Ms/Bs/TFs/TPs, носы TTT (0.1 %) и старты
   CCT.  Гейт: сталь (Fe и C в составе).
2. **Ползучесть** — `creep_assessment` для структуры creep.def
   (`resolve_structure` из селектора «Семейство сплава»).  ε̇ и t_r.
3. **Кривая течения** — `flow_stress_ddg` (DDG, σ0.2=σ_y из 27-Д),
   `ddc_stress_from_rate` (DDC, обращение 27-В), `controlling_strength`
   (min).  Что управляет.
4. **Отпуск** — `tempering_point` (C из состава, T/t ручные, матрица:
   E/ν из 27-Б → G=E/(2(1+ν)), B ручной).
5. **Реаустенитизация** — `reaustenitisation_equilibrium_inputs` → Ae1/TMs/
   Aeq(T); кинетика `calculate_reaustenitisation` готова, но без ΔG (не
   восстановлены) не считается — показана Aeq(T).
6. **SFE/LSW/усталость** — SFE из `alloy_sfe` (оценка); LSW
   `coarsening_assessment` (D_eff из `coarse_effective_diffusivity`,
   σ — заглушка 0.3 для сталей); усталость Coffin–Manson с пользовательскими
   b/c.

## 3. Числа (расчёт ThermoGar, не выгрузка JMatPro)

`results/wave28_v/examples.json`, скрипт `scripts/demo_models.py`.

316L (`jm_fe`, Fe 64.447 / Cr 17.3 / Ni 13.1 / Mo 2.66 / Mn 1.74 / Si 0.73 /
C 0.023, мас.%), 900 °C — входы 28-Г:

| Вход | Значение |
|---|---|
| E / G / ν | 127.641 ГПа / 47.719 ГПа / 0.337 |
| σ_y (27-Д dHTSol) | 90.179 МПа |
| SFE [В] | 75.041 мДж/м² |

* Ползучесть FCC-FE, σ=100 МПа: ε̇ = 6.0914·10⁻⁷ 1/с, t_r = 30.488 ч.
* Кривая течения ε=0.1, ε̇=3.33·10⁻⁵: DDG = 136.835 МПа, DDC = 232.016 МПа,
  управляет DDG/deform.
* Отпуск 5140 (0.42 мас.% C, 500 °C, 1 ч, матрица-черновик G/B/E/ν =
  80/170/210/0.3 ГПа): YS=852.207, TS=1111.417, Hv=354.403, HRc=36.251,
  r цементита 69.222 нм — ровно числа 27-Ж.
* TTT/CCT 5140: Ms=335.22 °C, Bs=577.36 °C, TFs=750.0 °C, TPs=725.0 °C,
  нос феррита 4.147 с — воспроизводит 27-Г.
* LSW (σ=0.3 заглушка, D_eff из diffusion.def): r(100 ч)=293.12 нм.
* Усталость (σu=1000 МПа, εf′=0.2, E=200 ГПа, b=−0.07, c=−0.75, Δε=0.02):
  N≈49.5 цикла.

Реаустенитизация 316L честно показывает: Ae1/TMs не найдены (316L аустенитный,
FCC≈1 в окне 700–1200 °C), Aeq(T) падает с 0.990 при 1200 °C до 0.321 при
700 °C (карбиды M23C6/CHI ниже ~850 °C).

## 4. Тесты

Окружение: Python 3.11.9, pytest 9.1.1, `PYTHONHASHSEED=0`, `-B -X utf8`.
Запуск из `D:\Pets\ThermoGar-w28v`:

```powershell
& $py -B -X utf8 -m pytest tools\test_tab_models.py -v
& $py -B -X utf8 -m pytest tools\test_version_consistency.py -q
```

Итоговые строки:

* `tools/test_tab_models.py` — **21 passed in 18.77s**.  Покрытие: TTT 5140
  (Ms/Bs/носы/CCT/качество, несталь→прочерк, нет VeqF→ошибка); ползучесть
  (контрольные числа 27-В, HCP-ZR→прочерк, неизвестная структура→ошибка);
  кривая течения (DDG/DDC/механизм, монотонность по ε); отпуск (контрольные
  числа 27-Ж, нет цементита→ошибка); реаустенитизация (только равновесие,
  кинетика с ΔG — контрольное число 27-З, неполные ΔG→ошибка); SFE (оценка),
  LSW (контрольные числа 27-Е), усталость (N, b/c пользовательские, b≥0→ошибка);
  прочерк (`format_number`), `is_steel_composition`, метки качества
  «данные»/«оценка» во всех блоках, `ALLOY_PRESETS`→структура creep.def.
* `tools/test_version_consistency.py` — **181 passed in 0.98s**
  (`results/wave28_v/test_version_consistency.txt`).  Нагрузка 162 → 164:
  +`app/thermogar_jmatpro_models_report.py`, +`app/thermogar_tab_models.py`;
  счётчик и комментарий обновлены осознанно.
* Существующие: `test_tab_props_jmatpro` + `test_jmatpro_{ttt,creep,flow,
  temper,reaus,sfe,coarsen,fatigue}` — **186 passed in 14.37s**;
  `test_jmatpro_inputs` — **15 passed in 63.50s**.

## 5. Соответствие правилам (`tasks/RULES.md`)

* В `main` не слито; ветка `wave28-v`; коммит кода `223455ce`, docs-коммит
  (отчёты + реестр) — последний, ветка пушится после него.
* Ничего не удалялось; `_to_delete/` не понадобился.
* Байты `databases/` не менялись: `git diff --stat main -- databases/` пуст.
* Версия/установщик/лицензии/существующие тексты экрана не трогались.
  `app/` пополнился двумя новыми модулями, `tools/` — новым тестом; счётчик
  нагрузки изменён осознанно.
* Источники: только разрешённые данные JMatPro 7 (через уже принятые модули
  27-Б…27-З и слой 28-Г); числа без источника не подставлялись — SFE помечена
  оценкой, σp=0, ΔG реаустенитизации не выдуманы.
* Тяжёлых потоков не было: тесты слоя отчётов — без pycalphad; демо-скрипт —
  один прогон равновесия (~1 мин), пик памяти не измерялся как отдельный
  тяжёлый поток.

## 6. Не проверено / осталось

1. **Живой UI не снят.** Вкладка проверена импортом и компиляцией, но
   рендер в браузере не снимался; регрессия `test_ui_f` по RULES — только при
   свободной памяти ≥ 6 ГиБ.
2. **Другие системы JMatPro** (Ni/Al/Ti/Co/…) не прогнаны: входы 28-Г
   проверены только на 316L (`jm_fe`); набор фаз по умолчанию — кандидаты,
   пересечённые с базой, для иных систем требует проверки.
3. **SFE не калибрована** (28-З) — [В]-модель 27-Е с `coefficient=1.0`.
4. **ΔG реаустенитизации** не восстановлены (`createIN` JMatPro) — кинетика
   KJMA/Avrami готова в слое отчёта, но в UI не считается.
5. **Дизайн блока** (кнопки, подписи, ручной выбор фаз) — отдельная задача
   дизайна; подписи — черновики на согласование владельцу.

## 7. Git

Коммит с кодом, тестами и результатами — `223455ce`.  Этот отчёт,
`WAVE28_V_OTCHET_RUKOVODITELU.md` и строка реестра — последний docs-коммит.

```
$ git log --oneline -3
223455ce feat(28-V): JMatPro 7 model screens tab (TTT/CCT, creep, flow, temper, reaus, SFE/LSW/fatigue), tests, results
80a27b2a docs(25): исправлена схема — 28-Д/В/З независимы (parallel), последовательный только хвост
a9362440 docs(25): порядок последовательный — 28-Д→28-В→28-З→дизайн→версия→выпуск→BL-81

$ git status --short
 M tasks/REGISTER.md
?? tasks/WAVE28_V_OTCHET_RUKOVODITELU.md
?? tasks/WAVE28_V_REPORT.md
```

## 8. Где смотреть

* `app/thermogar_jmatpro_models_report.py`, `app/thermogar_tab_models.py`,
  `app/ThermoGar_app.py`;
* `tools/test_tab_models.py`, `tools/test_version_consistency.py`;
* `results/wave28_v/` (`README.md`, `examples.json`, `scripts/demo_models.py`,
  `test_tab_models.txt`, `test_version_consistency.txt`);
* `tasks/WAVE28_V_OTCHET_RUKOVODITELU.md`, `tasks/REGISTER.md` (строка 28-В).
