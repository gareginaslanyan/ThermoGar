"""BL-45: сторож памяти обязан сработать **до** порога, а не после.

Проба гоняет тот же ``run_process`` из ``tools/study_wave16_a_lilith.py``, что
и расчёт «Лилит», только вместо расчёта — пожиратель памяти (``hog.py``,
около 1,2 ГиБ/с, темп отказов 16-А).

Порог задаётся **абсолютным** числом ГиБ свободной памяти: относительный
(«свободно минус 1,5») не годится, потому что Windows отпускает освобождённые
страницы не сразу, и в серии прогонов стартовое «свободно» падает — замерено
07.12.2026, три прогона подряд дали старты 6,74 / 4,39 / 1,98 ГиБ и порог ушёл
ниже нуля. Перед каждым прогоном проба ждёт восстановления памяти.

Режимы сторожа:

    --rezhim staryy   опрос 1,0 с, без упреждения (как было до BL-45)
    --rezhim novyy    опрос 0,2 с, упреждение 1,0 с (после BL-45)

``promah`` — на сколько ГиБ свободная память провалилась ниже порога до
снятия. Ноль и отрицательные значения — сторож успел; положительные —
промахнулся.

    python results/bl45_probe/probe.py --rezhim staryy --povtor 3
    python results/bl45_probe/probe.py --rezhim novyy  --povtor 3
"""

from __future__ import annotations

import argparse
import json
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent
if str(ROOT / "tools") not in sys.path:
    sys.path.insert(0, str(ROOT / "tools"))

import study_wave16_a_lilith as study  # noqa: E402

RECOVERY_DEADLINE_S = 180.0


def wait_for_memory(need_gib: float) -> float:
    deadline = time.time() + RECOVERY_DEADLINE_S
    while True:
        free = study.free_gib()
        if free >= need_gib or time.time() > deadline:
            return free
        time.sleep(2.0)


def one_run(rezhim: str, porog_gib: float, pauza_s: float) -> dict[str, object]:
    if rezhim == "staryy":
        study.MEMORY_POLL_S = 1.0
        study.MEMORY_LOOKAHEAD_S = 0.0
    else:
        study.MEMORY_POLL_S = 0.2
        study.MEMORY_LOOKAHEAD_S = 1.0

    free_at_start = wait_for_memory(porog_gib + 2.5)
    if pauza_s > 0:
        time.sleep(pauza_s)
        free_at_start = max(free_at_start, study.free_gib())
    record = study.run_process(
        [sys.executable, "-B", str(HERE / "hog.py")],
        HERE / f"hog_{rezhim}.txt",
        abort_gib=porog_gib,
        timeout_s=180,
    )
    minimum = float(record.get("min_svobodno_GiB", free_at_start))
    return {
        "svobodno_na_starte_GiB": round(free_at_start, 3),
        "porog_GiB": round(porog_gib, 3),
        "minimum_svobodno_GiB": round(minimum, 3),
        "promah_GiB": round(porog_gib - minimum, 3),
        "snyat": bool(record.get("snyat")),
        "prichina": str(record.get("prichina_snyatiya", "-")),
        "svobodno_pri_snyatii_GiB": round(float(record.get("svobodno_pri_snyatii_GiB", 0.0)), 3),
        "skorost_GiB_v_s": round(float(record.get("skorost_GiB_v_s", 0.0)), 3),
        "sekund": round(float(record.get("sekund", 0.0)), 2),
    }


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--rezhim", choices=("staryy", "novyy"), required=True)
    parser.add_argument("--porog", type=float, default=3.0, help="порог, ГиБ свободных")
    parser.add_argument("--povtor", type=int, default=1)
    parser.add_argument("--pauza", type=float, default=25.0, help="пауза между прогонами, с")
    args = parser.parse_args()

    runs = []
    for number in range(max(1, args.povtor)):
        runs.append(one_run(args.rezhim, args.porog, args.pauza if number else 0.0))
    worst = max(runs, key=lambda item: float(item["promah_GiB"]))
    summary = {
        "rezhim": args.rezhim,
        "poll_s": study.MEMORY_POLL_S,
        "lookahead_s": study.MEMORY_LOOKAHEAD_S,
        "porog_GiB": args.porog,
        "povtorov": len(runs),
        "hudshiy_promah_GiB": worst["promah_GiB"],
        "itogi": runs,
    }
    out = HERE / f"itogi_{args.rezhim}.json"
    out.write_text(json.dumps(summary, ensure_ascii=False, indent=2), encoding="utf-8")
    print(f"{args.rezhim}: poll={study.MEMORY_POLL_S}s lookahead={study.MEMORY_LOOKAHEAD_S}s "
          f"threshold={args.porog}GiB runs={len(runs)} worst_overshoot_GiB={worst['promah_GiB']} "
          f"worst_min_free_GiB={worst['minimum_svobodno_GiB']} -> {out.name}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
