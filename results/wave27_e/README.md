# results/wave27_e — SFE/APB, LSW-укрупнение, усталость (волна 27-Е)

Дата: 17.12.2026.  Ветка `wave27-sfe`, worktree `D:\Pets\ThermoGar-w27e`,
база `main` = `99d1da2`.  В `main` не сливалось.  Все числа — расчёт
ThermoGar; JMatPro exe/GUI не запускались.

## Что здесь

| Файл | Что |
|---|---|
| `README.md` | эта опись |
| `reverse_wave27e_exe.md` | что именно делает `coarse.exe`/`heist.exe`, адреса, формулы, расхождения, неизвестное |
| `examples.json` / `examples.txt` | контрольные числа и промежуточные величины |
| `thermo_examples.json`, `thermo_examples.log` | G(fcc), G(hcp), G(L1₂) из TDB Ni.tdb через pycalphad 0.11.2 (80.1 с, загрузка БД 77.3 с) |
| `scripts/demo_wave27e.py` | пересчёт `examples.*` из модулей и thermo_examples.json |
| `scripts/thermo_examples.py` | pycalphad-расчёт `thermo_examples.json` (лениво, ~80 с) |
| `evidence/` | псевдокод Ghidra (`heist_dCalcAPBE.c`, `coarse_dCoarsenRateCal.c`, `coarse_main.c`, `coarse_diffCalc0.c`), рендеры уравнений PDF; см. `evidence/README.md` |
| `test_jmatpro_sfe.txt` | `20 passed in 0.56s` |
| `test_jmatpro_coarsen.txt` | `18 passed in 0.62s` |
| `test_jmatpro_fatigue.txt` | `17 passed in 0.46s` |
| `test_version_consistency.txt` | `144 passed in 2.23s` (нагрузка 117 → 127) |
| `test_joint_with_previous.txt` | `276 passed in 9.30s` (27-Е + 27-В/Г/Д + consistency) |
| `hashes.sha256` | 35 записей: все файлы этого каталога (кроме самого `hashes.sha256`) + новые `app/`, `tools/`, `configs/` волны 27-Е |

## Команды

```powershell
$env:PYTHONHASHSEED = '0'
$py = 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe'
& $py -B -X utf8 tools\jmatpro_wave27e_export.py
& $py -B -X utf8 results\wave27_e\scripts\thermo_examples.py   # ~80 с, pycalphad
& $py -B -X utf8 results\wave27_e\scripts\demo_wave27e.py
& $py -B -X utf8 -m pytest tools\test_jmatpro_sfe.py tools\test_jmatpro_coarsen.py tools\test_jmatpro_fatigue.py -q
& $py -B -X utf8 -m pytest tools\test_version_consistency.py -q
```

## Ключевые числа

Обозначения: **Н** — наблюдение кода; **В** — вывод/реконструкция.

### APB (heist.exe `dCalcAPBE`; **Н** формула, **В** смысл p3/p4)

Стехиометрический Ni3Al (Ni–25 at.% Al), 1000 K, энергии — G-энергии
образования FCC и L1₂ из `databases/jmatpro/Ni.tdb` (pycalphad):

| величина | значение |
|---|---:|
| `G_FCC(Ni)`, `G_FCC(Al)` | −44 814.728776, −41 915.275886 Дж/моль |
| `G_FCC(x_Al=0.25)` | −78 213.138259 Дж/моль |
| `G_GAMMA_PRIME` (ordered) | −80 763.534005 Дж/моль |
| p3 = E_form(FCC) | −34 123.272705 Дж/моль |
| p4 = E_form(L1₂) | −36 673.668451 Дж/моль |
| E_ordering = p4−p3 | −2 550.395746 Дж/моль |
| W1, W2, W3 | 2 205.430846, 906.021772, 367.571808 Дж/моль |
| **dCalcAPBE APB[111]** | **0.05890105116 Дж/м²** |
| ур. 3 статьи с теми же W, a=0.36 нм | 0.02125263527 Дж/м² (код/статья = 2.77147) |

По T (та же [В]-подстановка): 800 K → 0.089160; 1000 K → 0.058901;
1200 K → 0.028557; 1400 K → **−0.001815** Дж/м².  Отрицательное число при
1400 K — признак, что назначение p3/p4 не подтверждено.

### SFE (только фраза PDF; **В**)

Чистый Ni, 1000 K: G_FCC=−44 814.728776, G_HCP=−40 363.528776
(ΔG=4451.2 Дж/моль), Vm FCC_A1=6.806965e−6 м³/моль (27-Б),
a=3.5624945e−10 м, A₁₁₁=33 094.813859 м²/моль →
**γ_SFE = 0.1344984147 Дж/м² = 134.498 мДж/м²** (coefficient=1).
По T: 800→127.775; 1000→134.498; 1200→141.089; 1400→147.561 мДж/м².
Тренд с T (рост) обычному эксперименту противоположен; модель без
магнитного/межфазного члена и не калибрована.

