# -*- coding: utf-8 -*-
"""Пробник 30-Ж: числа для отчёта (плотность одной точки на jm_ni)."""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent.parent
sys.path.insert(0, str(ROOT / "app"))

from pycalphad import Database, equilibrium, variables as v  # noqa: E402
from thermogar_app_common import prepare_calculation  # noqa: E402
from thermogar_physical import PhysicalDensityDatabase, calculate_physical_properties  # noqa: E402

db = Database(str(ROOT / "databases" / "jmatpro" / "Ni.tdb"))
pdb = PhysicalDensityDatabase(str(ROOT / "databases" / "physical" / "original" / "physical_data_v103.pdb"))

for label, entered, t_k in (("чистый Ni", {}, 1200.0), ("сплав AL=15", {"AL": 15.0}, 1200.0)):
    components, conditions, _ox, _ow, phases = prepare_calculation(
        db, "jm_ni", entered, "wt", "NI", "metastable")
    eq = equilibrium(db, components, phases,
                     {**conditions, v.N: 1.0, v.P: 101325.0, v.T: t_k},
                     calc_opts={"pdens": 500})
    props = calculate_physical_properties(db, eq, components, t_k, pdb)
    print(f"density {label}: {props.alloy_density_kg_m3:.2f} kg/m3, "
          f"mole_coverage={props.mole_coverage_pct:.2f}%, mass_coverage={props.mass_coverage_pct:.2f}%")
print("PROBE_OK")
