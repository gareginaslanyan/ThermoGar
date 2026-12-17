# -*- coding: utf-8 -*-
"""Контрольные примеры волны 27-Г: TTT/CCT 5140 по ThermoGar.

Входы: состав 5140 из TTT_CCT_Steels.pdf; TFs/TPs/VeqF(T) — адаптер
pycalphad (results/wave27_g/thermo_5140_pycalphad.json), startTemp=1123.15 K
(850 °C), grain=8.0 (демо-значение параметра __Grain, НЕ проверенное
соответствие ASTM N), x=0.001/0.999.  Числа — расчёт ThermoGar, не JMatPro.

Запуск из корня рабочего дерева:
    python -B -X utf8 results/wave27_g/scripts/demo_ttt.py
"""
from __future__ import annotations

import json
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "app"))

import thermogar_jmatpro_ttt as ttt  # noqa: E402

OUT = ROOT / "results" / "wave27_g"
COMP = {"C": 0.42, "Mn": 0.68, "Si": 0.16, "Cr": 0.93, "Fe": 97.81}
START_K = 1123.15
STOP_K = 823.15
GRAIN = 8.0


def phase_nose(res, phase):
    nose = res.nose(phase, 0)
    return None if nose is None else {"T_K": nose[0], "time_s": nose[1]}


