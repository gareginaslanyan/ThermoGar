"""29-Б: перебор всех 14 баз x 6 обращений к умолчаниям разделов.

Запуск до правки (main d2e33bc2) и после неё:
  python -B -X utf8 results/wave29_b/scripts/check_defaults.py \
      --app <путь к app> --out <json> [--show-keyerror]

``--app`` позволяет проверить исходный код main, не переключая worktree.
"""

from __future__ import annotations

import argparse
import json
import sys
import traceback
from pathlib import Path


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--app", default=str(Path("app").resolve()))
    parser.add_argument("--out", required=True)
    parser.add_argument("--show-keyerror", action="store_true")
    args = parser.parse_args()

    app = str(Path(args.app).resolve())
    sys.path.insert(0, app)
    import thermogar_app_texts as t

    dictionaries = {
        "BINARY_DIAGRAM_DEFAULTS": t.BINARY_DIAGRAM_DEFAULTS,
        "ISOPLETH_DEFAULTS": t.ISOPLETH_DEFAULTS,
        "TERNARY_DIAGRAM_DEFAULTS": t.TERNARY_DIAGRAM_DEFAULTS,
        "TERNARY_PHASE_MAP_DEFAULTS": t.TERNARY_PHASE_MAP_DEFAULTS,
        "SOLIDIFICATION_DEFAULTS": t.SOLIDIFICATION_DEFAULTS,
        "ENERGY_DEFAULTS": t.ENERGY_DEFAULTS,
    }
    rows = []
    for key in t.DATABASE_DEFINITIONS:
        row = {"database": key, "accesses": {}}
        for name, mapping in dictionaries.items():
            try:
                mapping[key]
                row["accesses"][name] = "ok"
            except Exception as error:  # noqa: BLE001 - фиксируем класс и текст
                row["accesses"][name] = f"{type(error).__name__}: {error}"
        rows.append(row)

    report = {
        "app": app,
        "texts_module": str(Path(t.__file__).resolve()),
        "python": sys.version,
        "access_count": len(rows) * len(dictionaries),
        "rows": rows,
    }
    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(
        json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    failing = [
        row["database"]
        for row in rows
        if any(value != "ok" for value in row["accesses"].values())
    ]
    missing = sum(
        value != "ok" for row in rows for value in row["accesses"].values()
    )
    print(
        f"app={app} databases={len(rows)} dictionaries={len(dictionaries)} "
        f"accesses={len(rows) * len(dictionaries)} "
        f"failing_databases={failing} missing_pairs={missing}"
    )
    if args.show_keyerror:
        try:
            t.ENERGY_DEFAULTS["jm_fe"]
        except KeyError:
            traceback.print_exc()
    return 1 if missing else 0


if __name__ == "__main__":
    raise SystemExit(main())
