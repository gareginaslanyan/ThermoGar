#!/usr/bin/env python3
"""BL-85: добавляет проектную поправку laves-femo-jmatpro-molar-volume в файл поправок.

Идемпотентно: если запись уже есть — не дублирует. Меняет только этот файл.
Байты physical_data_v103.pdb не трогаются.
"""
from __future__ import annotations

import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OVERRIDES = ROOT / "databases/physical/overrides/physical_data_v103.overrides.json"
ENTRY_ID = "laves-femo-jmatpro-molar-volume"

ENTRY = {
    "id": ENTRY_ID,
    "status": "filled",
    "status_note": "Заполнено в волне 27 (BL-85).",
    "kind": "density_parameter",
    "phase": "LAVES_PHASE",
    "constituents": [["FE"], ["MO"]],
    "order": 0,
    "name": "DP(LAVES_PHASE,FE:MO)",
    "quantity": (
        "Плотность конечного члена FE:MO модели LAVES_PHASE (LAVES 2:1, формульная "
        "единица Fe2Mo). В базе запись есть: 0.66*D0BCC_FE+0.34*D0BCC_MO+DTFEBCC = "
        "8675.09 кг/м³ при 25 °C — линейная комбинация плотностей элементов в ОЦК, "
        "занижающая плотность C14 Fe2Mo на 7,5 % против DFT и на 6,7 % против "
        "JMatPro 7. Запись проекта заменяет её плотностью по молярному объёму JMatPro 7."
    ),
    "affects": [
        "DP(LAVES_PHASE,FE:MO) — существующая запись базы; дописанный член той же "
        "специфичности идёт позже и побеждает при выборе (density_from_site_fractions, "
        "«later duplicates win»)",
        "Плотность фазы LAVES_PHASE у 18Ni300 при 25–600 °C и вслед за ней плотность сплава",
    ],
    "not_affected": [
        "Остальные семь записей LAVES_PHASE базы (CR:MO, CR:NB, CR:TI, CR:W, FE:NB, "
        "FE:TI, FE:W) — не меняются",
        "Два дописанных в 25-В конечных члена NI:MO и SI:MO — остаются как есть "
        "(оценка по формуле базы)",
        "Параметры HCP_A3, все прочие DP и функции physical_data_v103.pdb — не меняются",
        "Байты physical_data_v103.pdb (sha256 4cf81c99…) не меняются: запись живёт "
        "только в файле поправок",
    ],
    "original_expression": "0.66*D0BCC_FE+0.34*D0BCC_MO+DTFEBCC",
    "original_note": (
        "Строка 360 physical_data_v103.pdb: PARAMETER DP(LAVES_PHASE,FE:MO) "
        "2.98150E+02 0.66*D0BCC_FE+0.34*D0BCC_MO+DTFEBCC; 6.00000E+03 N. "
        "D0BCC_FE=7874, D0BCC_MO=10223.8, DTFEBCC(298.15)=2.15536: при 298,15 K "
        "8675.0874, при 673,15 K 8553.2262, при 873,15 K 8481.5884 кг/м³."
    ),
    "expression": "0.20764/(2.20314e-5+1.0039523e-9*T+2.777e-14*T**2+8.5658e-18*T**3)",
    "expression_grammar": (
        "Тот же язык, что в .pdb: T — температура в кельвинах, + - * / **. "
        "Числитель — масса одного моля Fe2Mo: 2·55,845 + 95,95 = 207,64 г/моль = "
        "0,20764 кг/моль (таблица _ATOMIC_MASSES проекта). Знаменатель — молярный объём "
        "JMatPro M_V(LAVES,FE:MO;0) в м³/моль на 1 моль формулы LAVES 2:1 (2 Fe + 1 Mo = "
        "3 атома). Результат — кг/м³."
    ),
    "expression_constraints": [
        "T, K; границы параметра — общие для DP-параметров проекта: 298,15…6000 K.",
        "При 298,15 K 9297,28 кг/м³; при 673,15 K 9138,12; при 873,15 K 9053,46 кг/м³.",
        "Коэффициенты — polynomial записи M_V(LAVES,FE:MO;0) из "
        "configs/jmatpro_properties/Molar_Volume.json без изменений: [[0, 2.20314e-05], "
        "[1, 1.0039523e-09], [2, 2.777e-14], [3, 8.5658e-18]]. В CDB запись задана как "
        "+2*MVLAVFE+MVLAVMO; polynomial совпадает с 2*MVLAVFE+MVLAVMO (проверено).",
        "Нормализация — на 1 моль формулы LAVES 2:1 (Fe2Mo): PHASE LAVES U 2 2 1 в CDB; "
        "у mc_fe LAVES_PHASE % 2 2 1. Ячейка C14 — 8 Fe + 4 Mo (Z=4 формулы Fe2Mo).",
    ],
    "estimate": True,
    "reason": (
        "Волна 25-В (BL-50) поставила вопрос: эндмембер FE:MO базы даёт 8675,1 кг/м³ "
        "против 9,38 г/см³ открытого DFT-расчёта C14 Fe2Mo (Vasilyev 2021, "
        "doi:10.1088/1742-6596/1942/1/012017) и ≈9,2 г/см³ по экспериментальным "
        "параметрам решётки. Волна 27 (BL-85) разобрала: JMatPro 7 Molar_Volume.CDB для "
        "того же эндмембера LAVES FE:MO даёт 9297,3 кг/м³ при 25 °C, 9138,1 при 400 °C, "
        "9053,5 при 600 °C — согласуется с DFT (−0,9 %) и кристаллографией (+1 %). "
        "Расхождение — не C14/C15 (устойчивая фаза и обе модели — C14; C15 по DFT выше "
        "по энергии), не магнетизм (спиновый расчёт Vasilyev: 4,451 μB/ячейку) и не "
        "метод DFT (GGA-PBE, ошибка ~1–2 %). Виноват референс DP базы: "
        "0.66*D0BCC_FE+0.34*D0BCC_MO+DTFEBCC — линейная комбинация плотностей элементов "
        "в ОЦК, а не молярный объём соединения. Замена — по решению волны 27, как для "
        "BL-86: молярный объём JMatPro того же эндмембера."
    ),
    "evidence": [
        "results/wave27_rest/bl85_fe2mo.txt: база 8675,09 / 8553,23 / 8481,59 кг/м³ при "
        "25 / 400 / 600 °C; JMatPro 9297,28 / 9138,12 / 9053,46; Δ +622,2 (+7,17 %) при 25 °C.",
        "configs/jmatpro_properties/Molar_Volume.json: parameters → phase LAVES, "
        "constituents [[FE],[MO]], raw_expression +2*MVLAVFE+MVLAVMO, polynomial "
        "[[0,2.20314e-05],[1,1.0039523e-09],[2,2.777e-14],[3,8.5658e-18]]; PHASE LAVES U 2 2 1 "
        "в property_cdb_full.json.",
        "Vasilyev D. 2021 J. Phys.: Conf. Ser. 1942 012017 (doi:10.1088/1742-6596/1942/1/012017), "
        "таблица 1: C14, WIEN2k FP-LAPW GGA-PBE, spin-polarized; a=4,672 Å, c=7,775 Å, "
        "V=147,004 Å³, ρ=9,38 г/см³; эксперимент V=149,579–150,802 Å³ → ρ≈9,15–9,22 г/см³; "
        "таблица 2: полный магнитный момент 4,451 μB/ячейку.",
        "results/wave27_rest/bl85_18ni300.txt: плотность 18Ni300 и LAVES_PHASE до/после "
        "поправки при 25/200/400/600 °C.",
        "Forti M. et al. npj Comput. Mater. 12 (2026) 161, doi:10.1038/s41524-026-02070-5: "
        "последовательность устойчивости Laves-фаз Fe2Mo C14–C36–C15, устойчивая — C14.",
    ],
    "source": {
        "источник": {
            "организация": "Sente Software Ltd., JMatPro 7",
            "название": "Molar_Volume.CDB — база физических свойств JMatPro 7, свойство M_V "
                        "(молярный объём), $VERSION V5 (January 2007)",
            "файл": "dbs/property/Molar_Volume.CDB, 445136 байт, sha256 "
                    "50530571441fb37f5d07c280fe36be030eeb3b529bae07e951fe1d55c688fcdc",
            "в_репозитории": "configs/jmatpro_properties/Molar_Volume.json (schema "
                             "thermogar-jmatpro-property-1, sha256 "
                             "d1e89d4b10807c8c2901127d3c37c6399ff080c799ad9068f07a49b6df22fd4b), "
                             "запись parameters: phase LAVES, constituents [[FE],[MO]], degree 0; "
                             "единицы M_V — m^3/mol",
            "что_взято": "M_V(LAVES,FE:MO;0) = +2*MVLAVFE+MVLAVMO = "
                         "2.20314E-5+1.0039523E-9*T+2.777E-14*T**2+8.5658E-18*T**3 м³/моль; "
                         "из CDB: PHASE LAVES U 2 2 1; FUN MVLAVFE=+6.5074E-6+440.0322E-12*T+"
                         "0.00976E-12*T**2; FUN MVLAVMO=+9.0166E-6+123.8879E-12*T+"
                         "0.00825E-12*T**2+8.5658E-18*T**3",
            "атрибуция": "JMatPro 7, Sente Software Ltd. (commercial physical-property databases "
                         "dbs/property/*.CDB). The right holder allowed use of the data in "
                         "ThermoGar with attribution in the user guide (JMatPro Reverse, "
                         "PERENOS_FUNKCIONALA.md, section 3). Коэффициенты скопированы без "
                         "изменений; нормализаций для этой записи нет.",
            "доступ": "данные JMatPro 7 уже введены в репозиторий волной 27-Б "
                      "(configs/jmatpro_properties/, tasks/WAVE27_B_REPORT.md §1); sha256 и "
                      "счётчики сверены с configs/jmatpro_properties/_manifest.json",
        },
        "структура": "PHASE LAVES U 2 2 1 — две подрешётки (2:1): эндмембер FE:MO = Fe2Mo, "
                     "C14 (MgZn2-type); это та же стехиометрия, что у LAVES_PHASE "
                     "(PHASE LAVES_PHASE % 2 2 1) и у DP(LAVES_PHASE,FE:MO) физической базы.",
        "пересчёт": "M(Fe2Mo) = 2·55,845 + 95,95 = 207,64 г/моль = 0,20764 кг/моль; "
                    "ρ(T) = M/Vm(T). При 298,15 K: Vm = 2,2333424e-5 м³/моль, ρ = 9297,28 кг/м³. "
                    "При 673,15 K: Vm = 2,2722407e-5, ρ = 9138,12. При 873,15 K: Vm = "
                    "2,2934875e-5, ρ = 9053,46 кг/м³. Эквивалентный объём ячейки C14 "
                    "(4 формулы): 148,35 Å³ при 25 °C против 147,00 Å³ у DFT и 149,58–150,80 Å³ "
                    "у эксперимента.",
        "неопределённость": "Это ОЦЕНКА модели JMatPro 7 (свойство M_V), а не прямое измерение. "
                            "Ориентиры: DFT C14 (Vasilyev 2021, WIEN2k FP-LAPW GGA-PBE, "
                            "spin-polarized): 9,38 г/см³ (JMatPro −0,9 %); экспериментальные "
                            "параметры решётки C14 из таблицы 1 статьи: V=149,579/150,802 Å³ "
                            "(комнатная T) → 9,22/9,15 г/см³ (JMatPro +0,8…1,6 %; база −5,6…−5,9 %); "
                            "V=150,573 Å³ при 1073 K → 9,16 г/см³. Старая запись базы 8675,1 кг/м³ "
                            "ниже DFT на 7,5 % и ниже JMatPro на 6,7 %.",
        "почему не формула базы": "DP(LAVES_PHASE,FE:MO)=0.66*D0BCC_FE+0.34*D0BCC_MO+DTFEBCC — "
                                  "арифметическая смесь плотностей элементов в ОЦК (0,66 и 0,34 — "
                                  "атомные доли Fe2Mo), а не объёмная модель соединения. Даже "
                                  "объёмно-аддитивная смесь тех же D0 (2·M_Fe/ρ_Fe + M_Mo/ρ_Mo) "
                                  "даёт только 8809 кг/м³ (−5,3 % к JMatPro): дело в самих D0(ОЦК), "
                                  "а не в способе смешения.",
    },
    "date": "2026-12-17",
    "wave": "27 (BL-85)",
    "user_message": (
        "Плотность конечного члена FE:MO фазы Лавеса посчитана по молярному объёму JMatPro 7 "
        "Molar_Volume.CDB для того же эндмембера LAVES FE:MO (Sente Software Ltd.; запись "
        "+2*MVLAVFE+MVLAVMO), а не по линейной формуле физической базы "
        "0,66·D0(Fe)+0,34·D0(Mo)+DTFEBCC. Это ОЦЕНКА модели JMatPro 7, не измерение: "
        "9297,3 кг/м³ при 25 °C, 9138,1 при 400 °C, 9053,5 при 600 °C против 8675,1 / 8553,2 / "
        "8481,6 кг/м³ у базы. JMatPro согласуется с открытым DFT-расчётом C14 Fe2Mo 9,38 г/см³ "
        "(Vasilyev 2021, doi:10.1088/1742-6596/1942/1/012017) и экспериментальными параметрами "
        "решётки ≈9,2 г/см³; расхождение базы 7,5 % — её референс DP. "
        "ρ(T) = 0,20764/(2,20314e-5 + 1,0039523e-9·T + 2,777e-14·T² + 8,5658e-18·T³) кг/м³. "
        "Коэффициенты — configs/jmatpro_properties/Molar_Volume.json; разбор — "
        "tasks/WAVE27_REST_REPORT.md, docs/DATABASES.md §8.9. Остальные конечные члены "
        "LAVES_PHASE (NI:MO, SI:MO) по-прежнему оценка по формуле базы. Чтобы считать строго по "
        "данным базы, снимите галочку «Применять поправки проекта ThermoGar к физической базе»."
    ),
}


