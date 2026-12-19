# -*- coding: utf-8 -*-
"""29-Б: поднять приложение на 8644 и переснять снимки 29-Д в results/wave29_b/snimki/."""

from __future__ import annotations

import os
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools"))
import make_guide_screens as mgs  # noqa: E402

PORT = 8644
LOGS = ROOT / "results" / "wave29_b" / "logs"


def main() -> int:
    LOGS.mkdir(parents=True, exist_ok=True)
    environment = dict(os.environ)
    environment["THERMOGAR_STATE_ROOT"] = (
        Path(os.environ.get("TEMP", str(ROOT))) / "tg29b_snimki_state"
    ).as_posix()
    environment["PYTHONHASHSEED"] = "0"
    environment["PYTHONUTF8"] = "1"
    log_file = (LOGS / "streamlit_snimki.log").open("wb")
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
    try:
        deadline = time.monotonic() + 180.0
        while time.monotonic() < deadline:
            if process.poll() is not None:
                raise RuntimeError(f"Streamlit завершился: {process.returncode}")
            if mgs.app_is_ready(PORT):
                break
            time.sleep(1.0)
        else:
            raise RuntimeError("Streamlit не поднялся за 180 с")
        result = subprocess.run(
            [
                sys.executable,
                "-B",
                "-X",
                "utf8",
                str(ROOT / "results" / "wave29_b" / "scripts" / "snimki.py"),
                "--port",
                str(PORT),
            ],
            cwd=str(ROOT),
            env=environment,
        )
        print(f"SNIMKI_EXIT={result.returncode}", flush=True)
        return result.returncode
    finally:
        if process.poll() is None:
            process.terminate()
            try:
                process.wait(timeout=15)
            except subprocess.TimeoutExpired:
                process.kill()
                process.wait(timeout=15)
        log_file.close()


if __name__ == "__main__":
    raise SystemExit(main())
