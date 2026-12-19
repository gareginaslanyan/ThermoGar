# -*- coding: utf-8 -*-
"""29-Б: живая проверка выбора jm_fe в настоящем Streamlit-приложении.

Скрипт сам поднимает ``app/ThermoGar_app.py`` на отдельном порту 8643 с
отдельным ``THERMOGAR_STATE_ROOT``, открывает страницу в headless Chromium,
выбирает базу «Железо и сплавы — база Fe» (``jm_fe``) в боковой панели и
проверяет: нет stException/KeyError, вкладки «Диаграммы», «Затвердевание»,
«Энергии», «Модели» присутствуют и открываются. Результат — JSON в
``results/wave29_b/evidence/live_check.json``, журнал Streamlit — в
``results/wave29_b/logs/streamlit_live.log``.
"""

from __future__ import annotations

import json
import os
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools"))

import make_guide_screens as mgs  # noqa: E402

PORT = 8643
EVIDENCE = ROOT / "results" / "wave29_b" / "evidence"
LOGS = ROOT / "results" / "wave29_b" / "logs"
BASE_OPTION = "Железо и сплавы — база Fe"


def main() -> int:
    EVIDENCE.mkdir(parents=True, exist_ok=True)
    LOGS.mkdir(parents=True, exist_ok=True)
    state_root = Path(os.environ.get("TEMP", str(ROOT))) / "tg29b_live_state"
    environment = dict(os.environ)
    environment["THERMOGAR_STATE_ROOT"] = str(state_root)
    environment["PYTHONHASHSEED"] = "0"
    environment["PYTHONUTF8"] = "1"

    log_path = LOGS / "streamlit_live.log"
    log_file = log_path.open("wb")
    process = subprocess.Popen(
        [
            sys.executable,
            "-m",
            "streamlit",
            "run",
            str(ROOT / "app" / "ThermoGar_app.py"),
            "--server.headless",
            "true",
            "--server.port",
            str(PORT),
            "--server.address",
            "127.0.0.1",
            "--client.toolbarMode",
            "auto",
        ],
        cwd=str(ROOT),
        env=environment,
        stdout=log_file,
        stderr=subprocess.STDOUT,
    )
    report: dict = {"port": PORT, "base": "jm_fe", "option": BASE_OPTION}
    try:
        deadline = time.monotonic() + 180.0
        while time.monotonic() < deadline:
            if process.poll() is not None:
                raise RuntimeError(f"Streamlit завершился раньше готовности: {process.returncode}")
            if mgs.app_is_ready(PORT):
                break
            time.sleep(1.0)
        else:
            raise RuntimeError("Streamlit не ответил на health-check за 180 с")
        report["health_ready"] = True

        from playwright.sync_api import sync_playwright

        with sync_playwright() as driver:
            browser = driver.chromium.launch(headless=True)
            context = browser.new_context(
                viewport={"width": 1440, "height": 900},
                device_scale_factor=1,
                color_scheme="light",
                locale="ru-RU",
                timezone_id="Europe/Moscow",
            )
            context.set_default_timeout(mgs.UI_TIMEOUT_MS)
            page = context.new_page()
            console_errors: list[str] = []
            page.on(
                "console",
                lambda message: console_errors.append(message.text)
                if message.type == "error"
                else None,
            )
            page.goto(f"http://127.0.0.1:{PORT}/", wait_until="domcontentloaded")
            page.get_by_role(
                "tab", name="Расчёты", exact=True
            ).wait_for(timeout=mgs.CALC_TIMEOUT_MS)
            mgs.wait_idle(page)

            expand = page.locator('[data-testid="stExpandSidebarButton"]')
            if expand.count() and expand.first.is_visible():
                expand.first.click()
                mgs.wait_idle(page)

            side = mgs.sidebar(page)
            mgs.set_selectbox(page, side, "База материалов", BASE_OPTION)

            snapshots: list[dict] = []

            def snapshot(stage: str) -> None:
                mgs.wait_idle(page)
                exceptions = page.locator('[data-testid="stException"]')
                exception_texts = exceptions.all_inner_texts()
                body = page.locator("body").inner_text()
                tabs = [text.strip() for text in page.get_by_role("tab").all_inner_texts()]
                snapshots.append(
                    {
                        "stage": stage,
                        "exception_count": exceptions.count(),
                        "exception_texts": exception_texts,
                        "keyerror_in_body": "KeyError" in body,
                        "traceback_in_body": "Traceback" in body,
                        "tabs": sorted(set(tabs)),
                    }
                )

            snapshot("after_select_jm_fe")
            for tab_name in ("Диаграммы", "Затвердевание", "Энергии", "Модели"):
                mgs.open_tab(page, tab_name)
                snapshot(f"open_{tab_name}")
                if tab_name == "Модели":
                    model_tabs = [
                        "TTT/CCT",
                        "Ползучесть",
                        "Кривая течения",
                        "Отпуск",
                        "Реаустенитизация",
                        "SFE, укрупнение и усталость",
                    ]
                    found_tabs = set(snapshots[-1]["tabs"])
                    report["models_subtabs"] = {
                        name: name in found_tabs for name in model_tabs
                    }
            report["snapshots"] = snapshots
            report["console_errors"] = console_errors
            report["ok"] = all(
                item["exception_count"] == 0
                and not item["keyerror_in_body"]
                and not item["traceback_in_body"]
                for item in snapshots
            ) and all(report.get("models_subtabs", {}).values())
            browser.close()
        (EVIDENCE / "live_check.json").write_text(
            json.dumps(report, ensure_ascii=False, indent=2) + "\n",
            encoding="utf-8",
        )
        print(json.dumps({
            "ok": report["ok"],
            "snapshots": [
                {k: item[k] for k in ("stage", "exception_count", "keyerror_in_body")}
                for item in report["snapshots"]
            ],
            "models_subtabs": report.get("models_subtabs"),
        }, ensure_ascii=False, indent=2))
        return 0 if report["ok"] else 1
    finally:
        if process.poll() is None:
            process.terminate()
            try:
                process.wait(timeout=15)
            except subprocess.TimeoutExpired:
                process.kill()
                process.wait(timeout=15)
        log_file.close()
        report["streamlit_exit_code"] = process.returncode
        if "snapshots" not in report:
            (EVIDENCE / "live_check.json").write_text(
                json.dumps(report, ensure_ascii=False, indent=2) + "\n",
                encoding="utf-8",
            )


if __name__ == "__main__":
    raise SystemExit(main())
