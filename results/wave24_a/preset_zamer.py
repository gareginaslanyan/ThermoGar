"""24-А, шаг 2: замер автонабора фаз против рукописных быстрых наборов.

Отвечает на вопрос задания числами: можно ли вывести рукописный быстрый набор
из самой базы. Считает для каждой базы: сколько фаз объявлено, сколько в
рукописном наборе, каким был бы автонабор (все фазы, кроме исключённых
паспортом), является ли рукописный набор его подмножеством и какие фазы
рукописный набор выбрасывает.

Запуск:

    python results/wave24_a/preset_zamer.py
"""

from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

from pycalphad import Database  # noqa: E402

import thermogar_database_catalog as catalog  # noqa: E402
import thermogar_phase_preset as presets_module  # noqa: E402


def main() -> int:
    passports = catalog.load_catalog(ROOT)
    overrides = json.loads(
        (ROOT / "configs" / "phase_presets.json").read_text(encoding="utf-8")
    )
    lines: list[str] = []
    summary: dict[str, object] = {}
    for key, passport in passports.items():
        database = Database.from_file(ROOT / passport.relative_path)
        phases = sorted({name.upper() for name in database.phases})
        auto = presets_module.auto_preset(passport, phases)
        override = [str(name).upper() for name in overrides.get(key, [])]
        inside = set(override) <= set(auto)
        dropped = sorted(set(auto) - set(override))
        summary[key] = {
            "phases_total": len(phases),
            "override_count": len(override),
            "auto_count": len(auto),
            "override_is_subset": inside,
            "dropped_by_override": len(dropped),
            "override_missing_in_base": sorted(set(override) - set(phases)),
        }
        lines.append(f"--- {key}")
        lines.append(f"фаз в базе: {len(phases)}; рукописный набор: {len(override)}; "
                     f"автонабор: {len(auto)}; рукописный ⊆ автонабор: {inside}")
        lines.append(f"рукописный набор выбрасывает: {len(dropped)}")
        lines.append("  " + ", ".join(dropped))
        missing = sorted(set(override) - set(phases))
        lines.append(f"в наборе есть, а в базе нет: {missing if missing else 'нет'}")
        lines.append("")
    (HERE / "preset_zamer.txt").write_text("\n".join(lines), encoding="utf-8")
    (HERE / "preset_zamer.json").write_text(
        json.dumps(summary, ensure_ascii=False, indent=2), encoding="utf-8"
    )
    for key, item in summary.items():
        print(f"{key}: фаз {item['phases_total']}, набор {item['override_count']}, "
              f"авто {item['auto_count']}, подмножество {item['override_is_subset']}, "
              f"выброшено {item['dropped_by_override']}, лишних в наборе "
              f"{len(item['override_missing_in_base'])}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
