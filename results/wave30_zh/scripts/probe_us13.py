# -*- coding: utf-8 -*-
"""Пробник волны 30-Ж: подтвердить правки US1 (одна температура) и US3 (чистый Ni)."""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent.parent
sys.path.insert(0, str(ROOT / "app"))

from pycalphad import Database, equilibrium  # noqa: E402
import thermogar_jmatpro_inputs as ji  # noqa: E402
from thermogar_app_common import prepare_calculation  # noqa: E402

TDB = ROOT / "databases" / "jmatpro" / "Ni.tdb"
db = Database(str(TDB))

CANDIDATES = ("FCC_A1", "BCC_A2", "HCP_A3", "GAMMA_PRIME", "M23C6", "CHI_A12", "CEMENTITE")
model_phases = tuple(p for p in CANDIDATES if p in db.phases)
print("model_phases:", model_phases)

# --- US3: run_equilibrium на чистом Ni (раньше degrees-of-freedom) ---
run = ji.run_equilibrium(
    {"NI": 100.0}, 1200.0, database=db, family="ni", phases=list(model_phases), pdens=150
)
print("US3 run_equilibrium pure Ni OK ->", dict(run.phase_fractions))

inp = ji.equilibrium_inputs(
    {"NI": 100.0}, 1200.0, database=db, family="ni", phases=list(model_phases),
    pdens=150, compute_sfe=True,
)
print("US3 equilibrium_inputs pure Ni OK -> phases:", dict(inp.phase_fractions),
      "sfe:", None if inp.sfe is None else round(inp.sfe.sfe_j_m2, 6))

# --- US1: prepare_calculation + equilibrium на чистом Ni и сплаве ---
for label, entered in (("чистый Ni", {}), ("сплав AL=15", {"AL": 15.0})):
    components, conditions, overall_x, overall_w, phases = prepare_calculation(
        db, "jm_ni", entered, "wt", "NI", "metastable"
    )
    eq = equilibrium(db, components, phases, {
        **conditions, "N": 1.0, "P": 101325.0, "T": 1200.0,
    }, calc_opts={"pdens": 500})
    names = [str(n) for n in eq.Phase.values.ravel()]
    fracs = [float(f) for f in eq.NP.values.ravel() if float(f) > 0]
    print(f"US1 {label}: components={components} n_phases={len(names)} "
          f"sample={names[:4]} frac={[round(f,3) for f in fracs[:4]]}")

print("PROBE_OK")
