# Волна 30-В — Ti (dTiStrength), γ′/γ″ и полная DDC-кривая

Дата работы: 19.12.2026. Worktree `D:\Pets\ThermoGar-w30v`, ветка
`wave30-ti`, база `main` = `d551b9b0`. В `main` ничего не сливалось;
основной каталог `D:\Pets\ThermoGar` и установленная программа не менялись.

## Коротко

* Модель восстановлена **статически** из `heist.exe` (sha256
  `7e23196bc8ed228c5f897d1cc4a2bdea8f621f860e2f3165e350ce60f4ee9209`,
  1 814 086 байт), `ttpcn.exe` (`10c427c82b085f6a76cfcf3802065e7bf3c377fc3dced94bc3e44e9cb96ae6a7`,
  2 554 659 байт) и `fcreep.exe` (`0392a5214fec6427c52fc766ef58a8e79d9db2c1917239dfdaca0be03717e824`,
  1 396 817 байт) через REA 6.9.0 + Ghidra 12.2 (read-only ephemeral).
  exe не запускались.
* **dTiStrength** (`heist.exe` VA 0x41f0fa): прочность HCP-Ti — формула
  `r=f/e; w2=a²r/(ar+c); w1=c²/(ar+c); σ=(1−w1−w2)(c·d+a·b)+w1·d+w2·b`
  (6 double, без констант); вызвана из `runHighTemp` (call-site 0x416f3f)
  для `Titanium Alloy`.
* **γ′/γ″** — перегрузка `dHTSol` (`ttpcn.exe` VA 0x42bb94, НЕ heist.exe):
  к прочности выделения добавляется γ′/γ″-член `(X−X2)·exp(B·exp(A/T))`;
  γ′ A=−3608.3714/B=−176.0, γ″ A=−3127.2552/B=−30.0; порог 1e8 Па и
  упрощённая ветка (1.15, −601.3952) для слабого выделения.
* **Полная DDC-кривая** — `fcreep.exe` `strain_calc` (VA 0x404b06):
  `ε(t)=ε0+первичная+вторичная+третичная`, истинная `ln(1+ε)`; PS-отношение =
  `Creep-ISRatio` = 3.0 (creep.def).
* Портировано в `app/thermogar_jmatpro_flow.py` (`ti_strength`,
  `high_temperature_precipitate_strength`) и
  `app/thermogar_jmatpro_creep.py` (`creep_strain_at_time`, `creep_curve`,
  `time_to_strain`); в чистый слой экрана «Модели» — `build_ti_strength_report`,
  `build_precipitate_strength_report`, `build_full_creep_curve_report`.
* Тесты: `test_jmatpro_flow.py` + `test_jmatpro_creep.py` +
  `test_tab_models.py` — **83 passed in 20.98s**;
  `test_version_consistency.py` — **181 passed in 0.91s** (нагрузка 164 не
  менялась — файлов не добавлялось).
* Байты `databases/` не менялись; тексты экрана без «да» не менялись (новые
  подписи — черновики); удалений не было — `_to_delete/wave30_v/` не понадобился.

## 1. Источник, разрешение, атрибуция

Основание — разрешение владельца на использование данных JMatPro 7 с
атрибуцией в руководстве пользователя (`JMatPro Reverse`,
`PERENOS_FUNKCIONALA.md` §3; уже применено в 27-Б…27-Д). Новых JSON/конфигов
не добавлялось: константы зашиты в модули и задокументированы (как
`R_DHTSOL`/`EPS0` в 27-Д); атрибуция остаётся в руководстве пользователя.

| Артефакт | Размер | sha256 |
|---|---:|---|
| `heist.exe` | 1 814 086 | `7e23196bc8ed228c5f897d1cc4a2bdea8f621f860e2f3165e350ce60f4ee9209` |
| `ttpcn.exe` | 2 554 659 | `10c427c82b085f6a76cfcf3802065e7bf3c377fc3dced94bc3e44e9cb96ae6a7` |
| `fcreep.exe` | 1 396 817 | `0392a5214fec6427c52fc766ef58a8e79d9db2c1917239dfdaca0be03717e824` |

Прочитаны `tasks/WAVE27_D_REPORT.md`, `tasks/WAVE27_V_REPORT.md`,
`results/wave27_d/evidence/` (свидетельства 27-Д) и существующие модули/тесты.

## 2. Какая модель реализована

### 2.1 dTiStrength — `heist.exe` VA 0x41f0fa (HCP-Ti)

```
dTiStrength(a, b, c, d, e, f):
    r  = f / e
    w2 = a²·r / (a·r + c)
    w1 = c² / (a·r + c)
    σ  = (1 − w1 − w2)·(c·d + a·b) + w1·d + w2·b
```

