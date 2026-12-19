# -*- coding: utf-8 -*-
"""28-З: SFE чистых элементов — ΔG(FCC→HCP) из TDB + Vm(FCC) из 27-Б.

γ_SFE = coefficient * (G_HCP - G_FCC) / A_111,  A_111 = sqrt(3)*a^2*N_A/4.
Пишет JSON+txt.  Использует ленивый pycalphad (calculate в одной точке).
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "app"))

import thermogar_jmatpro_sfe as sfe  # noqa: E402
from thermogar_jmatpro_properties import phase_property  # noqa: E402

OUT = Path(__file__).resolve().parent.parent
DB = ROOT / "databases" / "jmatpro"

# (label, tdb, element, temperatures K)
CASES = [
    ("Ni", "Ni.tdb", "NI", [300.0, 500.0, 800.0, 1000.0, 1200.0, 1400.0]),
    ("Al", "Al.tdb", "AL", [300.0, 500.0, 700.0, 900.0]),
    ("Cu", "Solder.tdb", "CU", [300.0, 500.0, 800.0, 1000.0, 1200.0]),
    ("Ag", "Solder.tdb", "AG", [300.0, 500.0, 800.0, 1000.0, 1200.0]),
    ("Fe", "Fe.tdb", "FE", [1200.0, 1300.0, 1400.0, 1500.0]),  # austenite range
    ("Co", "Co.tdb", "CO", [300.0, 500.0, 800.0, 1000.0, 1200.0]),
    ("Ti", "Ti.tdb", "TI", [300.0, 500.0, 700.0, 900.0, 1100.0]),
]

rows = []
for label, tdb, el, temps in CASES:
    path = DB / tdb
    for t in temps:
        try:
            g_fcc, g_hcp = sfe.pure_gibbs_fcc_hcp(str(path), el, t)
            vm = phase_property("molar_volume", "FCC_A1", ({el: 1.0}, {"VA": 1.0}), t)
            vm_val = vm.value if vm.value is not None else None
            if vm_val is None:
                rows.append({"label": label, "T_K": t, "error": "no Vm FCC"})
                continue
            delta = g_hcp - g_fcc
            a = sfe.fcc_lattice_parameter_m(vm_val)
            area = sfe.molar_area_111_m2_per_mol(vm_val)
            rho = 1.0 / area
            g1 = sfe.sfe_from_gibbs(g_fcc, g_hcp, vm_val, coefficient=1.0)
            g2 = sfe.sfe_from_gibbs(g_fcc, g_hcp, vm_val, coefficient=2.0)
            rows.append({
                "label": label, "T_K": t,
                "g_fcc_j_mol": g_fcc, "g_hcp_j_mol": g_hcp, "delta_g_j_mol": delta,
                "vm_m3_mol": vm_val, "a_m": a, "area_111_m2_mol": area,
                "rho_mol_m2": rho,
                "gamma_coef1_mJ_m2": g1 * 1000.0,
                "gamma_coef2_mJ_m2": g2 * 1000.0,
            })
        except Exception as exc:  # noqa: BLE001
            rows.append({"label": label, "T_K": t, "error": f"{type(exc).__name__}: {exc}"})

result = {"description": "28-З SFE pure elements: DeltaG(fcc-hcp) and gamma", "rows": rows}
(OUT / "sfe_comparison.json").write_text(json.dumps(result, ensure_ascii=False, indent=2),
                                          encoding="utf-8")

lines = ["# 28-З SFE чистых элементов", "",
         "gamma(coef) = coef * (G_HCP-G_FCC)/A_111;  A_111 = sqrt(3)*a^2*N_A/4",
         ""]
for row in rows:
    if "error" in row:
        lines.append(f"{row['label']:4s} T={row['T_K']:7.2f} K  ERROR {row['error']}")
        continue
    lines.append(
        f"{row['label']:4s} T={row['T_K']:7.2f} K  dG={row['delta_g_j_mol']:10.1f} J/mol  "
        f"rho={row['rho_mol_m2']:.6e} mol/m2  "
        f"gamma(coef1)={row['gamma_coef1_mJ_m2']:8.2f}  gamma(coef2)={row['gamma_coef2_mJ_m2']:8.2f} mJ/m2")
(OUT / "sfe_comparison.txt").write_text("\n".join(lines), encoding="utf-8")
print("\n".join(lines))
