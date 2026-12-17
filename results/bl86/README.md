# results/bl86 — волна 27, `BL-86`: `DP(HCP_A3,CR:N)` = Cr2N, а не Mo2C

Дата: 17.12.2026. Ветка `wave27-bl86` от `main` `406ef5ed`, дерево
`D:\Pets\ThermoGar-wbl86`. В `main` не сливалось.

## Коротко

* В `physical_data_v103.pdb` (строка 308) `DP(HCP_A3,CR:N) = D0_MO2C+DTFEBCC`:
  при 25 / 400 / 450 / 500 / 550 / 600 °C это 9182,16 / 9060,29 / 9042,82 /
  9025,05 / 9007,00 / 8988,66 кг/м³ — плотность Mo2C, а не Cr2N.
* У 316L при 400–600 °C `HCP_A3` — почти чистый Cr:N; до исправления её
  плотность 8997,4 / 8952,5 / 8882,5 / 8828,0 / 8818,7 кг/м³, плотность сплава
  завышена на 10,34 / 10,30 / 10,18 / 9,30 / 8,82 кг/м³ (0,113–0,132 %).
* Источник правильного значения — JMatPro 7 `Molar_Volume.CDB` (волна 27-Б,
  `configs/jmatpro_properties/Molar_Volume.json`):
  `PHASE HCP_A3 U 2 1.0 0.5`, `PAR M_V(HCP_A3,CR:N;0) = +8.7845E-6 +
  137.0375E-12·T + 0.07028E-12·T² − 4.0994E-18·T³` м³/моль.
  `ρ(T) = (M(Cr)+0,5·M(N))/Vm(T) = 0,0589995/Vm(T)`:
  **6680,58** кг/м³ при 25 °C; **6623,69 / 6615,18 / 6606,47 / 6597,55 /
  6588,44** при 400 / 450 / 500 / 550 / 600 °C. Это оценка модели JMatPro 7,
  не измерение; в файле поправок `estimate: true`.
* Внесено одиннадцатой записью `hcp-crn-jmatpro-molar-volume`
  (`kind: density_parameter`, `phase: HCP_A3`, `constituents: [["CR"],["N"]]`)
  в `databases/physical/overrides/physical_data_v103.overrides.json`. Байты
  `.pdb` не менялись: sha256 `4cf81c992b57263c50b370ea47eb0d5bb4f622cf23c18479bab54267762f20bd`.
* После исправления, 316L `pdens=50`, 400–600 °C: плотность сплава
  **7809,91 / 7797,87 / 7809,42 / 7818,45 / 7805,81** кг/м³; `ρ(HCP_A3)`
  6638,16 / 6621,29 / 6594,96 / 6588,68 / 6603,33 кг/м³; покрытие 100,000 %.
  На сетке `pdens=500` (её закрепляют тесты): 7809,91 / 7797,87 / 7814,38 /
  7819,72 / 7805,81 кг/м³.
* Остальные фазы не сдвинулись: 40 сравнений того же набора, что в 25-В,
  плюс 6 дополнительных (фазы, ставшие доступными после 25-В/26-А) — всего 46,
  расхождений 0. `HCP_A3` — целевая фаза, в эти 46 не входит.
* Литературный ориентир: нейтронные параметры упорядоченного Cr2N
  (Lee et al., Acta Cryst. B 62 (2006) 979–986,
  doi:10.1107/S0108768106034173): a = 4,800 Å, c = 4,472 Å, P-31m, Z = 3 →
  6,59 г/см³ для идеального Cr2N и 6,51 г/см³ при занятостях N 2,72 из 3.
  JMatPro даёт 6,68 г/см³ (+1,4…+2,5 %). `D0_CR2N = 6510` из базы ниже на 2,5 %;
  выбран JMatPro, потому что это молярный объём именно эндмембера HCP_A3 CR:N
  с теми же подрешётками 1:0,5 и с ρ(T).

## Файлы

| Файл | Что |
|---|---|
| `jmatpro_endmember.txt|json` | запись JMatPro, коэффициент, пересчёт ρ(T), сверка с шестью оценками 26-А, литературный ориентир |
| `defect_and_fix.txt|json` | три состояния (база / wave26 / wave27), 316L 400–600 °C, `pdens=50`: эндмембер, состав HCP_A3, покрытие, плотности, Δ |
| `posle.txt|json` | короткая таблица «до/после» для 316L, `pdens=50` |
| `posle_pdens500.txt|json` | то же на сетке `pdens=500` (как в штатном пути и в тестах) |
| `phase_density_comparison.txt|json` | 46 сравнений плотностей остальных фаз в 10 точках (316L, 18Ni300 × 25/200/400/600/800 °C), из них 40 — набор 25-В |
| `overrides_before_bl86.json` | копия файла поправок без записи BL-86 (состояние wave26), для воспроизводимости «до» |
| `scripts/jmatpro_endmember.py` | пересчёт по `Molar_Volume.json`; источник и атрибуция |
| `scripts/defect_and_fix.py` | расчёт 316L (`--pdens 50|500 --out ...`) |
| `scripts/compare_other_phases.py` | сверка остальных фаз |
| `test_final.txt`, `test_density_bl86.txt`, `*.run.txt` | журналы прогонов тестов и скриптов (в репозиторий кладутся как `.txt`: `*.log` — в `.gitignore`; совпадающие `.log` остаются локальными) |

## Воспроизвести

Из корня `D:\Pets\ThermoGar-wbl86`, Python —
`D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe -B -X utf8`,
`PYTHONHASHSEED=0`, `MPLBACKEND=Agg`:

```
python -B -X utf8 results/bl86/scripts/jmatpro_endmember.py
python -B -X utf8 results/bl86/scripts/defect_and_fix.py --pdens 50 --out defect_and_fix
python -B -X utf8 results/bl86/scripts/defect_and_fix.py --pdens 500 --out posle_pdens500
python -B -X utf8 results/bl86/scripts/compare_other_phases.py
python -B -X utf8 -m pytest tools/test_density.py tools/test_density_below_pdb.py \
    tools/test_density_bl50.py tools/test_density_bl82.py tools/test_density_bl86.py \
    tools/test_physical_overrides_toggle.py tools/test_version_consistency.py -q
```

Итоговые строки тестов — в `test_final.txt` и в `tasks/WAVE27_BL86_REPORT.md`.

## Что изменилось в дереве

* `databases/physical/overrides/physical_data_v103.overrides.json` — новая
  запись `hcp-crn-jmatpro-molar-volume` (11-я), общий `user_message` семи
  записей `HCP_A3`, дополнен `enabled_note`;
* `docs/DATABASES.md` — §8.9 (третья дыра закрыта, см. §8.10.1) и §8.10 +
  новый §8.10.1 с дефектом, источником, формулой, числами и оговоркой;
* `tools/test_density_bl82.py` — число «после» и число записей HCP_A3 (7:
  шесть оценок + замена CR:N), обновлены ожидаемые плотности 316L;
* `tools/test_physical_overrides_toggle.py` — одиннадцать записей, в списке
  снятых поправок есть `DP(HCP_A3,CR:N)`;
* `tools/test_density_bl86.py` — новый быстрый тест (7 проверок) на источник,
  арифметику Vm, перекрытие записи базы и неизменность остальных параметров;
* `tasks/REGISTER.md`, `tasks/WAVE27_BL86_REPORT.md`, `results/bl86/`.

Байты баз, версия, установщик, UI и тексты экрана не трогались.
