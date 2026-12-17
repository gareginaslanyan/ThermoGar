# -*- coding: utf-8 -*-
"""Контрольные числа flow stress JMatPro 7 (волна 27-Д).

Запуск из корня рабочего дерева::

    $env:PYTHONHASHSEED='0'
    & 'D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe' -B -X utf8 results/wave27_d/scripts/demo_flow.py

Скрипт читает только сохранённые конфиги/равновесие 27-Б и пишет
``results/wave27_d/examples.json|txt``.  pycalphad и exe не запускаются.
"""
from __future__ import annotations

import json
import math
import sys
from pathlib import Path

HERE = Path(__file__).resolve()
ROOT = HERE.parents[3]
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))
import thermogar_jmatpro_flow as fl  # noqa: E402
from thermogar_jmatpro_creep import elastic_moduli_from_27b  # noqa: E402

EQ = ROOT / "results" / "wave27_b" / "equilibrium_316l_properties.json"
OUT_JSON = ROOT / "results" / "wave27_d" / "examples.json"
OUT_TXT = ROOT / "results" / "wave27_d" / "examples.txt"


def load_point(T: float):
    eq = json.loads(EQ.read_text("utf-8"))
    point = next(p for p in eq["points"] if abs(float(p["temperature_k"]) - T) < 1e-6)
    matrix = next(p for p in point["phases"] if p["phase"] == "FCC_A1")
    props = point["phase_properties"][point["phases"].index(matrix)]["properties"]
    total_precip = sum(float(p["phase_fraction"]) for p in point["phases"]
                       if p["phase"] != "FCC_A1")
    return point, matrix, props, total_precip


def state_316l(T: float):
    _, matrix, props, total = load_point(T)
    sites = matrix["site_fractions"]
    ss = fl.solid_solution_flow_stress("FCC_A1", sites)
    elements = list(sites[0])
    fractions = [sites[0][e] for e in elements]
    terms = fl.solid_solution_terms("FCC-FE", elements, fractions)
    sigma_ht = fl.high_temperature_solid_solution_strength(
        T, ss.sigma_mpa, "FCC-FE", elements, fractions)
    E = props["youngs_modulus"]["value"]
    state = {
        "temperature_k": T,
        "temperature_c": T - 273.15,
        "phases": [{"phase": p["phase"], "phase_fraction": p["phase_fraction"]}
                   for p in load_point(T)[0]["phases"]],
        "fcc_site_fractions": sites,
        "rt_solid_solution_flow_stress_MPa": ss.sigma_mpa,
        "rt_cef_matched_parameters": ss.matched_parameters,
        "dHTSol_terms": {"alpha": terms.alpha, "beta_MPa": terms.beta_mpa,
                         "AE_J_mol": terms.activation_j_mol,
                         "weight_sum": terms.weight_sum,
                         "pure_fe_override": terms.pure_fe_override},
        "high_temperature_strength_MPa": sigma_ht,
        "E_GPa": E,
        "nu": props["poissons_ratio"]["value"],
    }
    r = fl.flow_stress_ddg("Austenitic Stainless Steel", sigma_ht, E, T,
                           0.1, 3.33e-5)
    state["ddg_at_eps_0.1_ref_rate"] = {
        "sigma_MPa": r.sigma_mpa, "n": r.n, "n0": r.n0, "K_MPa": r.K_mpa,
        "m": r.m, "elastic_strain": r.elastic_strain,
        "fracture_strain": r.fracture_strain,
        "above_fracture": r.above_fracture_strain,
    }
    composition = {str(k).upper(): float(v) for k, v in sites[0].items()}
    moduli = elastic_moduli_from_27b("FCC_A1", sites, T)
    kwargs = dict(sfe_J_m2=0.05, E_GPa=moduli.E_GPa, G_GPa=moduli.G_GPa,
                  matrix_fraction=float(matrix["phase_fraction"]),
                  total_precip_fraction=total,
                  material_type="Austenitic Stainless Steel")
    ddc_ref = fl.ddc_stress_from_rate("FCC-FE", T, 3.33e-5, composition, **kwargs)
    state["ddc_at_ref_rate"] = {"sigma_MPa": ddc_ref.sigma_mpa,
                                 "iterations": ddc_ref.iterations}
    ctrl = fl.controlling_strength(sigma_ht, ddc_ref.sigma_mpa)
    state["controlling_at_yield"] = {"sigma_MPa": ctrl.sigma_mpa,
                                     "mechanism": ctrl.mechanism,
                                     "deform_MPa": sigma_ht,
                                     "creep_MPa": ddc_ref.sigma_mpa}
    ctrl_flow = fl.controlling_strength(r.sigma_mpa, ddc_ref.sigma_mpa)
    state["controlling_flow_eps0.1"] = {"sigma_MPa": ctrl_flow.sigma_mpa,
                                        "mechanism": ctrl_flow.mechanism,
                                        "deform_MPa": r.sigma_mpa,
                                        "creep_MPa": ddc_ref.sigma_mpa}
    return state, composition, kwargs


