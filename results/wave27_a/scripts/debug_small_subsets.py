"""Small phase subsets at pdens=500 on the converted Fe TDB."""
from __future__ import annotations
import json, time, warnings, traceback
from pathlib import Path
import numpy as np
from pycalphad import Database, equilibrium, variables as v
from pycalphad.core.utils import filter_phases, unpack_species

ROOT = Path(__file__).resolve().parents[3]
WT = {"CR":17.3,"NI":13.1,"MO":2.66,"MN":1.74,"SI":0.73,"C":0.023,"FE":64.447}
def log(*a): print(f"[{time.strftime('%H:%M:%S')}]",*a,flush=True)
dbf=Database(str(ROOT/"databases/jmatpro/Fe.tdb")); log("loaded")
moles={el:w/float(dbf.refstates[el]["mass"]) for el,w in WT.items()}; tot=sum(moles.values())
mole={el:n/tot for el,n in sorted(moles.items())}
components=sorted(WT)+["VA"]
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
    except Exception as e:
        log(tag,"FAIL",type(e).__name__,e); traceback.print_exc()
for subset in [
 ["FCC_A1","BCC_A2"], ["FCC_A1","LIQUID"], ["FCC_A1","M23C6"], ["FCC_A1","M6C"],
 ["FCC_A1","M7C3"], ["FCC_A1","SIGMA"], ["FCC_A1","CHI_A12"], ["FCC_A1","LAVES"],
 ["FCC_A1","G_PHASE"], ["FCC_A1","CEMENTITE"], ["FCC_A1","B2_BCC"], ["FCC_A1","HCP_A3"],
 ["FCC_A1","BCC_A2","LIQUID"], ["FCC_A1","BCC_A2","LIQUID","M23C6","M6C","M7C3","SIGMA"],
 ["FCC_A1","M23C6","M6C","M7C3","SIGMA","CHI_A12","LAVES","G_PHASE","MU_PHASE","R_PHASE","ETA"],
]:
    run("sub_"+str(len(subset))+":"+",".join(subset),subset)