def main() -> int:
    text = OVERRIDES.read_text(encoding="utf-8")
    document = json.loads(text)
    ids = [entry.get("id") for entry in document["overrides"]]
    if ENTRY_ID not in ids:
        # Вставляем запись текстом, чтобы не переформатировать json.dumps'ом
        # компактные массивы constituents у чужих записей (дифф был бы шумным).
        anchor = '\n  ],\n  "disable_how"'
        assert text.count(anchor) == 1, text.count(anchor)
        entry_text = json.dumps(ENTRY, ensure_ascii=False, indent=2)
        entry_text = "\n".join("    " + line for line in entry_text.splitlines())
        text = text.replace(anchor, ",\n" + entry_text + anchor, 1)
        print("запись добавлена; всего overrides:", len(document["overrides"]) + 1)
    else:
        print("запись уже есть — файл не меняется")

    document = json.loads(text)
    note = document["enabled_note"]
    addition = (
        " В волне 27 (BL-85) существующая запись базы DP(LAVES_PHASE,FE:MO) = "
        "0.66*D0BCC_FE+0.34*D0BCC_MO+DTFEBCC (8675,1 кг/м³ при 25 °C) заменена плотностью "
        "того же эндмембера по молярному объёму JMatPro 7 Molar_Volume.CDB — оценка модели, "
        "не измерение (9297,3 кг/м³ при 25 °C, 9053,5 при 600 °C); база занижала на 7,5 % "
        "против DFT C14 Fe2Mo 9,38 г/см³ (Vasilyev 2021)."
    )
    if "BL-85" not in note:
        old = json.dumps(note, ensure_ascii=False)
        new = json.dumps(note + addition, ensure_ascii=False)
        assert text.count(old) == 1, "enabled_note не найден дословно"
        text = text.replace(old, new, 1)
    assert json.loads(text)["overrides"][-1]["id"] == ENTRY_ID
    OVERRIDES.write_text(text, encoding="utf-8", newline="\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
