"""Выпускная регрессия ThermoGar: пофайловый прогон ``tools`` с надёжным пределом.

Зачем свой прогонщик. Два прошлых подхода не дали вердикта:

* один общий процесс pytest шёл 96 минут одним куском и был остановлен;
* ``subprocess.run(capture_output=True, timeout=...)`` вешается на пределе,
  когда внук теста (поток пула, дочерний python) держит унаследованную трубу
  вывода: ``run`` убивает только прямой процесс, а потом ждёт EOF на трубе.

Здесь поэтому:

* вывод пишется в **файл**, а не в трубу, — держать нечего, зависания нет;
* тест запускается в своей группе процессов, на пределе дерево снимается
  ``taskkill /F /T``;
* вердикт по каждому файлу пишется в журнал сразу после файла, поэтому
  частичный результат сохраняется и прогон можно продолжить (``--skip-ok``).

Запуск:

    python results/regress_release/progon.py                 # не-slow, всё
    python results/regress_release/progon.py --marker slow    # медленные
    python results/regress_release/progon.py --only test_density.py
    python results/regress_release/progon.py --skip-ok        # продолжить

Файлы результата:

    zhurnal.txt   — строки «файл, метка, код, время, вердикт»
    itogi.json    — те же строки машиночитаемо
    logi/         — полный вывод pytest по каждому файлу
"""

from __future__ import annotations

import argparse
import json
import os
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TOOLS = ROOT / "tools"
PYTHON = ROOT / ".venv-windows" / "Scripts" / "python.exe"
HERE = Path(__file__).resolve().parent
LOGS = HERE / "logi"
JOURNAL = HERE / "zhurnal.txt"
ITOGI = HERE / "itogi.json"

# Файлы, которые заведомо тяжёлые: AppTest по трём базам, запуск приложения.
HEAVY = {"test_ui_f.py", "test_ui_g.py", "test_ui_h.py", "test_backend_calculations.py"}

MARKERS = {"notslow": "not slow", "slow": "slow", "all": None, "scenario": None}

# Сценарные скрипты: pytest в них тест-кейсов не видит (собран 0 тестов), они
# запускаются своим способом — как обычная программа. Так их гонял и 11-Р.
SCENARNYE = [
    "thermogar_converter_patch_test.py",
    "thermogar_diffusion_test.py",
    "thermogar_fe_database_test.py",
    "thermogar_physical_test.py",
    "thermogar_precipitation_test.py",
    "thermogar_properties_test.py",
    "thermogar_self_test.py",
]


def test_files() -> list[str]:
    names = {path.name for path in TOOLS.glob("test_*.py")}
    names |= {path.name for path in TOOLS.glob("*_test.py")}
    return sorted(names)


def read_journal() -> list[dict[str, object]]:
    if not JOURNAL.exists():
        return []
    rows: list[dict[str, object]] = []
    for line in JOURNAL.read_text(encoding="utf-8").splitlines():
        parts = line.split("\t")
        if len(parts) != 5:
            continue
        rows.append(
            {"file": parts[0], "marker": parts[1], "code": parts[2],
             "seconds": float(parts[3].removesuffix(" с")), "verdict": parts[4]}
        )
    return rows


def write_journal(rows: list[dict[str, object]]) -> None:
    lines = [
        f"{row['file']}\t{row['marker']}\t{row['code']}\t{row['seconds']:.1f} с\t{row['verdict']}"
        for row in rows
    ]
    JOURNAL.write_text("\n".join(lines) + "\n", encoding="utf-8")
    ITOGI.write_text(
        json.dumps({"root": str(ROOT), "rows": rows}, ensure_ascii=False, indent=2) + "\n",
        encoding="utf-8",
    )


def last_line(path: Path) -> str:
    try:
        text = path.read_text(encoding="utf-8", errors="replace")
    except OSError:
        return ""
    lines = [line.strip() for line in text.strip().splitlines() if line.strip()]
    return lines[-1] if lines else ""


def kill_tree(pid: int) -> None:
    try:
        subprocess.run(
            ["taskkill", "/F", "/T", "/PID", str(pid)],
            capture_output=True, text=True, timeout=120,
        )
    except (OSError, subprocess.SubprocessError):
        pass


def cpu_seconds(pid: int) -> float:
    """Сколько процессорного времени сожгло дерево процессов, секунды.

    Предел считается по этому числу, а не по стенным часам: машина уходит в
    сон, стенные часы идут, а работа стоит. 11.12.2026 ``test_ui_f -m slow``
    провисел 11 ч 30 мин, потратив 117 с процессорного времени, — по стенным
    часам это «очень долго», по делу это «почти не начинал».
    """

    try:
        import psutil
    except ImportError:
        return 0.0
    total = 0.0
    try:
        root = psutil.Process(pid)
    except psutil.Error:
        return 0.0
    for process in [root, *root.children(recursive=True)]:
        try:
            times = process.cpu_times()
        except psutil.Error:
            continue
        total += times.user + times.system
    return total


