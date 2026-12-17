#!/usr/bin/env python3
"""BL-86. Молярный объём HCP_A3 CR:N в JMatPro 7 → плотность эндмембера.

Читает ТОЛЬКО уже лежащие в репозитории данные:
  * configs/jmatpro_properties/Molar_Volume.json — коэффициенты M_V;
  * databases/physical/original/physical_data_v103.pdb — исходную запись
    DP(HCP_A3,CR:N) = D0_MO2C+DTFEBCC и D0_CR2N;
  * databases/physical/overrides/physical_data_v103.overrides.json — запись
    волны 27 (она должна совпасть с пересчётом).

Если доступен полный разбор `property_cdb_full.json` (вне репозитория), из
него дополнительно печатается исходная строка PHASE HCP_A3 и сама запись PAR.

Запуск (из корня дерева):
    .venv-windows\\Scripts\\python.exe -B -X utf8 results/bl86/scripts/jmatpro_endmember.py
"""

from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "results" / "bl86"
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

from thermogar_physical import PhysicalDensityDatabase  # noqa: E402

MOLAR = {"C": 12.011, "N": 14.007, "CR": 51.996, "FE": 55.845, "MO": 95.95, "NI": 58.693}
TEMPERATURES_C = [25, 400, 450, 500, 550, 600]
FULL_CDB = Path(r"D:\Pets\JMatPro Reverse\extract\json\property_cdb_full.json")


def poly_value(coeffs: list[list[float]], temperature_k: float) -> float:
    return sum(float(c) * float(temperature_k) ** int(k) for k, c in coeffs)


