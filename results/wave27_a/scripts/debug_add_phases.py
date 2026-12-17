"""Add important Fe phases to the working 11-phase subset at pdens=500."""
from __future__ import annotations
import time, warnings, traceback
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
def run(tag,phs,pdens=500,temperature=1373.15):
    st=time.time()
    c=dict(conds); c[v.T]=temperature
    try:
        with warnings.catch_warnings(record=True) as w:
            warnings.simplefilter("always")
            res=equilibrium(dbf,components,phs,c,calc_opts={"pdens":pdens})
        names=np.asarray(res.Phase.values,dtype=str).ravel(); amounts=np.asarray(res.NP.values,dtype=float).ravel()
        pres=[(str(n),float(a)) for n,a in zip(names,amounts) if n and np.isfinite(a) and float(a)>1e-9]
        gm=np.asarray(res.GM.values,dtype=float).ravel()
        log(tag,"T",temperature,"nph",len(phs),"t",round(time.time()-st,1),"GM",gm[:1],"present",pres,"warn",len(w))
        return bool(pres)
    except Exception as e:
        log(tag,"FAIL",type(e).__name__,e); traceback.print_exc(); return False
base=["FCC_A1","M23C6","M6C","M7C3","SIGMA","CHI_A12","LAVES","G_PHASE","MU_PHASE","R_PHASE","ETA"]
cur=list(base)
for ph in ["BCC_A2","LIQUID","CEMENTITE","M3C2","HCP_A3","DELTA","FE4N","GRAPHITE","B2_BCC"]:
    cur2=sorted(cur+[ph])
    ok=run("plus_"+ph,cur2)
    log("  result plus",ph,"ok",ok)
    if ok: cur.append(ph)
log("max working set",len(cur),cur)
run("base_at_1173K",base,500,1173.15)
run("base_at_1073K",base,500,1073.15)
