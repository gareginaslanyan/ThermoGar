"""Try phase subsets at pdens=500 to locate pycalphad hull degeneracy."""
from __future__ import annotations
import json, time, warnings, traceback
from pathlib import Path
import numpy as np
from pycalphad import Database, equilibrium, variables as v
from pycalphad.core.utils import filter_phases, unpack_species

ROOT = Path(__file__).resolve().parents[3]
WT = {"CR":17.3,"NI":13.1,"MO":2.66,"MN":1.74,"SI":0.73,"C":0.023,"FE":64.447}
def log(*a): print(f"[{time.strftime('%H:%M:%S')}]",*a,flush=True)
dbf=Database(str(ROOT/"databases/jmatpro/Fe.tdb"))
log("loaded")
moles={el:w/float(dbf.refstates[el]["mass"]) for el,w in WT.items()}; tot=sum(moles.values())
mole={el:n/tot for el,n in sorted(moles.items())}
components=sorted(WT)+["VA"]
active=sorted(filter_phases(dbf,unpack_species(dbf,components)))
manifest=json.loads((ROOT/"databases/jmatpro/_manifest.json").read_text("utf-8"))
alias={r["tdb"] for r in manifest["systems"]["Fe"]["phase_names"] if r["collision"]}
log("active",len(active),"aliases active",sorted(set(active)&alias))
prim=[p for p in active if p not in alias]
conds={v.N:1.0,v.P:101325.0,v.T:1373.15}
for el,x in mole.items():
    if el!="FE": conds[v.X(el)]=x
def run(tag,phs,pdens=500):
    st=time.time()
    try:
        with warnings.catch_warnings(record=True) as w:
            warnings.simplefilter("always")
            res=equilibrium(dbf,components,phs,conds,calc_opts={"pdens":pdens})
        names=np.asarray(res.Phase.values,dtype=str).ravel(); amounts=np.asarray(res.NP.values,dtype=float).ravel()
        pres=[(str(n),float(a)) for n,a in zip(names,amounts) if n and np.isfinite(a) and float(a)>1e-9]
        gm=np.asarray(res.GM.values,dtype=float).ravel()
        log(tag,"nph",len(phs),"t",round(time.time()-st,1),"GM",gm[:1],"present",pres,"warn",len(w))
        return pres
    except Exception as e:
        log(tag,"FAIL",type(e).__name__,e); traceback.print_exc(); return None
log("primaries",len(prim),prim)
run("primaries_pdens500",prim,500)
run("active_pdens100",active,100)
run("active_pdens150",active,150)
core=["FCC_A1","BCC_A2","LIQUID","M23C6","M6C","M7C3","SIGMA","CHI_A12","LAVES","G_PHASE","CEMENTITE","M3C2","MU_PHASE","R_PHASE","ETA","FE4N","HCP_A3","DELTA","B2_BCC"]
run("core19_pdens500",[p for p in core if p in active],500)
run("all_pdens500",active,500)
