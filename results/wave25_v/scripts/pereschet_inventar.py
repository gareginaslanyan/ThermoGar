"""Пересчитать инвентарь с учётом статуса «оценка эндмемберов модели».

`inventar_density.py` делит фазы на «прямая / связанная / без модели»; после
волны 25-В у `mc_fe` появился статус `estimated` (LAVES_PHASE достроена
оценкой), и сумма перестала сходиться. Скрипт пересчитывает counts по уже
готовому `inventar.json` и перерисовывает `inventar.txt`, ничего не считая
заново.
"""

from __future__ import annotations

import json
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "results" / "wave25_v"


def main() -> int:
    report = json.loads((OUT / "inventar.json").read_text(encoding="utf-8"))
    lines = [
        "Волна 25-В (BL-50). Инвентарь фаз без модели плотности",
        "Физическая база: physical_data_v103.pdb (байты не менялись)",
        "",
        "Фазы по трём отгружаемым термодинамическим базам:",
        f"{'база':6} {'фаз':>5} {'прямая':>7} {'оценка':>7} {'связанная':>10} "
        f"{'без модели':>11} {'доля без модели, %':>18}",
    ]
    for key, item in report["databases"].items():
        counts = Counter(row["quality"] for row in item["rows"])
        estimated = counts.get("estimated", 0)
        lines.append(
            f"{key:6} {item['phases_total']:5d} "
            f"{counts.get('direct', 0):7d} {estimated:7d} "
            f"{counts.get('inherited', 0) + counts.get('structural', 0):10d} "
            f"{counts.get('missing', 0):11d} "
            f"{100.0 * counts.get('missing', 0) / item['phases_total']:18.1f}")
    for key, item in report["databases"].items():
        lines.append("")
        missing = [row["phase"] for row in item["rows"] if row["quality"] == "missing"]
        estimated = [row["phase"] for row in item["rows"] if row["quality"] == "estimated"]
        lines.append(f"Без модели плотности, база {key} ({len(missing)}):")
        lines.append("  " + ", ".join(missing))
        if estimated:
            lines.append(
                "Оценка эндмемберов модели (поправка проекта ThermoGar), база "
                f"{key}: " + ", ".join(estimated))
    (OUT / "inventar.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("\n".join(lines[:12]))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
