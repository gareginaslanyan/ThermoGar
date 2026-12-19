# -*- coding: utf-8 -*-
"""28-З: проба, какие фазы доступны для чистых AG/CU в TDB (быстро, без равновесий)."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "app"))

from pycalphad import Database  # noqa: E402

DB_DIR = Path(r"D:\Pets\ThermoGar-w28z\databases\jmatpro")


def pure_phases(db, element):
    element = element.upper()
    out = []
    for ph, obj in db.phases.items():
        specs = [str(s).upper() for grp in obj.constituents for s in grp]
        if element in specs and set(specs) == {element, "VA"}:
            out.append(ph)
    return sorted(out)


for name in ("Solder.tdb", "Al.tdb", "Fe.tdb", "Ti.tdb", "Ni.tdb", "Co.tdb"):
    path = DB_DIR / name
    db = Database(str(path))
    print("=== ", name, " n_phases=", len(db.phases))
    for el in ("AG", "CU"):
        print("   pure", el, "->", pure_phases(db, el))
