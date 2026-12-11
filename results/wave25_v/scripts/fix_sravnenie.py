"""Пересобрать сверку «до/после» без NaN-строк и перерисовать densities.txt.

Равновесия заново не считаются: берётся уже готовый `densities.json`, в
сверке фаз пропускаются строки, где плотности нет ни до, ни после (у 316L при
400-600 °C это HCP_A3: модель есть, но плотность не выдаётся).

Запуск:
    python -B -X utf8 results/wave25_v/scripts/fix_sravnenie.py
"""

from __future__ import annotations

import json
import math
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "results" / "wave25_v"
sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(ROOT / "app"))

import inventar_density as inventar  # noqa: E402


def main() -> int:
    densities = json.loads((OUT / "densities.json").read_text(encoding="utf-8"))
    report = json.loads((OUT / "inventar.json").read_text(encoding="utf-8"))
    total = 0
    for marka, item in densities["alloys"].items():
        for point in item["points"]:
            before = {row["phase"]: row for row in point["before"]["phases"]}
            diffs = []
            for row in point["after"]["phases"]:
                old = before.get(row["phase"])
                if old is None or old["density_kg_m3"] is None \
                        or row["density_kg_m3"] is None:
                    continue
                try:
                    old_value = float(old["density_kg_m3"])
                    new_value = float(row["density_kg_m3"])
                except (TypeError, ValueError):
                    continue
                if not (math.isfinite(old_value) and math.isfinite(new_value)):
                    continue
                delta = new_value - old_value
                diffs.append({"phase": row["phase"], "delta_kg_m3": delta,
                              "identical": delta == 0.0})
            point["unchanged_phase_models"] = diffs
            total += len(diffs)
            print(marka, round(point["T_K"], 2), "сверено фаз:", len(diffs),
                  "расхождений:", sum(not d["identical"] for d in diffs))
    (OUT / "densities.json").write_text(
        json.dumps(densities, ensure_ascii=False, indent=1), encoding="utf-8")
    inventar.write_text(report, densities)
    print("всего сверено:", total)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
