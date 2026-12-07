"""24-А, приёмка: пофайловая быстрая регрессия ``tools``.

Полный прогон одним процессом идёт одним тяжёлым тестом и вердикта не даёт за
разумное время (остановлен на 96-й минуте 07.12.2026). Здесь каждый файл
запускается отдельным процессом со своим пределом времени: один медленный файл
не держит остальные, а итог виден по каждому файлу.

Пишет ``results/wave24_a/regress_po_faylam.txt`` после каждого файла, чтобы
частичный результат сохранялся.

Запуск:

    python results/wave24_a/regress_po_faylam.py [--limit 1500]
"""

from __future__ import annotations

import argparse
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TOOLS = ROOT / "tools"
PYTHON = ROOT / ".venv-windows" / "Scripts" / "python.exe"
REPORT = Path(__file__).resolve().parent / "regress_po_faylam.txt"


def test_files() -> list[str]:
    names = {path.name for path in TOOLS.glob("test_*.py")}
    names |= {path.name for path in TOOLS.glob("*_test.py")}
    return sorted(names)


def last_line(text: str) -> str:
    lines = [line.strip() for line in text.strip().splitlines() if line.strip()]
    return lines[-1] if lines else ""


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--limit", type=int, default=1500, help="предел на файл, с")
    args = parser.parse_args()

    rows: list[str] = []
    failures = 0
    started = time.perf_counter()
    for name in test_files():
        begin = time.perf_counter()
        verdict = ""
        try:
            completed = subprocess.run(
                [str(PYTHON), "-B", "-X", "utf8", "-m", "pytest", f"tools/{name}",
                 "-q", "-p", "no:cacheprovider", "-m", "not slow"],
                cwd=ROOT, capture_output=True, text=True, encoding="utf-8",
                errors="replace", timeout=args.limit,
            )
            code = completed.returncode
            verdict = last_line(completed.stdout) or last_line(completed.stderr)
        except subprocess.TimeoutExpired:
            code = "таймаут"
            verdict = f"превышен предел {args.limit} с"
        seconds = time.perf_counter() - begin
        if code != 0:
            failures += 1
        rows.append(f"{name}\t{code}\t{seconds:.1f} с\t{verdict}")
        REPORT.write_text("\n".join(rows) + "\n", encoding="utf-8")
        print(f"{name}: {code} ({seconds:.0f} с) {verdict}", flush=True)

    total = time.perf_counter() - started
    summary = f"\nфайлов {len(rows)}, с ошибкой {failures}, всего {total / 60:.1f} мин"
    with REPORT.open("a", encoding="utf-8") as handle:
        handle.write(summary + "\n")
    print(summary)
    return 0 if failures == 0 else 1


if __name__ == "__main__":
    raise SystemExit(main())
