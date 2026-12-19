"""Diagnose the FE4N model: compare HSER source vs converter TDB output.

Answers, from the HSER Fe.json source:
  * how many G/L/magnetic records FE4N has;
  * what keys the converter emits (duplicates merged? dropped?);
  * whether the TDB FE4N endmembers/interactions match the source.

Pure JSON/TDB inspection, no equilibrium, runs in seconds.
"""
from __future__ import annotations
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

import hser_to_tdb as conv  # noqa: E402

HSER_DIR = Path(r"D:\Pets\JMatPro Reverse\extract\json\hser")
MAP = Path(r"D:\Pets\JMatPro Reverse\extract\json\phase_name_map_full.json")
TDB = ROOT / "databases" / "jmatpro" / "Fe.tdb"


def main() -> None:
    src = json.loads((HSER_DIR / "Fe.json").read_text("utf-8"))
    phases = src["phases"]
    fe4n = next(p for p in phases if p["name"] == "FE4N")

    print("=== HSER FE4N header ===")
    print(json.dumps(fe4n["header"], ensure_ascii=False))
    print("sublattices:")
    for sl in fe4n["sublattices"]:
        names = [c["name"] for c in sl["constituents"]]
        print(f"  stoich={sl['stoich']} n={sl['n']} constituents={names}")

    print("\n=== HSER FE4N parameter records ===")
    n_g = n_l = n_mag = 0
    for q in fe4n["parameters"]:
        typ = q["type"]
        mag = q.get("magnetic")
        if typ == "G":
            n_g += 1
        elif typ == "L":
            n_l += 1
        if mag is not None:
            n_mag += 1
        groups, order = conv.parameter_key(fe4n, q)
        key = conv.key_text(groups, order)
        magtxt = f"mag={mag}" if mag is not None else ""
        print(f"  {typ:1s} {q['name']!r:24s} -> key={key!r:32s} {magtxt}")
    print(f"totals: G={n_g} L={n_l} magnetic_nonnull={n_mag} "
          f"records={len(fe4n['parameters'])}")

    print("\n=== Converter's FE4N emitted keys (from TDB text) ===")
    text, manifest = conv.convert_system("Fe", HSER_DIR, MAP)
    lines = [ln for ln in text.splitlines()
             if ln.startswith("PARAMETER ") and "(FE4N," in ln]
    for ln in lines:
        print(" ", ln)

    # Sanity: FE4N name mapping in the manifest.
    row = next(r for r in manifest["phase_names"] if r["hser"] == "FE4N")
    print("\n=== FE4N name mapping ===")
    print(json.dumps(row, ensure_ascii=False))

    # Stats for FE4N as seen by the converter.
    s = manifest["stats"]
    print("\n=== Fe system stats ===")
    for k in ("hser_G_records", "hser_L_records", "emitted_G", "emitted_L",
              "merged_duplicate_L_groups", "skipped_zero_G", "skipped_zero_L",
              "skipped_empty_G"):
        print(f"  {k}={s.get(k)}")
    dup = [d for d in manifest["duplicate_examples"] if d["phase"] == "FE4N"]
    print("duplicate_examples FE4N:", json.dumps(dup, ensure_ascii=False))
    issues_fe4n = [i for i in manifest["issues"] if "FE4N" in i]
    print("issues mentioning FE4N:", json.dumps(issues_fe4n, ensure_ascii=False))


if __name__ == "__main__":
    main()
