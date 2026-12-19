# -*- coding: utf-8 -*-
"""28-З: детальная проба составов фаз с AG/CU."""
import sys
from pathlib import Path

from pycalphad import Database

DB_DIR = Path(r"D:\Pets\ThermoGar-w28z\databases\jmatpro")

for name in ("Solder.tdb", "Al.tdb", "Fe.tdb"):
    db = Database(str(DB_DIR / name))
    print("==========", name)
    for el in ("AG", "CU"):
        hits = []
        for ph, obj in db.phases.items():
            text = repr(obj.constituents)
            if el in text.upper():
                hits.append((ph, [ [str(s) for s in grp] for grp in obj.constituents ]))
        print(f"  phases mentioning {el}:")
        for ph, cons in hits:
            print("     ", ph, cons)
