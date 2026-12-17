#!/usr/bin/env python3
"""BL-85. Плотность эндмембера LAVES_PHASE FE:MO: база, JMatPro 7, DFT, кристаллография.

Читает только лежащие в репозитории данные:
  * configs/jmatpro_properties/Molar_Volume.json (+ _manifest.json) — M_V;
  * databases/physical/original/physical_data_v103.pdb — выражение базы;
  * databases/physical/overrides/physical_data_v103.overrides.json — если запись
    BL-85 уже внесена, сверяет её с пересчётом;
  * (вне репозитория, необязательно) полный property_cdb_full.json — сырые
    строки PHASE/PAR для цитаты.

Числа литературы берутся из открытой статьи Vasilyev 2021 (DOI ниже),
которая читалась в этой волне: таблица 1 (a, c, V, эксперимент и расчёт) и
таблица 2 (магнитные моменты).

Запуск (из корня дерева):
    python -B -X utf8 results/wave27_rest/scripts/bl85_fe2mo.py
"""

from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "results/wave27_rest"
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

from thermogar_physical import PhysicalDensityDatabase  # noqa: E402

FULL_CDB = Path(r"D:\Pets\JMatPro Reverse\extract\json\property_cdb_full.json")
PDB = ROOT / "databases/physical/original/physical_data_v103.pdb"
OVERRIDES = ROOT / "databases/physical/overrides/physical_data_v103.overrides.json"
MOLAR = {"FE": 55.845, "MO": 95.95, "CR": 51.996, "NB": 92.906, "TI": 47.867, "W": 183.84}
D0 = {"CR": "D0BCC_CR", "FE": "D0BCC_FE", "MO": "D0BCC_MO", "NB": "D0BCC_NB",
      "TI": "D0HCP_TI", "W": "D0BCC_W"}
NA = 6.02214076e23
TEMPERATURES_C = [25, 100, 200, 300, 400, 500, 600]

# Vasilyev 2021, таблица 1 (a, c в Å, V в Å³) и таблица 2 (магнитные моменты).
VASILYEV = {
    "doi": "10.1088/1742-6596/1942/1/012017",
    "citation": "Vasilyev D. // J. Phys.: Conf. Ser. 1942 (2021) 012017",
    "method": "WIEN2k, FP-LAPW, GGA-PBE, spin-polarized; RMT(Fe)=2.05, RMT(Mo)=2.15, RKmax=9; "
              "12-атомная ячейка C14 (P63/mmc, hP12: 8 Fe + 4 Mo); k-сетка 13x13x6; "
              "силы < 0.005 эВ/Å, напряжение < 0.02 ГПа, SCF 5e-6 эВ/атом",
    "phase": "C14, MgZn2-type, P63/mmc, hP12; Fe 2a + Fe 6h, Mo 4f",
    "this_work": {"a_A": 4.672, "c_A": 7.775, "c_over_a": 1.664, "V_A3": 147.004, "dH_kJ_mol": -2.210},
    "experiment": [
        {"ref": "[14] Wang X M et al. 2019 J. Phase Equilib. Diffus. 40 413-422",
         "a_A": 4.73, "c_A": 7.72, "c_over_a": 1.632, "V_A3": 149.579},
        {"ref": "[7] Pavlu J, Sob M 2012 J. Min. Metall. Sect. B-Metall. 48(3) 395-401",
         "a_A": 4.745, "c_A": 7.734, "c_over_a": 1.630, "V_A3": 150.802},
        {"ref": "[13] Eumann M, Sauthoff G, Palm M 2008 Intermetallics 16 706-716 (T=1073 K, 1500 h)",
         "a_A": 4.731, "c_A": 7.768, "c_over_a": 1.642, "V_A3": 150.573},
    ],
    "other_calculations": [
        {"ref": "[7] Pavlu, Sob", "a_A": 4.682, "c_A": 7.560, "c_over_a": 1.615, "V_A3": 143.551},
        {"ref": "[6] Lejaeghere et al.", "a_A": 4.659, "c_A": 7.743, "c_over_a": 1.662, "V_A3": 145.585},
        {"ref": "[5] Rajkumar, Hari Kumar", "a_A": 4.669, "c_A": 7.793, "c_over_a": 1.669, "V_A3": 147.124,
         "dH_kJ_mol": -0.714},
        {"ref": "[16] Guillerment (assessment)", "a_A": 4.744, "c_A": 7.725, "c_over_a": 1.628, "V_A3": 150.563},
    ],
    "magnetic_moment_total_uB_cell": 4.451,
    "magnetic_moments_uB": {"Fe_2a": -1.241, "Fe_6h": 1.195, "Mo_4f": -0.034},
    "density_stated_g_cm3": 9.38,
}