Без констант и строк; тело 0x41f0fa..0x41f172 (121 байт, 46 инструкций).
Вызывается ровно один раз из `runHighTemp` (0x40d3ae), call-site 0x416f3f:

```
dTiStrength(local_84c[i][0], local_89c[i][0]/local_84c[i][0],
            local_84c[i][1], dVar1/dVar2, local_94c, local_944)
```

для `Titanium Alloy` при числе фаз > 1 и `local_934 == 1`. `local_84c`/`local_89c`
— двумерные массивы прочностей фаз (по температуре/скорости), `local_94c`/`local_944`
— накопленные суммы; полная цепочка их вычисления в runHighTemp не портирована —
это ограничение (§7).

### 2.2 dHTSol-overload 0x42bb94 (ttpcn.exe) — γ′/γ″

Семиаргументный `dHTSol(double T, double X, phase, elements, fractions,
double X2, int flag)`. Нормализация фазы и средние alpha/beta/AE — как в
5-арг dHTSol (27-Д). Дополнительно:

```
если X2 > 1e8 Па (100 МПа):
    precip = X2 − (1 − exp((AE/−8.314)·(1/298.15 − 1/T)))·(alpha·X2 + beta·1e6)
иначе:
    precip = X2 − (1 − exp((1/298.15 − 1/T)·(−601.3952)))·(X2·1.15)
gamma = max(0, (X − X2)·exp(B·exp(A/T)))
  γ′ : A = −3608.3714216983403, B = −176.0
  γ″ : A = −3127.2552321385615, B = −30.0
σ = precip + gamma   (Па; возвращается МПа)
```

Прочность твёрдого раствора в overload вычисляется, но в возврат не входит —
возвращается только вклад выделения. Константы (.rdata ttpcn.exe) — таблица
в `results/wave30_v/evidence/dHTSol_overload_0x42bb94.asm.txt`.

### 2.3 Полная DDC-кривая — `fcreep.exe` `strain_calc` 0x404b06

```
ε_инж(t) = ε0 + первичная + вторичная + третичная
первичная = (ε̇/1e-6)·ln(1 + (PS−1)·(1 − exp(−t·1e-6)))
вторичная = ε̇·t
третичная = 2·(1.1·t/t_r)⁴·(ε̇·t)
ε_ист(t)  = ln(1 + ε_инж)
скорость  = (ε(t1) − ε(t0))/1e-6,  t0=max(0,t−1e-6), t1=t0+1e-6
```

`PS` = `__dPSRatio` = `Creep-ISRatio` (creep.def, значение 3.0); `ε0` = начальная
деформация; `ε̇` — исправленная вторичная скорость 27-В (ACorr/BCorr уже внутри
`creep_rate`). Константы 1e-6 / 1.1 / 4 / 2 — литералы exe.

### Расхождения с 27-Д

1. **dHTSol живёт в ttpcn.exe, а не heist.exe.** В `WAVE27_D_REPORT.md` §2.2
   заголовок и `configs/jmatpro_flow/model_constants.json` помечают dHTSol
   «heist.exe», но по символам и файлам-свидетельствам (`ttpcn_dHTSol_*`) обе
   версии — в ttpcn.exe. В heist.exe адрес 0x42bb94 — другая (мелкая) функция
   инициализации. JSON не правился (избегая пересчёта манифеста 27-Д),
   расхождение задокументировано.
2. dTiStrength (27-Д §7.3 «не восстановлена») — восстановлена здесь.
3. Полная кривая DDC (27-Д §7.4/27-В §7.3 «не реализована») — реализована.

## 3. Числа

Все числа — расчёт ThermoGar по восстановленным формулам, **не выгрузка
JMatPro** (exe не запускались).

* dTiStrength(1,2,3,4,5,6) = **−10.857142857142854**; масштаб e,f не меняет
  результат (r=f/e).
* γ′ (BCC-FE чистое Fe, T=1000 K, X=300 МПа, X2=200 МПа):
  precip=86.41355234710579, gamma=0.8489839098354623, **σ=87.26253625694125 МПа**.
  γ″ (те же входы): **σ=113.25726069012012 МПа**.  X2=50 МПа (упрощённая
  ветка): σ=8.58098817431255 МПа.  T=298.15 → precip=X2 (тождество эталона).
* Полная кривая (rate=1e-8 1/с, t=1e6 с, t_r=1e7 с, PS=3): ε_инж=
  0.018175324754020773 (перв. 0.008172396554020776 + втор. 0.01 +
  трет. 2.9282e-06); время до ε=0.01 — 452829.21339094173 с.

Подробнее — `results/wave30_v/examples.txt`.

