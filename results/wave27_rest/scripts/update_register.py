#!/usr/bin/env python3
"""Обновляет строки BL-28, BL-85 и добавляет строку 27-REST в tasks/REGISTER.md."""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
REGISTER = ROOT / "tasks/REGISTER.md"

TEST_LINE = sys.argv[1] if len(sys.argv) > 1 else "см. отчёт"

BL28 = (
    "| BL-28 | `13-Р2` (`Д-1`) | кинетика KWN Ni (`FCC_A1 / GAMMA_PRIME`, 800 °C, сетка (0,2; 5) нм × 30 классов): "
    "в эталоне волны 1C — 97 строк, сейчас — 246 при той же сетке и тех же пакетах | "
    "**закрыт волной 27 (17.12.2026), причина найдена; код не менялся.** 97 у Ni в 1C — измеренный пустой расчёт "
    "(доля 0, R 0, частиц 0; D(Al)=1,30·10⁻²⁰ м²/с, β=2,5·10⁻¹² 1/с, τ=1/(θβZ²)=1,73·10¹⁶ с ≫ 1 с, exp(−τ/t) гасит "
    "зарождение), а не перенос из строки Al. 97→246 даёт коммит `6ee93bf` волны 10 (`app/thermogar_database_repair.py`: "
    "умолчания MQ материализуются в явные строки, а не удаляются); бисекция: 1c47789…724da6e — 97, начиная с 6ee93bf — "
    "246; первая версия b816f0a число не меняет. После правки D(Al)=1,52·10⁻¹⁷, D(Ni)=5,31·10⁻¹⁸, D(Cr)=5,48·10⁻¹⁸, "
    "β=2,17·10⁵, τ=0,199 с, за 1 с доля 6,59958 %, R=1,547 нм, 3,569·10²⁴ 1/м³, 246 строк; на main b01c9363 "
    "перепроверено — те же числа. Эталон 246 верен. Al: 97 строк и до, и после — пустой (G*/kT=47,45, τ=442 с, доля 0), "
    "`test_kwn_module` пустой расчёт не ловит. Разбор впервые — origin/wave22-v (33ea91b8, 1d7cea62; в main не влита), "
    "перепроверено волной 27: docs/DATABASES.md §8.11, results/wave27_rest/bl28/, tasks/WAVE27_REST_REPORT.md. |"
)

BL85 = (
    "| BL-85 | `25-В` | плотность эндмембера `FE:MO` (`LAVES_PHASE`) в базе 8675,1 кг/м³ против 9380 кг/м³ в открытом "
    "расчёте C14 Fe2Mo (`J. Phys. Conf. Ser. 1942 (2021) 012017`) и ≈9200 по кристаллографии — расхождение 7,5 % | "
    "**закрыт 27 (17.12.2026).** Причина — референс DP базы `0.66*D0BCC_FE+0.34*D0BCC_MO+DTFEBCC` (арифметическая "
    "смесь плотностей ОЦК), а не C14/C15 (устойчивая фаза C14; DFT C14–C36–C15, doi:10.1038/s41524-026-02070-5), не "
    "магнетизм (спиновый расчёт Vasilyev 2021: 4,451 μB/ячейку) и не метод DFT (WIEN2k FP-LAPW GGA-PBE). JMatPro 7 "
    "`Molar_Volume.CDB` (`PHASE LAVES U 2 2 1`, `M_V(LAVES,FE:MO)=+2*MVLAVFE+MVLAVMO`) даёт 9297,28 / 9138,12 / 9053,46 "
    "кг/м³ при 25 / 400 / 600 °C — к DFT −0,90 %, к кристаллографии +1,24 %. Внесена 12-я запись поправок "
    "`laves-femo-jmatpro-molar-volume` (`density_parameter`, `estimate: true`): "
    "ρ(T)=0,20764/(2,20314e-5+1,0039523e-9·T+2,777e-14·T²+8,5658e-18·T³). 18Ni300 (pdens=50): 8213,57 → **8231,96** "
    "кг/м³ при 25 °C (+18,38; +0,224 %), 200/400/600 °C 8198,72 / 8174,89 / 8170,01; ρ(LAVES_PHASE) 8665,44 → 9085,14. "
    "Байты .pdb не тронуты. Остальные 7 эндмемберов LAVES_PHASE — формула базы (JMatPro −2,2…+11,9 %) — остаётся "
    "открытым вопросом. docs/DATABASES.md §8.9.1, docs/guide/08-ogranicheniya.md §2.12, tools/test_density_bl85.py "
    "(8 passed), тесты: " + TEST_LINE + ". |"
)