def main() -> None:
    out: dict = {"attribution": "JMatPro 7 data; see configs/jmatpro_flow/_manifest.json",
                 "note": "SFE=0.05 J/m2 and sigma_p=0 are explicit TEST inputs, not 316L properties"}
    # 1. Pure Fe dHTSol: BCC-FE override
    terms_fe = fl.solid_solution_terms("BCC-FE", ["Fe"], [1.0])
    ht_fe = fl.high_temperature_solid_solution_strength(1000.0, 300.0, "BCC-FE",
                                                         ["Fe"], [1.0])
    out["pure_fe_bcc_1000K_ref300"] = {
        "terms": {"alpha": terms_fe.alpha, "beta_MPa": terms_fe.beta_mpa,
                  "AE_J_mol": terms_fe.activation_j_mol,
                  "pure_fe_override": terms_fe.pure_fe_override},
        "high_temperature_strength_MPa": ht_fe,
        "rt_solid_solution_flow_stress_MPa": fl.solid_solution_flow_stress(
            "BCC_A2", [{"FE": 1.0}, {"VA": 1.0}]).sigma_mpa,
    }
    # 2. 316L states
    state1100, comp1100, kw1100 = state_316l(1373.15)
    state900, comp900, kw900 = state_316l(1173.15)
    out["316l_1100C"] = state1100
    out["316l_900C"] = state900
    # 3. DDG curve at 900C (strain scan, ref rate), sigma02 from dHTSol
    sig = state900["high_temperature_strength_MPa"]
    E = state900["E_GPa"]
    curve = []
    for eps in (0.0, 0.0002, 0.0005, 0.0007065082579503573, 0.001, 0.002,
                0.005, 0.01, 0.02, 0.05, 0.1, 0.2, 0.3, 0.4, 0.47238740350884045,
                0.6):
        r = fl.flow_stress_ddg("Austenitic Stainless Steel", sig, E, 1173.15,
                               eps, 3.33e-5)
        curve.append({"strain": eps, "sigma_MPa": r.sigma_mpa,
                      "elastic": r.elastic, "above_fracture": r.above_fracture_strain})
    out["ddg_strain_scan_316l_900C"] = curve
    # 4. rate scan at eps=0.1
    scan = []
    for rate in (3.33e-5, 1e-4, 1e-3, 1e-2, 0.1, 1.0, 100.0):
        r = fl.flow_stress_ddg("Austenitic Stainless Steel", sig, E, 1173.15,
                               0.1, rate)
        scan.append({"strain_rate_per_s": rate, "sigma_MPa": r.sigma_mpa})
    out["ddg_rate_scan_316l_900C"] = scan
    # 5. DDC inversion control: sigma=100 MPa -> 27-В rate at 900C and 1100C
    check = {}
    for label, T, state, comp, kw in (("900C", 1173.15, state900, comp900, kw900),
                                       ("1100C", 1373.15, state1100, comp1100, kw1100)):
        from thermogar_jmatpro_creep import creep_rate
        r100 = creep_rate("FCC-FE", T, 100.0, comp, **kw)
        inv = fl.ddc_stress_from_rate("FCC-FE", T, r100.rate_per_s, comp, **kw)
        check[label] = {"creep_rate_at_100MPa_per_s": r100.rate_per_s,
                        "inverted_sigma_MPa": inv.sigma_mpa,
                        "iterations": inv.iterations}
    out["ddc_inversion_control"] = check
    # 6. fcreep variant
    out["fcreep_true_stress_316l_900C_eps0.1"] = fl.fcreep_true_stress(
        "Austenitic Stainless Steel", sig, E, 1173.15, 0.1)
    OUT_JSON.write_text(json.dumps(out, ensure_ascii=False, indent=1) + "\n",
                        encoding="utf-8", newline="\n")
    lines = []
    lines.append("JMatPro 7 flow stress (wave 27-D): examples")
    lines.append("Attribution: JMatPro 7, Sente Software Ltd.; see configs/jmatpro_flow/_manifest.json")
    lines.append("SFE=0.05 J/m2 and sigma_p=0 are TEST inputs for DDC, not 316L properties.")
    lines.append("")
    lines.append("pure Fe BCC-FE, T=1000 K, reference strength 300 MPa:")
    lines.append(f"  terms alpha={terms_fe.alpha} beta={terms_fe.beta_mpa} MPa "
                 f"AE={terms_fe.activation_j_mol} J/mol override={terms_fe.pure_fe_override}")
    lines.append(f"  dHTSol sigma={ht_fe:.9f} MPa; RT F_S(BCC_A2,Fe:VA)="
                 f"{out['pure_fe_bcc_1000K_ref300']['rt_solid_solution_flow_stress_MPa']} MPa")
    lines.append("")
    for label, st in (("316L 900 C", state900), ("316L 1100 C", state1100)):
        lines.append(f"{label} (equilibrium 27-B, FCC_A1):")
        lines.append(f"  F_S CEF sum = {st['rt_solid_solution_flow_stress_MPa']:.9f} MPa "
                     f"({st['rt_cef_matched_parameters']} terms)")
        t = st["dHTSol_terms"]
        lines.append(f"  dHTSol alpha={t['alpha']:.12g} beta={t['beta_MPa']:.12g} MPa "
                     f"AE={t['AE_J_mol']:.12g} J/mol weight_sum={t['weight_sum']:.12g}")
        lines.append(f"  dHTSol sigma_y(T) = {st['high_temperature_strength_MPa']:.9f} MPa; "
                     f"E = {st['E_GPa']:.9f} GPa")
        d = st["ddg_at_eps_0.1_ref_rate"]
        lines.append(f"  DDG eps=0.1 rate=3.33e-5: sigma={d['sigma_MPa']:.9f} MPa, "
                     f"n={d['n']:.12g}, n0={d['n0']:.12g}, K={d['K_MPa']:.9f} MPa, "
                     f"eps_el={d['elastic_strain']:.12g}, eps_f={d['fracture_strain']:.12g}")
        dd = st["ddc_at_ref_rate"]
        cy = st["controlling_at_yield"]
        cf = st["controlling_flow_eps0.1"]
        lines.append(f"  DDC creep strength at rate=3.33e-5: {dd['sigma_MPa']:.9f} MPa")
        lines.append(f"  controlling at yield: {cy['mechanism']} -> {cy['sigma_MPa']:.9f} MPa")
        lines.append(f"  controlling at eps=0.1: {cf['mechanism']} -> {cf['sigma_MPa']:.9f} MPa")
        lines.append("")
    lines.append("DDG strain scan, 316L 900 C, rate=3.33e-5:")
    for item in curve:
        lines.append(f"  eps={item['strain']:.12g} sigma={item['sigma_MPa']:.9f} MPa "
                     f"elastic={item['elastic']} above_fracture={item['above_fracture']}")
    lines.append("")
    lines.append("DDG rate scan, 316L 900 C, eps=0.1:")
    for item in scan:
        lines.append(f"  rate={item['strain_rate_per_s']:.6g} sigma={item['sigma_MPa']:.9f} MPa")
    lines.append("")
    for label, item in check.items():
        lines.append(f"DDC inversion {label}: rate(100 MPa)={item['creep_rate_at_100MPa_per_s']:.12g} "
                     f"-> sigma={item['inverted_sigma_MPa']:.9f} MPa ({item['iterations']} iterations)")
    lines.append(f"fcreep 6-arg true stress (316L 900C, eps=0.1): "
                 f"{out['fcreep_true_stress_316l_900C_eps0.1']:.9f} MPa")
    OUT_TXT.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
    print("wrote", OUT_JSON, OUT_TXT)


if __name__ == "__main__":
    main()
