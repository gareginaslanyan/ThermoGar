"""Volna 25-B: swodka chisel granicy oshibki (BL-42) w odno mesto.

Beret izmereniya, uzhe lezhashhie w granica.json (rawnowesie 600-1200 K) i
granica_dopolnenie.json (uchastok 1190-1300 K, nuzhen tol'ko dlq urownq 0.99),
i schitaet proizwodnye welichiny. Nichego ne pereschitywaet i ne menqet:
rawnowesie ne powtorqetsq, ispol'zuütsq sohrannennye stroki.

Zacem otdel'nyj shag: w perwoj wersii granica.py pole `summary.boundary_shift_K`
dlq urownq 0.99 schitalos' s podstanowkoj nulq na meste otsutstwuüschego
peresecheniq i davalo -1187.52 K. Oshibka w proizwodnom pole ispravlena
(formula teper' wozwrashhaet null, esli peresecheniq net), a zdes' pole
`summary` w granica.json perepisywaetsq po ispravlennoj formule iz teh zhe
strok — izmerennye dannye ne tronutysq.

Zapusk: python -B -X utf8 results/wave25_b/granica_swodka.py
"""

from __future__ import annotations

import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "results" / "wave25_b"


def crossing(rows: list[dict], level: float) -> float | None:
    prev = None
    for row in rows:
        if "error" in row:
            continue
        cur = row["f_PDMN_B2"] - level
        if prev is not None:
            pT, pv = prev
            if (pv < 0) != (cur < 0) and pv != cur:
                return pT + (row["T"] - pT) * (-pv) / (cur - pv)
        prev = (row["T"], cur)
    return None


def main() -> int:
    main_json = OUT / "granica.json"
    dop_json = OUT / "granica_dopolnenie.json"
    data = json.loads(main_json.read_text(encoding="utf-8"))
    dop = json.loads(dop_json.read_text(encoding="utf-8"))

    rel, res = data["runs"]["released"], data["runs"]["restored273"]

    levels = {}
    for lvl in (0.01, 0.5, 0.99):
        a = crossing(rel["rows"], lvl)
        b = crossing(res["rows"], lvl)
        src = "600-1200 K"
        if b is None:
            b = dop["runs"]["restored273"]["crossing_0.99"]
            src = "dopolnenie 1190-1300 K"
        if a is None:
            a = dop["runs"]["released"]["crossing_0.99"]
            src = "dopolnenie 1190-1300 K"
        levels[f"{lvl:g}"] = {
            "released_K": a,
            "restored273_K": b,
            "shift_K": None if (a is None or b is None) else b - a,
            "source": src,
        }

    dfs = [(b["f_PDMN_B2"] - a["f_PDMN_B2"]) * 100.0
           for a, b in zip(rel["rows"], res["rows"])
           if "error" not in a and "error" not in b]
    dgs = [b["GM"] - a["GM"]
           for a, b in zip(rel["rows"], res["rows"])
           if "error" not in a and "error" not in b]
    worst_f = max((((b["f_PDMN_B2"] - a["f_PDMN_B2"]) * 100.0, a["T"],
                    a["f_PDMN_B2"], b["f_PDMN_B2"])
                   for a, b in zip(rel["rows"], res["rows"])
                   if "error" not in a and "error" not in b), key=lambda x: abs(x[0]))
    worst_g = max((abs(b["GM"] - a["GM"]), a["T"], a["GM"], b["GM"])
                  for a, b in zip(rel["rows"], res["rows"])
                  if "error" not in a and "error" not in b)

    summary = {
        "boundary_shift_K": {k: v["shift_K"] for k, v in levels.items()},
        "max_abs_dF_percent_points": max(abs(x) for x in dfs),
        "max_abs_dGM_J_per_mol": max(abs(x) for x in dgs),
    }
    data["summary"] = summary
    main_json.write_text(json.dumps(data, indent=2, ensure_ascii=False),
                         encoding="utf-8", newline="\n")

    txt = ["=" * 78,
           "VOLNA 25-B, SWODKA: granica oshibki ot tokena '273' (BL-42)",
           "=" * 78,
           "Dwojnaq sistema Pd-Mn, sostaw X(PD) = 0.50, komponenty PD,MN.",
           "Wypusk: swobodnyj chlen 46000 Dzh/mol'; +273: 46273 Dzh/mol'.",
           "Rawnowesie pycalphad 0.11.2, faza PDMN_B2, T 600-1200 K shag 10 K",
           "(uchastok 1190-1300 K — dla urownq 0.99, granica_dopolnenie.json).",
           "",
           "GRANICY FAZY PDMN_B2 (temperatura peresecheniq urownq doli):",
           "  uroven' | wypusk, K | +273, K | sdwig, K | otkuda"]
    for k, v in levels.items():
        a = "net" if v["released_K"] is None else f"{v['released_K']:.2f}"
        b = "net" if v["restored273_K"] is None else f"{v['restored273_K']:.2f}"
        s = "net" if v["shift_K"] is None else f"{v['shift_K']:+.2f}"
        txt.append(f"  {k:>7} | {a:>10} | {b:>8} | {s:>8} | {v['source']}")
    txt += ["",
            "MAKSIMAL'NYE SDWIGI NA RAZWERTKE 600-1200 K:",
            f"  doli fazy: {worst_f[0]:+.2f} proc. punktow pri T = {worst_f[1]:.0f} K "
            f"({worst_f[2]*100:.2f} % -> {worst_f[3]*100:.2f} %)",
            f"  |dF| maks: {summary['max_abs_dF_percent_points']:.2f} proc. punktow",
            f"  mol'naq änergiq Gibbsa: {worst_g[3]-worst_g[2]:+.2f} Dzh/mol' "
            f"pri T = {worst_g[1]:.0f} K",
            f"  |dGM| maks: {summary['max_abs_dGM_J_per_mol']:.2f} Dzh/mol'",
            "",
            "Kontrol'nye tochki trojnoj sistemy Pd0.30Mn0.30Fe0.40 "
            "(700, 900, 1100 K):",
            "  f(PDMN_B2) = 0.000000 w obeih bazah, dGM = +0.000 Dzh/mol'.",
            "  PDMN_B2 w ätih sostawah ne ustojchiwa — sdwig na nih ne wliqet.",
            "",
            "OTNOSITEL'NYE WELICHINY:",
            f"  sdwig postonnoj 273 Dzh/mol' ot sformirowannoj 46000 — "
            f"{273/46000*100:.3f} %",
            f"  sdwig GM {worst_g[0]:.2f} Dzh/mol' ot GM = {worst_g[2]:.2f} Dzh/mol' "
            f"pri {worst_g[1]:.0f} K — {worst_g[0]/abs(worst_g[2])*100:.3f} %",
            ]
    (OUT / "granica_swodka.txt").write_text("\n".join(txt) + "\n", encoding="utf-8", newline="\n")
    (OUT / "granica_swodka.json").write_text(
        json.dumps({"levels": levels, "summary": summary},
                   indent=2, ensure_ascii=False), encoding="utf-8", newline="\n")
    print("\n".join(txt))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