def run_one(name: str, marker: str, limit: int, wall_limit: int) -> dict[str, object]:
    tag = marker.replace(" ", "_")
    log = LOGS / f"{name}__{tag}.log"
    if marker == "scenario":
        command = [str(PYTHON), "-B", "-X", "utf8", f"tools/{name}"]
        text = (TOOLS / name).read_text(encoding="utf-8", errors="replace")
        if "--project-root" in text:
            command += ["--project-root", str(ROOT)]
    else:
        command = [str(PYTHON), "-B", "-X", "utf8", "-m", "pytest", f"tools/{name}",
                   "-q", "-p", "no:cacheprovider"]
        expression = MARKERS[marker]
        if expression:
            command += ["-m", expression]
        if name in HEAVY:
            # У тяжёлых файлов нужен видимый ход: -q не печатает ничего до
            # итоговой строки, и по логу нельзя понять, живёт прогон или встал.
            command.append("-v")

    env = dict(os.environ)
    env["PYTHONHASHSEED"] = "0"
    env["PYTHONIOENCODING"] = "utf-8"

    # Два предела. Основной — по процессорному времени: сон машины его не
    # тратит, поэтому «долго» здесь значит «действительно считал». Второй — по
    # стенным часам, страховка от настоящего зависания, когда не тратится и ЦП.
    began = time.time()
    wall_deadline = began + wall_limit
    with log.open("wb") as out:
        flags = 0
        if os.name == "nt":
            flags = subprocess.CREATE_NEW_PROCESS_GROUP
        process = subprocess.Popen(
            command, cwd=str(ROOT), stdout=out, stderr=subprocess.STDOUT,
            stdin=subprocess.DEVNULL, env=env, creationflags=flags,
        )
        next_beat = began + 300
        while True:
            code: object = process.poll()
            if code is not None:
                break
            now = time.time()
            spent = cpu_seconds(process.pid)
            if spent >= limit:
                kill_tree(process.pid)
                try:
                    process.wait(timeout=120)
                except subprocess.TimeoutExpired:
                    pass
                code = "предел ЦП"
                break
            if now >= wall_deadline:
                kill_tree(process.pid)
                try:
                    process.wait(timeout=120)
                except subprocess.TimeoutExpired:
                    pass
                code = "предел часов"
                break
            if now >= next_beat:
                print(f"    … {name}: {now - began:.0f} с по часам, "
                      f"{spent:.0f} с по ЦП", flush=True)
                next_beat = now + 300
            time.sleep(2)

    seconds = time.time() - began
    verdict = last_line(log)
    if code in ("предел ЦП", "предел часов"):
        verdict = f"{code} ({limit} с ЦП / {wall_limit} с часов), хвост: {verdict or 'вывода нет'}"
    return {"file": name, "marker": marker, "code": str(code),
            "seconds": seconds, "verdict": verdict}


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--marker", default="notslow", choices=sorted(MARKERS))
    parser.add_argument("--only", default="", help="имена файлов через запятую")
    parser.add_argument("--limit", type=int, default=2400, help="предел на файл, с")
    parser.add_argument("--wall-limit", type=int, default=14400,
                        help="страховка по стенным часам на файл, с")
    parser.add_argument("--heavy-limit", type=int, default=7200,
                        help="предел на тяжёлый файл (UI, backend), с")
    parser.add_argument("--skip-ok", action="store_true",
                        help="пропустить файлы, уже прошедшие с этой меткой")
    args = parser.parse_args()

    LOGS.mkdir(parents=True, exist_ok=True)
    names = SCENARNYE if args.marker == "scenario" else test_files()
    if args.only:
        wanted = [part.strip() for part in args.only.split(",") if part.strip()]
        unknown = [name for name in wanted if name not in names]
        if unknown:
            print(f"нет таких файлов: {', '.join(unknown)}", file=sys.stderr)
            return 2
        names = wanted

    rows = read_journal()
    done_ok = {
        str(row["file"]) for row in rows
        if str(row["code"]) == "0" and str(row["marker"]) == args.marker
    }
    if args.skip_ok:
        names = [name for name in names if name not in done_ok]

    print(f"файлов к прогону: {len(names)} (метка {args.marker})", flush=True)
    began = time.perf_counter()
    for index, name in enumerate(names, start=1):
        limit = args.heavy_limit if name in HEAVY else args.limit
        row = run_one(name, args.marker, limit, args.wall_limit)
        # Свежий снимок журнала: пока файл считался, в него мог писать другой
        # прогон. 11.12.2026 так и вышло — два прогона шли одновременно, и
        # поздний затёр строки, вписанные руками после отсоединённого прогона.
        rows = read_journal()
        rows = [old for old in rows
                if not (old["file"] == row["file"] and old["marker"] == row["marker"])]
        rows.append(row)
        rows.sort(key=lambda item: (str(item["marker"]), str(item["file"])))
        write_journal(rows)
        passed = "ок " if str(row["code"]) == "0" else "ОШИБКА"
        print(f"[{index}/{len(names)}] {passed} {name}: код {row['code']}, "
              f"{row['seconds']:.0f} с — {row['verdict']}", flush=True)

    mine = [row for row in rows if str(row["marker"]) == args.marker]
    # Код 5 — pytest не собрал ни одного теста: у файла все кейсы помечены slow,
    # он пойдёт в медленном проходе. Это не ошибка, а «здесь гонять нечего».
    bad = [row for row in mine if str(row["code"]) not in ("0", "5")]
    empty = [row for row in mine if str(row["code"]) == "5"]
    total = time.perf_counter() - began
    print(f"\nитог: файлов {len(mine)}, с ошибкой {len(bad)}, "
          f"без тестов для этой метки {len(empty)}, "
          f"этот прогон {total / 60:.1f} мин", flush=True)
    for row in empty:
        print(f"  пусто {row['file']}: {row['verdict']}", flush=True)
    for row in bad:
        print(f"  ОШИБКА {row['file']}: {row['verdict']}", flush=True)
    return 0 if not bad else 1


if __name__ == "__main__":
    raise SystemExit(main())
