# -*- coding: utf-8 -*-
"""Что выбрано в «Базе материалов» у нового сеанса и что видно на экране.

Запуск из корня рабочего дерева:
    python -B -X utf8 results/wave30_ni/scripts/probe_default.py [метка]
Пишет JSON в results/wave30_ni/evidence/default_<метка>.json.
Папка состояния — временная, вне дерева; установленное не трогается.
"""
from __future__ import annotations

import json
import os
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
APP = ROOT / "app"
if str(APP) not in sys.path:
    sys.path.insert(0, str(APP))

LABEL = sys.argv[1] if len(sys.argv) > 1 else "probe"


def text_of(element) -> str:
    return str(getattr(element, "value", ""))


def main() -> int:
    from streamlit.testing.v1 import AppTest

    from thermogar_app_texts import DATABASE_DEFINITIONS

    state_root = Path(tempfile.mkdtemp(prefix="tg30ni_state_"))
    os.environ["THERMOGAR_STATE_ROOT"] = str(state_root)
    started = time.time()
    app = AppTest.from_file(str(APP / "ThermoGar_app.py"), default_timeout=900)
    app.run()
    elapsed = round(time.time() - started, 1)

    database = None
    for box in app.sidebar.selectbox:
        if box.label == "База материалов":
            database = box
    key = (
        str(app.session_state["thermogar_database_key"])
        if "thermogar_database_key" in app.session_state
        else None
    )
    report = {
        "elapsed_s": elapsed,
        "exception": [str(item.message) for item in app.exception],
        "database_key": key,
        "selected_value": None if database is None else str(database.value),
        "selected_label": (
            DATABASE_DEFINITIONS[key]["label"] if key in DATABASE_DEFINITIONS else None
        ),
        "selectbox_options": None if database is None else [str(x) for x in database.options],
        "tabs": [str(tab.label) for tab in app.tabs],
        "subheaders": [text_of(item) for item in app.subheader],
        "errors": [text_of(item) for item in [*app.error, *app.sidebar.error]],
        "warnings": [text_of(item) for item in [*app.warning, *app.sidebar.warning]],
        "captions_first": [
            text_of(item) for item in [*app.caption, *app.sidebar.caption]
        ][:12],
        "number_input_keys": [str(item.key) for item in app.number_input if item.key],
        "state_root": str(state_root),
    }
    out = ROOT / "results" / "wave30_ni" / "evidence" / f"default_{LABEL}.json"
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8")
    print(json.dumps(report, ensure_ascii=False, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
