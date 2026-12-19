# -*- coding: utf-8 -*-
"""28-З: теплопроводность λ(T) — PAR-база против PAR+XFN/XPR (thermal_excess).

Без pycalphad: чистые металлы и 316L (состав FCC_A1 из 27-Б).  Пишет JSON+txt.
"""
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "app"))

from thermogar_jmatpro_properties import phase_property  # noqa: E402

OUT = Path(__file__).resolve().parent.parent

# Чистые металлы: (фаза, {элемент}, вторая подрешётка VA)
PURE = {
    "Al_FCC_A1": ("FCC_A1", ({"AL": 1.0}, {"VA": 1.0})),
    "Ni_FCC_A1": ("FCC_A1", ({"NI": 1.0}, {"VA": 1.0})),
    "Fe_BCC_A2": ("BCC_A2", ({"FE": 1.0}, {"VA": 1.0})),
    "Fe_FCC_A1": ("FCC_A1", ({"FE": 1.0}, {"VA": 1.0})),
    "Ti_HCP_A3": ("HCP_A3", ({"TI": 1.0}, {"VA": 1.0})),
    "Ti_BCC_A2": ("BCC_A2", ({"TI": 1.0}, {"VA": 1.0})),
}

TEMPS = [300.0, 373.15, 473.15, 573.15, 673.15, 773.15, 873.15, 973.15, 1073.15, 1173.15, 1273.15, 1373.15]

# Состав FCC_A1 316L из 27-Б (thermal_excess_diagnostic.json, равновесие 1100 °C)
S316L = (
    {"CR": 0.18532347400004973, "FE": 0.6427952742290873, "MN": 0.017641303350973265,
     "MO": 0.01544316057448937, "NI": 0.12431949920183812, "SI": 0.014477288643562247},
    {"C": 0.001066603323269921, "VA": 0.9989333966767301},
)


def lam(phase, sites, t, excess):
    r = phase_property("thermal_conductivity", phase, sites, t, thermal_excess=excess)
    return None if r.value is None else r.value


rows = []
for label, (phase, sites) in PURE.items():
    for t in TEMPS:
        try:
            base = lam(phase, sites, t, False)
            full = lam(phase, sites, t, True)
        except Exception as exc:  # noqa: BLE001
            base = full = f"ERR:{type(exc).__name__}"
        rows.append({"case": label, "T_K": t,
                     "par_W_mK": base, "par_xfn_xpr_W_mK": full})

for t in TEMPS:
    try:
        base = lam("FCC_A1", S316L, t, False)
        full = lam("FCC_A1", S316L, t, True)
    except Exception as exc:  # noqa: BLE001
        base = full = f"ERR:{type(exc).__name__}"
    rows.append({"case": "316L_FCC_A1", "T_K": t,
                 "par_W_mK": base, "par_xfn_xpr_W_mK": full})

result = {"description": "28-З thermal conductivity: PAR base vs PAR+XFN/XPR", "rows": rows}
(OUT / "thermal_conductivity_comparison.json").write_text(
    json.dumps(result, ensure_ascii=False, indent=2), encoding="utf-8")

lines = ["# 28-З λ(T) PAR vs PAR+XFN/XPR, W/(m*K)", ""]
cur = None
for row in rows:
    if row["case"] != cur:
        cur = row["case"]
        lines.append(f"\n## {cur}")
    b = row["par_W_mK"]
    f = row["par_xfn_xpr_W_mK"]
    if isinstance(b, float):
        lines.append(f"  T={row['T_K']:7.2f} K  PAR={b:9.4f}   PAR+XFN+XPR={f:9.4f}")
    else:
        lines.append(f"  T={row['T_K']:7.2f} K  PAR={b}  PAR+XFN+XPR={f}")
(OUT / "thermal_conductivity_comparison.txt").write_text("\n".join(lines), encoding="utf-8")
print("\n".join(lines))
