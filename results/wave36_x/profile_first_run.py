"""Профилирование первого (холодного) прогона ThermoGar_app.py — все потоки.

Первая версия профилировала только поток AppTest-обвязки (time.sleep-поллинг),
потому что cProfile.Profile().enable() ставит sys.setprofile только на текущий
поток, а сам скрипт Streamlit исполняет в отдельном потоке ScriptRunner.
Здесь используется threading.setprofile(...), чтобы поймать именно работу
скрипта (импорт, разбор баз, рендер вкладок).

Запуск:
    D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe -B -X utf8 ^
        results\\wave36_x\\profile_first_run.py
"""

from __future__ import annotations

import cProfile
import io
import os
import pstats
import sys
import tempfile
import threading
import time
from pathlib import Path

WORKTREE = Path(__file__).resolve().parent.parent.parent
APP = WORKTREE / "app" / "ThermoGar_app.py"
RESULTS = WORKTREE / "results" / "wave36_x"
RESULTS.mkdir(parents=True, exist_ok=True)


def _fresh(name: str) -> str:
    path = Path(tempfile.mkdtemp(prefix=f"tg36_{name}_"))
    print(f"  {name}: {path}", flush=True)
    return str(path)


def main() -> None:
    os.environ["PYTHONHASHSEED"] = "0"
    os.environ["THERMOGAR_STATE_ROOT"] = _fresh("state")
    os.environ["LOCALAPPDATA"] = _fresh("local")
    os.environ["MPLCONFIGDIR"] = _fresh("mpl")

    sys.path.insert(0, str(WORKTREE / "app"))

    from streamlit.testing.v1 import AppTest  # noqa: E402

    at = AppTest.from_file(str(APP), default_timeout=1200)

    profiler = cProfile.Profile()
    # Профилируем ВСЕ потоки, в т.ч. ScriptRunner, который исполняет скрипт.
    threading.setprofile(profiler.dispatcher)
    t0 = time.monotonic()
    try:
        at.run()
    finally:
        threading.setprofile(None)
    t1 = time.monotonic()
    profiler.create_stats()

    wall = t1 - t0
    print(f"run wall-clock: {wall:.2f} s", flush=True)
    print(f"exception: {at.exception!r}", flush=True)

    cum = io.StringIO()
    pstats.Stats(profiler, stream=cum).sort_stats("cumtime").print_stats(100)
    (RESULTS / "profile_run_cumtime.txt").write_text(cum.getvalue(), encoding="utf-8")

    tot = io.StringIO()
    pstats.Stats(profiler, stream=tot).sort_stats("tottime").print_stats(100)
    (RESULTS / "profile_run_tottime.txt").write_text(tot.getvalue(), encoding="utf-8")

    # Только вызовы из кода ThermoGar (app/...), чтобы отделить наш код от
    # pycalphad/streamlit.
    ours = io.StringIO()
    stats = pstats.Stats(profiler, stream=ours)
    stats.sort_stats("cumtime")
    def keep(stat):
        fn = stat[0]
        return "thermogar" in fn.lower() or "ThermoGar" in fn
    stats.print_stats(keep, 100)
    (RESULTS / "profile_run_thermogar_cumtime.txt").write_text(ours.getvalue(), encoding="utf-8")

    (RESULTS / "profile_run_summary.txt").write_text(
        f"wall_clock_seconds: {wall:.2f}\nexception: {at.exception!r}\n",
        encoding="utf-8",
    )
    print("done", flush=True)


if __name__ == "__main__":
    main()
