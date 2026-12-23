# -*- coding: utf-8 -*-
"""32-В (тёплый повтор): healthcheck на распакованной поставке с прогретым кэшем.

Первый прогон `clean_install_check.py` дал ложный «NO_RUN»: холодный старт
(импорт pycalphad) превысил бюджет обнаружения launcher.pyw (240 с) из-за сна
машины. Здесь кэш уже прогрет — тот же каталог `tg32_clean_install` и состояние
`tg32_clean_state` переиспользуются, поэтому старт должен уложиться в бюджет.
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
    env = dict(os.environ)
    env["LOCALAPPDATA"] = str(state)
    env["THERMOGAR_STATE_ROOT"] = str(state)
    env["PYTHONHASHSEED"] = "0"
    env["PYTHONUTF8"] = "1"
    env["THERMOGAR_NO_BROWSER"] = "1"

    pythonw = install / "runtime" / "pythonw.exe"
    python = install / "runtime" / "python.exe"
    health = install / "healthcheck.py"
    stop = install / "stop.pyw"
    launcher_py = install / "launcher.pyw"

    report: dict = {"install": str(install), "state": str(state)}
    launcher = subprocess.Popen(
        [str(pythonw), str(launcher_py)], cwd=str(install), env=env
    )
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

    (EVIDENCE / "clean_install_check_warm.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    print(json.dumps(report, ensure_ascii=False, indent=2))
    return 0 if report["ok"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
