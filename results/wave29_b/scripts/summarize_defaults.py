# -*- coding: utf-8 -*-
"""29-Б: сводка заданных умолчаний 11 баз jm_* в JSON и Markdown."""

from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "app"))

import thermogar_app_texts as t  # noqa: E402

EVIDENCE = ROOT / "results" / "wave29_b" / "evidence"


def number(value: float) -> str:
    return f"{value:g}"


def main() -> int:
    jm_keys = [key for key in t.DATABASE_DEFINITIONS if key.startswith("jm_")]
    rows = []
    for key in jm_keys:
        b = t.BINARY_DIAGRAM_DEFAULTS[key]
        i = t.ISOPLETH_DEFAULTS[key]
        r = t.TERNARY_DIAGRAM_DEFAULTS[key]
        m = t.TERNARY_PHASE_MAP_DEFAULTS[key]
        s = t.SOLIDIFICATION_DEFAULTS[key]
        e = t.ENERGY_DEFAULTS[key]
        rows.append(
            {
                "database": key,
                "binary": {
                    "system": f"{b['left']}–{b['right']}",
                    "units": b["units"],
                    "c": [b["c_min"], b["c_max"], b["c_step"]],
                    "t": [b["t_min"], b["t_max"], b["t_step"]],
                },
                "isopleth": {
                    "variable": i["variable"],
                    "fixed": i["fixed"],
                    "c": [i["c_min"], i["c_max"], i["c_step"]],
                    "t": [i["t_min"], i["t_max"], i["t_step"]],
                },
                "ternary": {
                    "vertices": [r["x"], r["y"], r["dependent"]],
                    "temperature": r["temperature"],
                    "step": r["step"],
                    "tieline_every": r["tieline_every"],
                },
                "phase_map": {
                    "vertices": [m["x"], m["y"], m["dependent"]],
                    "temperature": m["temperature"],
                    "step": m["step"],
                    "phase": m["phase"],
                    "units": m["units"],
                    "appearance_threshold": m["appearance_threshold"],
                },
                "solidification": {
                    "start_temperature_c": s["start_temperature_c"],
                    "step_temperature_c": s["step_temperature_c"],
                },
                "energy": {
                    "phases": e["phases"],
                    "driving_phase": e["driving_phase"],
                    "tzero_phases": e["tzero_phases"],
                    "variable_element": e["variable_element"],
                    "units": e["units"],
                    "c": [e["c_min"], e["c_max"], e["c_step"]],
                    "t": [e["t_min"], e["t_max"], e["t_step"]],
                    "tzero_t": [e["tzero_t_min"], e["tzero_t_max"]],
                },
            }
        )
    (EVIDENCE / "defaults_summary.json").write_text(
        json.dumps(rows, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )

    lines = [
        "| База | Бинарная T–X | Многокомпонентное T–X | Тройная T=const | Карта доли фазы | Затвердевание | Энергии |",
        "|---|---|---|---|---|---|---|",
    ]
    for row in rows:
        b = row["binary"]
        i = row["isopleth"]
        r = row["ternary"]
        m = row["phase_map"]
        s = row["solidification"]
        e = row["energy"]
        binary = (
            f"{b['system']}, {b['units']}; C {number(b['c'][0])}–{number(b['c'][1])} "
            f"(шаг {number(b['c'][2])}); T {number(b['t'][0])}–{number(b['t'][1])} °C "
            f"(шаг {number(b['t'][2])})"
        )
        isopleth = (
            f"{i['variable']}, fixed {i['fixed']}; C {number(i['c'][0])}–{number(i['c'][1])} "
            f"ат.% (шаг {number(i['c'][2])}); T {number(i['t'][0])}–{number(i['t'][1])} °C "
            f"(шаг {number(i['t'][2])})"
        )
        ternary = (
            f"{r['vertices'][0]}–{r['vertices'][1]}–{r['vertices'][2]}, "
            f"{number(r['temperature'])} °C; шаг {number(r['step'])}; линии 1/{r['tieline_every']}"
        )
        phase_map = (
            f"{m['vertices'][0]}–{m['vertices'][1]}–{m['vertices'][2]}, "
            f"{number(m['temperature'])} °C; {m['phase']}, {m['units']}; шаг {number(m['step'])}; "
            f"порог {number(m['appearance_threshold'])}"
        )
        solidification = (
            f"старт {number(s['start_temperature_c'])} °C, шаг {number(s['step_temperature_c'])} °C"
        )
        energy = (
            f"фазы {', '.join(e['phases'])}; движущая {e['driving_phase']}; "
            f"T₀ {', '.join(e['tzero_phases'])}; {e['variable_element']} "
            f"{number(e['c'][0])}–{number(e['c'][1])} {e['units']} (шаг {number(e['c'][2])}); "
            f"T {number(e['t'][0])}–{number(e['t'][1])} °C (шаг {number(e['t'][2])}); "
            f"окно T₀ {number(e['tzero_t'][0])}–{number(e['tzero_t'][1])} °C"
        )
        lines.append(
            f"| `{row['database']}` | {binary} | {isopleth} | {ternary} | {phase_map} | "
            f"{solidification} | {energy} |"
        )
    (EVIDENCE / "defaults_summary.md").write_text(
        "\n".join(lines) + "\n", encoding="utf-8"
    )
    print(f"wrote {len(rows)} rows")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
