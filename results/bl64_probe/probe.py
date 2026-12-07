"""BL-64: воркер пула не должен повторно исполнять главный модуль.

Проба показывает это числом: при импорте модуль печатает строку-маркер с
``__name__`` и pid. Если ``spawn`` повторно исполняет главный модуль, маркер
появляется ещё раз — с ``__name__=__mp_main__`` из дочернего процесса.

Запуск без починки и с починкой:

    python results/bl64_probe/probe.py --no-patch
    python results/bl64_probe/probe.py

Подставляемая функция — ``os.getpid``, а не локальная: при снятой записи о
главном модуле воркер не смог бы её распаковать, и проба проверяла бы не то.
Движок передаёт воркеру только ``thermogar_parallel._run_point``, поэтому у
него такой зависимости нет.
"""

from __future__ import annotations

import argparse
import concurrent.futures
import multiprocessing
import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

MARKER = "MAIN-MODULE-EXECUTED"
print(f"{MARKER}: __name__={__name__} pid={os.getpid()}", flush=True)


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--no-patch", action="store_true",
                        help="не ставить починку BL-64 — видно исходное поведение")
    args = parser.parse_args()

    import thermogar_parallel as tp

    if not args.no_patch:
        tp._worker_skips_main_module()

    with concurrent.futures.ProcessPoolExecutor(
        max_workers=1, mp_context=multiprocessing.get_context("spawn")
    ) as pool:
        child_pid = pool.submit(os.getpid).result()

    print(f"RESULT: parent={os.getpid()} worker={child_pid} "
          f"patch={'off' if args.no_patch else 'on'}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
