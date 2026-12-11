"""Volna 25-B, shag 3, dopolnenie: zakryt' uroven' 0.99 granicy PDMN_B2.

Osnownaj razwertka (granica.py) idet 600-1200 K. U warianta s tokenom '273'
dolq PDMN_B2 pri 1200 K esche 0.8165, poätomu peresechenie urownq 0.99 w nee
ne popadaet. Zdes' ta zhe baza i tot zhe sostaw prodolzheny do 1300 K —
tol'ko ätot uchastok, chtoby nazwat' tret'ü granicu chislom.

Zapusk: python -B -X utf8 results/wave25_b/granica_dopolnenie.py
"""

from __future__ import annotations

import hashlib
import json
import math
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT_DIR = ROOT / "results" / "wave25_b"
RELEASED = ROOT / "databases" / "converted" / "fe" / "mc_fe_v2062.thermogar.tdb"
PHASE = "PDMN_B2"
X_PD = 0.50
T_FROM, T_TO, T_STEP = 1190.0, 1300.0, 10.0


def log(msg: str) -> None:
    print(f"[{time.strftime('%H:%M:%S')}] {msg}", flush=True)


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


def sweep(path: Path) -> list[dict]:
    from pycalphad import Database, equilibrium, variables as v

    db = Database(str(path))
    phases = list(db.phases.keys())
    rows = []
    T = T_FROM
    while T <= T_TO + 1e-9:
        r = equilibrium(db, ["PD", "MN"], phases,
                        {v.T: T, v.P: 101325, v.X("PD"): X_PD})
        names = [str(x) for x in r.Phase.values.ravel()]
        nps = [float(x) for x in r.NP.values.ravel()]
        gm = float(r.GM.values.ravel()[0])
        if not math.isfinite(gm) or not names:
            raise ValueError(f"wyrozhdennyj rezultat pri T={T}")
        rows.append({
            "T": T,
            "GM": gm,
            "f_PDMN_B2": sum(n for p, n in zip(names, nps) if p == PHASE),
            "phases": {p: round(n, 8)
                       for p, n in sorted(zip(names, nps), key=lambda t: -t[1])
                       if n > 1e-8},
        })
        T += T_STEP
    return rows


def main() -> int:
    variant = Path(tempfile.gettempdir()) / "thermogar_w25b" / "mc_fe_v2062_pdm273.thermogar.tdb"
    if not variant.is_file():
        raise SystemExit("net varianta s tokenom 273 — snachala granica.py")
    result = {"schema": "wave25_b_granica_dopolnenie/1",
              "T_range": [T_FROM, T_TO, T_STEP], "x": {"PD": X_PD}, "runs": {}}
    for tag, path in (("released", RELEASED), ("restored273", variant)):
        log(f"baza: {tag}, {T_FROM:.0f}-{T_TO:.0f} K")
        rows = sweep(path)
        result["runs"][tag] = {
            "sha256": hashlib.sha256(path.read_bytes()).hexdigest(),
            "rows": rows,
            "crossing_0.99": crossing(rows, 0.99),
        }
        log(f"    uroven' 0.99: {result['runs'][tag]['crossing_0.99']}")

    a = result["runs"]["released"]["crossing_0.99"]
    b = result["runs"]["restored273"]["crossing_0.99"]
    result["shift_0.99_K"] = None if (a is None or b is None) else b - a

    lines = ["=" * 78,
             "VOLNA 25-B, ShAG 3, DOPOLNENIE: uroven' 0.99 granicy PDMN_B2",
             "=" * 78,
             f"sostaw Pd{X_PD:.2f}Mn{X_PD:.2f}, T {T_FROM:.0f}-{T_TO:.0f} K, shag {T_STEP:.0f} K",
             ""]
    lines.append("  T, K | f(PDMN_B2) wypusk | f(PDMN_B2) +273")
    for ra, rb in zip(result["runs"]["released"]["rows"],
                      result["runs"]["restored273"]["rows"]):
        lines.append(f"  {ra['T']:5.0f} | {ra['f_PDMN_B2']:17.6f} | {rb['f_PDMN_B2']:14.6f}")
    lines.append("")
    for tag in ("released", "restored273"):
        c = result["runs"][tag]["crossing_0.99"]
        lines.append(f"  uroven' 0.99, {tag:12s}: "
                     + ("net peresecheniq" if c is None else f"{c:8.2f} K"))
    if result["shift_0.99_K"] is not None:
        lines.append(f"  sdwig urownq 0.99: {result['shift_0.99_K']:+.2f} K")
    (OUT_DIR / "granica_dopolnenie.txt").write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
    (OUT_DIR / "granica_dopolnenie.json").write_text(
        json.dumps(result, indent=2, ensure_ascii=False), encoding="utf-8", newline="\n")
    print("\n".join(lines), flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
