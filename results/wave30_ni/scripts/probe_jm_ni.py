# -*- coding: utf-8 -*-
"""30-Е: что делает приложение на базе по умолчанию jm_ni.

Новый сеанс, временная папка состояния вне дерева. Собирает:
  * выбор базы и отсутствие исключений на первом рендере;
  * какие разделы/кнопки есть и какие активны;
  * текст ошибок/предупреждений/информации Кинетики без добавок и с Al=15;
  * выполняется ли равновесие «Одна температура» на чистом Ni;
  * что показывает вкладка «Покрытие базы подвижностей».

Пишет results/wave30_ni/evidence/jm_ni_probe.json после каждого шага.
"""
from __future__ import annotations

import json
import os
import sys
import tempfile
import time
import traceback
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
APP = ROOT / "app"
if str(APP) not in sys.path:
    sys.path.insert(0, str(APP))

OUT = ROOT / "results" / "wave30_ni" / "evidence" / "jm_ni_probe.json"
REPORT: dict = {"steps": {}}


def write() -> None:
    OUT.parent.mkdir(parents=True, exist_ok=True)
    OUT.write_text(json.dumps(REPORT, ensure_ascii=False, indent=2, default=str), encoding="utf-8")


def texts(elements) -> list[str]:
    out = []
    for item in elements:
        value = getattr(item, "value", "")
        out.append(str(value))
    return out


def take(app, elapsed: float | None = None) -> dict:
    return {
        "elapsed_s": None if elapsed is None else round(elapsed, 1),
        "exception": [str(item.message) for item in app.exception],
        "errors": texts(app.error),
        "warnings": texts(app.warning),
        "infos": texts(app.info),
        "successes": texts(app.success),
        "subheaders": texts(app.subheader),
        "tabs": [str(tab.label) for tab in app.tabs],
        "buttons": [
            {"key": str(item.key), "label": str(item.label), "disabled": bool(item.disabled)}
            for item in app.button
            if item.key
        ],
        "metrics": [
            {"label": str(item.label), "value": str(item.value)} for item in app.metric
        ],
        "text_areas": [
            {"key": str(item.key), "value": str(item.value)}
            for item in app.text_area
            if item.key
        ],
    }


def main() -> int:
    from streamlit.testing.v1 import AppTest

    state_root = Path(tempfile.mkdtemp(prefix="tg30ni_probe_"))
    os.environ["THERMOGAR_STATE_ROOT"] = str(state_root)
    REPORT["state_root"] = str(state_root)
    app = AppTest.from_file(str(APP / "ThermoGar_app.py"), default_timeout=1800)
    started = time.time()
    app.run()
    REPORT["steps"]["fresh"] = take(app, time.time() - started)
    REPORT["fresh_database_key"] = (
        str(app.session_state["thermogar_database_key"])
        if "thermogar_database_key" in app.session_state
        else None
    )
    write()

    # --- Кинетика: смена вида ------------------------------------------------
    try:
        view = app.segmented_control(key="kinetics_diffusion_view")
        started = time.time()
        view.set_value("Многофазная гомогенизация").run()
        REPORT["steps"]["homogenization_view"] = take(app, time.time() - started)
        write()
        view = app.segmented_control(key="kinetics_diffusion_view")
        started = time.time()
        view.set_value("Покрытие базы подвижностей").run()
        REPORT["steps"]["mobility_coverage_view"] = take(app, time.time() - started)
        write()
        app.segmented_control(key="kinetics_diffusion_view").set_value("Однофазная пара").run()
    except Exception:
        REPORT["steps"]["kinetics_error"] = traceback.format_exc()
        write()

    # --- Равновесие «Одна температура», умолчание jm_ni: чистый Ni ---------
    try:
        started = time.time()
        app.button(key="single_calculate").click().run()
        step = take(app, time.time() - started)
        state = app.session_state
        single_key = "_thermogar_vlb_b3_result_equilibrium_single"
        step["single_result_present"] = single_key in state
        if single_key in state:
            result = state[single_key]
            step["single_result_keys"] = sorted(str(k) for k in result.keys())
            display = result.get("display") if isinstance(result, dict) else None
            if isinstance(display, dict):
                summary = display.get("summary")
                if summary is not None and hasattr(summary, "to_dict"):
                    step["single_summary_records"] = json.loads(
                        summary.to_json(orient="records", force_ascii=False)
                    )
                settings = display.get("settings")
                if settings is not None and hasattr(settings, "to_dict"):
                    step["single_settings"] = json.loads(
                        settings.to_json(orient="records", force_ascii=False)
                    )
        REPORT["steps"]["single_default_pure_ni"] = step
        write()
    except Exception:
        REPORT["steps"]["single_error"] = traceback.format_exc()
        write()

    # --- Состав Al=15 на jm_ni: отказы подвижности уже по делу --------------
    try:
        started = time.time()
        app.sidebar.text_area(key="thermogar_composition_jm_ni").set_value("AL=15").run()
        step = take(app, time.time() - started)
        REPORT["steps"]["composition_al15"] = step
        write()
        # Выделения: нажать кнопку, если она есть (ожидается, что её нет).
        step["precipitation_button_keys"] = [
            item["key"] for item in step["buttons"] if "precip" in item["key"]
        ]
        step["diffusion_button_keys"] = [
            item["key"] for item in step["buttons"] if item["key"].startswith("kin_")
        ]
        write()
    except Exception:
        REPORT["steps"]["composition_error"] = traceback.format_exc()
        write()

    REPORT["finished"] = True
    write()
    print(str(OUT))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
