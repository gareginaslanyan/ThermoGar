# -*- coding: utf-8 -*-
"""Термодинамические примеры волны 27-Е (pycalphad, TDB JMatPro Ni.tdb).

Запуск из корня рабочего дерева::

    $env:PYTHONHASHSEED = '0'
    & 'D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe' -B -X utf8 results/wave27_e/scripts/thermo_examples.py

Что считается
-------------
* Чистый Ni: GM(FCC_A1) и GM(HCP_A3) при T; из разности и Vm FCC (27-Б)
  получается [В]-оценка SFE по ``thermogar_jmatpro_sfe.sfe_from_gibbs``.
* Ni–25 at.% Al (Ni3Al): GM FCC_A1 в неупорядоченном состоянии и
  GM GAMMA_PRIME в упорядоченном L1₂-состоянии (0.75-подрешётка Ni,
  0.25-подрешётка Al).  Из них:
      E_form(FCC)  = G_FCC(0.25) - 0.75 G_FCC(Ni) - 0.25 G_FCC(Al)
      E_form(L1₂)  = G_GP(0.25)  - 0.75 G_FCC(Ni) - 0.25 G_FCC(Al)
      E_ordering   = G_GP(0.25)  - G_FCC(0.25)
  E_form(FCC), E_form(L1₂) подставляются в ``apb_energy_111`` как p3, p4 —
  это НАША интерпретация двух безымянных double из dCalcAPBE [В].

``points`` в pycalphad ``calculate`` — полные доли по подрешёткам (в
порядке ``model.site_fractions``); для FCC_A1(AL,NI,VA) это
[y0_AL, y0_NI, y1_VA], для GAMMA_PRIME — [y0_AL,y0_NI,y1_AL,y1_NI].
Для чистого Ni удобно брать components ['NI','VA'] и pdens=1: одна точка.

Пишет ``results/wave27_e/thermo_examples.json``.
"""
from __future__ import annotations

import json
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "app"))

import numpy as np  # noqa: E402
from pycalphad import Database, calculate  # noqa: E402

import thermogar_jmatpro_sfe as sfe  # noqa: E402
from thermogar_jmatpro_properties import phase_property  # noqa: E402

TDB = ROOT / "databases" / "jmatpro" / "Ni.tdb"
OUT = ROOT / "results" / "wave27_e" / "thermo_examples.json"


def _gm(db, components, phase, temperature, points=None, pdens=1):
    kwargs = {"T": float(temperature), "P": 101325.0, "N": 1.0, "output": "GM"}
    if points is not None:
        kwargs["points"] = np.array(points, dtype=float)
    else:
        kwargs["pdens"] = pdens
    result = calculate(db, components, phase, **kwargs)
    values = np.asarray(result.GM.values, dtype=float).ravel()
    values = values[np.isfinite(values)]
    if values.size == 0:
        raise RuntimeError(f"no finite GM for {phase} {components} {temperature}")
    return float(values[0])


def main() -> None:
    started = time.time()
    db = Database(str(TDB))
    load_s = time.time() - started
    rows = []
    temps = (800.0, 1000.0, 1200.0, 1400.0)
    for temperature in temps:
        g_ni_fcc = _gm(db, ["NI", "VA"], "FCC_A1", temperature)
        g_ni_hcp = _gm(db, ["NI", "VA"], "HCP_A3", temperature)
        g_al_fcc = _gm(db, ["AL", "NI", "VA"], "FCC_A1", temperature,
                       points=[[1.0, 0.0, 1.0]])
        g_fcc25 = _gm(db, ["AL", "NI", "VA"], "FCC_A1", temperature,
                      points=[[0.25, 0.75, 1.0]])
        g_gp = _gm(db, ["AL", "NI", "VA"], "GAMMA_PRIME", temperature,
                   points=[[0.0, 1.0, 1.0, 0.0]])
        e_form_fcc = g_fcc25 - (0.75 * g_ni_fcc + 0.25 * g_al_fcc)
        e_form_gp = g_gp - (0.75 * g_ni_fcc + 0.25 * g_al_fcc)
        e_ordering = g_gp - g_fcc25
        w1, w2, w3 = sfe.apb_weights(["NI", "AL"], [0.75, 0.25], e_form_fcc, e_form_gp)
        apb = sfe.apb_energy_111(["NI", "AL"], [0.75, 0.25], e_form_fcc, e_form_gp)
        vm = phase_property("molar_volume", "FCC_A1", ({"NI": 1.0}, {"VA": 1.0}),
                            temperature).value
        sfe_ni = sfe.sfe_from_gibbs(g_ni_fcc, g_ni_hcp, float(vm))
        rows.append({
            "temperature_k": temperature,
            "g_fcc_ni_pure_j_mol": g_ni_fcc,
            "g_hcp_ni_pure_j_mol": g_ni_hcp,
            "g_fcc_al_pure_j_mol": g_al_fcc,
            "g_fcc_x_al_0p25_j_mol": g_fcc25,
            "g_gamma_prime_ordered_j_mol": g_gp,
            "energy_gamma_fcc_formation_j_mol": e_form_fcc,
            "energy_gamma_prime_formation_j_mol": e_form_gp,
            "ordering_energy_gp_minus_fcc_j_mol": e_ordering,
            "apb_w1_j_mol": w1,
            "apb_w2_j_mol": w2,
            "apb_w3_j_mol": w3,
            "apb_111_j_m2": apb,
            "molar_volume_fcc_ni_m3_mol": float(vm),
            "delta_g_hcp_minus_fcc_ni_j_mol": g_ni_hcp - g_ni_fcc,
            "sfe_pure_ni_j_m2_coefficient_1": sfe_ni,
        })
        print(temperature, "APB111", apb, "SFE_Ni", sfe_ni, flush=True)
    document = {
        "schema": "thermogar-wave27e-thermo-examples-1",
        "tdb": "databases/jmatpro/Ni.tdb",
        "pycalphad_version": __import__("pycalphad").__version__,
        "pythonhashseed": "0",
        "database_load_wall_s": load_s,
        "model": "FCC_A1 (2 sublattices, AL,NI:VA) and GAMMA_PRIME (0.75:0.25, AL,NI:AL,NI); "
                 "GM from calculate() at exact site fractions",
        "interpretation_warning": "E_form(FCC), E_form(L1₂) as p3,p4 of dCalcAPBE is OUR [В] "
                                  "assignment; JMatPro GUI was not run, its strength.in values "
                                  "and exact meaning of p3,p4 are not known",
        "rows": rows,
    }
    OUT.write_text(json.dumps(document, ensure_ascii=False, indent=1) + "\n",
                   encoding="utf-8", newline="\n")
    print("wrote", OUT, "in", round(time.time() - started, 1), "s")


if __name__ == "__main__":
    main()
