# results/wave27_d — flow stress JMatPro 7 (волна 27-Д)

Дата: 17.12.2026. Worktree `D:\Pets\ThermoGar-w27d`, ветка `wave27-flow`,
база `main` = `bb7969a`. В `main` ничего не сливалось, основной каталог и
установленная программа не трогались.

## Что здесь

| файл | содержание |
|---|---|
| `README.md` | эта опись и ключевые числа |
| `reverse_flow_exe.md` | восстановленная модель, адреса, расхождения с документацией, неизвестное |
| `examples.json`, `examples.txt` | контрольные числа (316L 900/1100 °C, чистый Fe, DDC-инверсия) |
| `scripts/demo_flow.py` | генератор examples из сохранённых конфигов и равновесия 27-Б |
| `test_jmatpro_flow.txt` | лог `pytest tools/test_jmatpro_flow.py -v` — **21 passed in 1.53s** |
| `test_version_consistency.txt` | лог `pytest tools/test_version_consistency.py -q` — **134 passed in 0.67s** |
| `hashes.sha256` | sha256 кода/конфигов/тестов/результатов |
| `evidence/` | тексты декомпиляции Ghidra (избранное; см. evidence/README.md) |

Код и данные: `app/thermogar_jmatpro_flow.py`,
`configs/jmatpro_flow/` (5 JSON + `_manifest.json`), `tools/jmatpro_flow_export.py`,
`tools/test_jmatpro_flow.py`. Счётчик нагрузки в
`tools/test_version_consistency.py` изменён осознанно: 110 → 117
(+1 модуль, +6 JSON), комментарий обновлён.

## Модель в одном экране

```
# 1. RT solid-solution flow stress из Flow_Stress.CDB (CEF-сумма F_S)  [В]
sigma_RT(phase, site_fractions) = Σ_PAR w_PAR * F_S(PAR)
   w = Π по подрешёткам y_group; для пары y_i*y_j*(y_i-y_j)^degree
   FS_UN_ASS = FUN(+0.0), не «нет данных»

# 2. dHTSol (heist.exe 0x42ae0e): T-зависимость прочности твёрдого раствора
alpha,beta,AE = Σ f_i * param_i / Σ_{i: AE_i != 0} f_i
   (по умолчанию 0.65 / 100.0 МПа / 3500.0; BCC-FE,Fe>=0.99: 0.75/0/5000)
sigma_y(T) = X - (1 - exp((AE/-8.314)*(1/298.15 - 1/T))) * (alpha*X + beta)
   X = reference_strength_mpa (в exe Па, beta*1e6)

# 3. DDG (ttpcn.exe 0x405718):
n0 = CoefA*exp(CoefB*sigma02)
n  = max(1e-4, n0 * (1+CoefD*(T-298.15)+CoefE*(T-298.15)^2))   # T<298.15: factor=1
eps_f = FStrA*n0/(1-n0)+FStrB
K = sigma02 / 0.002**n ; eps_el = sigma02/(1000*E_GPa)
sigma_DDG = E_GPa*1000*eps                                if eps <= eps_el
          = K*(eps - eps_el + 0.002)**n                   otherwise
sigma_DDG *= (eps_dot/3.33e-5)**m ; m = srs.def StrainRateSensitivity
   eps > eps_f — только флаг, напряжение не обрезается

# 4. DDC: creep_rate(structure,T,sigma,composition,...)=eps_dot -> sigma (27-В, бисекция)
# 5. controlling_strength = min(Deform/DDG, Creep/DDC) (как в heist runHighTemp)
```

## Ключевые числа (из examples.txt)

SFE=0.05 Дж/м² и sigma_p=0 — **явные тестовые входы** для DDC (SFE в 27-Б
нет); это не свойства 316L. RT-прочность твёрдого раствора — реконструкция
по CEF, не выгрузка JMatPro.

* Чистый BCC Fe, dHTSol: T=1000 K, X=300 МПа → **129.620328521 МПа**
  (override 0.75/0/5000 сработал; F_S(BCC_A2,Fe:VA)=36 МПа).
* 316L 27-Б, FCC_A1, 1100 °C: F_S CEF = **202.016251061 МПа**;
  dHTSol = **92.004043272 МПа**; E=111.661796554 ГПа; n=0.113317386646,
  K=186.057482829 МПа, eps_el=0.000823952740435, eps_f=0.470835650976;
  DDG(eps=0.1, ref rate) = **143.517594681 МПа**;
  DDC(ref rate) = **89.745654587 МПа**; controlling at yield = **DDC/creep
  89.745654587 МПа** (и при eps=0.1 тоже DDC).
* 316L 27-Б, FCC_A1, 900 °C: F_S CEF = **194.641513095 МПа**;
  dHTSol = **90.179298493 МПа**; E=127.640827235 ГПа; n=0.1920244873,
  n0=0.284230704177, K=297.423434214 МПа, eps_el=0.00070650825795,
  eps_f=0.472387403509; DDG(eps=0.1, ref rate) = **191.611905333 МПа**;
  DDC(ref rate) = **466.360637292 МПа**; controlling at yield =
  **DDG/deform 90.179298493 МПа**; при eps=0.1 — DDG 191.611905333.
* DDG 900 °C, eps=0.1, скорость 0.001/1/100 1/с → 215.842489385 /
  274.876075246 / 322.951228718 МПа (m=0.035; монотонно).
* DDC-инверсия 27-В: rate(100 МПа)=2.20412209424e-8 (900 °C) →
  sigma=99.999999996 МПа (33 итерации); при 1100 °C
  rate(100 МПа)=5.56962234417e-5 → 99.999999996 МПа.
* fcreep-вариант истинного напряжения (900 °C, eps=0.1): 174.192641212 МПа
  ≠ ttpcn-напряжение/1.1; документирован, в основном API не используется.

## Команды

```powershell
$py = 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe'
Set-Location D:\Pets\ThermoGar-w27d
$env:PYTHONHASHSEED = '0'
& $py -B -X utf8 tools\jmatpro_flow_export.py
& $py -B -X utf8 results\wave27_d\scripts\demo_flow.py
& $py -B -X utf8 -m pytest tools\test_jmatpro_flow.py -v
& $py -B -X utf8 -m pytest tools\test_version_consistency.py -q
```

Экспорт детерминирован и проверен тестом (байтовое совпадение JSON с
исходниками `srs.def`, `str_comp.def`, `sh.cfg`, `Flow_Stress.CDB`).

## Ограничения (подробно — reverse_flow_exe.md §7)

Нет запуска JMatPro/GUI и независимого эталона; Flow_Stress.CDB как
RT-прочность — вывод [В] (heist его не читает); dTiStrength/HCP, γ′/γ″,
полный dHTSol-перегрузка и полная DDC-кривая ползучести не портированы;
General Steel m берётся буквально из srs.def (в heist есть отдельная логика).