def main() -> int:
    thermo = json.loads((OUT / "thermo_5140_pycalphad.json").read_text("utf-8"))
    t0 = time.time()
    ttt_res = ttt.calculate_ttt(
        COMP, TFs=thermo["TFs"], TPs=thermo["TPs"], start_temp_K=START_K,
        stop_temp_K=STOP_K, grain=GRAIN, fractions=(0.001, 0.999),
        veq_T=thermo["veq_T"], veq_F=thermo["veq_F"], n_flag_cutoff=1)
    t_ttt = time.time() - t0
    t1 = time.time()
    cct_res = ttt.calculate_cct(
        COMP, TFs=thermo["TFs"], TPs=thermo["TPs"], start_temp_K=START_K,
        stop_temp_K=STOP_K, grain=GRAIN, fractions=(0.001, 0.999),
        veq_T=thermo["veq_T"], veq_F=thermo["veq_F"], TMs=ttt_res.martensite_start_K,
        TBs=ttt_res.bainite_start_K)
    t_cct = time.time() - t1

    params = ttt.composition_parameters(COMP)
    diff_rows = []
    for TK in (873.15, 923.15, 973.15, 1023.15, 1073.15):
        diff_rows.append({
            "T_K": TK,
            "D_ferrite": ttt.diffusion_ferrite(TK, COMP),
            "D_pearlite": ttt.diffusion_pearlite(TK, COMP),
            "D_bainite": ttt.diffusion_bainite(TK, COMP),
        })
    ttt_rows = []
    for i, T in enumerate(ttt_res.temperatures_K):
        if i % 2 and T < 1003.15:
            continue
        ttt_rows.append({
            "T_K": T,
            "ferrite_x1e-3_s": None if ttt_res.times["ferrite"][0][i] < 0 else ttt_res.times["ferrite"][0][i],
            "pearlite_x1e-3_s": None if ttt_res.times["pearlite"][0][i] < 0 else ttt_res.times["pearlite"][0][i],
            "bainite_x1e-3_s": None if ttt_res.times["bainite"][0][i] < 0 else ttt_res.times["bainite"][0][i],
            "pearlite_x999_s": None if ttt_res.times["pearlite"][1][i] < 0 else ttt_res.times["pearlite"][1][i],
            "bainite_x999_s": None if ttt_res.times["bainite"][1][i] < 0 else ttt_res.times["bainite"][1][i],
        })
    cct_rows = []
    for curve in cct_res.curves:
        row = {
            "cooling_param": curve.cooling_param,
            "cooling_rate_K_per_s": curve.cooling_rate_K_per_s,
        }
        for ph in ("ferrite", "pearlite", "bainite"):
            point = curve.crossings[ph][0]
            row[ph + "_start"] = None if point is None else {
                "T_K": point.temperature_K, "time_s": point.time_s,
                "additivity": point.additivity,
            }
        # Для перлита/бейнита — также конец (x=0.999).
        for ph in ("pearlite", "bainite"):
            point = curve.crossings[ph][1]
            row[ph + "_finish"] = None if point is None else {
                "T_K": point.temperature_K, "time_s": point.time_s,
            }
        cct_rows.append(row)

    examples = {
        "schema": "thermogar-wave27g-examples-1",
        "note": (
            "Расчёт ThermoGar по восстановленной модели hslattt.exe; НЕ "
            "выгрузка JMatPro. TFs/TPs/VeqF — pycalphad-адаптер на Fe.tdb."
        ),
        "composition_wt_percent": COMP,
        "inputs": {
            "TFs_K": thermo["TFs"], "TPs_K": thermo["TPs"],
            "start_temp_K": START_K, "stop_temp_K": STOP_K,
            "grain": GRAIN, "fractions": [0.001, 0.999],
        },
        "parameters": params,
        "bainite_start_K": ttt.bainite_start_K(COMP),
        "martensite_start_K": ttt.martensite_start_K(COMP),
        "martensite_start_C": ttt.martensite_start_C(COMP),
        "diffusion": diff_rows,
        "ttt": {
            "temperatures_K_count": len(ttt_res.temperatures_K),
            "nose_start_ferrite": phase_nose(ttt_res, "ferrite"),
            "nose_start_pearlite": phase_nose(ttt_res, "pearlite"),
            "nose_start_bainite": phase_nose(ttt_res, "bainite"),
            "rows": ttt_rows,
            "elapsed_s": t_ttt,
        },
        "cct": {
            "curves": cct_rows,
            "elapsed_s": t_cct,
            "crossing_counts": {
                ph: {str(fi): sum(1 for c in cct_res.curves
                                  if c.crossings[ph][fi] is not None)
                     for fi in range(len(cct_res.fractions))}
                for ph in ("ferrite", "pearlite", "bainite")
            },
        },
    }
    (OUT / "examples.json").write_text(
        json.dumps(examples, ensure_ascii=False, indent=1) + "\n",
        encoding="utf-8", newline="\n")
    lines = []
    lines.append("Волна 27-Г: ThermoGar TTT/CCT 5140 (расчёт, не JMatPro)")
    lines.append("Состав, масс.%: " + ", ".join(f"{k}={v}" for k, v in COMP.items() if k != "Fe"))
    lines.append(f"TFs={thermo['TFs']:.2f} K, TPs={thermo['TPs']:.2f} K (pycalphad adapter)")
    lines.append(f"TBs={examples['bainite_start_K']:.4f} K; TMs={examples['martensite_start_K']:.4f} K "
                 f"({examples['martensite_start_C']:.4f} C)")
    lines.append("Параметры: " + json.dumps(params))
    lines.append("")
    lines.append("D(T), m^2/s:")
    for r in diff_rows:
        lines.append(f"  T={r['T_K']:.2f} K  D_F={r['D_ferrite']:.6e}  D_P={r['D_pearlite']:.6e}  D_B={r['D_bainite']:.6e}")
    lines.append("")
    lines.append("TTT, время до x=0.001 (с) (прочерк = HOLE после cutoff):")
    lines.append("  T,K     Ferrite     Pearlite    Bainite     P(x=.999)   B(x=.999)")
    for r in ttt_rows:
        def f(v):
            return "     -     " if v is None else f"{v:11.4g}"
        lines.append(f"  {r['T_K']:7.2f} {f(r['ferrite_x1e-3_s'])} {f(r['pearlite_x1e-3_s'])} "
                     f"{f(r['bainite_x1e-3_s'])} {f(r['pearlite_x999_s'])} {f(r['bainite_x999_s'])}")
    lines.append("")
    lines.append("Носы (старт x=0.001):")
    for ph in ("ferrite", "pearlite", "bainite"):
        nose = examples["ttt"]["nose_start_" + ph]
        lines.append(f"  {ph}: T={nose['T_K']:.2f} K, t={nose['time_s']:.4g} s" if nose else f"  {ph}: нет")
    lines.append("")
    lines.append("CCT (55 кривых): выбранные cooling_param -> rate K/s, старт феррита/перлита/бейнита (T K, t s):")
    for row in cct_rows:
        if row["cooling_param"] not in (0.1, 1.0, 10.0, 100.0, 1000.0, 1000000.0):
            continue
        def fmt(p):
            return "-" if p is None else f"T={p['T_K']:.1f},t={p['time_s']:.3g}"
        lines.append(f"  param={row['cooling_param']:g} rate={row['cooling_rate_K_per_s']:.5g} "
                     f"F={fmt(row['ferrite_start'])} P={fmt(row['pearlite_start'])} B={fmt(row['bainite_start'])}")
    lines.append("")
    lines.append("Пересечения CCT по фазам: " + json.dumps(examples["cct"]["crossing_counts"]))
    lines.append(f"Время расчёта: TTT {t_ttt:.2f} s, CCT {t_cct:.2f} s")
    (OUT / "examples.txt").write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
    print(f"written examples.json/.txt; TTT {t_ttt:.2f}s CCT {t_cct:.2f}s")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
