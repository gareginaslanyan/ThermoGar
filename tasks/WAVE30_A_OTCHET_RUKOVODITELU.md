# Волна 30-А — отчёт руководителю проекта

Дата: 19.12.2026.  Ветка `wave30-dg` (worktree `D:\Pets\ThermoGar-w30a`),
база `main` = `d551b9b0`, в `main` не слито.  Коммит кода, конфига,
тестов и результатов — **`f649fd722f3c50162fed3d021a4be03566157f32`**
(`f649fd72`); отчёт и строка реестра — последний docs-коммит ветки
(его хеш — в `git log` ветки и в ответе исполнителя).

## Вердикт одной строкой

**Готово:** определение `_dGPA`/`_dGFAA` восстановлено статически из
`createIN` reaus.exe (четыре GM равновесных наборов фаз, формулы, доли
MP при Ae1, сетка 1373.15…873.15 K шаг −2 K); числа считает
pycalphad-замена на Fe.tdb с честным `quality="оценка"`; кинетика
PTOA/FATOA и экран «Модели → Реаустенитизация» показывают f_A(T,t) на
CHT/TTA/ISO, а не только Aeq(T); 5140 проверен, тесты зелёные.

## Что сделано

* **Статика createIN 0x426f9e** (exe не запускался; REA 6.9.0 + Ghidra
  12.2, сверка capstone 5.0.7; [Н] — инструкции/строки PE):

  ```
  ΔG_PA(T)  = max(0, GM_eq(FERRITE+CEMENTITE) − GM(AUSTENITE))
  ΔG_FAA(T) = (f_P·GM(AUSTENITE) + f_F·GM(FERRITE)
               − GM_eq(FERRITE+AUSTENITE)) / (1 − f_P)
  ```

  `GM` — молярная энергия Гиббса равновесного набора фаз (Дж/моль):
  `summary.out`, строки `GM  = %-13.5f`, читает `findFunctionCurve`
  (0x4154be).  Четыре `getSummaryOut` (0x423262):
  `0x42a461 {AUSTENITE}` → GM_A; `0x42a94a {FERRITE,CEMENTITE}` → GM_FC;
  `0x42affc {FERRITE}` → GM_F; `0x42b4db {FERRITE,AUSTENITE}` → GM_FA;
  `findFunctionCurve` 0x42a607/0x42aaf0/0x42b1a2/0x42b681.
  `_dGPA` — цикл asm `0x42ab7e..0x42ac54` (разность GM_FC−GM_A, clamp 0);
  `_dGFAA` — цикл `0x42b7a0..0x42b88b` (взвешенная сумма GM_A/GM_F,
  минус GM_FA, деление на 1−f_P).
  `f_P`/`f_F` — **не цементит ниже Ae1**, а нормированные мольные доли
  `MP[AUSTENITE]`/`MP[FERRITE]` при `T=_TPs` (getOnePhaseInfo 0x41641e,
  вызовы 0x4292da/0x4294c6; нормировка 0x4295d2..0x429922).
  Сетка: 1373.15→873.15 K, шаг −2.0 K, 251 точка (константы
  0x4c11e0/0x4c11e8/0x4c11f0; `_dGTemp` из `[START]`-T summary).
  Крайние ветви `_bNoCm`/`_bNoF` (обнуление ΔG и quirk сетки) описаны.
* **Код** `app/thermogar_jmatpro_inputs.py`: `reaustenitisation_driving_forces`
  (pycalphad `equilibrium(...).GM` на `databases/jmatpro/Fe.tdb`,
  `pdens=150`), `reaustenitisation_ae1_fractions`,
  `reaustenitisation_kinetic_inputs` (собирает `ReaustenitisationInputs`
  с обоими рядами ΔG, Ae1/TMs/Aeq, f_P/f_F, скоростями, Tst/ISO).
  `configs/jmatpro_reaus/createin_driving.json` — машинное описание
  определения (адреса, hex-константы, фазы, формулы, quality-политика,
  атрибуция JMatPro 7).
* **Кинетика/экран:** `build_reaus_report(..., driving_meta=...)` —
  `kinetic["curves"]` (CHT по каждой скорости), `kinetic["tta_curves"]`
  (TTA по каждой), `kinetic["isothermal"]`, `driving_forces` (GM/ΔG/
  метод), `quality["dG"]` из meta; `app/thermogar_tab_models.py` —
  поля скоростей/конечной T/выдержки, кнопка «Рассчитать кинетику
  реаустенитизации (CHT)», таблицы ΔG(T), TTA, CHT f_A(T), ISO f_A(t),
  Aeq(T), метрики и quality/sources.  Новые подписи блока — черновики.
  `thermogar_jmatpro_reaus.py`: публичный `tta_from_curve` (модель 27-З
  не менялась).
* **Тесты** — новый `tools/test_jmatpro_reaus_driving.py` (9), обновлён
  `tools/test_tab_models.py` (21→22), `tools/test_version_consistency.py`
  (нагрузка 164→165: +`configs/jmatpro_reaus/createin_driving.json`;
  passed 181→182).

## Доказательства

Логи — `results/wave30_a/test_*.txt` (из `D:\Pets\ThermoGar-w30a`,
`PYTHONHASHSEED=0`, `python -B -X utf8 -m pytest ... -q`):

```
tools/test_jmatpro_reaus_driving.py   9 passed in 86.42s
tools/test_jmatpro_reaus.py           23 passed in 1.24s
tools/test_jmatpro_inputs.py          15 passed in 80.87s
tools/test_tab_models.py              22 passed in 18.87s
tools/test_version_consistency.py     182 passed in 1.41s
```

