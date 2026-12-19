"""28-А: равновесие на новых JMatPro-базах — демонстрация, что базы считаются.

Проверяет, что после подключения к каталогу новая база реально считает
равновесие: загружает ``databases/jmatpro/<Sys>.tdb``, считает равновесие
pycalphad на стандартной сетке приложения (``pdens=500``) и выводит фазы с
мольными долями (NP) и составом каждой фазы (X). Составы — демонстрационные
входы, а не промышленные марки.

Запуск (из корня дерева, PYTHONHASHSEED=0):

    python -B -X utf8 results/wave28_a/scripts/run_equilibrium_new_base.py
"""

from __future__ import annotations

import json
import time
from pathlib import Path

import numpy as np
from pycalphad import Database, equilibrium, variables as v
from pycalphad.core.utils import filter_phases, unpack_species

ROOT = Path(__file__).resolve().parents[3]

# system -> состав (ат.%, остаток — balance) и температуры, K.
CASES = {
    "Al": {"balance": "AL", "composition": {"CU": 4.0}, "temperatures_k": [773.15]},
    "Ni": {"balance": "NI", "composition": {"AL": 15.0, "CR": 10.0}, "temperatures_k": [973.15]},
}


def log(message: str) -> None:
    print(f"[{time.strftime('%H:%M:%S')}] {message}", flush=True)


def run_case(system: str, spec: dict) -> dict:
    tdb = ROOT / "databases" / "jmatpro" / f"{system}.tdb"
    t0 = time.perf_counter()
    dbf = Database(str(tdb))
    balance = spec["balance"]
    if balance not in dbf.elements:
        raise RuntimeError(f"{system}: балансный элемент {balance} не в базе")
    components = sorted(set(spec["composition"]) | {balance}) + ["VA"]
    mole = {element: value / 100.0 for element, value in spec["composition"].items()}
    mole[balance] = 1.0 - sum(mole.values())
    active = sorted(filter_phases(dbf, unpack_species(dbf, components)))
    log(f"{system}: loaded {len(dbf.phases)} phases, {len(dbf._parameters)} params "
        f"({time.perf_counter()-t0:.2f}s); balance={balance} "
        f"mole={json.dumps(mole, ensure_ascii=False)} active_phases={len(active)}")
    rows = []
    for temp_k in spec["temperatures_k"]:
        cond = {v.N: 1.0, v.P: 101325.0, v.T: temp_k}
        for element, x in mole.items():
            if element != balance:
                cond[v.X(element)] = x
        res = equilibrium(dbf, components, active, cond, calc_opts={"pdens": 500})
        phase_names = [str(name) for name in np.asarray(res.Phase.values).ravel()]
        np_amounts = np.asarray(res.NP.values, dtype=float).ravel()
        comp_names = [str(name) for name in np.asarray(res.component.values).ravel()]
        xarr = np.asarray(res.X.values, dtype=float)
        # Последние две оси — (vertex, component); ведущие — условия.
        n_vertex = xarr.shape[-2]
        xflat = xarr.reshape(-1, n_vertex, len(comp_names))[0]
        gm = float(np.asarray(res.GM.values).ravel()[0])
        phases = []
        for vertex, (name, amount) in enumerate(zip(phase_names, np_amounts)):
            if not name or not np.isfinite(amount) or amount <= 1e-12:
                continue
            comp = {comp_names[j]: float(xflat[vertex, j]) for j in range(len(comp_names))}
            phases.append({"phase": name, "NP": float(amount), "X": comp})
        phases.sort(key=lambda r: -r["NP"])
        rows.append({
            "temperature_k": temp_k,
            "temperature_c": temp_k - 273.15,
            "GM_J_per_mol": gm,
            "phase_fractions_sum": sum(p["NP"] for p in phases),
            "phases": phases,
        })
        log(f"{system} T={temp_k} K ({temp_k-273.15:g} C) GM={gm:.6f} J/mol")
        for p in phases:
            comp_txt = ", ".join(f"{el}={p['X'][el]*100:.3f} at%" for el in sorted(p["X"]))
            log(f"    {p['phase']:20s} NP={p['NP']:.6f}  [{comp_txt}]")
    return {"system": system, "tdb": f"databases/jmatpro/{system}.tdb",
            "balance": balance, "mole_fractions": mole, "components": components,
            "active_phases": active, "results": rows}


def main() -> int:
    out_dir = ROOT / "results" / "wave28_a"
    payload = {system: run_case(system, spec) for system, spec in CASES.items()}
    (out_dir / "equilibrium_new_base.json").write_text(
        json.dumps(payload, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    log(f"written {out_dir / 'equilibrium_new_base.json'}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
