# -*- coding: utf-8 -*-
"""32-В: живая проверка версии 0.7.0 и новых экранов на чистом состоянии.

Поднимает ``app/ThermoGar_app.py`` на отдельном порту с чистым
``THERMOGAR_STATE_ROOT`` и ``PYTHONHASHSEED=0``, открывает страницу в headless
Chromium и проверяет (без «глаз»):

  * подпись боковой панели содержит «0.7.0»;
  * в «База материалов» ровно 14 баз (ni, al, fe + 11 jm_*);
  * вкладка «Модели» — 7 подвкладок, внутри «Кривой течения» два раскрытия
    «Прочность Ti (dTiStrength)» и «Прочность γ′/γ″ (dHTSol-overload)»;
  * вкладка «Свойства» содержит подвкладку «Термофизические свойства»;
  * на всех шагах нет stException / KeyError / Traceback.

Снимки — в ``results/wave32_v/snimki/``, отчёт — ``results/wave32_v/evidence/live_check.json``,
журнал Streamlit — ``results/wave32_v/logs/streamlit_live.log``.
"""

from __future__ import annotations

import json
import os
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

import make_guide_screens as mgs  # noqa: E402

PORT = 8652
HERE = ROOT / "results" / "wave32_v"
EVIDENCE = HERE / "evidence"
SNIMKI = HERE / "snimki"
LOGS = HERE / "logs"

MODEL_SUBTABS = [
    "TTT/CCT",
    "TTP M(C,N)",
    "Ползучесть",
    "Кривая течения",
    "Отпуск",
    "Реаустенитизация",
    "SFE, укрупнение и усталость",
]