**5140** (Fe-0.42C-0.68Mn-0.16Si-0.93Cr, Fe 97.81, Grain 8 = 22.45 мкм;
Fe.tdb, pdens=150; `results/wave30_a/examples.json`):

* Ae1 = 1000.0 K (726.85 °C), TMs = 1050.0 K (776.85 °C);
  f_P = 0.092405358, f_F = 0.907594642 (MP при Ae1); Aeq(1000/1025/1050)
  = 0.086332 / 0.832217 / 1.0.
* ΔG, Дж/моль (сетка 25 K): T=900/1000/1050/1100/1173.15/1273.15/1373.15 →
  ΔG_PA = 0 / 0 / 125.253 / 247.294 / 376.230 / 480.187 / 506.875;
  ΔG_FAA = 264.052 / 437.844 / 514.027 / 560.427 / 587.578 / 574.525 / 524.221.
  ΔG_PA max 507.837 при 1348.15 K; ΔG_FAA max 588.815 при 1198.15 K;
  max(0,·) даёт 0 при 900/1000 K (GM_FC < GM_A).
* TTA (CHT до 900 °C), скорости 1/10/100 К/с: старт 1009.15 / 1028.15 /
  1050.15 K; конец 1049.15 / 1049.15 / 1050.15 K; гомогенизация
  1116.15 K только при 1 К/с.
* CHT f_A: 1 К/с: 1010.15 K → 0.389161, 1025.15 → 0.833223,
  1040.15 → 0.933893, 1050.15 → 1.0; 10 К/с: 1025.15 → 0.0043832,
  1040.15 → 0.933893; 100 К/с: 1025.15 → 4.49046e-6, 1040.15 →
  0.000141043; при T≥TMs exe принудительно f_A=1.  Все значения
  конечны, 0≤f_A≤1, f_A не убывает (mono_all=True,
  mono_intercritical=True в examples.json на всех скоростях).
* ISO 1025.15 K после 10 К/с: t=72.7 с f_A=0.004383 → 73.7 с 0.584570 →
  77.7 с 0.833223 → 672.7 с 0.833223 (=Aeq); монотонно, NaN нет.
* Полные GM/ΔG/числа — `results/wave30_a/{README.md, reverse_createin.md,
  examples.json, demo_run.log}`; asm-выдержки —
  `results/wave30_a/evidence/createin_relevant.asm`; hashes.sha256.

## Что проверено / не проверено

**Проверено:** статика createIN по PE (адреса/строки/константы/формулы/
сетка; независимая дизассемблерная сверка), pycalphad 5140 (ΔG/GM,
f_P/f_F, CHT/TTA/ISO, монотонность/без NaN), все пять тестовых файлов,
`test_version_consistency`, демо-пример.  Байты `databases/` не менялись;
ничего не удалялось (лишнее — `_to_delete/wave30_a/` с
`inventar_sha256.txt`); в `main` не слито.

**Не проверено:** сверка с лицензионным JMatPro (exe не запускался — `hp`);
другие стали/составы и TDB-семейства; чувствительность к `pdens`/шагу
сеток; живой рендер вкладки Streamlit (`test_ui_f` не запускался, правило
памяти ≥6 ГиБ); полный createIN (`findPhaseBoundary`/Aeq остаются
эвристиками 28-Г).

## Риски и что осталось

* Числа — **не JMatPro**: определение величин [Н] из createIN, но GM
  считает pycalphad на `Fe.tdb`; закрытая термобиблиотека `psolver` не
  воспроизведена → `quality="оценка"`.  Точная сверка/легальная выгрузка
  `_dGPA/_dGFAA` из createIN переведёт числа в «данные» без смены формул.
* pycalphad-сетка ΔG 21 точка шаг 25 K (родная 251 точка шаг 2 K);
  Ae1/TMs/Aeq — шаг 25 K, эвристики 28-Г; TMs может быть завышен на ≤25 K.
  f_P/f_F — MP по createIN, отличаются от цементита ниже Ae1 (28-Г).
* ΔG_PA/ΔG_FAA не строго монотонны у верхней границы (разность GM);
  T≥TMs — принудительный f_A=1 как в exe; резкий рост f_A при 10/100 К/с
  перед TMs — гейт FATOA f_P≥0.1 и потолок Aeq.
* Живой UI не снят; новые подписи блока — черновики на согласование.
* Осталось: проверка других сталей/TDB, уточнение границ Ae1/TMs
  (bisection/мелкий шаг), живой снимок вкладки, возможная сверка с JMatPro.

## Пути к файлам

* `results/wave30_a/README.md`, `reverse_createin.md`, `examples.json`,
  `demo_run.log`, `scripts/demo_reaus_driving.py`,
  `evidence/createin_relevant.asm`, `test_*.txt`, `hashes.sha256`;
* `configs/jmatpro_reaus/createin_driving.json`;
* `app/thermogar_jmatpro_inputs.py`, `app/thermogar_jmatpro_models_report.py`,
  `app/thermogar_tab_models.py`, `app/thermogar_jmatpro_reaus.py`;
* `tools/test_jmatpro_reaus_driving.py`, `tools/test_tab_models.py`,
  `tools/test_version_consistency.py`;
* `tasks/WAVE30_A_REPORT.md` (полный), `tasks/WAVE30_A_OTCHET_RUKOVODITELU.md`
  (этот), `tasks/REGISTER.md` (строка 30-А);
* `_to_delete/wave30_a/probe_5140_eq.log` + `inventar_sha256.txt`.
