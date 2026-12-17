#!/usr/bin/env python3
"""BL-85: обновляет user_message записей NI:MO и SI:MO (числа 18Ni300 после замены FE:MO)."""
from __future__ import annotations

import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OVERRIDES = ROOT / "databases/physical/overrides/physical_data_v103.overrides.json"

NEW = {
    "laves-nimo-endmember": (
        "Плотность конечного члена NI:MO фазы Лавеса у 18Ni300 достроена ОЦЕНКОЙ, а не "
        "измерением: соединения Ni2Mo в структуре Лавеса не существует (реальное Ni2Mo — "
        "Pt2Mo), измеренной плотности у такого члена нет. Взята формула самой базы "
        "0,66·D0(Ni)+0,34·D0(Mo)+DTFEBCC = 9361,5 кг/м³ (при 25 °C). После замены FE:MO по "
        "JMatPro 7 (волна 27, BL-85) плотность сплава 18Ni300 при 25 °C равна 8232,0 кг/м³, "
        "это +1,63 % к паспортным 8,1 г/см³; остаточную разницу объясняет оценка NI:MO и "
        "SI:MO по формуле базы, а не измерение."
    ),
    "laves-simo-endmember": (
        "Плотность конечного члена SI:MO фазы Лавеса — ОЦЕНКА по формуле самой базы "
        "0,66·D0(Si)+0,34·D0(Mo)+DTFEBCC = 5015,4 кг/м³, а не измерение: «Si2Mo» в "
        "структуре Лавеса не существует, измеренной плотности у него нет. Вклад этого "
        "члена в плотность сплава 18Ni300 мал (вес 0,036); итоговая плотность сплава с "
        "достройкой 8232,0 кг/м³, +1,63 % к паспортным 8,1 г/см³, и разницу объясняет оценка."
    ),
}


def main() -> int:
    text = OVERRIDES.read_text(encoding="utf-8")
    document = json.loads(text)
    for entry in document["overrides"]:
        new = NEW.get(entry.get("id"))
        if new is None:
            continue
        old = entry["user_message"]
        old_quoted = json.dumps(old, ensure_ascii=False)
        new_quoted = json.dumps(new, ensure_ascii=False)
        assert text.count(old_quoted) == 1, entry["id"]
        text = text.replace(old_quoted, new_quoted, 1)
    document = json.loads(text)
    for entry in document["overrides"]:
        if entry.get("id") in NEW:
            assert entry["user_message"] == NEW[entry["id"]]
    OVERRIDES.write_text(text, encoding="utf-8", newline="\n")
    print("обновлены user_message:", ", ".join(NEW))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
