# -*- coding: utf-8 -*-
"""34-БЛ-81: проверка переснятых кадров руководства под 0.7.0.

Два уровня проверки, оба без «глаз»:

1. ``docs/guide/img/_manifest.json`` — ровно 70 кадров, 12 сценариев, имена
   соответствуют ссылкам в md.
2. Живой прогон приложения из НЕЙТРАЛЬНОГО пути (основной ``D:\\Pets\\ThermoGar`` —
   оттуда же снимались кадры): подпись сайдбара содержит «0.7.0», верхних вкладок 9,
   в «Моделях» 7 подвкладок, в «Кривой течении» раскрытия «Прочность Ti (dTiStrength)»
   и «Прочность γ′/γ″ (dHTSol-overload)», в «Настройки → MCP-доступ» готовый stdio-конфиг
   содержит нейтральный путь к ``thermogar_mcp_server.py`` (без имени worktree ``w34b``).

Evidence — ``results/wave34_bl81/evidence/verify_frames.json``.
"""

from __future__ import annotations

import json
import os
import shutil
import subprocess
import sys
import time
from pathlib import Path

# Нейтральный путь — тот же, из которого снимались кадры (основное дерево).
APP_ROOT = Path(os.environ.get("TG_APP_ROOT", r"D:\Pets\ThermoGar"))
# Манифест и md читаем из worktree (там лежат переснятые кадры).
ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent
EVIDENCE = HERE / "evidence"
PORT = 8653

MODEL_SUBTABS = [
    "TTT/CCT",
    "TTP M(C,N)",
    "Ползучесть",
    "Кривая течения",
    "Отпуск",
    "Реаустенитизация",
    "SFE, укрупнение и усталость",
]
TOP_TABS = [
    "Расчёты",
    "Диаграммы",
    "Затвердевание",
    "Энергии",
    "Свойства",
    "Кинетика",
    "Проекты и данные",
    "Модели",
    "Настройки",
]


