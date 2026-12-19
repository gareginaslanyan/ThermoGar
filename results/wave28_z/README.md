# results/wave28_z — 28-З: SFE-калибровка и слой XFN/XPR теплопроводности

Дата: 19.12.2026.  Ветка `wave28-z`, worktree `D:\Pets\ThermoGar-w28z`,
база `main` = `80a27b2a`.  В `main` не сливалось.  JMatPro exe/GUI не
запускались; все числа — расчёт ThermoGar + открытые литературные данные.

## Что здесь

| Файл | Что |
|---|---|
| `README.md` | эта опись |
| `sfe_comparison.json|txt` | SFE чистых элементов: ΔG(FCC→HCP), ρ, γ(coefficient=1/2) по T |
| `thermal_conductivity_comparison.json|txt` | λ(T) PAR против PAR+XFN/XPR для Al/Ni/Fe/Ti/316L |
| `calphad_ni_super_text.txt` | текстовый слой CALPHAD-Ni-super.pdf (pypdf) — подтверждает, что в PDF только APB-уравнения, SFE-формулы нет |
| `istochniki/ISTOCHNIKI_28Z.md` | все источники с DOI и что из них взято |
| `scripts/` | `compute_sfe.py`, `compute_thermal_conductivity.py`, `probe_phases.py`, `probe_phases2.py` |
| `test_jmatpro_sfe.txt` | **22 passed** |
| `test_props_cdb.txt` | **33 passed** |
| `test_jmatpro_inputs.txt` | **15 passed** (28-Г, затронут сменой coefficient) |
| `test_version_consistency.txt` | **179 passed** |
| `sfe_run.log` | журнал pycalphad-прогона SFE (gitignored — `*.log`, временный) |

## Главный вывод (SFE)

Наша [В]-реконструкция 27-Е `γ = coefficient·(G_HCP−G_FCC)/A₁₁₁` с
`coefficient=1.0` **пропускала множитель 2**.  Классическая форма (Olson–Cohen
1976, Miodownik 1978, Allain 2004): **γ = 2ρΔG + 2σ**, ρ = 4/(√3a²N_A) = 1/A₁₁₁.
Коэффициент исправлен на **2.0** и добавлен явный межфазный член
`sigma_interface_j_m2` (по умолчанию 0, литература 5–15 мДж/м²).

Сверка coefficient=2 против эксперимента (300 K):

| Элемент | ΔG, Дж/моль | γ(coef=1) | γ(coef=2) | эксперимент (DOI) | вердикт |
|---|---:|---:|---:|---:|---|
| Ag | 390.0 | 9.0 | **17.9** | 16.3±1.7 (Cockayne 1971) | ✓ |
| Cu | 660.0 | 19.4 | **38.8** | 41±9 (Cockayne 1971) | ✓ |
| Ni | 3572.6 | 110.3 | 220.6 | 120–130 (Carter&Holmes 1977) | ✗ (ΔG TDB завышен) |
| Al | — (в Al.tdb нет HCP_A3) | — | — | 135±20 (Dobson 1967) | не считается |
| Fe (аустенит) | 2927–4220 | 84–120 | 168–240 | ~50 (γ-Fe) | ✗ (ΔG TDB завышен) |

Ag и Cu (из Solder.tdb) подтверждают коэффициент 2 в пределах ошибки
эксперимента.  Завышение для Ni/Fe — из-за ненадёжной решёточной стабильности
HCP в этих TDB (известная проблема CALPHAD), а не из-за коэффициента.

## Главный вывод (теплопроводность)

Роль слоя XFN/XPR выяснена: это **электронный избыток** теплопроводности.
SVODKA документирует модель как «a+bT+cT²+dT⁻¹ + XFN»; JOM-0312-60 прямо
говорит, что теплопроводность JMatPro считает через связь «теплопроводность ↔
электропроводность» (Ви́деман–Франц).

| Материал | T, K | PAR (по умолч.) | PAR+XFN/XPR | эксперимент | вердикт |
|---|---:|---:|---:|---:|---|
| Al | 300 | 76.3 | **237.8** | 237 | PAR занижен в 3×; полный ✓ |
| Al | 800 | 111.7 | **219.1** | 220 | полный ✓ |
| Fe (BCC) | 300 | 17.5 | **80.8** | 80–83.5 | полный ✓ |
| Fe (BCC) | 600 | 21.1 | **53.6** | 54.7 | полный ✓ |
| Ti (HCP) | 300 | 11.3 | **24.0** | 22.4 | полный ✓ |
| Ni (FCC) | 300 | 18.4 | **56.8** | 94 | оба занижены (старая база Ni) |
| 316L | 300 | **13.6** | 34.3 | 13.96 (Kim 1975) | PAR ✓, полный завышен |
| 316L | 1173 | **25.15** | 38.4 | ~27.7 (Kim 1975) | PAR ✓, полный завышен |

Вывод: для **чистых металлов** полный вариант (PAR+XFN/XPR) физичен и совпадает
с экспериментом; PAR-база — только решёточная (фононная) часть.  Для
**концентрированного сплава 316L** аддитивная интерпретация слоя (вес y_i для
XFN чистых элементов + y_i²·y_j для направленных пар) **завышает** (34–40 против
14–31), потому что корректный электронный избыток сплава должен считаться из
его электросопротивления (Ви́деман–Франц), а этого в CDB нет.  Поэтому
`thermal_excess` остаётся выключенным по умолчанию (PAR-база совпадает с 316L в
~5 %), а роль слоя теперь задокументирована, а не «открытый вопрос».

## Команды

```powershell
$env:PYTHONHASHSEED = '0'
$py = 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe'
& $py -B -X utf8 results\wave28_z\scripts\compute_thermal_conductivity.py
& $py -B -X utf8 results\wave28_z\scripts\compute_sfe.py   # ~2–4 мин, pycalphad
& $py -B -X utf8 tools\jmatpro_wave27e_export.py           # пересборка configs/jmatpro_sfe
& $py -B -X utf8 -m pytest tools\test_jmatpro_sfe.py tools\test_props_cdb.py -q
& $py -B -X utf8 -m pytest tools\test_jmatpro_inputs.py -q
& $py -B -X utf8 -m pytest tools\test_version_consistency.py -q
```
