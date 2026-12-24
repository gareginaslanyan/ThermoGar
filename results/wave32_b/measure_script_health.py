# -*- coding: utf-8 -*-
"""32-Б: замер — когда script-health-check отвечает 200 и что его будит.

Проверяет гипотезу: при запуске streamlit headless без клиента скрипт не
выполняется (script-health-check не 200), пока к порту не подключится клиент
(браузер/оболочка). Заодно меряет время первого прогона.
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
PORT = 8654


def get(port: int, path: str, timeout: int = 8):
    try:
        with urllib.request.urlopen(f"http://127.0.0.1:{port}{path}", timeout=timeout) as r:
            return r.status, r.read(200).decode("utf-8", "replace")
    except urllib.error.HTTPError as exc:
        return exc.code, exc.read(200).decode("utf-8", "replace")
    except Exception as exc:
        return None, str(exc)


def main() -> int:
    env = dict(os.environ)
    env["THERMOGAR_STATE_ROOT"] = str(Path(os.environ.get("TEMP", str(ROOT))) / "tg32b_meas_state")
    env["PYTHONHASHSEED"] = "0"
    env["PYTHONUTF8"] = "1"
    log = open(str(Path(os.environ.get("TEMP", str(ROOT))) / "tg32b_meas_streamlit.log"), "wb")
    t0 = time.monotonic()
    proc = subprocess.Popen(
        [sys.executable, "-m", "streamlit", "run",
         str(ROOT / "app" / "ThermoGar_app.py"),
         "--server.headless", "true", "--server.port", str(PORT),
         "--server.address", "127.0.0.1",
         "--server.scriptHealthCheckEnabled", "true"],
        cwd=str(ROOT), env=env, stdout=log, stderr=subprocess.STDOUT,
    )
    try:
        # 1. ждём сервер
        while time.monotonic() - t0 < 120:
            if proc.poll() is not None:
                print(f"streamlit exit early {proc.returncode}", flush=True)
                return 1
            code, _ = get(PORT, "/_stcore/health", 5)
            if code == 200:
                break
            time.sleep(1.0)
        else:
            print("health not ready", flush=True)
            return 1
        print(f"[{time.monotonic()-t0:.1f}s] server up", flush=True)

        # 2. script-health-check БЕЗ клиента (5 опросов)
        for i in range(5):
            code, body = get(PORT, "/_stcore/script-health-check", 8)
            print(f"[{time.monotonic()-t0:.1f}s] no-client poll#{i}: {code} {body[:80]!r}", flush=True)
            time.sleep(1.0)

        # 3. подключаем "клиента" (GET /, как браузер)
        code, _ = get(PORT, "/", 15)
        print(f"[{time.monotonic()-t0:.1f}s] GET / -> {code}", flush=True)

        # 4. script-health-check после клиента
        for i in range(30):
            code, body = get(PORT, "/_stcore/script-health-check", 8)
            print(f"[{time.monotonic()-t0:.1f}s] post-client poll#{i}: {code} {body[:80]!r}", flush=True)
            if code == 200:
                print(f"RESULT: script-health-check 200 at {time.monotonic()-t0:.1f}s", flush=True)
                return 0
            if code == 503:
                print(f"RESULT: script-health-check 503 at {time.monotonic()-t0:.1f}s body={body[:200]!r}", flush=True)
                return 2
            time.sleep(2.0)
        print("RESULT: script-health-check never 200/503", flush=True)
        return 3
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
