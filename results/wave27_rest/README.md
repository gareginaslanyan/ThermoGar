# wave27_rest — BL-85, BL-28, сверка D0/Q JMatPro ↔ kawin

Дерево `D:\Pets\ThermoGar-wrest`, ветка `wave27-rest` от `main` (`b01c9363`).
Отчёт — `tasks/WAVE27_REST_REPORT.md`. Здесь — только результаты и
воспроизводимые скрипты; ничего в `databases/` не менялось, кроме
проектного файла поправок.

## Что где

| Файл | Что это |
|---|---|
| `bl85_fe2mo.txt` / `.json` | BL-85: база (`DP(LAVES_PHASE,FE:MO)`), JMatPro 7 `M_V(LAVES,FE:MO)`, DFT Vasilyev 2021, кристаллография; разложение разницы, все 8 эндмемберов LAVES_PHASE |
| `bl85_18ni300.txt` / `.json`, `bl85_18ni300_run.log` | BL-85: 18Ni300 до/после поправки, 25/200/400/600 °C, `pdens=50`, полный набор фаз mc_fe 2.062 |
| `diffuziya_sverka.md` | сверка D0/Q: итог, карта структур, несравненные пары, сводка по парам и точки по T |
| `diffuziya_sverka.csv` | длинная таблица по T: `D_JMatPro`, `D_kawin`, отношение, флаги 2×/5×/10× |
| `diffuziya_sverka_summary.csv` | по паре: D0/Q JMatPro, эффективные D0/Q kawin (Arrhenius-фит), min/max отношения, вердикт |
| `diffuziya_sverka.json` | всё то же + карта, причины несравненных пар, sha256 TDB и diffusion.json, версии R |
| `diffuziya_sverka_run.log` | журнал запуска |
| `bl28/ni_current_*`, `bl28/al_current_*` | BL-28: перепроверка KWN на текущем `main` (кинетика CSV, сводка, β/Z/τ/D, лог) |
| `bl28/wave22v_*` | доказательства волны 22-В из `origin/wave22-v` (коммиты `33ea91b8`, `1d7cea62`), дословно; в `main` та ветка не влита |
| `test_final.txt` | общий прогон плотностных наборов и `test_version_consistency.py` |

## Команды (из корня `D:\Pets\ThermoGar-wrest`, `PYTHONHASHSEED=0`)

```
python -B -X utf8 results/wave27_rest/scripts/bl85_fe2mo.py
python -B -X utf8 results/wave27_rest/scripts/bl85_18ni300.py
python -B -X utf8 results/wave27_rest/scripts/bl28_verify.py --db ni --tag current
python -B -X utf8 results/wave27_rest/scripts/bl28_verify.py --db al --tag current
python -B -X utf8 results/wave27_rest/scripts/diffuziya_sverka.py
python -B -X utf8 -m pytest tools/test_density.py tools/test_density_below_pdb.py \
    tools/test_density_bl50.py tools/test_density_bl82.py tools/test_density_bl86.py \
    tools/test_density_bl85.py tools/test_physical_overrides_toggle.py \
    tools/test_version_consistency.py -q
```

Поправка и тексты уже внесены скриптами `scripts/add_bl85_override.py` и
`scripts/update_bl50_messages.py` (идемпотентны; запускать не обязательно).

## Ключевые числа

**BL-85.** База 8675,09 / 8553,23 / 8481,59 кг/м³ при 25 / 400 / 600 °C →
JMatPro 7 **9297,28 / 9138,12 / 9053,46** (+622,19 кг/м³, +7,17 % при 25 °C).
DFT C14 Fe2Mo (Vasilyev 2021, doi:10.1088/1742-6596/1942/1/012017) 9381,9 кг/м³
(статья: 9,38 г/см³); кристаллография (V=149,579…150,802 Å³) 9146…9220 кг/м³.
JMatPro: −0,90 % к DFT, +1,24 % к среднему эксперименту комнатной T; база:
−7,53 % и −5,53 %. 18Ni300: **8213,57 → 8231,96 кг/м³** (+18,38; +0,224 %) при
25 °C; ρ(LAVES_PHASE) 8665,44 → 9085,14 (+4,84 %); 200/400/600 °C:
8198,72 / 8174,89 / 8170,01 кг/м³ (было 8186,13 / 8165,20 / 8162,64).

**BL-28.** На `main` KWN Ni: **246 строк**, доля 6,59958 %, R = 1,547 нм,
3,569·10²⁴ 1/м³, τ = 0,1987 с, β = 2,1737·10⁵ 1/с, D(Al)=1,5173·10⁻¹⁷ м²/с,
458 строк MQ/MF FCC_A1. В `1c47789` (1C): 97 строк, доля 0, R 0, частиц 0,
D(Al)=1,299·10⁻²⁰, β=2,498·10⁻¹², τ=1,729·10¹⁶ с. Причина 97→246 — коммит
`6ee93bf` (волна 10): умолчания MQ материализуются в явные строки. Al: 97
строк и до, и после — пустой расчёт (G*/kT=47,45, τ=442 с, доля 0).

**D0/Q.** JMatPro (100 пар) ↔ kawin: сравнено **67** пар, **33** без аналога
(нет фазы/элемента/подвижности в наших TDB). Вердикты по всей сетке T:
в пределах 2× — **15**, 5× — **12**, 10× — **7**, >10× — **33**. По структурам
(2×/5×/10×/>10×): FCC-AL 6/2/0/3; BCC-FE 1/0/0/11; FCC-FE 2/1/2/6; FCC-NI
3/5/1/1; FCC-CO 3/3/2/2 (условно); BCC-TI 0/1/1/6 (условно); FCC-MG 0/0/1/4
(условно). Опорное состояние — чистый хост; kawin зависит от состава.

## Проверка неизменности байтов

`databases/physical/original/physical_data_v103.pdb` sha256
`4cf81c992b57263c50b370ea47eb0d5bb4f622cf23c18479bab54267762f20bd` — не
менялся. Байты TDB из `databases/converted/` и `configs/jmatpro_*` не
менялись. Временные зонды (`_probe_mobility.py`, `_probe_diffusion.py`) —
в `_to_delete/wave27_rest/` с `SHA256SUMS.txt`.
