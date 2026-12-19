# Отчёт руководителю — волна 30-В (Ti, γ′/γ″, полная DDC-кривая)

## Вердикт (одной строкой)

Ti-прочность (dTiStrength), γ′/γ″-ветки dHTSol-overload и полная DDC-кривая
(fcreep strain_calc) восстановлены статически побайтово и портированы; тесты
зелёные; что не портировано (цепочка входов dTiStrength и RT-прочность
выделения γ′/γ″) названо честно.

## Ветка и хеш коммита

Ветка `wave30-ti` (worktree `D:\Pets\ThermoGar-w30v`, база `main` = `d551b9b0`).
Код/тесты/результаты: `2d89f6c1`; итоговый docs-коммит (отчёт + строка реестра) —
последний в `git log` ветки (хеш — в `git log` и в ответе исполнителя).
В `main` ничего не сливалось.

## Что сделано

1. **dTiStrength** (heist.exe, VA 0x41f0fa) — прочность HCP-Ti:
   `r=f/e; w2=a²r/(ar+c); w1=c²/(ar+c); σ=(1−w1−w2)(c·d+a·b)+w1·d+w2·b`
   (6 double, без констант).  Портирована как `thermogar_jmatpro_flow.ti_strength`.
2. **γ′/γ″** — перегрузка `dHTSol` (ttpcn.exe, VA 0x42bb94; НЕ heist.exe — см.
   ниже): ветки γ′ (A=−3608.3714, B=−176.0) и γ″ (A=−3127.2552, B=−30.0),
   порог прочности выделения 1e8 Па, упрощённая ветка 1.15 / −601.3952.
   Портирована как `high_temperature_precipitate_strength`.
3. **Полная DDC-кривая** — `fcreep.exe` `strain_calc` (0x404b06): первичная +
   вторичная + третичная, PS-отношение = Creep-ISRatio = 3.0.  Портирована как
   `creep_strain_at_time` / `creep_curve` / `time_to_strain`.
4. **Экран «Модели»** — в чистый слой `thermogar_jmatpro_models_report`
   добавлены `build_ti_strength_report`, `build_precipitate_strength_report`,
   `build_full_creep_curve_report` (quality/sources честно; подписи — черновики).

## Доказательства

* **Тесты** (из `results/wave30_v/test_models.txt`):
  `tools/test_jmatpro_flow.py tools/test_jmatpro_creep.py tools/test_tab_models.py` —
  **83 passed in 20.98s** (было 63: +10 flow/creep, +4 tab_models, +6 creep-кривая).
  `tools/test_version_consistency.py` — **181 passed in 0.91s** (нагрузка 164 не менялась:
  файлов не добавлялось).
* **Числа Ti и γ′/γ″** (расчёт ThermoGar, НЕ выгрузка JMatPro):
  dTiStrength(1,2,3,4,5,6) = **−10.857142857142854**;
  γ′ (BCC-FE чистое Fe, T=1000 K, X=300/X2=200 МПа) = **87.26253625694125 МПа**
  (precip 86.41355 + gamma 0.84898); γ″ = **113.25726069012012 МПа**;
  полная кривая rate=1e-8 1/с, t=1e6 с, t_r=1e7 с, PS=3 → ε_инж=**0.018175324754020773**.
* **Адреса**: dTiStrength 0x41f0fa (call-site 0x416f3f в runHighTemp);
  dHTSol-overload 0x42bb94 (константы .rdata 0x50d170–0x50d1e8);
  strain_calc 0x404b06 (вызовы из `_main` 0x401396).

## Что проверено / не проверено

Проверено: три порта воспроизводят формулы независимыми записями в тестах;
монотонность ε(t), обращение времени-до-деформации, клампы и ошибки входа;
качество/источники каждого нового блока — только «данные»/«оценка».

НЕ проверено: живой JMatPro (exe не запускались — лицензионная проверка, обход
не делался); живой UI (регрессия `test_ui_f` не гонялась); сверка с выгрузками
JMatPro для реальных Ti/Ni-сплавов.

## Риски и что осталось

1. **dTiStrength**: формула побайтово верна, но физический смысл шести скаляров
   a…f восстановлен только до уровня вызова runHighTemp (элементы массивов
   прочностей фаз и отношения); цепочка их вычисления не портирована.
2. **γ′/γ″**: эталонная RT-прочность выделения X2 в JMatPro даётся расчётом
   выделений (dCalcAPBE/MyPPT, tttconfig) — не портирован; в ThermoGar это вход
   (оценка).
3. **Полная кривая**: PS-отношение взято = Creep-ISRatio = 3.0 (creep.def);
   константы 1.1/4/2 и 1e-6 — литералы exe, физический смысл не установлен.
4. **Расхождение с 27-Д**: в `WAVE27_D_REPORT.md` §2.2 и в
   `configs/jmatpro_flow/model_constants.json` dHTSol помечен «heist.exe», но по
   символам и файлам-свидетельствам обе версии dHTSol живут в **ttpcn.exe**
   (в heist.exe 0x42bb94 — другая функция). JSON не правился (избегая пересчёта
   манифеста), расхождение задокументировано.

## Пути к файлам

* `app/thermogar_jmatpro_flow.py`, `app/thermogar_jmatpro_creep.py`,
  `app/thermogar_jmatpro_models_report.py` — код.
* `tools/test_jmatpro_flow.py`, `tools/test_jmatpro_creep.py`,
  `tools/test_tab_models.py` — тесты.
* `results/wave30_v/` (README, evidence/, examples.txt, логи, hashes.sha256).
* `tasks/WAVE30_V_REPORT.md` — полный отчёт; `tasks/REGISTER.md` — строка 30-В.