## 4. Тесты

Окружение: `D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe` (Python 3.11.9,
pytest 9.1.1), `PYTHONHASHSEED=0`, `-B -X utf8`. Запуск из
`D:\Pets\ThermoGar-w30v`:

```powershell
& $py -B -X utf8 -m pytest tools\test_jmatpro_flow.py tools\test_jmatpro_creep.py tools\test_tab_models.py -q
& $py -B -X utf8 -m pytest tools\test_version_consistency.py -q
```

* **83 passed in 20.98s** (`results/wave30_v/test_models.txt`): прежние 63 +
  новые — dTiStrength (формула, масштаб, ошибки), γ′/γ″ (контрольные числа,
  ветки, кламп, ошибки), полная кривая (контрольные числа, монотонность,
  скорость, обращение времени-до-деформации, ошибки), три блока экрана
  «Модели» с quality/sources.
* **181 passed in 0.91s** (`results/wave30_v/test_version_consistency.txt`) —
  нагрузка 164 не менялась (файлов не добавлялось/не удалялось).

## 5. Соответствие правилам

* `tasks/RULES.md`: в `main` не слито; коммит и пуш — в ветке `wave30-ti`;
  `git log`/`git status` — §8. Ничего не удалялось.
* Байты `databases/` не менялись (`git diff --stat main -- databases/` пуст).
* Тексты экрана, версия, установщик, UI, лицензии не трогались; новые подписи
  в чистом слое «Модели» — черновики (правило «без да»).
* Источники: только разрешённые данные JMatPro 7 и собственные результаты
  27-Б/27-Д; константы — из .rdata exe; «общеизвестных» чисел не подставлялось.
* Тяжёлых расчётов (pycalphad, приложение, exe) не запускалось; тесты лёгкие.

## 6. Что проверено / не проверено

Проверено: формулы портов независимыми записями; монотонность ε(t), обращение
времени, клампы, ошибки входа; quality/sources новых блоков.

Не проверено: живой JMatPro/GUI и эталонные выгрузки Ti/Ni-сплавов; живой UI
(регрессия `test_ui_f`).

## 7. Что осталось / неизвестно

1. **dTiStrength**: цепочка вычисления шести входов (массивы фаз runHighTemp)
   не портирована — в ThermoGar входы ручные.
2. **γ′/γ″**: RT-прочность выделения X2 (`dCalcAPBE`/`MyPPT`, tttconfig) не
   портирована — вход (оценка).
3. **Полная кривая**: физический смысл констант 1e-6/1.1/4/2 не установлен;
   сверки с полной кривой JMatPro нет.
4. Расхождение «dHTSol в heist.exe» из 27-Д (см. §2) не исправлено в JSON —
   только задокументировано (пересчёт манифеста 27-Д вне объёма волны).

## 8. Git (на момент оформления отчёта)

```
$ git log --oneline -5
2d89f6c1 feat(30-V): Ti dTiStrength, gamma'/gamma'' dHTSol overload, full DDC creep curve
d551b9b0 docs(25): вариант Б — волны 30-А…30-Г (ΔG reaus, TTP M(C,N), dTiStrength/γ′γ″/DDC, fcreep) до версии
e6798de1 docs(25): 29-Б влита — jm_* не падает в старых вкладках; все пункты ворот до версии закрыты
d86fbfb8 docs(29-Б): итоговый журнал ветки в отчётах
0eedbe4f docs(29-Б): отчёт руководителю, полный отчёт и раздел Git

$ git log --oneline main..HEAD
2d89f6c1 feat(30-V): Ti dTiStrength, gamma'/gamma'' dHTSol overload, full DDC creep curve

$ git status --short
 M tasks/REGISTER.md
?? tasks/WAVE30_V_OTCHET_RUKOVODITELU.md
?? tasks/WAVE30_V_REPORT.md
```

Эти позиции входят в последний docs-коммит ветки `wave30-ti`; после него
`git status --short` пуст. Хеш последнего коммита — в ответе исполнителя и в
`git log` ветки. Ветка запушена после финального коммита.

## 9. Где смотреть

* `results/wave30_v/README.md` — опись и команды;
* `results/wave30_v/evidence/` — псевдокод/ассемблер и константы;
* `results/wave30_v/examples.txt` — контрольные числа;
* `results/wave30_v/test_models.txt`, `test_version_consistency.txt` — логи;
* `app/thermogar_jmatpro_flow.py` (`ti_strength`,
  `high_temperature_precipitate_strength`),
  `app/thermogar_jmatpro_creep.py` (`creep_strain_at_time`, `creep_curve`,
  `time_to_strain`), `app/thermogar_jmatpro_models_report.py` — код.
