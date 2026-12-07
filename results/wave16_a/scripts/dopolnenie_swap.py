"""BL-46 (07.12.2026): в ``16A_thermogar.csv`` добавлены ``swap_do_MiB`` и
``prirost_swap_MiB``.

``pik_swap_MiB`` держит **абсолютный** пик занятого swap. У строк, где swap за
задание не рос, в нём стоит состояние машины на входе — отсюда одинаковые
884 МиБ в девяти строках контроля мака. Пик задания и состояние машины столбец
не различал; новые два столбца это разделяют:

* ``swap_do_MiB`` — сколько swap было занято на входе задания (первая попытка);
* ``prirost_swap_MiB`` — насколько он вырос за задание (не меньше нуля).

Числа берутся из ``results/wave16_a/raw/<job_id>.json`` тем же правилом, каким
их собирает ``build_rows()`` в ``tools/study_wave16_a_lilith.py``: попытка с
наибольшим пиком, прирост — ``pik_swap_MiB - swap_do_MiB`` этой же попытки.
Если в записи прироста нет (снята до BL-46), он считается вычитанием.

Почему не пересобираем таблицу целиком: ``table`` требует мака и повторного
прогона 199 заданий. Здесь меняются только два новых столбца по уже снятым
``raw/``; старые столбцы обязаны остаться байт в байт — скрипт это проверяет.

Запуск:

    python results/wave16_a/scripts/dopolnenie_swap.py
"""

from __future__ import annotations

import csv
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
CSV_PATH = ROOT / "results" / "wave16_a" / "16A_thermogar.csv"
RAW = ROOT / "results" / "wave16_a" / "raw"


def attempt_numbers(popytki: list[dict]) -> tuple[float, float]:
    """Состояние swap на входе и прирост за задание, МиБ."""
    if not popytki:
        return 0.0, 0.0
    swap_do = float(popytki[0].get("swap_do_MiB") or 0.0)
    prirost = 0.0
    for attempt in popytki:
        start = float(attempt.get("swap_do_MiB") or 0.0)
        peak = float(attempt.get("pik_swap_MiB") or 0.0)
        growth = attempt.get("prirost_swap_MiB")
        growth = float(growth) if growth is not None else max(0.0, peak - start)
        prirost = max(prirost, growth)
    return swap_do, prirost


def main() -> int:
    original = CSV_PATH.read_bytes().decode("utf-8")
    lines = original.split("\r\n")
    if lines and lines[-1] == "":
        lines = lines[:-1]

    rows = list(csv.reader(lines))
    header = rows[0]
    index = {name: position for position, name in enumerate(header)}
    for required in ("job_id", "metod", "pik_swap_MiB"):
        if required not in index:
            print(f"нет столбца {required}", file=sys.stderr)
            return 1

    out: list[list[str]] = [header + ["swap_do_MiB", "prirost_swap_MiB"]]
    filled = 0
    for row in rows[1:]:
        job_id = row[index["job_id"]]
        csv_swap = row[index["pik_swap_MiB"]]
        swap_do_text = ""
        prirost_text = ""
        if csv_swap:
            path = RAW / f"{job_id}.json"
            second = RAW / f"{job_id}_z2.json"
            if row[index["metod"]] == "Lilit-skript" and second.is_file():
                path = second
            if not path.is_file():
                print(f"{job_id}: нет {path.name}", file=sys.stderr)
                return 1
            data = json.loads(path.read_text("utf-8"))
            popytki = data.get("popytki", [])
            recomputed = max((float(p.get("pik_swap_MiB") or 0.0) for p in popytki), default=0.0)
            if f"{recomputed:.0f}" != csv_swap:
                print(f"{job_id}: в CSV {csv_swap}, по raw {recomputed:.0f}", file=sys.stderr)
                return 1
            swap_do, prirost = attempt_numbers(popytki)
            swap_do_text = f"{swap_do:.0f}"
            prirost_text = f"{prirost:.0f}"
            filled += 1
        out.append(row + [swap_do_text, prirost_text])

    with CSV_PATH.open("w", encoding="utf-8", newline="") as handle:
        writer = csv.writer(handle, lineterminator="\r\n", quoting=csv.QUOTE_ALL)
        writer.writerows(out)

    # Проверка: каждая новая строка начинается со старой байт в байт.
    new_lines = CSV_PATH.read_bytes().decode("utf-8").split("\r\n")
    if new_lines and new_lines[-1] == "":
        new_lines = new_lines[:-1]
    if len(new_lines) != len(lines):
        print(f"строк было {len(lines)}, стало {len(new_lines)}", file=sys.stderr)
        return 1
    for number, (old, new) in enumerate(zip(lines, new_lines), start=1):
        if not new.startswith(old):
            print(f"строка {number} изменилась в старых столбцах:\n  было {old}\n  стало {new}",
                  file=sys.stderr)
            return 1

    print(f"строк {len(lines) - 1}, заполнено swap {filled}; старые столбцы не менялись")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
