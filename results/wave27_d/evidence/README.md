# evidence wave27_d

Тексты декомпиляции REA 6.9.0 + Ghidra 12.2 (read-only, ephemeral), сняты
17.12.2026. Это не исходники JMatPro: имена переменных и типы — артефакты
декомпилятора; адреса, immediate-константы и строки — из бинарей.

| файл | что |
|---|---|
| `ttpcn_dStressStrain_0x405718.pseudo.txt` | ttpcn.exe `dStressStrain` 7 арг (DDG), псевдокод |
| `ttpcn_dStressStrain_0x405718.asm.txt` | он же, ассемблер Ghidra (421 инструкция) — опора для констант и порядка x87 |
| `ttpcn_getWHCoeff_0x4021be.pseudo.txt` | `getWHCoeff(string,double)` — n0 |
| `ttpcn_getWHCoeff_0x402346.pseudo.txt` | `getWHCoeff(string,double,double)` — n с T-фактором |
| `ttpcn_GetU_Str_0x4bec10.pseudo.txt` | `x/(1-x)` для FStr |
| `ttpcn_dHTSol_0x42ae0e.pseudo.txt` | `dHTSol(double,double,string,vector<string>,vector<double>)` |
| `ttpcn_dHTSol_0x42bb94.pseudo.txt` | перегрузка с доп. double,int (не реализована) |
| `fcreep_dStressStrain_0x404d0a.pseudo.txt`, `fcreep_dDStressStrain_0x4052e4.pseudo.txt`, `fcreep_strain_calc_0x404b06.pseudo.txt` | fcreep.exe: 6-арг `dStressStrain`, сумма `dDStressStrain`, `strain_calc` 0x404b06 |
| `heist_runHighTemp_excerpts.pseudo.txt` | heist.exe `runHighTemp` 0x40d3ae: избранные фрагменты (m, вызов dHTSol, `pow(rate/3.33e-5,m)`, min, формула кривой, заголовки колонок) |

Полный псевдокод `runHighTemp` — 9 058 строк / 640 515 байт; в репозиторий не
кладётся, сохранён только excerpt. Полные `evidence_*.json` bundles REA
(5 МБ) в репозиторий не кладутся — они остаются во временном каталоге
сессии; здесь только переносимый текст.

Ключевые адреса см. `configs/jmatpro_flow/model_constants.json`.
