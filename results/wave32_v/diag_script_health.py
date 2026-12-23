# -*- coding: utf-8 -*-
"""32-В: диагностика — проходит ли script-health-check на свежем запуске.

Проверяет гипотезу: на свежем запуске с jm_ni (пустой состав) секция
«Кинетика выделений» поднимает UserValueError и script-health-check даёт не-200,
из-за чего launcher.pyw не публикует run.json и healthcheck не HEALTHY.
"""

from __future__ import annotations

import os
import subprocess
import sys
import time
import urllib.error
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
PORT = 8653


def get(port: int, path: str, timeout: int = 10):
    try:
        with urllib.request.urlopen(f"http://127.0.0.1:{port}{path}", timeout=timeout) as r:
            return r.status, r.read(200).decode("utf-8", "replace")
    except urllib.error.HTTPError as exc:
        return exc.code, exc.read(200).decode("utf-8", "replace")
    except Exception as exc:
        return None, str(exc)


def main() -> int:
    env = dict(os.environ)
    env["THERMOGAR_STATE_ROOT"] = str(Path(os.environ.get("TEMP", str(ROOT))) / "tg32v_diag_state")
    env["PYTHONHASHSEED"] = "0"
    env["PYTHONUTF8"] = "1"
    log = open(str(Path(os.environ.get("TEMP", str(ROOT))) / "tg32v_diag_streamlit.log"), "wb")
    proc = subprocess.Popen(
        [
            sys.executable, "-m", "streamlit", "run",
            str(ROOT / "app" / "ThermoGar_app.py"),
            "--server.headless", "true", "--server.port", str(PORT),
            "--server.address", "127.0.0.1",
            "--server.scriptHealthCheckEnabled", "true",
        ],
        cwd=str(ROOT), env=env, stdout=log, stderr=subprocess.STDOUT,
    )
    try:
        deadline = time.monotonic() + 240.0
        while time.monotonic() < deadline:
            if proc.poll() is not None:
                print(f"streamlit exit early: {proc.returncode}")
                break
            code, _ = get(PORT, "/_stcore/health", 5)
            if code == 200:
                break
            time.sleep(1.0)
        else:
            print("health not ready in 240s")
            return 1
        # poll script-health-check
        result = None
        deadline = time.monotonic() + 300.0
        while time.monotonic() < deadline:
            code, body = get(PORT, "/_stcore/script-health-check", 30)
            print(f"script-health-check -> {code} body={body[:120]!r} at {time.monotonic():.0f}s")
            if code in (200, 503):
                result = code
                break
            time.sleep(2.0)
        print(f"FINAL script-health-check: {result}")
        return 0 if result == 200 else 2
    finally:
        if proc.poll() is None:
            proc.terminate()
            try:
                proc.wait(timeout=15)
            except subprocess.TimeoutExpired:
                proc.kill()
        log.close()


if __name__ == "__main__":
    raise SystemExit(main())