def main() -> int:
    EVIDENCE.mkdir(parents=True, exist_ok=True)
    SNIMKI.mkdir(parents=True, exist_ok=True)
    LOGS.mkdir(parents=True, exist_ok=True)
    state_root = Path(os.environ.get("TEMP", str(ROOT))) / "tg32v_live_state"
    if state_root.exists():
        import shutil

        shutil.rmtree(state_root)
    environment = dict(os.environ)
    environment["THERMOGAR_STATE_ROOT"] = str(state_root)
    environment["PYTHONHASHSEED"] = "0"
    environment["PYTHONUTF8"] = "1"

    log_file = (LOGS / "streamlit_live.log").open("wb")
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
    report: dict = {"port": PORT, "app": "ThermoGar 0.7.0"}
    try:
        deadline = time.monotonic() + 240.0
        while time.monotonic() < deadline:
            if process.poll() is not None:
                raise RuntimeError(f"Streamlit завершился: {process.returncode}")
            if mgs.app_is_ready(PORT):
                break
            time.sleep(1.0)
        else:
            raise RuntimeError("Streamlit не ответил на health-check за 240 с")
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
            page.get_by_role("tab", name="Расчёты", exact=True).wait_for(timeout=mgs.CALC_TIMEOUT_MS)
            mgs.wait_idle(page)

            expand = page.locator('[data-testid="stExpandSidebarButton"]')
            if expand.count() and expand.first.is_visible():
                expand.first.click()
                mgs.wait_idle(page)

            side = mgs.sidebar(page)

            def problems() -> dict:
                exceptions = page.locator('[data-testid="stException"]')
                body = page.locator("body").inner_text()
                return {
                    "exception_count": exceptions.count(),
                    "keyerror": "KeyError" in body,
                    "traceback": "Traceback" in body,
                }

            # 1. версия в боковой панели
            side_text = side.inner_text()
            report["sidebar_has_0_7_0"] = "0.7.0" in side_text

            # 2. четырнадцать баз в «База материалов»
            control = mgs.widget(side, "stSelectbox", "База материалов")
            control.locator('input[role="combobox"]').first.scroll_into_view_if_needed()
            control.locator('input[role="combobox"]').first.click()
            page.get_by_role("option").first.wait_for(timeout=10_000)
            # Streamlit виртуализует список баз: часть опций под сгибом не в DOM.
            # Скроллим до тех пор, пока число видимых опций не перестанет расти.
            options: list[str] = []
            for _ in range(30):
                current = [o.strip() for o in page.get_by_role("option").all_inner_texts()]
                if current and len(current) == len(options):
                    options = current
                    break
                options = current
                try:
                    page.get_by_role("option").last.scroll_into_view_if_needed(timeout=2000)
                except Exception:
                    pass
                page.wait_for_timeout(150)
            options = [o.strip() for o in page.get_by_role("option").all_inner_texts()]
            report["base_option_count"] = len(options)
            report["bases"] = [o.strip() for o in options]
            report["has_jm_ni_default"] = any("Никелевые сплавы — база Ni" in o for o in options)
            report["has_jm_fe"] = any("Железо и сплавы — база Fe" in o for o in options)
            page.keyboard.press("Escape")
            mgs.wait_idle(page)

            page.screenshot(path=str(SNIMKI / "01_start_svet.png"))
            report["start_problems"] = problems()

            # 3. «Модели»: 7 подвкладок + вложенные Ti/γ′γ″ в «Кривой течения»
            mgs.set_database(page, "Железо и сплавы — база Fe")
            mgs.open_tab(page, "Модели")
            root = mgs.main_area(page)
            tabs = [t.strip() for t in page.get_by_role("tab").all_inner_texts()]
            report["models_subtabs"] = {name: name in tabs for name in MODEL_SUBTABS}

            mgs.open_tab(page, "Кривая течения")
            has_ti = mgs.expander(root, "Прочность Ti (dTiStrength)").count() > 0
            has_g = mgs.expander(root, "Прочность γ′/γ″ (dHTSol-overload)").count() > 0
            report["krivaya_techeniya_nested"] = {"Ti": has_ti, "gamma_prime": has_g}
            page.screenshot(path=str(SNIMKI / "02_modeli_krivaya_techeniya_svet.png"))

            # 4. «Свойства» → «Термофизические свойства»
            mgs.set_database(page, "Никелевые сплавы — база Ni")
            mgs.open_tab(page, "Свойства")
            props_tabs = [t.strip() for t in page.get_by_role("tab").all_inner_texts()]
            report["has_thermophysical_subtab"] = "Термофизические свойства" in props_tabs
            mgs.open_tab(page, "Термофизические свойства")
            has_calc_btn = (
                page.get_by_role("button", name="Рассчитать свойства", exact=True).count() > 0
            )
            report["thermophysical_calc_button"] = has_calc_btn
            page.screenshot(path=str(SNIMKI / "03_svoystva_termofizicheskie_svet.png"))

            report["console_errors"] = console_errors
            report["final_problems"] = problems()

            report["ok"] = (
                report["sidebar_has_0_7_0"]
                and report["base_option_count"] == 14
                and all(report["models_subtabs"].values())
                and has_ti
                and has_g
                and report["has_thermophysical_subtab"]
                and has_calc_btn
                and report["start_problems"]["exception_count"] == 0
                and report["final_problems"]["exception_count"] == 0
                and not report["final_problems"]["keyerror"]
                and not report["final_problems"]["traceback"]
            )
            browser.close()

        (EVIDENCE / "live_check.json").write_text(
            json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
        )
        summary = {
            "ok": report["ok"],
            "sidebar_has_0_7_0": report["sidebar_has_0_7_0"],
            "base_option_count": report["base_option_count"],
            "models_subtabs": report["models_subtabs"],
            "krivaya_techeniya_nested": report["krivaya_techeniya_nested"],
            "has_thermophysical_subtab": report["has_thermophysical_subtab"],
            "thermophysical_calc_button": report["thermophysical_calc_button"],
            "problems": report["final_problems"],
        }
        print(json.dumps(summary, ensure_ascii=False, indent=2))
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
        if "ok" not in report:
            (EVIDENCE / "live_check.json").write_text(
                json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
            )


if __name__ == "__main__":
    raise SystemExit(main())
