"""Volna 25-B, shag 3: granica oshibki ot tokena '273' w PDMN_B2 (BL-42).

Dwe bazy:
  RELEASED — kak wypuskaetsq: databases/converted/fe/mc_fe_v2062.thermogar.tdb,
             swobodnyj chlen 46000 Dzh/mol' w oboih parametrah PDMN_B2;
  SOURCE273 — kopiq wREMENNOJ papke, gde wozwraschen token '273', t.e.
             swobodnyj chlen 46273 Dzh/mol' (tak chitaet pycalphad — shag 2).

Postawlqemaq baza ne menqetsq: kopiq delaetsq w %TEMP%, databases/ tol'ko chitaetsq.

Raschet: rawnowesie pycalphad, dwojnaj sistemа Pd-Mn (odna temperaturnaq
razwertka 600-1200 K, shag 10 K) plyus tri kontrol'nye tochki trojnoj
sistemy s Fe. Schitaem:
  * sdwig temperatury granicy fazy (K),
  * sdwig doli fazy (w procentnyh punktah),
  * sdwig mol'noj energii Gibbsa (Dzh/mol').

Zapusk:
  python -B -X utf8 results/wave25_b/granica.py
"""

from __future__ import annotations

import hashlib
import json
import math
import re
import sys
import tempfile
import time
import traceback
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT_DIR = ROOT / "results" / "wave25_b"
RELEASED = ROOT / "databases" / "converted" / "fe" / "mc_fe_v2062.thermogar.tdb"

PARAMS = [
    "PARAMETER G(PDMN_B2,MN:PD;0) 273.00 +46000-23*T",
    "PARAMETER G(PDMN_B2,PD:MN;0) 273.00 +46000-23*T",
]
PARAMS_RESTORED = [
    "PARAMETER G(PDMN_B2,MN:PD;0) 273.00 273 +46000-23*T",
    "PARAMETER G(PDMN_B2,PD:MN;0) 273.00 273 +46000-23*T",
]

T_START, T_STOP, T_STEP = 600.0, 1200.0, 10.0

# Osnownaq razwertka — dwojnaq sistema Pd-Mn.
# W dwojnoj sisteme zadawaetsq TOL'KO odna sostawnaq koordinata: X(MN) i X(PD)
# w summe dawali by 1, i chislo stepenej swobody ne rawnqlos' by nulü.
SWEEP_COMPOSITION = ("Pd0.50Mn0.50", {"PD": 0.50})
# Kontrol'nye tochki trojnoj sistemy (Pd-Mn-Fe) — bez razwertki, ona ne nuzhna:
# zdes' prowerqaetsq, wliqet li sdwig na sistemu s Fe.
TERNARY_COMPOSITION = ("Pd0.30Mn0.30Fe0.40", {"MN": 0.30, "PD": 0.30})
TERNARY_TEMPERATURES = (700.0, 900.0, 1100.0)

PHASE = "PDMN_B2"

# Komponenty zadаütsq razdel'no: w dwojnoj postanowke Fe s X=0 delaet sistemu
# wyrozhdennoj (pycalphad wozwrashhaet NaN i pustoj nabor faz), hotq formal'no
# takaa postanowka "ta zhe". Dlä dwojnoj sistemy — dwa komponenta.
BINARY_COMPONENTS = ["PD", "MN"]
TERNARY_COMPONENTS = ["PD", "MN", "FE"]


def log(msg: str) -> None:
    print(f"[{time.strftime('%H:%M:%S')}] {msg}", flush=True)


