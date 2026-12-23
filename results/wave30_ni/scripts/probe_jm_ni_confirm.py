# -*- coding: utf-8 -*-
"""30-Е: подтверждение результата там, где на jm_ni не было новой ошибки.

Новый сеанс AppTest на том же кэше TDB (state_root из jm_ni_probe.json).
Нажимает «Построить плотность по температуре» и «Рассчитать свойства»
(JMatPro), затем печатает наличие ключей результата в session_state.
"""
from __future__ import annotations

import json
import os
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
APP = ROOT / "app"
if str(APP) not in sys.path:
    sys.path.insert(0, str(APP))
EVID = ROOT / "results" / "wave30_ni" / "evidence"
OUT = EVID / "jm_ni_confirm.json"

KEYS = {
    "physical_scan_calculate": "_thermogar_vlb_b4b_result_property_density_temperature",
    "jmatpro_props_calculate": "_thermogar_vlb_b4b_result_jmatpro_properties",
    "physical_single_calculate": "_thermogar_vlb_b4b_result_property_density_single",
}


def main() -> int:
    from streamlit.testing.v1 import AppTest

    source = json.loads((EVID / "jm_ni_probe.json").read_text(encoding="utf-8"))
    root = Path(sys.argv[1] if len(sys.argv) > 1 else source["state_root"])
    os.environ["THERMOGAR_STATE_ROOT"] = str(root)
    report: dict = {"state_root": str(root), "steps": {}}
    OUT.write_text(json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8")

    def state_keys(app) -> list[str]:
        return [str(k) for k in app.session_state.filtered_state.keys()]

    app = AppTest.from_file(str(APP / "ThermoGar_app.py"), default_timeout=1800)
    started = time.time()
    app.run()
    report["fresh"] = {
        "elapsed_s": round(time.time() - started, 1),
        "key": str(app.session_state["thermogar_database_key"]),
        "exception": [str(item.message) for item in app.exception],
        "errors": [str(item.value) for item in app.error],
        "keys_count": len(state_keys(app)),
    }
    OUT.write_text(json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8")

    for action, state_key in KEYS.items():
        step: dict = {}
        started = time.time()
        app.button(key=action).click().run()
        step["elapsed_s"] = round(time.time() - started, 1)
        step["exception"] = [str(item.message) for item in app.exception]
        step["errors"] = [str(item.value) for item in app.error]
        step["warnings_count"] = len(list(app.warning))
        step["result_key_present"] = state_key in state_keys(app)
        if step["result_key_present"]:
            value = app.session_state[state_key]
            if isinstance(value, dict):
                step["result_dict_keys"] = sorted(str(k) for k in value.keys())
                if "projections" in value:
                    step["projection_count"] = len(value["projections"])
                    first = value["projections"][0]
                    step["first_projection_keys"] = sorted(str(k) for k in first.keys())
                    step["first_density"] = first.get("alloy_density_kg_m3")
                    step["first_coverage_pct"] = first.get("mole_coverage_pct")
                display = value.get("display")
                if isinstance(display, dict):
                    step["display_keys"] = sorted(str(k) for k in display.keys())
        report["steps"][action] = step
        OUT.write_text(json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8")
        print(action, json.dumps(step, ensure_ascii=False)[:900], flush=True)

    report["finished"] = True
    OUT.write_text(json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
