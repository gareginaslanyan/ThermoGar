# Результаты волны 27-З — реаустенитизация JMatPro 7 (`reaus.exe`)

17.12.2026.  Ветка `wave27-reaus` от `main` = `68b5a6b`; работа в
`D:\Pets\ThermoGar-w27z`; `main` не сливался, основной каталог не менялся.

## Что здесь лежит

| Файл | Содержимое |
|---|---|
| `reverse_reaus.md` | Полный разбор: аргументы `dGrowthCalc`, модель KJMA/Avrami, алгоритм `reAust`, константы/адреса, равновесные входы, ловушки, неизвестное |
| `evidence/ghidra/` | Псевдокод Ghidra 12.2 для `reAust`, `dGrowthCalc`, `GetNG`, `GetX`, `dLinInter`, `_main`, `readGUI`, `createIN` + asm `reAust` + README |
| `examples.json` / `examples.txt` | Числа модели на синтетическом тестовом входе (CHT, TTA, ISO, фундаментальные формулы) |
| `scripts/demo_reaus.py` | Воспроизводимый расчёт примеров |
| `test_jmatpro_reaus.txt`, `test_version_consistency.txt` | Полные логи pytest |
| `hashes.sha256` | sha256 файлов этой папки и кода/конфигов/тестов (без самого `hashes.sha256`) |

## Быстрая сводка

* **Модель:** двухстадийная KJMA/Avrami в эффективной координате x:
  `GetX(NG,x,p)=1−exp(−NG·x^p)`, `GetNG=Nv·g^p·L0^(3−p)`, `p=3` во всех
  наборах reaconfig (поэтому `L0=2.5e-9` численно сокращается).
  `g=dGrowthCalc(k, D(T), ΔG_eff, T) = k·D·ΔG/(8.3144·T)`;
  `D(T)=1.5e-5·exp(−136000/(8.3144·T))` м²/с.
* **Аргументы dGrowthCalc:** (1) `k` из `reaconfig.def` (PTOA 3e7; FATOA 1e7 N
  / 2e7 Q); (2) `D(T)` — коэффициент диффузии углерода; (3) `ΔG` — движущая
  сила по таблице `_dGPA(T)` (PTOA) или `fac·_dGFAA(T)` (FATOA; `fac=1−f_A`,
  но 0.99 при f_A≥0.01); (4) `T` K.  R=8.3144 (0x4c1878), D0/Q — литералы
  0x4c17d0/0x4c17d8.
* **Две стадии:** PTOA (перлит→аустенит) с порогом завершения f_P≥0.999;
  FATOA (феррит+аустенит→аустенит) включается при f_P≥0.1 (0.0 если
  `_bNoCm`), ограничен сверху равновесной долей `Aeq(T)`.
* **Данные:** `configs/jmatpro_reaus/reaconfig.json` — 16 параметров
  `reaconfig.def` дословно (2 набора N/Q × 2 модели PTOA/FATOA × p,Nv,k,L0);
  `reaus_model.json` — 22 double-литерала, 38 глобалов, 10 функций с VA;
  `_manifest.json` — атрибуция JMatPro 7 и sha256.  Генератор —
  `tools/jmatpro_reaus_export.py` (перечитывает PE и .def, сверяет sha256).
* **Код:** `app/thermogar_jmatpro_reaus.py` — формулы + полный перенос CHT/ISO
  (режимы TTA и кривых), hom/grain второго прохода, опциональный pycalphad
  помощник.  Тесты: `tools/test_jmatpro_reaus.py`.
* **Равновесие:** TDB/thermo-входы в exe считает `createIN`, а не `reAust`;
  модуль принимает их явно (`ReaustenitisationInputs`).  В примерах —
  синтетический тестовый набор, не выгрузка JMatPro.

## Ключевые числа (синтетический вход examples.json)

Ae1=1000 K, полный аустенит=1100 K; исходно 25% перлита + 75% феррита;
ΔG_PA(T) 30→300 Дж/моль, ΔG_FAA(T) 10→100, Aeq(T): 0→0.4→1; скорости
1, 10, 100 K/s; Tst=1150 K; выдержка 3600 с при 1060 K (последняя скорость
100 K/s).

* `D(1000 K)=1.1810422172944213e-12` м²/с; `D(1200)=1.8039994255798224e-11`.
* `dGrowthCalc(3e7, D(1000), 1000, 1000)=4.2614339602175315e-06`.
* `GetX(NG=1,x=1,p=3)=1−e⁻¹=0.6321205588285577`.
* CHT 100 K/s: T=1040.15 K → f_A=0.0024918206223 (перлит 0.2475081794,
  феррит 0.75); T=1080.15 K → f_A=0.1683588277 (перлит 0.0818342704,
  феррит 0.7498069019).  CHT 1 K/s: T=1100.15 K → f_A=1, grain=7.3101682;
  T=1140.15 K → homogenised=True, grain=11.4838547.
* TTA: 1 K/s → start=1002.15 K, end=1100.15 K, homog=1140.15 K;
  10 K/s → 1014.15 / 1100.15 / None; 100 K/s → 1051.15 / 1100.15 / None.
* ISO при 1060 K после нагрева 100 K/s до 1060 K: старт f_A=0.0288277475,
  перлит 0.2211723053, феррит 0.7499999472; через 1 с выдержки (t=8.61 с)
  f_A=0.2577768050, перлит 0, феррит 0.7422231950; к 10 с — f_A=0.52
  (Aeq(1060)), феррит 0.48.
* При фиксированном времени выдержки T↑ (1020→1080 K) f_A растёт
  0.16→0.24→0.32→0.40→0.52→0.64→0.76.

## Команды

```powershell
$env:PYTHONHASHSEED='0'
& D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe -B -X utf8 tools\jmatpro_reaus_export.py
& D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe -B -X utf8 results\wave27_z\scripts\demo_reaus.py
& D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe -B -X utf8 -m pytest tools\test_jmatpro_reaus.py -q
& D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe -B -X utf8 -m pytest tools\test_version_consistency.py -q
```

Логи прогонов — `test_jmatpro_reaus.txt`, `test_version_consistency.txt`
(см. также `tasks/WAVE27_Z_REPORT.md`).

## Что осталось неизвестным

См. `reverse_reaus.md` §7.  Коротко: как именно закрытая термодинамическая
библиотека JMatPro (через `createIN`) считает `_dGPA/_dGFAA`; единицы `k` и
выводимого Grain size в коде не подписаны; смысл констант hom/роста зерна —
по коду [Н], физическая интерпретация [В]/[?]; сверки с запущенным
лицензионным JMatPro не было (exe не запускался).