REST = (
    "| 27-REST | `wave27-rest` | остаток волны 27 (план 0.7.0, шаги 12–14): BL-85 (Fe2Mo −7,5 %: разбор и проектная "
    "поправка по JMatPro 7 `M_V(LAVES,FE:MO)`), BL-28 (KWN Ni 246 против 97: причина — `6ee93bf`, эталон 246 верен, "
    "без правки кода), сверка D0/Q JMatPro `diffusion.def` ↔ kawin (100 пар, 67 сравнено, 33 без аналога); "
    "`results/wave27_rest/`, отчёт, реестр | "
    "**сдано, мастер не смотрел.** BL-85 закрыт: база 8675,09 → JMatPro 9297,28 кг/м³ при 25 °C (+7,17 %); DFT 9381,9 "
    "(−0,90 %), кристаллография 9146…9220; JMatPro согласуется с обоими, база — нет; причина — референс DP. Внесена "
    "12-я запись `laves-femo-jmatpro-molar-volume` (`estimate: true`); 18Ni300 8213,57 → 8231,96 кг/м³ (+18,38; "
    "+0,224 %), LAVES 8665,44 → 9085,14; .pdb не тронуты. BL-28 закрыт: 97 в 1C — измеренный пустой расчёт "
    "(D(Al)=1,30·10⁻²⁰, τ=1,73·10¹⁶ с, доля 0); 97→246 — `6ee93bf` (волна 10, материализация умолчаний MQ), код KWN не "
    "менялся; на main 246 строк, доля 6,59958 %, R 1,547 нм, τ 0,199 с; эталон 246 верен; Al 97 и сейчас пуст "
    "(G*/kT=47,45, τ=442 с). Сверка D0/Q ничего не меняла: 100 пар, 67 сравнено, 33 без аналога; 2×/5×/10×/>10× = "
    "15/12/7/33; лучше FCC-AL (6/11 — 2×), FCC-NI (3/10 — 2×, 5/10 — 5×), BCC-FE только Co (1/12 — 2×); опорное "
    "состояние — чистый хост. Тесты: " + TEST_LINE + ". Отчёт `tasks/WAVE27_REST_REPORT.md`, `docs/DATABASES.md` "
    "§8.9.1, §8.11; `docs/guide/08-ogranicheniya.md` §2.12, §3.9. |"
)


def main() -> int:
    text = REGISTER.read_text(encoding="utf-8")
    lines = text.splitlines()
    replaced = {"BL-28": 0, "BL-85": 0}
    for i, line in enumerate(lines):
        if line.startswith("| BL-28 |"):
            lines[i] = BL28
            replaced["BL-28"] += 1
        elif line.startswith("| BL-85 |"):
            lines[i] = BL85
            replaced["BL-85"] += 1
    assert replaced == {"BL-28": 1, "BL-85": 1}, replaced
    if not any(line.startswith("| 27-REST |") for line in lines):
        # Последняя строка файла — строка 27-BL86; добавляем после неё.
        lines.append("")
        lines.append(REST)
    else:
        lines = [REST if line.startswith("| 27-REST |") else line for line in lines]
    REGISTER.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
    print("REGISTER обновлён:", replaced, "плюс строка 27-REST")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
