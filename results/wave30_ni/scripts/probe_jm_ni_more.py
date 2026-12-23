# -*- coding: utf-8 -*-
"""30-Е: остальные основные кнопки на jm_ni — что отказывает и как.

Берёт папку состояния, где уже лежит разобранный кэш TDB (из
jm_ni_probe.json), и начинает НОВЫЙ сеанс AppTest (session_state пуст).
По каждой кнопке пишет: прошло секунд, текст ошибок на экране, новые
записи logs/stage14/errors.jsonl (тип, сообщение, контекст).
"""
from __future__ import annotations

import json
import os
import sys
import time
import traceback
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
APP = ROOT / "app"
if str(APP) not in sys.path:
    sys.path.insert(0, str(APP))

EVID = ROOT / "results" / "wave30_ni" / "evidence"
OUT = EVID / "jm_ni_probe_more.json"


def read_log(root: Path) -> list[dict]:
    path = root / "logs" / "stage14" / "errors.jsonl"
    if not path.is_file():
        return []
    rows = []
    for line in path.read_text(encoding="utf-8").splitlines():
        if line.strip():
            try:
                rows.append(json.loads(line))
            except Exception:
                pass
    return rows


def brief(app) -> dict:
    return {
        "exception": [str(item.message) for item in app.exception],
        "errors": [str(item.value) for item in app.error],
        "warnings": [str(item.value) for item in app.warning],
        "successes": [str(item.value) for item in app.success],
    }


def main() -> int:
    from streamlit.testing.v1 import AppTest

    source = json.loads((EVID / "jm_ni_probe.json").read_text(encoding="utf-8"))
    state_root = Path(
        sys.argv[1] if len(sys.argv) > 1 else source["state_root"]
    )
    os.environ["THERMOGAR_STATE_ROOT"] = str(state_root)
    report: dict = {"state_root": str(state_root), "steps": {}}
    OUT.write_text(json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8")

    def save() -> None:
        OUT.write_text(json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8")

    app = AppTest.from_file(str(APP / "ThermoGar_app.py"), default_timeout=1800)
    started = time.time()
    app.run()
    report["fresh"] = brief(app)
    report["fresh"]["elapsed_s"] = round(time.time() - started, 1)
    report["fresh"]["database_key"] = (
        str(app.session_state["thermogar_database_key"])
        if "thermogar_database_key" in app.session_state
        else None
    )
    report["fresh"]["log_count"] = len(read_log(state_root))
    save()

    actions = [
        "temperature_calculate",
        "concentration_calculate",
        "physical_single_calculate",
        "physical_scan_calculate",
        "physical_coverage_view",
        "physical_database_self_test",
        "b4b2_elastic_prepare_calculate",
        "jmatpro_props_calculate",
        "energy_curve_calculate",
        "driving_force_calculate",
        "tzero_calculate",
        "models_creep_calc",
        "models_sfe_calc",
    ]
    for key in actions:
        before = len(read_log(state_root))
        step: dict = {"before_log_count": before}
        try:
            button = app.button(key=key)
            step["button_present"] = True
            step["button_disabled"] = bool(button.disabled)
            if button.disabled:
                report["steps"][key] = step
                save()
                continue
            started = time.time()
            button.click().run()
            step["elapsed_s"] = round(time.time() - started, 1)
            step.update(brief(app))
            rows = read_log(state_root)[before:]
            step["new_log"] = [
                {
                    "context": row.get("context"),
                    "exception_type": row.get("exception_type"),
                    "message": row.get("message"),
                }
                for row in rows[-8:]
            ]
            step["state_keys_new"] = [
                str(k)
                for k in app.session_state.filtered_state.keys()
                if isinstance(k, str) and "result" in k.lower()
            ][:20]
        except Exception:
            step["probe_error"] = traceback.format_exc()[-1500:]
        report["steps"][key] = step
        save()
        print(key, json.dumps(step, ensure_ascii=False)[:1200], flush=True)

    report["finished"] = True
    save()
    print(str(OUT))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
