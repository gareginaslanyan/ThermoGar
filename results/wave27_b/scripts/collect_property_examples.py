# -*- coding: utf-8 -*-
"""Сводка контрольных чисел волны 27-Б (без pycalphad; только таблицы свойств).

Запуск из корня рабочего дерева:
    python -B -X utf8 results/wave27_b/scripts/collect_property_examples.py
Пишет results/wave27_b/property_examples.json и .txt.
"""
from __future__ import annotations

import json
import math
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "app"))
import thermogar_jmatpro_properties as jp  # noqa: E402

OUT = ROOT / "results" / "wave27_b"
PHASES = {
    "FCC_Al": ("FCC_A1", ({"AL": 1.0}, {"VA": 1.0})),
    "FCC_Ni": ("FCC_A1", ({"NI": 1.0}, {"VA": 1.0})),
    "BCC_Fe": ("BCC_A2", ({"FE": 1.0}, {"VA": 1.0})),
    "LIQ_Al": ("LIQUID", ({"AL": 1.0}, {"VA": 1.0})),
    "LIQ_Ni": ("LIQUID", ({"NI": 1.0}, {"VA": 1.0})),
    "LIQ_Ag": ("LIQUID", ({"AG": 1.0}, {"VA": 1.0})),
}
PROPS = ("thermal_conductivity", "viscosity", "surface_tension", "youngs_modulus",
         "bulk_modulus", "poissons_ratio", "molar_volume", "hall_petch")


def rows():
    obj = {"examples": []}
    for label, (phase, sites) in PHASES.items():
        for temperature in (300.0, 600.0, 900.0, 1000.0, 1100.0, 1800.0):
            if label == "LIQ_Ag" and temperature not in (1000.0, 1235.0):
                continue
            for prop in PROPS:
                try:
                    value = jp.phase_property(prop, phase, sites, temperature)
                except Exception as error:  # noqa: BLE001
                    continue
                if value.value is None:
                    continue
                row = {"state": label, "phase": phase, "T_K": temperature, "property": prop,
                       "value": value.value, "unit": value.unit, "coverage": value.coverage}
                obj["examples"].append(row)
    # liquid Ag surface tension at melting-like 1235 K (not in the loop above)
    for temperature in (1000.0, 1235.0):
        value = jp.phase_property("surface_tension", "LIQUID", PHASES["LIQ_Ag"][1], temperature)
        obj["examples"].append({"state": "LIQ_Ag", "phase": "LIQUID", "T_K": temperature,
                                "property": "surface_tension", "value": value.value,
                                "unit": value.unit, "coverage": value.coverage})
    # Excess variant for pure FCC Al / BCC Fe / FCC Ni at 300/600/900 K
    obj["thermal_excess_variant"] = []
    for label in ("FCC_Al", "FCC_Ni", "BCC_Fe"):
        phase, sites = PHASES[label]
        for temperature in (300.0, 600.0, 900.0):
            base = jp.phase_property("thermal_conductivity", phase, sites, temperature)
            exc = jp.phase_property("thermal_conductivity", phase, sites, temperature,
                                    thermal_excess=True)
            obj["thermal_excess_variant"].append({
                "state": label, "T_K": temperature, "par_part": base.value,
                "xpr_excess_part": exc.components["xpr_excess_part"],
                "full_with_excess": exc.value,
            })
    return obj


def main() -> int:
    obj = rows()
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "property_examples.json").write_text(
        json.dumps(obj, ensure_ascii=False, indent=1) + "\n", encoding="utf-8", newline="\n")
    lines = []
    wanted = {
        ("FCC_Al", 300.0), ("FCC_Al", 600.0), ("FCC_Al", 900.0),
        ("FCC_Ni", 300.0), ("FCC_Ni", 600.0), ("FCC_Ni", 900.0),
        ("BCC_Fe", 300.0), ("BCC_Fe", 600.0), ("BCC_Fe", 900.0),
        ("LIQ_Al", 1000.0), ("LIQ_Ni", 1800.0), ("LIQ_Ag", 1000.0), ("LIQ_Ag", 1235.0),
    }
    lines.append("Контрольные значения phase_property (по умолчанию: теплопроводность — PAR-база)")
    lines.append("state      T_K     property                  value           unit")
    for r in obj["examples"]:
        if (r["state"], r["T_K"]) in wanted:
            lines.append(f"{r['state']:9s} {r['T_K']:7.2f} {r['property']:24s} {r['value']:14.8g}  {r['unit']}")
    lines.append("")
    lines.append("Полный вариант теплопроводности FUN+PAR+XFN+XPR (thermal_excess=True), W/(m*K)")
    for r in obj["thermal_excess_variant"]:
        lines.append(f"{r['state']:9s} T={r['T_K']:6.1f}  PAR={r['par_part']:10.5f}  "
                     f"XPR-избыток={r['xpr_excess_part']:10.5f}  полный={r['full_with_excess']:10.5f}")
    # viscosity formula constants
    lines.append("")
    lines.append("Вязкость: η = A*exp(Q/(R*T)), R=8.31446261815324; A в мПа*с, Q в Дж/моль")
    for label, T in (("LIQ_Al", 1000.0), ("LIQ_Ni", 1800.0)):
        phase, sites = PHASES[label]
        v = jp.phase_property("viscosity", phase, sites, T)
        lines.append(f"{label} T={T}: eta={v.value:.8f} mPa*s, A={v.components['A_mPa_s']}, "
                     f"Q={v.components['Q_J_mol']}")
        lines.append(f"  check: {v.components['A_mPa_s']}*exp({v.components['Q_J_mol']}/(R*{T})) = "
                     f"{v.components['A_mPa_s']*math.exp(v.components['Q_J_mol']/(8.31446261815324*T)):.8f}")
    text = "\n".join(lines) + "\n"
    (OUT / "property_examples.txt").write_text(text, encoding="utf-8", newline="\n")
    print(text)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
