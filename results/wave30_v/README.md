# Волна 30-В — Ti, γ′/γ″ и полная DDC-кривая

Дата: 19.12.2026.  Worktree `D:\Pets\ThermoGar-w30v`, ветка `wave30-ti`,
база `main` = `d551b9b0`.  В `main` ничего не сливалось.

## Что сделано

* **dTiStrength** (heist.exe 0x41f0fa) — прочность HCP-Ti: восстановлена
  побайтово и портирована как `thermogar_jmatpro_flow.ti_strength`.
* **γ′/γ″** — перегрузка `dHTSol` (ttpcn.exe 0x42bb94): восстановлены ветки
  γ′/γ″ с константами из .rdata, портирована как
  `thermogar_jmatpro_flow.high_temperature_precipitate_strength`.
* **Полная DDC-кривая** — `fcreep.exe` `strain_calc` (0x404b06): первичная +
  вторичная + третичная, портирована как
  `thermogar_jmatpro_creep.creep_strain_at_time` / `creep_curve` / `time_to_strain`.
* **Экран «Модели»** — в чистый слой добавлены `build_ti_strength_report`,
  `build_precipitate_strength_report`, `build_full_creep_curve_report`
  (подписи — черновики; тексты экрана без «да» не менялись).

## Файлы

* `evidence/dTiStrength_0x41f0fa.pseudo.txt` — псевдокод dTiStrength и сайт вызова.
* `evidence/dHTSol_overload_0x42bb94.asm.txt` — декодированная формула γ′/γ″ и константы.
* `evidence/fcreep_strain_calc_0x404b06.pseudo.txt` — псевдокод полной кривой.
* `examples.txt` — контрольные числа.
* `test_models.txt`, `test_version_consistency.txt` — логи тестов.

## Команды

```powershell
$env:PYTHONHASHSEED = '0'
& 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe' -B -X utf8 -m pytest `
    tools\test_jmatpro_flow.py tools\test_jmatpro_creep.py tools\test_tab_models.py -q
& 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe' -B -X utf8 -m pytest `
    tools\test_version_consistency.py -q
```

## Ограничения (честно)

* exe JMatPro не запускались — сверки с GUI/выгрузками нет; все числа —
  расчёт ThermoGar по статически восстановленным формулам.
* dTiStrength: формула восстановлена побайтово, но физический смысл шести
  скаляров a…f восстановлен до уровня вызова runHighTemp (элементы массивов
  прочностей фаз и их отношения); полная цепочка их вычисления не портирована.
* γ′/γ″: эталонная RT-прочность выделения X2 в JMatPro даётся расчётом
  выделений/tttconfig (dCalcAPBE/MyPPT) — не портирован, в ThermoGar это
  вход (оценка).
* Полная кривая: «Creep-ISRatio» (PS-отношение) = 3.0 из creep.def; роль
  ACorr/BCorr уже учтена во вторичной скорости 27-В (вход curve — уже
  исправленная ε̇).
