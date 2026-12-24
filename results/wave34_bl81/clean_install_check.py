# -*- coding: utf-8 -*-
"""34-БЛ-81: healthcheck HEALTHY на распакованном stage (образец 32-Б).

Копирует ``dist/stage`` в свежий каталог, запускает ``launcher.pyw`` с изолированным
``LOCALAPPDATA``/``THERMOGAR_STATE_ROOT``, ждёт ``healthcheck.py --json`` == HEALTHY,
останавливает ``stop.pyw``. Evidence — ``results/wave34_bl81/evidence/clean_install_check.json``.

Запуск (после ``packaging\\build_installer.ps1 -Version 0.7.0 -KeepStage``):
    python -B -X utf8 results/wave34_bl81/clean_install_check.py
"""

from __future__ import annotations

import json
import os
import shutil
import subprocess
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HERE = ROOT / "results" / "wave34_bl81"
EVIDENCE = HERE / "evidence"
# Сборка шла из основного дерева (там runtime-источник), поэтому stage лежит
# в dist основного клона, а не в worktree.
STAGE = Path(os.environ.get("TG_STAGE", r"D:\Pets\ThermoGar\dist\stage"))


def main() -> int:
    EVIDENCE.mkdir(parents=True, exist_ok=True)
    install = Path(os.environ.get("TEMP", str(ROOT))) / "tg34_clean_install"
    state = Path(os.environ.get("TEMP", str(ROOT))) / "tg34_clean_state"

    for path in (install, state):
        if path.exists():
            shutil.rmtree(path)
    state.mkdir(parents=True, exist_ok=True)

    report: dict = {"install": str(install), "state": str(state)}
    shutil.copytree(STAGE, install)
    report["install_files"] = sum(1 for _ in install.rglob("*") if _.is_file())

    env = dict(os.environ)
    env["LOCALAPPDATA"] = str(state)
    env["THERMOGAR_STATE_ROOT"] = str(state)
    env["PYTHONHASHSEED"] = "0"
    env["PYTHONUTF8"] = "1"
    env["THERMOGAR_NO_BROWSER"] = "1"

    pythonw = install / "runtime" / "pythonw.exe"
    python = install / "runtime" / "python.exe"
    launcher = install / "launcher.pyw"
    health = install / "healthcheck.py"
    stop = install / "stop.pyw"

    policy = (install / "app" / "thermogar_release_policy.py").read_text("utf-8")
    report["app_version_0_7_0"] = 'APP_VERSION: Final = "0.7.0"' in policy

    launcher_proc = subprocess.Popen([str(pythonw), str(launcher)], cwd=str(install), env=env)
    report["launcher_pid"] = launcher_proc.pid
    healthy = None
    last = ""
    deadline = time.monotonic() + 1800.0
    while time.monotonic() < deadline:
        if launcher_proc.poll() is not None:
            report["launcher_exit_early"] = launcher_proc.returncode
            break
        result = subprocess.run(
            [str(python), str(health), "--json"],
            cwd=str(install), env=env, capture_output=True, text=True, timeout=30,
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
            cwd=str(install), env=env, capture_output=True, text=True, timeout=150,
        )
        report["stop_stdout"] = stop_result.stdout.strip()[:300]
        report["stop_rc"] = stop_result.returncode
    except subprocess.TimeoutExpired:
        report["stop_stdout"] = "TIMEOUT"
        report["stop_rc"] = None

    if launcher_proc.poll() is None:
        try:
            launcher_proc.wait(timeout=30)
        except subprocess.TimeoutExpired:
            launcher_proc.kill()
    report["launcher_final_rc"] = launcher_proc.returncode
    report["ok"] = bool(report["healthy"])

    (EVIDENCE / "clean_install_check.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    print(json.dumps(report, ensure_ascii=False, indent=2))
    return 0 if report["ok"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