def sha256_of(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def make_variant() -> Path:
    """Kopiq bazy w %TEMP% s wozwraschennym tokenom '273'."""
    tmp = Path(tempfile.gettempdir()) / "thermogar_w25b"
    tmp.mkdir(parents=True, exist_ok=True)
    dst = tmp / "mc_fe_v2062_pdm273.thermogar.tdb"
    text = RELEASED.read_bytes().decode("utf-8")
    for old, new in zip(PARAMS, PARAMS_RESTORED):
        assert text.count(old) == 1, (old, text.count(old))
        text = text.replace(old, new)
    assert text.count("273.00 273 +46000-23*T") == 2
    dst.write_bytes(text.encode("utf-8"))
    log(f"kopiq s tokenom 273: {dst} ({dst.stat().st_size} B)")
    return dst


def verify_only_two_parameters(released: Path, variant: Path) -> dict:
    """Dokazat', chto bazy razlichaütsq tol'ko dwumq parametrami."""
    from pycalphad import Database

    def dump(path: Path) -> dict:
        db = Database(str(path))
        out = {}
        for x in db._parameters.all():
            ca = ":".join(",".join(s.name for s in sub)
                          for sub in x["constituent_array"])
            key = f"{x['phase_name']}|{x['parameter_type']}|{ca}|{x['parameter_order']}"
            out[key] = str(x["parameter"])
        return out

    a, b = dump(released), dump(variant)
    changed = []
    for key in sorted(set(a) & set(b)):
        if a[key] != b[key]:
            changed.append({"key": key, "released": a[key], "restored": b[key]})
    return {
        "parameters_released": len(a),
        "parameters_restored": len(b),
        "only_released": sorted(set(a) - set(b)),
        "only_restored": sorted(set(b) - set(a)),
        "changed": changed,
    }


def _point(db, components, phases, comps: dict, T: float) -> dict:
    from pycalphad import equilibrium, variables as v

    conds = {v.T: T, v.P: 101325}
    for el, x in comps.items():
        conds[v.X(el)] = x
    r = equilibrium(db, components, phases, conds)
    names = [str(x) for x in r.Phase.values.ravel()]
    nps = [float(x) for x in r.NP.values.ravel()]
    gm = float(r.GM.values.ravel()[0])
    # Zaschita ot molchalivogo NaN: pustaq baza faz i nechislennaq GM — äto
    # ne rezul'tat, a wyrozhdennaq postanowka (naprimer, komponent s X=0).
    if not math.isfinite(gm) or not names:
        raise ValueError(
            f"wyrozhdennyj rezul'tat: GM={gm!r}, faz {len(names)} "
            f"(komponenty {components})"
        )
    return {
        "T": T,
        "GM": gm,
        "f_PDMN_B2": sum(n for p, n in zip(names, nps) if p == PHASE),
        "phases": {
            p: round(n, 8)
            for p, n in sorted(zip(names, nps), key=lambda t: -t[1])
            if n > 1e-8
        },
    }


def sweep(db, components, phases, comps: dict, step: float) -> list[dict]:
    rows: list[dict] = []
    t0 = time.process_time()
    wall = time.time()
    T = T_START
    while T <= T_STOP + 1e-9:
        try:
            rows.append(_point(db, components, phases, comps, T))
        except Exception as exc:  # noqa: BLE001
            rows.append({"T": T, "error": f"{type(exc).__name__}: {exc}"})
            log(f"    T={T} OSHIBKA {type(exc).__name__}: {exc}")
        T += step
    log(f"    {len(rows)} tochek, CPU {time.process_time()-t0:.1f} s, "
        f"stena {time.time()-wall:.1f} s")
    return rows


def probe(db, components, phases, comps: dict, temps) -> list[dict]:
    out = []
    t0 = time.process_time()
    for T in temps:
        try:
            out.append(_point(db, components, phases, comps, T))
        except Exception as exc:  # noqa: BLE001
            out.append({"T": T, "error": f"{type(exc).__name__}: {exc}"})
    log(f"    {len(out)} kontrol'nyh tochek, CPU {time.process_time()-t0:.1f} s")
    return out


def crossing(rows: list[dict], level: float) -> float | None:
    """Temperatura, gde f_PDMN_B2 peresekaet uroven' (linejnaja interpolqciq)."""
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


def load(path: Path):
    from pycalphad import Database

    db = Database(str(path))
    return db, list(db.phases.keys())


def main() -> int:
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    log("start")
    variant = make_variant()

    result: dict = {
        "schema": "wave25_b_granica/1",
        "released": {
            "path": RELEASED.relative_to(ROOT).as_posix(),
            "sha256": sha256_of(RELEASED),
            "size": RELEASED.stat().st_size,
        },
        "variant": {"path": str(variant), "sha256": sha256_of(variant),
                    "size": variant.stat().st_size},
        "T_sweep": [T_START, T_STOP, T_STEP],
        "sweep_composition": SWEEP_COMPOSITION[0],
        "sweep_x": SWEEP_COMPOSITION[1],
        "ternary_composition": TERNARY_COMPOSITION[0],
        "ternary_x": TERNARY_COMPOSITION[1],
        "ternary_temperatures": list(TERNARY_TEMPERATURES),
        "binary_components": BINARY_COMPONENTS,
        "ternary_components": TERNARY_COMPONENTS,
        "runs": {},
    }

    log("proverka: bazy razlichaütsq tol'ko dwumq parametrami")
    result["parameter_diff"] = verify_only_two_parameters(RELEASED, variant)
    pd = result["parameter_diff"]
    log(f"    parametrow {pd['parameters_released']} / "
        f"{pd['parameters_restored']}, izmeneno {len(pd['changed'])}, "
        f"tol'ko w odnoj {len(pd['only_released'])}/{len(pd['only_restored'])}")
    for ch in pd["changed"]:
        log(f"    {ch['key']}")
        log(f"      wypusk : {ch['released'][:120]}")
        log(f"      ishodn.: {ch['restored'][:120]}")

    for tag, path in (("released", RELEASED), ("restored273", variant)):
        log(f"baza: {tag} ({path.name})")
        db, phases = load(path)
        result["phase_count"] = len(phases)
        log(f"  razwertka {SWEEP_COMPOSITION[0]}, shag {T_STEP} K, "
            f"{T_START:.0f}-{T_STOP:.0f} K")
        rows = sweep(db, BINARY_COMPONENTS, phases, SWEEP_COMPOSITION[1], T_STEP)
        result["runs"][tag] = {
            "components": BINARY_COMPONENTS,
            "rows": rows,
            "crossings": {str(l): crossing(rows, l) for l in (0.01, 0.5, 0.99)},
        }
        log(f"  kontrol'nye tochki trojnoj sistemy {TERNARY_COMPOSITION[0]}")
        result["runs"][tag]["ternary"] = probe(
            db, TERNARY_COMPONENTS, phases, TERNARY_COMPOSITION[1],
            TERNARY_TEMPERATURES,
        )
        del db, phases
        (OUT_DIR / "granica.json").write_text(
            json.dumps(result, indent=2, ensure_ascii=False), encoding="utf-8", newline="\n")
        log("  promezhutochnyj granica.json zapisan")

    build_text(result)
    (OUT_DIR / "granica.json").write_text(
        json.dumps(result, indent=2, ensure_ascii=False), encoding="utf-8", newline="\n")
    log("gotowo")
    return 0


def fmt(x) -> str:
    return "   net   " if x is None else f"{x:8.2f} K"


def build_text(result: dict) -> None:
    txt: list[str] = []
    add = txt.append
    rel = result["runs"].get("released")
    res = result["runs"].get("restored273")

    add("=" * 78)
    add("VOLNA 25-B, ShAG 3. GRANICA OSHIBKI OT TOKENA '273' (BL-42)")
    add("=" * 78)
    add(f"Wypusk  : {result['released']['path']}")
    add(f"          {result['released']['size']} B  sha256 {result['released']['sha256']}")
    add(f"Wariant : {result['variant']['path']}")
    add(f"          {result['variant']['size']} B  sha256 {result['variant']['sha256']}")
    add("")
    add("Bazy razlichaütsq TOL'KO dwumq parametrami PDMN_B2: swobodnyj chlen")
    add("46000 -> 46273 Dzh/mol' (+273). Eto prowereno razborom obeih baz")
    add("parserom pycalphad, a ne srawneniem teksta:")
    pd = result.get("parameter_diff", {})
    add(f"  parametrow: wypusk {pd.get('parameters_released')}, "
        f"wariant {pd.get('parameters_restored')}")
    add(f"  izmeneno: {len(pd.get('changed', []))}; "
        f"tol'ko w wypuske {len(pd.get('only_released', []))}, "
        f"tol'ko w wariante {len(pd.get('only_restored', []))}")
    for ch in pd.get("changed", []):
        add(f"  * {ch['key']}")
        add(f"      +273: {ch['restored'][:160]}")
    add("")
    add(f"Raschet: pycalphad 0.11.2, faza {PHASE}, sistema "
        f"{result['sweep_composition']} (X = {result['sweep_x']}, "
        f"komponenty {result.get('binary_components')}),")
    add(f"T {result['T_sweep'][0]:.0f}-{result['T_sweep'][1]:.0f} K, "
        f"shag {result['T_sweep'][2]:.0f} K, faz {result.get('phase_count')}.")
    add("")

    if not rel or not res:
        add("NE HWATAET DANYH: odna iz baz esche ne poschitana.")
        (OUT_DIR / "granica.txt").write_text("\n".join(txt) + "\n", encoding="utf-8", newline="\n")
        return

    add("-" * 78)
    add("RAZWERTKA PO TEMPERATURE")
    add("-" * 78)
    add("  T, K | f(PDMN_B2) wypusk | f(PDMN_B2) +273 | dF, proc.p. | dGM, Dzh/mol'")
    for a, b in zip(rel["rows"], res["rows"]):
        if "error" in a or "error" in b:
            add(f"  {a['T']:5.0f} | OSHIBKA")
            continue
        df = (b["f_PDMN_B2"] - a["f_PDMN_B2"]) * 100.0
        add(f"  {a['T']:5.0f} | {a['f_PDMN_B2']:17.6f} | {b['f_PDMN_B2']:14.6f} |"
            f" {df:+11.3f} | {b['GM']-a['GM']:+12.3f}")
    add("")

    add("GRANICY FAZY (temperatura, gde f(PDMN_B2) peresekaet uroven'):")
    dts = []
    for lvl in ("0.01", "0.5", "0.99"):
        ta = rel["crossings"].get(lvl)
        tb = res["crossings"].get(lvl)
        if ta is None or tb is None:
            add(f"  uroven' {lvl:>4}: wypusk {fmt(ta)}, +273 {fmt(tb)} — "
                f"peresecheniq net")
        else:
            dts.append(tb - ta)
            add(f"  uroven' {lvl:>4}: wypusk {ta:8.2f} K, +273 {tb:8.2f} K, "
                f"sdwig {tb-ta:+7.2f} K")
    add("")

    dfs = [(b["f_PDMN_B2"] - a["f_PDMN_B2"]) * 100.0
           for a, b in zip(rel["rows"], res["rows"])
           if "error" not in a and "error" not in b]
    dgs = [b["GM"] - a["GM"]
           for a, b in zip(rel["rows"], res["rows"])
           if "error" not in a and "error" not in b]
    if dfs:
        add("MAKSIMAL'NYE SDWIGI PO RAZWERTKE:")
        add(f"  doli fazy: {max(dfs, key=abs):+.3f} proc. punktow")
        add(f"  GM       : {max(dgs, key=abs):+.3f} Dzh/mol'")
        add(f"  |dF| maks: {max(abs(x) for x in dfs):.3f} proc. punktow")
        add(f"  |dGM|maks: {max(abs(x) for x in dgs):.3f} Dzh/mol'")
    add("")

    add("-" * 78)
    add(f"KONTROL'NYE TOCHKI TROJNOJ SISTEMY {result['ternary_composition']} "
        f"(X = {result['ternary_x']})")
    add("-" * 78)
    add("  T, K | f(PDMN_B2) wypusk | f(PDMN_B2) +273 | dF, proc.p. | dGM, Dzh/mol'"
        " | fazy (wypusk)")
    for a, b in zip(rel.get("ternary", []), res.get("ternary", [])):
        if "error" in a or "error" in b:
            add(f"  {a['T']:5.0f} | OSHIBKA")
            continue
        dfs_t = (b["f_PDMN_B2"] - a["f_PDMN_B2"]) * 100.0
        ph = " ".join(f"{p}:{n:.3f}" for p, n in a["phases"].items())
        add(f"  {a['T']:5.0f} | {a['f_PDMN_B2']:17.6f} | {b['f_PDMN_B2']:14.6f} |"
            f" {dfs_t:+11.3f} | {b['GM']-a['GM']:+12.3f} | {ph}")
    add("")

    shifts = {}
    for lvl in ("0.01", "0.5", "0.99"):
        ta = rel["crossings"].get(lvl)
        tb = res["crossings"].get(lvl)
        shifts[lvl] = None if (ta is None or tb is None) else tb - ta
    result["summary"] = {
        "boundary_shift_K": shifts,
        "max_abs_dF_percent_points": max(abs(x) for x in dfs) if dfs else None,
        "max_abs_dGM_J_per_mol": max(abs(x) for x in dgs) if dgs else None,
    }
    (OUT_DIR / "granica.txt").write_text("\n".join(txt) + "\n", encoding="utf-8", newline="\n")
    print("\n".join(txt), flush=True)


if __name__ == "__main__":
    try:
        sys.exit(main())
    except Exception:
        traceback.print_exc()
        sys.exit(1)