### LSW-укрупнение

Синтетический пример (tutorial inputs, не JMatPro output):
σ=0.2 Дж/м², D=1e−17 м²/с, Vm=7e−6 м³/моль, Nα=0.05, Nβ=0.18,
T=1173.15 K, φ=2.0 →

| величина | значение |
|---|---:|
| k = r³−r0³ за секунду | **1.79294911155e−27 м³/с** |
| `dCoarsenRateCal` = 2·(3600k)^(1/3)·1e9 | **37.304379567 нм·ч^(−1/3)** |
| r(100 ч) из r0=10 нм | **86.466443 нм** |

316L@900 °C, M23C6 — [В]-иллюстрация на входах 27-А/27-Б/27-В (**не
прогноз**): σ=0.3 Дж/м² (заглушка самого exe: IFE для Austenitic
отсутствует), D по `diffCalc0`=2.7951173e−16 м²/с (27-В даёт
1.7163406e−16 — другая нормировка), Vm(M23C6)=1.9082240e−4 м³/моль
(на формульную единицу M23C6), Nα=0.967882, Nβ=0.786522 (Fe,Cr,Mo,Ni;
подрешётки 20:3:6) → k=6.890977e−25 м³/с, rate=271.17185
нм·ч^(−1/3), r(100 ч из 10 нм)=628.34 нм.  Вход `coarsening.in`
реального GUI не проверен.

### Coffin–Manson (PDF + справка; кода exe нет)

`Δε/2 = (σf'/E)(2N)^b + εf'(2N)^c`.

| пример | Δε/2 при N=100 | Δε |
|---|---:|---:|
| Hastelloy X, 816 °C (Table 1) | 0.01185136045 | 0.02370272 |
| SS304, 430 °C, 10 cpm, row0 (Table 3) | 0.03368917254 | 0.06737835 |

SS304 430 °C row0: N=1 → 0.25241; N=1e3 → 0.013045; N=1e5 → 0.00269094;
N=1e6 → 0.00155350 (амплитуда).  Обращение: амплитуда 0.01 → N=1975.8585.
b,c — фиты пользователя (справка JMatPro: remain user-defined); σf'=σu,
εf'=εf — подход статьи.  Пресеты: Hastelloy X b=−0.07,c=−0.75; Haynes
230 −0.07/−0.9; SS304 −0.087/−0.45.

## Где что в коде

* `app/thermogar_jmatpro_sfe.py` — `apb_energy_111` (литеральный
  `dCalcAPBE`), `apb_weights`, `apb_l12_111_j_m2`, `apb_l12_001_j_m2`,
  `apb_first_neighbour_j_m2` (ур. 2–4), `sfe_from_gibbs`,
  `pure_gibbs_fcc_hcp`/`pure_element_sfe_from_tdb` (ленивый pycalphad,
  только чистый элемент).
* `app/thermogar_jmatpro_coarsen.py` — `coarsen_rate_k`,
  `d_coarsen_rate_cal` (литеральный exe), `k_from_code_rate`,
  `radius_from_k`, `time_to_radius_s`, `sigma_from_hm`,
  `tttconfig_ife`, `interfacial_energy_for_alloy`,
  `nickel_solute_fraction`, `coarse_effective_diffusivity`
  (нормировка `diffCalc0`), `coarsening_assessment`.
* `app/thermogar_jmatpro_fatigue.py` — `CoffinMansonParameters`,
  `strain_amplitude`, `strain_range`, `strain_life`,
  `reversals_to_failure`, `cycles_to_failure`, `life_from_strain_range`,
  `from_tensile`, `preset`.
* `configs/jmatpro_sfe/` (`apb.json`, `sfe.json`, `_manifest.json`),
  `configs/jmatpro_coarsening/` (`coarsening.json`, `_manifest.json`),
  `configs/jmatpro_fatigue/` (`fatigue.json`, `_manifest.json`).
* `tools/jmatpro_wave27e_export.py` — детерминированный экспорт; читает
  `tttconfig.def`, сверяет sha256.
* `tools/test_jmatpro_sfe.py`, `tools/test_jmatpro_coarsen.py`,
  `tools/test_jmatpro_fatigue.py`.

## Коротко о честности

* **Из кода [Н]:** `dCalcAPBE` (APB[111], heist.exe) — полностью;
  `dCoarsenRateCal` (k, φ, R, 0.3333, 3600, ×2), `_main`-развилки
  σ (7e-6·Hm / IFE / 0.3), списки Nα/Nβ Ni-based, `diffCalc0` — из
  `coarse.exe`.
* **Только из PDF / [В]:** SFE (в PDF нет численной формулы — наша
  ρ·ΔG-реконструкция); усталость (формула и таблицы; b,c — фиты
  пользователя); смысл p3/p4 в APB; как GUI применяет K_code.
* **Не сделано:** запуск JMatPro/GUI, сверка с выгрузками, декомпиляция
  JMatPro.exe (SFE FaultBox, усталость).
