# -*- coding: utf-8 -*-
"""Диагностика: PAR-база против PAR+XFN+XPR для состава FCC_A1 из 316L @1100°C.

Читает results/wave27_b/equilibrium_316l_properties.json (подрешёточные доли
FCC_A1 при 1373.15 K) и считает теплопроводность при нескольких T.
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "app"))
import thermogar_jmatpro_properties as jp  # noqa: E402

HERE = ROOT / "results" / "wave27_b"


def main() -> int:
    eq = json.loads((HERE / "equilibrium_316l_properties.json").read_text("utf-8"))
    point = next(p for p in eq["points"] if abs(p["temperature_k"] - 1373.15) < 1e-6)
    fcc = next(p for p in point["phases"] if p["phase"] == "FCC_A1")
    sites = tuple(fcc["site_fractions"])
    rows = []
    for temperature in (300.0, 373.15, 500.0, 773.15, 1073.15, 1173.15, 1373.15):
        base = jp.phase_property("thermal_conductivity", "FCC_A1", sites, temperature)
        full = jp.phase_property("thermal_conductivity", "FCC_A1", sites, temperature,
                                 thermal_excess=True)
        rows.append({"T_K": temperature, "T_C": temperature - 273.15,
                     "par_base_W_mK": base.value,
                     "xpr_excess_W_mK": full.components["xpr_excess_part"],
                     "par_plus_xfn_xpr_W_mK": full.value})
    payload = {
        "description": "FCC_A1 composition of 316L from wave27_b equilibrium at 1100 C; "
                       "base PAR thermal conductivity vs optional XFN/XPR excess layer",
        "sites": list(sites),
        "rows": rows,
    }
    (HERE / "thermal_excess_diagnostic.json").write_text(
        json.dumps(payload, ensure_ascii=False, indent=1) + "\n", encoding="utf-8", newline="\n")
    for row in rows:
        print(f"T={row['T_K']:7.2f} K ({row['T_C']:6.1f} C): PAR={row['par_base_W_mK']:8.3f} "
              f"XPR={row['xpr_excess_W_mK']:8.3f} FULL={row['par_plus_xfn_xpr_W_mK']:8.3f}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
