# -*- coding: utf-8 -*-
"""30-Ж: end-to-end проверка экранов на jm_ni (AppTest).

Свежий сеанс на jm_ni; по каждой кнопке фиксируется, что на экране нет
старых отказов (DATABASE_KEY_REJECTED / DATA_UNAVAILABLE / degrees of freedom),
а там, где результат осмыслен, — что он появился.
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

EVID = ROOT / "results" / "wave30_zh" / "evidence"
OUT = EVID / "jm_ni_ui_probe.json"


def brief(app) -> dict:
    return {
        "exception": [str(item.message) for item in app.exception],
        "errors": [str(item.value) for item in app.error],
        "warnings": [str(item.value) for item in app.warning],
        "infos": [str(item.value) for item in app.info],
    }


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


def main() -> int:
    from streamlit.testing.v1 import AppTest

    state_root = Path(sys.argv[1]) if len(sys.argv) > 1 else (
        Path(os.environ.get("TEMP", ".")) / "thermogar_w30zh_probe"
    )
    os.environ["THERMOGAR_STATE_ROOT"] = str(state_root)
    report: dict = {"state_root": str(state_root), "steps": {}}
    EVID.mkdir(parents=True, exist_ok=True)

    def save() -> None:
        OUT.write_text(json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8")

    save()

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
    save()

    actions = [
        "single_calculate",
        "jm_density_single_calculate",
        "jm_elastic_prepare_calculate",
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
            started = time.time()
            button.click().run()
            step["elapsed_s"] = round(time.time() - started, 1)
            step.update(brief(app))
            rows = read_log(state_root)[before:]
            step["new_log"] = [
                {"context": row.get("context"), "exception_type": row.get("exception_type"),
                 "message": row.get("message")}
                for row in rows[-6:]
            ]
        except Exception:
            step["probe_error"] = traceback.format_exc()[-1500:]
        report["steps"][key] = step
        save()
        print(key, json.dumps(step, ensure_ascii=False)[:1600], flush=True)

    # jm-ветка убрала старые verified-кнопки из «Свойств» на jm_ni.
    report["absent_verified_buttons"] = {
        key: (key not in app.button)
        for key in ("physical_single_calculate", "physical_coverage_view",
                    "physical_database_self_test", "b4b2_elastic_prepare_calculate")
    }
    save()

    def all_text() -> str:
        parts = []
        for mark in (app.error, app.warning, app.info, app.success):
            parts.extend(str(item.value) for item in mark)
        return "\n".join(parts)

    text = all_text()
    report["no_data_unavailable"] = "DATA_UNAVAILABLE" not in text
    report["no_database_key_rejected"] = "DATABASE_KEY_REJECTED" not in text
    report["no_dof_error"] = "degrees of freedom" not in text.lower()
    report["no_generic_fail"] = "не завершил расчёт" not in text
    report["finished"] = True
    save()
    print(str(OUT))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
