# -*- coding: utf-8 -*-
"""Демо-числа TTP M(C,N) волны 30-Б (пишет results/wave30_b/examples.*).

Все числа — расчёт ThermoGar по восстановленной из ttpcn.exe модели, НЕ
выгрузка JMatPro.  Термодинамические таблицы Veq/DG/HM — синтетический
демо-вход (как в тестах), потому что JMatPro считает их закрытым
createIN; pycalphad-адаптер на JMatPro-базах даёт хрупкие/нефизичные
решения для M(C,N) (зафиксировано в отчёте).
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

import thermogar_jmatpro_ttp as ttp  # noqa: E402

COMPOSITION = {"FE": 67.0, "CR": 18.0, "NI": 12.0, "MN": 1.5, "MO": 0.5,
               "SI": 0.5, "C": 0.08, "N": 0.02, "NB": 0.4}
SOLUTION_T_K = 1300.0
FRACTIONS = (0.001, 0.999)


def thermo_tables():
    temps = [SOLUTION_T_K - 25.0 * i for i in range(17)]  # 1300..900 K
    veq = [0.0 if t >= 1200.0 else min(0.01 * (1200.0 - t) / 30.0 + 0.002, 0.02)
           for t in temps]
    dg = [0.0 if t >= 1200.0 else 8000.0 * (1200.0 - t) / 300.0 for t in temps]
    hm = [0.0 if t >= 1200.0 else 30000.0 for t in temps]
    return temps, veq, dg, hm


def main() -> None:
    temps, veq, dg, hm = thermo_tables()
    models = ttp.ttp_models()
    out: dict = {
        "composition_wt_percent": COMPOSITION,
        "solution_temperature_K": SOLUTION_T_K,
        "fractions": list(FRACTIONS),
        "note": (
            "Veq/DG/HM — синтетический демо-вход (solvus 1200 K, "
            "DG=8000·(1200−T)/300 Дж/моль, HM=30000 Дж/моль). "
            "Кинетика — восстановленная модель ttpcn.exe."
        ),
        "models": {},
        "rows": [],
    }
    for name, model in models.items():
        curve = ttp.ttp_curve(model, temperatures_K=temps, veq=veq,
                              delta_gm_j_mol=dg, delta_hm_j_mol=hm,
                              composition=COMPOSITION,
                              fractions=FRACTIONS,
                              solution_temperature_k=SOLUTION_T_K)
        out["models"][name] = {
            "config": {k: model[k] for k in
                       ("n", "Nv", "theta", "k", "alpha", "L0", "DG", "IFE")},
            "diagnostics": curve.diagnostics,
            "nose_0001": curve.nose("0.001"),
            "nose_0999": curve.nose("0.999"),
            "points": [
                {
                    "T_K": p.temperature_k,
                    "Veq": p.veq,
                    "DG": p.delta_gm_j_mol,
                    "HM": p.delta_hm_j_mol,
                    "D_m2_s": p.diffusivity_m2_s,
                    "Nr_1_m3_s": p.nucleation_rate_per_m3_s,
                    "Gr_m_s": p.growth_rate_m_per_s,
                    "t_0001_s": p.time("0.001"),
                    "t_0999_s": p.time("0.999"),
                    "saturated_0001": p.saturated.get("0.001", False),
                }
                for p in curve.points
            ],
        }
    for index, t_k in enumerate(temps):
        out["rows"].append({
            "T_K": t_k,
            "GB_t0001_s": out["models"]["M(C,N) GB"]["points"][index]["t_0001_s"],
            "GB_t0999_s": out["models"]["M(C,N) GB"]["points"][index]["t_0999_s"],
            "MX_t0001_s": out["models"]["M(C,N) Matrix"]["points"][index]["t_0001_s"],
            "MX_t0999_s": out["models"]["M(C,N) Matrix"]["points"][index]["t_0999_s"],
        })
    dest = ROOT / "results" / "wave30_b"
    (dest / "examples.json").write_text(
        json.dumps(out, ensure_ascii=False, indent=1) + "\n", encoding="utf-8")
    lines = ["# TTP M(C,N) 30-Б: демо-числа (синтетические термодинамические входы)",
             f"# состав: {COMPOSITION}",
             f"# Tst = {SOLUTION_T_K} K; доли X = {FRACTIONS}",
             "",
             "T, K | GB t(0.001), s | GB t(0.999), s | Matrix t(0.001), s | Matrix t(0.999), s"]
    for row in out["rows"]:
        def fmt(v):
            return "—" if v < 0 else f"{v:.6g}"
        lines.append(
            f"{row['T_K']:.0f} | {fmt(row['GB_t0001_s'])} | {fmt(row['GB_t0999_s'])}"
            f" | {fmt(row['MX_t0001_s'])} | {fmt(row['MX_t0999_s'])}")
    lines.append("")
    for name, block in out["models"].items():
        lines.append(f"{name}: нос(0.001) = {block['nose_0001']}, "
                     f"нос(0.999) = {block['nose_0999']}")
        lines.append(f"  dNrRatio = {block['diagnostics']['dnr_ratio']}, "
                     f"f(theta) = {block['diagnostics']['f_theta']:.6g}, "
                     f"f*(16pi/3)*a^3 = "
                     f"{block['diagnostics']['factor_16pi3_alpha3']:.6g}")
    (dest / "examples.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("\n".join(lines))


if __name__ == "__main__":
    main()
