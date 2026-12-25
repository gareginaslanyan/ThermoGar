"""Замер стенных часов одного холодного первого прогона (без cProfile).

То же, что профилировалось, но без накладных расходов профилировщика: свежие
temp-каталоги (холодный state + холодный db_cache), один
AppTest.from_file(...).run(). Печатает секунды и исключение.

Запуск:
    D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe -B -X utf8 ^
        results\\wave36_x\\measure_first_run.py
"""

from __future__ import annotations

import os
import sys
import tempfile
import time
from pathlib import Path

WORKTREE = Path(__file__).resolve().parent.parent.parent
APP = WORKTREE / "app" / "ThermoGar_app.py"
RESULTS = WORKTREE / "results" / "wave36_x"


def main() -> None:
    os.environ["PYTHONHASHSEED"] = "0"
    os.environ["THERMOGAR_STATE_ROOT"] = tempfile.mkdtemp(prefix="tg36_state_")
    os.environ["LOCALAPPDATA"] = tempfile.mkdtemp(prefix="tg36_local_")
    os.environ["MPLCONFIGDIR"] = tempfile.mkdtemp(prefix="tg36_mpl_")
    sys.path.insert(0, str(WORKTREE / "app"))

    from streamlit.testing.v1 import AppTest

    at = AppTest.from_file(str(APP), default_timeout=1200)
    t0 = time.monotonic()
    at.run()
    wall = time.monotonic() - t0
    print(f"first_run_wall_seconds: {wall:.2f}", flush=True)
    print(f"exception: {at.exception!r}", flush=True)
    (RESULTS / "measure_first_run.txt").write_text(
        f"first_run_wall_seconds: {wall:.2f}\nexception: {at.exception!r}\n",
        encoding="utf-8",
    )


if __name__ == "__main__":
    main()
