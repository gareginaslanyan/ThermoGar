# Волна 28-В — экраны моделей (результаты)

Опись результатов волны 28-В: новая вкладка «Модели» с шестью блоками
расчётных моделей JMatPro 7.

## Файлы

* `examples.json` — числа шести блоков (316L на `jm_fe` 900 °C, 5140 TTT/CCT,
  отпуск, LSW, усталость), получены `scripts/demo_models.py`.
* `test_tab_models.txt` — `tools/test_tab_models.py`, **21 passed**.
* `test_version_consistency.txt` — `tools/test_version_consistency.py`,
  **181 passed** (нагрузка 162 → 164).
* `scripts/demo_models.py` — воспроизведение чисел.

## Команды

```powershell
$py = 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe'
$env:PYTHONHASHSEED = '0'
& $py -B -X utf8 -m pytest tools\test_tab_models.py -v
& $py -B -X utf8 -m pytest tools\test_version_consistency.py -q
& $py -B -X utf8 results\wave28_v\scripts\demo_models.py
```

## Ключевые числа

316L (`jm_fe`, Fe 64.447 / Cr 17.3 / Ni 13.1 / Mo 2.66 / Mn 1.74 / Si 0.73 /
C 0.023, мас.%) при 900 °C — входы равновесия 28-Г: E=127.641 ГПа, G=47.719,
σ_y=90.179 МПа, SFE=75.041 мДж/м².

* Ползучесть (FCC-FE, 100 МПа): ε̇=6.09·10⁻⁷ 1/с, t_r=30.49 ч.
* Кривая течения (ε=0.1, ε̇=3.33·10⁻⁵): DDG=136.84 МПа, DDC=232.02 МПа,
  управляет DDG/deform.
* Отпуск 5140 (0.42 мас.% C, 500 °C, 1 ч, матрица-черновик G/B/E/ν =
  80/170/210/0.3): YS=852.207, TS=1111.417, Hv=354.403, HRc=36.251.
* TTT/CCT 5140: Ms=335.22 °C, Bs=577.36 °C, TFs=750.0 °C, TPs=725.0 °C;
  нос феррита 4.147 с.
* LSW (316L, σ=0.3 заглушка): r(100 ч)=293.12 нм.
* Усталость (σu=1000 МПа, εf′=0.2, E=200 ГПа, b=−0.07, c=−0.75, Δε=0.02):
  N≈49.5 цикла.