def main() -> int:
    table = json.loads(
        (ROOT / "configs/jmatpro_properties/Molar_Volume.json").read_text(encoding="utf-8")
    )
    manifest = json.loads(
        (ROOT / "configs/jmatpro_properties/_manifest.json").read_text(encoding="utf-8")
    )
    molar_manifest = next(p for p in manifest["properties"] if p["name"] == "Molar_Volume")

    params = [
        p for p in table["parameters"]
        if p.get("phase") == "HCP_A3"
        and [[c.upper() for c in group] for group in p["constituents"]]
        == [["CR"], ["N"]]
    ]
    assert len(params) == 1, f"HCP_A3 CR:N записей: {len(params)}"
    par = params[0]
    coeffs = par["polynomial"]
    assert coeffs == [
        [0, 8.7845e-06], [1, 1.370375e-10], [2, 7.028e-14], [3, -4.0994e-18]
    ], coeffs

    phase_raw = None
    raw_par = None
    if FULL_CDB.is_file():
        full = json.loads(FULL_CDB.read_text(encoding="utf-8"))["Molar_Volume"]
        for phase in full["PHASE"]:
            if phase["name"] == "HCP_A3":
                phase_raw = phase["raw"]
                break
        for item in full["PAR"]:
            if item["phase"] == "HCP_A3" and item["constituent"] == "CR:N":
                raw_par = item
                break

    pdb_plain = PhysicalDensityDatabase(
        ROOT / "databases/physical/original/physical_data_v103.pdb", overrides=None
    )
    pdb_fix = PhysicalDensityDatabase(
        ROOT / "databases/physical/original/physical_data_v103.pdb"
    )
    fixed = [
        p for p in pdb_fix.parameters_by_phase["HCP_A3"]
        if p.constituent_array == (("CR",), ("N",))
    ]
    assert len(fixed) == 2, "ожидались запись базы и запись поправки"
    # Последняя (наша) запись — та, что выбирает density_from_site_fractions.
    assert fixed[-1].raw_command.startswith("OVERRIDE hcp-crn-jmatpro-molar-volume")

    mass_kg_per_mol = (MOLAR["CR"] + 0.5 * MOLAR["N"]) * 1e-3
    rows = []
    for tc in TEMPERATURES_C:
        tk = tc + 273.15
        vm = poly_value(coeffs, tk)
        rho = mass_kg_per_mol / vm
        old = pdb_plain.expression("D0_MO2C+DTFEBCC").evaluate(tk, pdb_plain.function_value)
        new_model = pdb_fix.parameter_value(fixed[-1], tk)
        assert abs(new_model - rho) < 1e-6, (new_model, rho)
        rows.append({
            "T_C": tc,
            "T_K": tk,
            "Vm_m3_per_mol": vm,
            "rho_kg_m3": rho,
            "rho_g_cm3": rho / 1000.0,
            "old_DP_HCP_A3_CR_N_kg_m3": old,
            "delta_kg_m3": rho - old,
            "delta_pct": 100.0 * (rho / old - 1.0),
            "new_model_kg_m3": new_model,
            "D0_CR2N_kg_m3": pdb_plain.function_value("D0_CR2N", tk),
            "difference_from_D0_CR2N_pct": 100.0 * (rho / 6510.0 - 1.0),
        })

    # Сверка порядка величины: те же коэффициенты JMatPro для шести остальных
    # эндмемберов HCP_A3 против оценок 26-А (из их выражений в файле поправок).
    estimates = {}
    for parameter in pdb_fix.parameters_by_phase["HCP_A3"]:
        arr = parameter.constituent_array
        if len(arr) != 2 or len(arr[0]) != 1 or len(arr[1]) != 1:
            continue
        if arr[0][0] not in MOLAR or arr[1][0] not in ("C", "N"):
            continue
        estimates[(arr[0][0], arr[1][0])] = (
            pdb_fix.parameter_value(parameter, 298.15),
            parameter.raw_command,
        )
    jm = []
    for p in table["parameters"]:
        if p.get("phase") != "HCP_A3":
            continue
        cs = [[c.upper() for c in g] for g in p["constituents"]]
        if len(cs) != 2 or len(cs[0]) != 1 or len(cs[1]) != 1:
            continue
        key = (cs[0][0], cs[1][0])
        if key not in estimates or key == ("CR", "N"):
            continue
        vm = poly_value(p["polynomial"], 298.15)
        rho = (MOLAR[key[0]] + 0.5 * MOLAR[key[1]]) * 1e-3 / vm
        jm.append({
            "endmember": ":".join(key),
            "jmatpro_Vm_m3_per_mol": vm,
            "jmatpro_rho_kg_m3": rho,
            "wave26_rho_kg_m3": estimates[key][0],
            "difference_pct": 100.0 * (rho / estimates[key][0] - 1.0),
        })

    # Литературный ориентир — нейтронные параметры решётки Cr2N, DOI ниже.
    a_lit, c_lit = 4.800, 4.472  # Å, Lee et al. 2006, doi:10.1107/S0108768106034173
    v_cell = a_lit * a_lit * c_lit * (3.0 ** 0.5) / 2.0
    M_CR, M_N = MOLAR["CR"], MOLAR["N"]
    rho_ideal = 3.0 * (2 * M_CR + M_N) * 1e-3 / (6.02214076e23 * v_cell * 1e-30)
    n_occ = 1.00 + 2 * 0.74 + 2 * 0.12  # 2.72 N на ячейку по занятостям статьи
    rho_measured_occ = (6 * M_CR + n_occ * M_N) * 1e-3 / (6.02214076e23 * v_cell * 1e-30)
    literature = {
        "reference": "Lee T.-H., Kim S.-J., Shin E., Takaki S. // Acta Cryst. B 62 (2006) 979-986",
        "doi": "10.1107/S0108768106034173",
        "a_A": a_lit,
        "c_A": c_lit,
        "space_group": "P-31m (ordered Cr2N; trigonal)",
        "Z": 3,
        "cell_volume_A3": v_cell,
        "rho_ideal_Cr2N_kg_m3": rho_ideal,
        "N_per_cell_from_occupancies": n_occ,
        "rho_with_measured_N_occupancy_kg_m3": rho_measured_occ,
        "jmatpro_vs_ideal_pct": 100.0 * (rows[0]["rho_kg_m3"] / rho_ideal - 1.0),
        "jmatpro_vs_measured_occupancy_pct": 100.0 * (
            rows[0]["rho_kg_m3"] / rho_measured_occ - 1.0
        ),
        "note": "DOI получен через Crossref API 17.12.2026; a, c, P-31m и занятости N — из аннотации статьи. Плотность посчитана здесь; это ориентир порядка величины, а не источник поправки.",
    }

    report = {
        "question": "BL-86: DP(HCP_A3,CR:N) в физической базе = D0_MO2C+DTFEBCC (Mo2C), а не Cr2N",
        "jmatpro_file": "configs/jmatpro_properties/Molar_Volume.json",
        "jmatpro_json_sha256": molar_manifest["json_sha256"],
        "jmatpro_source_sha256": molar_manifest["source_sha256"],
        "jmatpro_attribution": table["attribution"],
        "phase_record": phase_raw,
        "par_record": {
            "phase": par["phase"],
            "constituents": par["constituents"],
            "degree": par["degree"],
            "tlow": par["tlow"],
            "thigh": par["thigh"],
            "raw_expression": par["raw_expression"],
            "expression": par["expression"],
            "polynomial": par["polynomial"],
            "raw_par_from_full_cdb": raw_par,
        },
        "formula_mass_kg_per_mol": mass_kg_per_mol,
        "formula_mass_note": "M(CrN0.5)=51.996+0.5*14.007=58.9995 г/моль; _ATOMIC_MASSES проекта",
        "density_expression_in_overrides": fixed[-1].expression,
        "old_expression": "D0_MO2C+DTFEBCC",
        "rows": rows,
        "six_other_endmembers_vs_wave26": jm,
        "literature_check": literature,
        "conclusion": (
            "JMatPro Molar_Volume.CDB содержит PHASE HCP_A3 U 2 1.0 0.5 и запись "
            "M_V(HCP_A3,CR:N;0)=+8.7845E-6+137.0375E-12*T+0.07028E-12*T**2-4.0994E-18*T**3 м³/моль. "
            "Плотность (M(Cr)+0.5*M(N))/Vm: 6680.6 кг/м³ при 25 C, 6623.7 при 400 C, 6588.4 при 600 C. "
            "Старая запись базы давала 9182.2 / 9060.3 / 8988.7 кг/м³ — завышение на 37.5 % / 36.8 % / 36.4 %."
        ),
    }
    (OUT / "jmatpro_endmember.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8"
    )

    lines = []
    lines.append("BL-86. JMatPro 7 Molar_Volume.CDB: эндмембер HCP_A3 CR:N")
    lines.append("=" * 100)
    lines.append("Источник: " + table["attribution"])
    lines.append(
        f"Файл: configs/jmatpro_properties/Molar_Volume.json, sha256 {molar_manifest['json_sha256']}"
    )
    lines.append(
        f"Исходный CDB: sha256 {molar_manifest['source_sha256']}, {molar_manifest.get('source_bytes', '445136')} байт"
    )
    if phase_raw:
        lines.append("Строка фазы в CDB: " + phase_raw)
    lines.append("")
    lines.append("Запись PAR (без изменений):")
    lines.append("  phase = %s, constituents = %s, degree = %s" % (
        par["phase"], par["constituents"], par["degree"]))
    lines.append("  M_V = " + par["raw_expression"] + "  м³/моль")
    lines.append("  polynomial = " + json.dumps(coeffs))
    lines.append("")
    lines.append("Пересчёт: M(CrN0,5) = 51,996 + 0,5·14,007 = 58,9995 г/моль; ρ(T) = 0,0589995 / Vm(T)")
    lines.append("")
    lines.append(
        f"{'T, C':>5} {'T, K':>8} {'Vm, м³/моль':>16} {'ρ JMatPro':>11} "
        f"{'ρ базы (Mo2C)':>14} {'Δ, кг/м³':>10} {'Δ, %':>7} {'D0_CR2N':>8}"
    )
    for row in rows:
        lines.append(
            f"{row['T_C']:>5} {row['T_K']:>8.2f} {row['Vm_m3_per_mol']:>16.10e} "
            f"{row['rho_kg_m3']:>11.2f} {row['old_DP_HCP_A3_CR_N_kg_m3']:>14.2f} "
            f"{row['delta_kg_m3']:>10.2f} {row['delta_pct']:>7.2f} {row['D0_CR2N_kg_m3']:>8.1f}"
        )
    lines.append("")
    lines.append("Сверка порядка величины с шестью оценками 26-А при 298,15 K:")
    lines.append(
        f"{'эндмембер':>10} {'Vm JMatPro':>13} {'ρ JMatPro':>11} {'ρ 26-А':>10} {'разница, %':>11}"
    )
    for item in jm:
        lines.append(
            f"{item['endmember']:>10} {item['jmatpro_Vm_m3_per_mol']*1e6:>11.4f}см³ "
            f"{item['jmatpro_rho_kg_m3']:>11.1f} {item['wave26_rho_kg_m3']:>10.1f} "
            f"{item['difference_pct']:>+11.1f}"
        )
    lines.append(
        "  (JMatPro-эндмемберы HCP_A3 — модельные объёмы для той же стехиометрии M2X; "
        "у Fe2N, Ni2N реальная структура не hcp, поэтому там разброс до 10 % — "
        "это подтверждает, что числа извлекаются в правильном масштабе.)"
    )
    lines.append("")
    lines.append("Литературный ориентир порядка величины (не источник поправки):")
    lines.append("  " + literature["reference"] + ", doi:" + literature["doi"])
    lines.append(
        f"  a = {a_lit} Å, c = {c_lit} Å, P-31m, Z = 3: V = {v_cell:.2f} Å³; "
        f"ρ(идеальный Cr2N) = {rho_ideal:.1f} кг/м³; ρ(с занятостью N {n_occ:.2f}/3) = {rho_measured_occ:.1f} кг/м³"
    )
    lines.append(
        f"  JMatPro 6680.6 кг/м³ выше идеального ориентира на {literature['jmatpro_vs_ideal_pct']:+.1f} %, "
        f"с измеренной занятостью — на {literature['jmatpro_vs_measured_occupancy_pct']:+.1f} %."
    )
    lines.append("")
    lines.append(report["conclusion"])
    (OUT / "jmatpro_endmember.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("\n".join(lines))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
