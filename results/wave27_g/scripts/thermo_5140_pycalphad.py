# -*- coding: utf-8 -*-
"""5140: TFs/TPs/VeqF(T) из pycalphad (JMatPro TDB Fe.tdb) для TTT/CCT.

Это адаптер ThermoGar, а не выгрузка JMatPro: JMatPro считает свои
TFs/TPs/VeqF собственным термодинамическим движком, формулы которого
в hslattt.exe отсутствуют (они приходят во входном temp/hslattt.in).
Состав 5140 — из TTT_CCT_Steels.pdf (Fig.1), масс.%.

Запуск (из корня рабочего дерева, PYTHONHASHSEED=0):
    python -B -X utf8 results/wave27_g/scripts/thermo_5140_pycalphad.py
"""
from __future__ import annotations

import json
import os
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "app"))

import thermogar_jmatpro_ttt as ttt  # noqa: E402

OUT = ROOT / "results" / "wave27_g" / "thermo_5140_pycalphad.json"
COMP = {"C": 0.42, "MN": 0.68, "SI": 0.16, "CR": 0.93, "FE": 97.81}


def main() -> int:
    t0 = time.time()
    result = ttt.thermo_inputs_pycalphad(
        COMP,
        phases=("FCC_A1", "BCC_A2", "CEMENTITE"),
        start_temp_K=1173.15,
        stop_temp_K=823.15,
        step_K=25.0,
        pdens=200,
    )
    import pycalphad
    result["composition_wt_percent"] = COMP
    result["pythonhashseed"] = os.environ.get("PYTHONHASHSEED")
    result["pycalphad_version"] = pycalphad.__version__
    result["tdb_relative"] = "databases/jmatpro/Fe.tdb"
    result["elapsed_s"] = time.time() - t0
    result["adapter_note"] = (
        "Heuristic pycalphad adapter, NOT JMatPro output: TFs = highest T "
        "with bcc_fraction>0.01 on the 25 K grid; TPs = lowest T with "
        "fcc_fraction>0.01 above a lower T where FCC is gone; VeqF = BCC "
        "mole fraction. Phases FCC_A1+BCC_A2+CEMENTITE, pdens=200."
    )
    OUT.write_text(json.dumps(result, ensure_ascii=False, indent=1) + "\n",
                   encoding="utf-8", newline="\n")
    print(json.dumps({"out": str(OUT), "TFs": result["TFs"],
                      "TPs": result["TPs"],
                      "elapsed_s": result["elapsed_s"]}, ensure_ascii=False))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
