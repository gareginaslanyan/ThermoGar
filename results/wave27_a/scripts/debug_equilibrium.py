"""Diagnostics for the 316L equilibrium on the converted Fe TDB."""
from __future__ import annotations
import json, os, sys, time, traceback, warnings
from pathlib import Path
import numpy as np
from pycalphad import Database, Model, equilibrium, variables as v, calculate
from pycalphad.core.utils import filter_phases, unpack_species

ROOT = Path(__file__).resolve().parents[3]
WT = {"CR":17.3,"NI":13.1,"MO":2.66,"MN":1.74,"SI":0.73,"C":0.023,"FE":64.447}

def log(*a):
    print(f"[{time.strftime('%H:%M:%S')}]", *a, flush=True)

log("loading")
t0=time.time(); dbf=Database(str(ROOT/"databases/jmatpro/Fe.tdb")); log("loaded",round(time.time()-t0,1))
moles={el:w/float(dbf.refstates[el]["mass"]) for el,w in WT.items()}
tot=sum(moles.values()); mole={e:n/tot for e,n in sorted(moles.items())}
log("mole",mole)
components=sorted(WT)+["VA"]
phases=sorted(filter_phases(dbf, unpack_species(dbf, components)))
log("phases",len(phases),phases)
T=1373.15
conds={v.N:1.0,v.P:101325.0,v.T:T}
for el,x in mole.items():
    if el!="FE": conds[v.X(el)]=x

def show(tag,res):
    names=np.asarray(res.Phase.values,dtype=str).ravel()
    amounts=np.asarray(res.NP.values,dtype=float).ravel()
    gm=np.asarray(res.GM.values,dtype=float).ravel()
    log(tag,"GM",gm[:3],"rows",len(names),"finite amounts",[(str(n),float(a)) for n,a in zip(names,amounts) if n and np.isfinite(a)])

for phase in ["FCC_A1","BCC_A2","LIQUID"]:
    try:
        with warnings.catch_warnings(record=True) as w:
            warnings.simplefilter("always")
            m=Model(dbf,components,phase)
        log("Model",phase,"ok warnings",len(w),[str(x.message)[:200] for x in w[:3]])
        log("  GM expr length",len(str(m.GM)),"has nan?", "nan" in str(m.GM).lower())
        # check energy at a few grid points through calculate
        with warnings.catch_warnings(record=True) as w:
            warnings.simplefilter("always")
            st=time.time()
            calc=calculate(dbf,components,phase,T=T,P=101325.0,N=1.0,pdens=50,output="GM")
        vals=np.asarray(calc.GM.values,dtype=float).ravel(); log("  calculate pdens50",phase,"n",vals.size,"finite",np.isfinite(vals).sum(),"minmax",(np.nanmin(vals),np.nanmax(vals)) if vals.size else None,"t",round(time.time()-st,1),"warn",len(w),[str(x.message)[:150] for x in w[:2]])
    except Exception as e:
        log("Model/calc",phase,"FAIL",type(e).__name__,e); traceback.print_exc()

def run(tag, phs, pdens):
    try:
        with warnings.catch_warnings(record=True) as w:
            warnings.simplefilter("always")
            st=time.time()
            res=equilibrium(dbf,components,phs,conds,calc_opts={"pdens":pdens})
            el=time.time()-st
        log(tag,"done",round(el,1),"warnings",len(w),[str(x.message)[:300] for x in w[:5]])
        show(tag,res)
        return res
    except Exception as e:
        log(tag,"FAIL",type(e).__name__,e); traceback.print_exc(); return None

run("eq_FCC_only",["FCC_A1"],500)
run("eq_3phases_pdens60",["FCC_A1","BCC_A2","LIQUID"],60)
run("eq_all_pdens60",phases,60)
run("eq_all_pdens500",phases,500)
run("eq_all_pdens200",phases,200)