def poly_value(coeffs: list[list[float]], temperature_k: float) -> float:
    return sum(float(c) * float(temperature_k) ** int(k) for k, c in coeffs)


def rho_fractional(volume_a3: float) -> float:
    """ρ ячейки C14 (8 Fe + 4 Mo) по объёму ячейки, кг/м³."""
    mass_cell_kg = (8 * MOLAR["FE"] + 4 * MOLAR["MO"]) * 1e-3 / NA
    return mass_cell_kg / (volume_a3 * 1e-30)


def main() -> int:
    table = json.loads(
        (ROOT / "configs/jmatpro_properties/Molar_Volume.json").read_text(encoding="utf-8")
    )
    manifest = json.loads(
        (ROOT / "configs/jmatpro_properties/_manifest.json").read_text(encoding="utf-8")
    )
    molar_manifest = next(p for p in manifest["properties"] if p["name"] == "Molar_Volume")
    functions = {f["name"]: f for f in table["functions"]}
    par = next(
        p for p in table["parameters"]
        if p.get("phase") == "LAVES" and p["constituents"] == [["FE"], ["MO"]]
    )
    coeffs = par["polynomial"]
    # Полином записи обязан быть 2*MVLAVFE + MVLAVMO (так он и записан в CDB).
    fe_c = functions["MVLAVFE"]["polynomial"]
    mo_c = functions["MVLAVMO"]["polynomial"]
    rebuilt = [0.0] * 4
    for k, c in fe_c:
        rebuilt[int(k)] += 2.0 * float(c)
    for k, c in mo_c:
        rebuilt[int(k)] += float(c)
    rebuilt_ok = all(
        abs(float(coeffs[i][1]) - rebuilt[i]) <= 1e-18 * max(1.0, abs(rebuilt[i]))
        for i in range(4)
    )

    # Сырые строки CDB — для цитаты (файл вне репозитория, необязателен).
    raw_phase = raw_par = None
    if FULL_CDB.is_file():
        full = json.loads(FULL_CDB.read_text(encoding="utf-8"))
        mvf = full["Molar_Volume"]
        for phase in mvf.get("PHASE", []):
            if str(phase.get("name", "")).upper() == "LAVES":
                raw_phase = phase.get("raw")
        for item in mvf.get("PAR", []):
            if str(item.get("phase", "")).upper() == "LAVES" and str(item.get("constituent", "")).upper() == "FE:MO":
                raw_par = item

    # Запись проекта BL-85 (должна быть внесена в overrides файл).
    overrides_doc = json.loads(OVERRIDES.read_text(encoding="utf-8"))
    entry = next((e for e in overrides_doc["overrides"] if e.get("id") == "laves-femo-jmatpro-molar-volume"), None)

    pdb_plain = PhysicalDensityDatabase(PDB, overrides=None)
    pdb_fix = PhysicalDensityDatabase(PDB)  # с файлом поправок (BL-85 уже внесён)
    new_params = [
        p for p in pdb_fix.parameters_by_phase["LAVES_PHASE"]
        if p.constituent_array == (("FE",), ("MO",))
    ]
    explained = {
        "base_expression": "0.66*D0BCC_FE+0.34*D0BCC_MO+DTFEBCC",
        "new_expression": new_params[-1].expression if new_params else None,
    }

    mass_fraction_mol = (2 * MOLAR["FE"] + MOLAR["MO"]) * 1e-3  # кг на моль Fe2Mo
    rows = []
    for tc in TEMPERATURES_C:
        tk = tc + 273.15
        vm = poly_value(coeffs, tk)
        rho_jm = mass_fraction_mol / vm
        old = pdb_plain.expression("0.66*D0BCC_FE+0.34*D0BCC_MO+DTFEBCC").evaluate(
            tk, pdb_plain.function_value
        )
        new_model = pdb_fix.parameter_value(new_params[-1], tk) if new_params else None
        rows.append({
            "T_C": tc, "T_K": tk, "Vm_m3_per_mol": vm,
            "rho_jmatpro_kg_m3": rho_jm,
            "rho_base_kg_m3": old,
            "delta_jm_minus_base_kg_m3": rho_jm - old,
            "delta_jm_minus_base_pct": 100.0 * (rho_jm / old - 1.0),
            "rho_model_override_kg_m3": new_model,
        })

    # Объём ячейки C14, эквивалентный молярному объёму JMatPro: 4 формульные единицы.
    cell_volume_jm_25 = 4.0 * rows[0]["Vm_m3_per_mol"] / NA * 1e30

    # Литература: проверяем арифметику по a, c и по V из таблицы 1.
    dft = VASILYEV["this_work"]
    dft_volume_from_ac = dft["a_A"] ** 2 * dft["c_A"] * (3.0 ** 0.5) / 2.0
    dft_rho_from_v = rho_fractional(dft["V_A3"])
    dft_rho_from_ac = rho_fractional(dft_volume_from_ac)
    exp_rows = []
    for item in VASILYEV["experiment"]:
        v_from_ac = item["a_A"] ** 2 * item["c_A"] * (3.0 ** 0.5) / 2.0
        exp_rows.append({
            **item,
            "V_from_ac_A3": v_from_ac,
            "rho_from_V_kg_m3": rho_fractional(item["V_A3"]),
            "rho_from_ac_kg_m3": rho_fractional(v_from_ac),
        })
    exp_rho_v = [r["rho_from_V_kg_m3"] for r in exp_rows]
    exp_rho_ac = [r["rho_from_ac_kg_m3"] for r in exp_rows]
    exp20 = [r for r in exp_rows if "1073" not in r["ref"]]
    exp20_v = [r["rho_from_V_kg_m3"] for r in exp20]

    rho_jm_25 = rows[0]["rho_jmatpro_kg_m3"]
    rho_base_25 = rows[0]["rho_base_kg_m3"]
    # Сравнения при 25 °C: JMatPro и база против DFT (0 K) и эксперимента (комнатная T).
    comparisons = {
        "base_vs_dft_pct": 100.0 * (rho_base_25 / dft_rho_from_v - 1.0),
        "jmatpro_vs_dft_pct": 100.0 * (rho_jm_25 / dft_rho_from_v - 1.0),
        "base_vs_exp20_mean_pct": 100.0 * (rho_base_25 / (sum(exp20_v) / len(exp20_v)) - 1.0),
        "jmatpro_vs_exp20_mean_pct": 100.0 * (rho_jm_25 / (sum(exp20_v) / len(exp20_v)) - 1.0),
        "base_vs_jmatpro_pct": 100.0 * (rho_base_25 / rho_jm_25 - 1.0),
        "jmatpro_cell_volume_A3_equiv": cell_volume_jm_25,
        "dft_cell_volume_A3": dft["V_A3"],
        "exp20_cell_volume_range_A3": [min(r["V_A3"] for r in exp20), max(r["V_A3"] for r in exp20)],
        "exp_all_rho_from_V_range_kg_m3": [min(exp_rho_v), max(exp_rho_v)],
        "exp_all_rho_from_ac_range_kg_m3": [min(exp_rho_ac), max(exp_rho_ac)],
        "dft_rho_from_V_kg_m3": dft_rho_from_v,
        "dft_rho_from_ac_kg_m3": dft_rho_from_ac,
        "dft_volume_from_ac_A3": dft_volume_from_ac,
    }

    # Разложение разницы: что даёт смена правила смешения на объёмно-аддитивное
    # по тем же D0 элементов (без модели фазы).
    d0_fe = pdb_plain.function_value("D0BCC_FE", 298.15)
    d0_mo = pdb_plain.function_value("D0BCC_MO", 298.15)
    dtfebcc = pdb_plain.function_value("DTFEBCC", 298.15)
    harmonic = mass_fraction_mol / (
        2 * MOLAR["FE"] * 1e-3 / d0_fe + MOLAR["MO"] * 1e-3 / d0_mo
    )
    arithmetic_exact = (2 / 3) * d0_fe + (1 / 3) * d0_mo + dtfebcc
    decomposition = {
        "D0BCC_FE": d0_fe, "D0BCC_MO": d0_mo, "DTFEBCC_298K": dtfebcc,
        "base_0.66_0.34_plus_DTFEBCC": 0.66 * d0_fe + 0.34 * d0_mo + dtfebcc,
        "arithmetic_exact_2_3_1_3_plus_DTFEBCC": arithmetic_exact,
        "volume_additive_from_base_D0": harmonic,
        "volume_additive_minus_base_pct": 100.0 * (harmonic / rho_base_25 - 1.0),
        "jmatpro_minus_volume_additive_pct": 100.0 * (rho_jm_25 / harmonic - 1.0),
        "jmatpro_minus_base_pct": 100.0 * (rho_jm_25 / rho_base_25 - 1.0),
        "note": "Арифметическое правило базы (0.66*D0(Fe)+0.34*D0(Mo)+DTFEBCC) "
                "не объёмно-аддитивно; но и объёмно-аддитивная смесь тех же D0 "
                "даёт лишь ~8.81 г/см³: главная разница — сами D0 элементов в ОЦК, "
                "а не в способе смешения.",
    }

    # Все восемь эндмемберов LAVES_PHASE базы против JMatPro при 25 °C.
    all_laves = []
    for p in pdb_plain.parameters_by_phase["LAVES_PHASE"]:
        arr = p.constituent_array
        if p.is_interaction or len(arr) != 2 or len(arr[0]) != 1 or len(arr[1]) != 1:
            continue
        e1, e2 = arr[0][0], arr[1][0]
        if e1 not in MOLAR or e2 not in MOLAR:
            continue
        jm = next((q for q in table["parameters"] if q.get("phase") == "LAVES"
                   and q["constituents"] == [[e1], [e2]]), None)
        base_val = pdb_plain.parameter_value(p, 298.15)
        if jm is None:
            all_laves.append({"endmember": f"{e1}:{e2}", "base_kg_m3": base_val,
                              "jmatpro_kg_m3": None, "delta_pct": None})
            continue
        vm = poly_value(jm["polynomial"], 298.15)
        rho = (2 * MOLAR[e1] + MOLAR[e2]) * 1e-3 / vm
        all_laves.append({
            "endmember": f"{e1}:{e2}", "base_kg_m3": base_val,
            "jmatpro_kg_m3": rho, "delta_pct": 100.0 * (rho / base_val - 1.0),
            "base_expression": p.expression,
        })

    report = {
        "question": "BL-85: DP(LAVES_PHASE,FE:MO) базы 8675.1 кг/м³ против DFT C14 Fe2Mo 9380 и ~9.2 г/см³ по кристаллографии",
        "jmatpro_file": "configs/jmatpro_properties/Molar_Volume.json",
        "jmatpro_json_sha256": molar_manifest["json_sha256"],
        "jmatpro_source_sha256": molar_manifest["source_sha256"],
        "jmatpro_attribution": table["attribution"],
        "raw_phase": raw_phase, "raw_par": raw_par,
        "par": {k: par.get(k) for k in ("phase", "constituents", "degree", "tlow", "thigh",
                                         "raw_expression", "expression", "polynomial")},
        "formula_mass_kg_per_mol": mass_fraction_mol,
        "formula_note": "M(Fe2Mo)=2*55.845+95.95=207.64 г/моль; LAVES 2:1 → на 1 моль формулы 3 атома",
        "rebuilt_from_MVLAVFE_MVLAVMO_ok": rebuilt_ok,
        "MVLAVFE_polynomial": fe_c, "MVLAVMO_polynomial": mo_c,
        "override_present": entry is not None,
        "override_expression": entry.get("expression") if entry else None,
        "rows": rows,
        "comparisons": comparisons,
        "decomposition": decomposition,
        "all_laves_endmembers_vs_jmatpro": all_laves,
        "vasilyev_2021": {
            **VASILYEV,
            "experiment_rows": exp_rows,
        },
        "c15_question": {
            "reference": "Forti M. et al. // npj Comput. Mater. 12 (2026) 161, doi:10.1038/s41524-026-02070-5",
            "quote": "the sequence of structural stability of the Fe2Mo Laves phases is C14-C36-C15 "
                     "in both cases, in line with the corresponding C14 line compound in the phase diagram",
            "conclusion": "Устойчивая фаза Fe2Mo — C14; C15 по DFT-расчётам выше по энергии (C14-C36-C15). "
                          "И база, и JMatPro, и Vasilyev 2021 относятся к C14, так что разница 7.5 % — не C14/C15.",
        },
        "conclusion": (
            "Разница в 7.5 % — не структура (C14/C15), не магнетизм и не метод DFT: JMatPro 7 для того же "
            "эндмембера LAVES FE:MO даёт 9297.3 кг/м³ при 25 °C (9138.1 при 400 °C, 9053.5 при 600 °C), "
            "что согласуется с DFT 9380 (−0.9 %) и кристаллографией 9.15–9.22 г/см³ (+1 %). "
            "Виноват референс DP физической базы: 0.66*D0BCC_FE+0.34*D0BCC_MO+DTFEBCC — линейная "
            "комбинация плотностей элементов в ОЦК, не молярный объём соединения; она даёт 8675.1 кг/м³, "
            "то есть −7.5 % к DFT и −6.7 % к JMatPro. Проектная поправка — молярный объём JMatPro 7 "
            "M_V(LAVES,FE:MO) = 2*MVLAVFE+MVLAVMO: ρ(T)=0.20764/(2.20314e-5+1.0039523e-9·T+"
            "2.777e-14·T²+8.5658e-18·T³)."
        ),
    }
    (OUT / "bl85_fe2mo.json").write_text(json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8")

    lines = []
    lines.append("BL-85. LAVES_PHASE FE:MO: база против JMatPro 7, DFT и кристаллографии")
    lines.append("=" * 100)
    lines.append("Источник JMatPro: " + table["attribution"])
    lines.append(f"Файл: configs/jmatpro_properties/Molar_Volume.json, sha256 {molar_manifest['json_sha256']}")
    lines.append(f"Исходный CDB: sha256 {molar_manifest['source_sha256']}; PHASE: {raw_phase!r}")
    lines.append("PAR: " + json.dumps(raw_par, ensure_ascii=False) if raw_par else "PAR: (property_cdb_full.json недоступен)")
    lines.append("")
    lines.append("Запись M_V JMatPro (phase LAVES, constituents [[FE],[MO]]):")
    lines.append("  raw_expression = " + str(par.get("raw_expression")))
    lines.append("  polynomial = " + json.dumps(coeffs))
    lines.append(f"  совпадает с 2*MVLAVFE+MVLAVMO: {rebuilt_ok}")
    lines.append(f"  M(Fe2Mo) = {mass_fraction_mol*1000:.3f} г/моль → ρ(T) = M/Vm(T)")
    lines.append("")
    lines.append(f"{'T, °C':>6} {'Vm, м³/моль':>16} {'JMatPro, кг/м³':>16} {'база, кг/м³':>14} {'Δ, кг/м³':>10} {'Δ, %':>8}")
    for r in rows:
        lines.append(f"{r['T_C']:>6} {r['Vm_m3_per_mol']:>16.10e} {r['rho_jmatpro_kg_m3']:>16.2f} "
                     f"{r['rho_base_kg_m3']:>14.2f} {r['delta_jm_minus_base_kg_m3']:>+10.2f} "
                     f"{r['delta_jm_minus_base_pct']:>+8.2f}")
    lines.append("")
    lines.append("Литература (Vasilyev 2021, DOI 10.1088/1742-6596/1942/1/012017, таблица 1):")
    lines.append("  метод: " + VASILYEV["method"])
    lines.append(f"  C14 this work: a={dft['a_A']} Å, c={dft['c_A']} Å, c/a={dft['c_over_a']}, "
                 f"V={dft['V_A3']} Å³ (по a,c: {dft_volume_from_ac:.2f}); ρ={dft_rho_from_v:.1f} кг/м³ "
                 f"(в статье 9.38 г/см³; по a,c {dft_rho_from_ac:.1f})")
    for e in exp_rows:
        lines.append(f"  эксперимент {e['ref']}: a={e['a_A']}, c={e['c_A']}, V={e['V_A3']} → "
                     f"ρ(V)={e['rho_from_V_kg_m3']:.1f}, ρ(a,c)={e['rho_from_ac_kg_m3']:.1f} кг/м³")
    lines.append(f"  магнитные моменты (таблица 2): всего {VASILYEV['magnetic_moment_total_uB_cell']} μB/ячейку; "
                 + ", ".join(f"{k}={v}" for k, v in VASILYEV["magnetic_moments_uB"].items()))
    lines.append("")
    lines.append("Сравнение при 25 °C:")
    lines.append(f"  база {rho_base_25:.1f} кг/м³: к DFT {comparisons['base_vs_dft_pct']:+.2f} %; "
                 f"к эксп. (комнатная T) {comparisons['base_vs_exp20_mean_pct']:+.2f} %")
    lines.append(f"  JMatPro {rho_jm_25:.1f} кг/м³: к DFT {comparisons['jmatpro_vs_dft_pct']:+.2f} %; "
                 f"к эксп. (комнатная T) {comparisons['jmatpro_vs_exp20_mean_pct']:+.2f} %; "
                 f"к базе {100*(rho_jm_25/rho_base_25-1):+.2f} %")
    lines.append(f"  эквивалентный объём ячейки C14 из M_V JMatPro: {cell_volume_jm_25:.2f} Å³ "
                 f"(DFT 147.00, эксп. комнатной T {comparisons['exp20_cell_volume_range_A3']})")
    lines.append("")
    lines.append("Разложение разницы (T=298.15 K):")
    for k in ("D0BCC_FE", "D0BCC_MO", "DTFEBCC_298K", "base_0.66_0.34_plus_DTFEBCC",
              "arithmetic_exact_2_3_1_3_plus_DTFEBCC", "volume_additive_from_base_D0"):
        lines.append(f"  {k}: {decomposition[k]:.4f}")
    lines.append("  " + decomposition["note"])
    lines.append("")
    lines.append("Все восемь эндмемберов LAVES_PHASE базы против JMatPro при 25 °C (та же величина M_V):")
    for a in all_laves:
        if a["jmatpro_kg_m3"] is None:
            lines.append(f"  {a['endmember']:>7}: база {a['base_kg_m3']:.1f}; JMatPro — нет записи")
        else:
            lines.append(f"  {a['endmember']:>7}: база {a['base_kg_m3']:8.1f}; JMatPro {a['jmatpro_kg_m3']:8.1f}; "
                         f"Δ {a['delta_pct']:+6.2f} %")
    lines.append("")
    lines.append("C14/C15: " + report["c15_question"]["quote"])
    lines.append("  " + report["c15_question"]["conclusion"])
    lines.append("")
    lines.append("ВЫВОД: " + report["conclusion"])
    (OUT / "bl85_fe2mo.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("\n".join(lines))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
