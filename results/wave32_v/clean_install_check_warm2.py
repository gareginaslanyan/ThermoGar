# -*- coding: utf-8 -*-
"""32-В: прогрев байткод-кэша рантайма + healthcheck на распакованной поставке.

Первый и второй прогоны дали «NO_RUN»: launcher.pyw ждёт готовности Streamlit
240 с (стенные), а рантайм поставки запускается с ``-B`` (не пишет .pyc) и без
заранее скомпилированного байткода — холодный импорт pycalphad/streamlit при
спящей машине не укладывается в 240 с стенных. Здесь байткод рантайма
прогревается заранее (импорт тяжёлых модулей БЕЗ ``-B``), после чего ``-B``-запуск
launcher переиспользует готовые .pyc и укладывается в бюджет.
"""

from __future__ import annotations

import json
import os
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HERE = ROOT / "results" / "wave32_v"
EVIDENCE = HERE / "evidence"


def main() -> int:
    EVIDENCE.mkdir(parents=True, exist_ok=True)
    install = Path(os.environ.get("TEMP", str(ROOT))) / "tg32_clean_install"
    state = Path(os.environ.get("TEMP", str(ROOT))) / "tg32_clean_state"
    python = install / "runtime" / "python.exe"
    pythonw = install / "runtime" / "pythonw.exe"
    health = install / "healthcheck.py"
    stop = install / "stop.pyw"
    launcher_py = install / "launcher.pyw"

    report: dict = {"install": str(install), "state": str(state)}

    # 1. Прогрев байткода (без -B, чтобы .pyc записались в runtime).
    warm_env = dict(os.environ)
    warm_env["PYTHONHASHSEED"] = "0"
    warm_env["PYTHONUTF8"] = "1"
    t0 = time.monotonic()
    try:
        warm = subprocess.run(
            [str(python), "-X", "utf8", "-c", "import pycalphad, streamlit, kawin, numpy, pandas"],
            cwd=str(install),
            env=warm_env,
            capture_output=True,
            text=True,
            timeout=900,
        )
        report["warm_rc"] = warm.returncode
        report["warm_stderr_tail"] = warm.stderr.strip()[-400:]
    except subprocess.TimeoutExpired:
        report["warm_rc"] = "TIMEOUT"
    report["warm_seconds"] = round(time.monotonic() - t0, 1)

    # 2. Запуск launcher с -B-ребёнком, теперь с готовым .pyc.
    env = dict(os.environ)
    env["LOCALAPPDATA"] = str(state)
    env["THERMOGAR_STATE_ROOT"] = str(state)
    env["PYTHONHASHSEED"] = "0"
    env["PYTHONUTF8"] = "1"
    env["THERMOGAR_NO_BROWSER"] = "1"

    launcher = subprocess.Popen([str(pythonw), str(launcher_py)], cwd=str(install), env=env)
    report["launcher_pid"] = launcher.pid
    healthy = None
    last = ""
    deadline = time.monotonic() + 600.0
    while time.monotonic() < deadline:
        if launcher.poll() is not None:
            report["launcher_exit_early"] = launcher.returncode
            break
        result = subprocess.run(
            [str(python), str(health), "--json"],
            cwd=str(install),
            env=env,
            capture_output=True,
            text=True,
            timeout=30,
        )
        last = result.stdout.strip()
        try:
            parsed = json.loads(last)
            if parsed.get("status") == "HEALTHY":
                healthy = parsed
                break
        except Exception:
            pass
        time.sleep(1.0)

    report["healthy"] = healthy is not None
    report["health_status"] = (healthy or {}).get("status")
    report["health_last"] = last[:400]
    if healthy:
        report["ui_port"] = healthy.get("ui_port")
        report["control_port"] = healthy.get("control_port")

    try:
        stop_result = subprocess.run(
            [str(python), str(stop), "--json"],
            cwd=str(install),
            env=env,
            capture_output=True,
            text=True,
            timeout=150,
        )
        report["stop_stdout"] = stop_result.stdout.strip()[:300]
        report["stop_rc"] = stop_result.returncode
    except subprocess.TimeoutExpired:
        report["stop_stdout"] = "TIMEOUT"
        report["stop_rc"] = None

    if launcher.poll() is None:
        try:
            launcher.wait(timeout=30)
        except subprocess.TimeoutExpired:
            launcher.kill()
    report["launcher_final_rc"] = launcher.returncode
    report["ok"] = bool(report["healthy"])

    (EVIDENCE / "clean_install_check_warm2.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    print(json.dumps(report, ensure_ascii=False, indent=2))
    return 0 if report["ok"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
