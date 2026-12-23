# Волна 30-Г — полная кривая ползучести JMatPro 7 (fcreep.exe)

Полная кривая деформация–время ε(t) с первичной, вторичной и третичной
стадиями, восстановленная статически из `fcreep.exe` (REA 6.9.0 + Ghidra 12.2;
exe не запускался) и подключённая к экрану «Модели → Ползучесть».

## Файлы

* `reverse_fcreep_exe.md` — восстановленная модель, адреса, hex-константы,
  роль `Creep-ISRatio`, ACorr/BCorr, HCP-ZR/BCC-ZR, многоматричность;
* `evidence/strain_calc_0x404b06.pseudo.txt`, `.asm.txt` — тексты декомпиляции
  ключевой функции `strain_calc` (0x404b06);
* `examples.txt`, `examples.json` — контрольные числа;
* `scripts/demo_fcreep.py` — их расчёт;
* `test_jmatpro_creep.txt`, `test_tab_models.txt`,
  `test_version_consistency.txt` — логи тестов;
* `hashes.sha256` — sha256 кода, конфигов, тестов, результатов.

## Ключевые числа

Чистый Fe, FCC-FE, T=1000 K, σ=100 МПа (E=150 ГПа, G=60 ГПа, SFE=0.05):

* вторичная скорость α = 2.235359e-10 1/с, t_r = 30908.6 ч;
* начальная деформация ε0 = σ/(1000·E) = 6.6667e-4;
* `Creep-ISRatio` = 3.0 (начальная скорость = 3·α);
* ε(t_r) = 9.8618e-2 (первичная 2.46e-4, вторичная 2.49e-2, третичная 7.28e-2).

## Команды

```powershell
cd D:\Pets\ThermoGar-w30g
$env:PYTHONHASHSEED = '0'
& 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe' -B -X utf8 -m pytest tools/test_jmatpro_creep.py tools/test_tab_models.py -q
& 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe' -B -X utf8 -m pytest tools/test_version_consistency.py -q
```
