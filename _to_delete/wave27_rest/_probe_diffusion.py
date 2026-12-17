#!/usr/bin/env python3
"""Черновой зонд: пары D0/Q JMatPro и D при одной T."""
from __future__ import annotations

import json
import math
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
R = 8.3144


def main() -> int:
    data = json.loads(
        (ROOT / "configs/jmatpro_creep/diffusion.json").read_text(encoding="utf-8")
    )
    for structure, entries in data["structures"].items():
        print("==", structure, len(entries))
        for element, v in entries.items():
            d0 = v["D0"]["value"]
            q = v["Q"]["value"]
            d800 = d0 * math.exp(-q / (R * 1073.15))
            print(
                f"   {element:3s} D0={d0:.4g} Q={q:.6g} "
                f"D(800C)={d800:.4e} lnD0={math.log(d0):.4f}"
            )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