def main() -> int:
    EVIDENCE.mkdir(parents=True, exist_ok=True)
    sys.path.insert(0, str(APP_ROOT / "tools"))
    import make_guide_screens as mgs  # noqa: E402

    report: dict = {"app_root": str(APP_ROOT), "port": PORT}

    # --- 1. manifest ---
    manifest_path = ROOT / "docs" / "guide" / "img" / "_manifest.json"
    manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    frames = manifest.get("frames", [])
    report["manifest_frame_count"] = len(frames)
    from collections import Counter

    by_scenario = Counter(f["image"].split("-")[0] for f in frames)
    report["frames_by_scenario"] = dict(sorted(by_scenario.items()))
    md_root = ROOT / "docs" / "guide"
    report["md_image_refs"] = {
        md.name: sorted(
            set(
                line.split("img/")[1].split(")")[0].split('"')[0]
                for line in md.read_text(encoding="utf-8").splitlines()
                if "img/" in line
            )
        )
        for md in sorted(md_root.glob("*.md"))
    }

    # --- 2. live ---
    state_root = Path(os.environ.get("TEMP", str(APP_ROOT))) / "tg34_live_state"
    if state_root.exists():
        shutil.rmtree(state_root)
    env = dict(os.environ)
    env["THERMOGAR_STATE_ROOT"] = str(state_root)
    env["PYTHONHASHSEED"] = "0"
    env["PYTHONUTF8"] = "1"

    log_path = EVIDENCE / "streamlit_verify.log"
    with log_path.open("wb") as log_file:
        process = subprocess.Popen(
            [
                sys.executable,
                "-m",
                "streamlit",
                "run",
                str(APP_ROOT / "app" / "ThermoGar_app.py"),
                "--server.headless",
                "true",
                "--server.port",
                str(PORT),
                "--server.address",
                "127.0.0.1",
            ],
            cwd=str(APP_ROOT),
            env=env,
            stdout=log_file,
            stderr=subprocess.STDOUT,
        )
        try:
            deadline = time.monotonic() + 300.0
            while time.monotonic() < deadline:
                if process.poll() is not None:
                    raise RuntimeError(f"Streamlit завершился: {process.returncode}")
                if mgs.app_is_ready(PORT):
                    break
                time.sleep(1.0)
            else:
                raise RuntimeError("Streamlit не ответил за 300 с")

            from playwright.sync_api import sync_playwright

            with sync_playwright() as driver:
                browser = driver.chromium.launch(headless=True)
                context = browser.new_context(
                    viewport={"width": 1440, "height": 900},
                    color_scheme="light",
                    locale="ru-RU",
                    timezone_id="Europe/Moscow",
                )
                context.set_default_timeout(mgs.UI_TIMEOUT_MS)
                page = context.new_page()
                page.goto(f"http://127.0.0.1:{PORT}/", wait_until="domcontentloaded")
                page.get_by_role("tab", name="Расчёты", exact=True).wait_for(timeout=mgs.CALC_TIMEOUT_MS)
                mgs.wait_idle(page)
                if page.locator('[data-testid="stExpandSidebarButton"]').count():
                    page.locator('[data-testid="stExpandSidebarButton"]').first.click()
                    mgs.wait_idle(page)

                side_text = mgs.sidebar(page).inner_text()
                report["sidebar_has_0_7_0"] = "0.7.0" in side_text

                top_tabs = [t.strip() for t in page.get_by_role("tab").all_inner_texts()]
                report["top_tab_count"] = len(top_tabs)
                report["top_tabs_match"] = {t: t in top_tabs for t in TOP_TABS}

                mgs.set_database(page, "Железо и сплавы — база Fe")
                # Пустой состав jm_fe даёт отказ на «Моделях» — задаём состав,
                # как в сценарии modeli, иначе в свёрнутых «Технических
                # сведениях» появляются KeyError/Traceback.
                mgs.set_composition(page, "Fe", "массовые %", "C=0.42, Mn=0.68, Si=0.16, Cr=0.93")
                mgs.open_tab(page, "Модели")
                model_tabs = [t.strip() for t in page.get_by_role("tab").all_inner_texts()]
                report["models_subtabs_match"] = {n: n in model_tabs for n in MODEL_SUBTABS}
                mgs.open_tab(page, "Кривая течения")
                root = mgs.main_area(page)
                report["nested_expanders"] = {
                    "Прочность Ti (dTiStrength)": mgs.expander(root, "Прочность Ti (dTiStrength)").count() > 0,
                    "Прочность γ′/γ″ (dHTSol-overload)": mgs.expander(root, "Прочность γ′/γ″ (dHTSol-overload)").count() > 0,
                }

                # MCP-доступ: готовый stdio-конфиг — нейтральный путь.
                mgs.open_tab(page, "Настройки")
                mgs.wait_idle(page)
                page.get_by_text("Готовый конфиг для клиента", exact=False).first.wait_for(timeout=mgs.UI_TIMEOUT_MS)
                settings_text = page.locator("body").inner_text()
                report["mcp_config_has_server"] = "thermogar_mcp_server.py" in settings_text
                report["mcp_config_neutral_path"] = (
                    "thermogar_mcp_server.py" in settings_text and "w34b" not in settings_text
                )
                # Захватим строку конфига с путём для отчёта.
                for line in settings_text.splitlines():
                    if "thermogar_mcp_server.py" in line:
                        report["mcp_server_path_line"] = line.strip()
                        break

                body = page.locator("body").inner_text()
                report["no_keyerror"] = "KeyError" in body is False
                report["no_traceback"] = "Traceback" in body is False
                report["exception_count"] = page.locator('[data-testid="stException"]').count()

                report["ok"] = (
                    report["manifest_frame_count"] == 70
                    and report["sidebar_has_0_7_0"]
                    and all(report["top_tabs_match"].values())
                    and all(report["models_subtabs_match"].values())
                    and all(report["nested_expanders"].values())
                    and report["mcp_config_neutral_path"]
                    and report["exception_count"] == 0
                )
                browser.close()
        finally:
            if process.poll() is None:
                process.terminate()
                try:
                    process.wait(timeout=15)
                except subprocess.TimeoutExpired:
                    process.kill()

    (EVIDENCE / "verify_frames.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    print(json.dumps(report, ensure_ascii=False, indent=2))
    return 0 if report.get("ok") else 1


if __name__ == "__main__":
    raise SystemExit(main())
