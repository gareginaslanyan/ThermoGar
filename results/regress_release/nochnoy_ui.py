"""Медленные матрицы интерфейса — отдельным процессом, вне сессии агента.

Зачем отдельный файл: среда за ночь перезапускалась трижды и убивала фоновые
прогоны. Процесс, запущенный через ``Start-Process``, живёт сам по себе;
его ход виден в ``nochnoy_ui_sostoyanie.txt``, вывод каждого файла — в
``logi/<файл>__slow.log``.

Запуск::

    Start-Process .\\.venv-windows\\Scripts\\python.exe -ArgumentList '-B','-X','utf8',
        'results\\regress_release\\nochnoy_ui.py' -WindowStyle Hidden
"""

from __future__ import annotations

import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
PYTHON = ROOT / ".venv-windows" / "Scripts" / "python.exe"
LOGS = ROOT / "results" / "regress_release" / "logi"
SOSTOYANIE = ROOT / "results" / "regress_release" / "nochnoy_ui_sostoyanie.txt"
FILES = ["test_ui_g.py", "test_ui_h.py"]


def zapis(text: str) -> None:
    with SOSTOYANIE.open("a", encoding="utf-8") as handle:
        handle.write(f"[{time.strftime('%Y-%m-%d %H:%M:%S')}] {text}\n")


def main() -> int:
    SOSTOYANIE.write_text("", encoding="utf-8")
    zapis(f"старт, файлов {len(FILES)}")
    for name in FILES:
        zapis(f"пошёл {name}")
        log = LOGS / f"{name}__slow.log"
        began = time.time()
        with log.open("wb") as out:
            code = subprocess.call(
                [str(PYTHON), "-B", "-X", "utf8", "-m", "pytest", f"tools/{name}",
                 "-m", "slow", "-v", "--timeout=900", "-p", "no:cacheprovider"],
                cwd=str(ROOT), stdout=out, stderr=subprocess.STDOUT,
                stdin=subprocess.DEVNULL,
            )
        zapis(f"кончил {name}, код {code}, {time.time() - began:.0f} с по часам")
    zapis("всё")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
