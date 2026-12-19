# -*- coding: utf-8 -*-
"""Демонстрация слоя «входы от равновесия» (28-Г): 316L на databases/jmatpro/Fe.tdb.

Считает равновесие и входы моделей при 900/1100 °C, таблицу ΔG(T) (SFE, [В])
и равновесную часть реаустенитизации.  Пишет ``examples.json`` и
``examples.txt`` в ``results/wave28_g/``.

Запуск (из корня worktree, PYTHONHASHSEED=0):

    & 'D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe' -B -X utf8 results\\wave28_g\\scripts\\demo_inputs.py
"""
from __future__ import annotations

import json
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "app"))

import thermogar_jmatpro_inputs as inp

COMP_316L = {
    "FE": 64.447, "CR": 17.3, "NI": 13.1, "MO": 2.66,
    "MN": 1.74, "SI": 0.73, "C": 0.023,
}

T_900 = 1173.15
T_1100 = 1373.15
DELTA_T = [873.15, 973.15, 1073.15, 1173.15, 1273.15, 1373.15]


def main() -> None:
    t0 = time.time()
    database = inp.jmatpro_database(family="fe")
    print(f"TDB loaded: {time.time() - t0:.1f} s")

    rows = []
    result_objects = []
    for label, t in (("900 C", T_900), ("1100 C", T_1100)):
        r = inp.equilibrium_inputs(COMP_316L, t, database=database, family="fe")
        rows.append({"label": label, **r.as_dict()})
        result_objects.append(r)

    t1 = time.time()
    sfe_table = inp.sfe_delta_g_table(
        COMP_316L, DELTA_T, database=database,
        molar_volume_m3_mol=result_objects[0].sfe.molar_volume_m3_mol,
    )
    print(f"dG table: {time.time() - t1:.1f} s")

    reaus = inp.reaustenitisation_equilibrium_inputs(
        COMP_316L, database=database, family="fe",
        start_temp_k=1400.0, stop_temp_k=1200.0, step_k=50.0,
    )

    payload = {
        "composition_wt": COMP_316L,
        "database": "databases/jmatpro/Fe.tdb",
        "inputs": rows,
        "sfe_delta_g_table": [
            {
                "temperature_k": row.temperature_k,
                "g_fcc_j_mol": row.g_fcc_j_mol,
                "g_hcp_j_mol": row.g_hcp_j_mol,
                "delta_g_j_mol": row.delta_g_j_mol,
                "sfe_j_m2": row.sfe_j_m2,
                "sfe_mJ_m2": row.sfe_j_m2 * 1000.0,
                "quality": row.quality,
            }
            for row in sfe_table
        ],
        "reaustenitisation_equilibrium": reaus.as_dict(),
    }

    out_dir = ROOT / "results" / "wave28_g"
    out_dir.mkdir(parents=True, exist_ok=True)
    (out_dir / "examples.json").write_text(
        json.dumps(payload, ensure_ascii=False, indent=1) + "\n", "utf-8")

    lines = [
        "Волна 28-Г — входы моделей от равновесия, 316L на databases/jmatpro/Fe.tdb",
        f"Состав (масс.%): {COMP_316L}",
        "",
        "Фазовые доли (мольные NP):",
    ]
    for row in rows:
        lines.append(f"  {row['label']}: {row['phase_fractions']}")
    lines.append("")
    lines.append("Модули и прочность:")
    for row in rows:
        lines.append(
            f"  {row['label']}: E={row['youngs_modulus_gpa']:.4f} ГПа, "
            f"nu={row['poissons_ratio']:.6f}, G={row['shear_modulus_gpa']:.4f} ГПа, "
            f"sigma_y={row['sigma_y_mpa']:.4f} МПа, sigma_p={row['sigma_p_mpa']} МПа, "
            f"SFE={row['sfe_j_m2']:.4f} Дж/м2 (оценка)"
        )
    lines.append("")
    lines.append("ΔG(T) = G_HCP - G_FCC и SFE (27-Е, [В] оценка):")
    lines.append("  T, K    | ΔG, Дж/моль | SFE, мДж/м2")
    for row in sfe_table:
        lines.append(
            f"  {row.temperature_k:7.1f} | {row.delta_g_j_mol:12.3f} | "
            f"{row.sfe_j_m2 * 1000.0:10.3f}"
        )
    lines.append("")
    lines.append("Равновесная часть реаустенитизации (27-З):")
    lines.append(f"  ae1_k={reaus.ae1_k}, full_austenite_k={reaus.full_austenite_k}")
    lines.append(f"  a_eq(T): {list(zip(reaus.a_eq_temperature_k, reaus.a_eq_fraction))}")
    (out_dir / "examples.txt").write_text("\n".join(lines) + "\n", "utf-8")
    print("\n".join(lines))
    print(f"\ntotal wall: {time.time() - t0:.1f} s")


if __name__ == "__main__":
    main()
