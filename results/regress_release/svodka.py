"""Сводка выпускной регрессии из журнала в markdown.

Читает ``zhurnal.txt`` и печатает таблицы по меткам: сколько файлов, что прошло,
что упало, что гонять было нечего, и самые долгие файлы. Ничего не считает
заново — только то, что записано в журнале.

Запуск::

    python results/regress_release/svodka.py > tasks/REGRESS_VYPUSK_0_7.md
"""

from __future__ import annotations

from pathlib import Path

HERE = Path(__file__).resolve().parent
JOURNAL = HERE / "zhurnal.txt"

METKI = {
    "notslow": "Обычный проход (`-m \"not slow\"`)",
    "slow": "Медленная метка (`-m slow`)",
    "scenario": "Сценарные скрипты (запуск своим способом)",
}


def chitat() -> list[dict[str, object]]:
    rows: list[dict[str, object]] = []
    for line in JOURNAL.read_text(encoding="utf-8").splitlines():
        parts = line.split("\t")
        if len(parts) != 5:
            continue
        try:
            seconds = float(parts[3].removesuffix(" с"))
        except ValueError:
            seconds = 0.0
        rows.append({"file": parts[0], "marker": parts[1], "code": parts[2],
                     "seconds": seconds, "verdict": parts[4]})
    return rows


def main() -> int:
    rows = chitat()
    print("# Выпускная регрессия ThermoGar: итог")
    print()
    print("Сводка собрана из `results/regress_release/zhurnal.txt` скриптом "
          "`results/regress_release/svodka.py`; полный вывод каждого файла — "
          "`results/regress_release/logi/`.")
    print()
    for marker, title in METKI.items():
        mine = [row for row in rows if row["marker"] == marker]
        if not mine:
            continue
        ok = [row for row in mine if str(row["code"]) == "0"]
        empty = [row for row in mine if str(row["code"]) == "5"]
        bad = [row for row in mine if str(row["code"]) not in ("0", "5")]
        print(f"## {title}")
        print()
        print(f"Файлов в журнале: **{len(mine)}**. Прошли: **{len(ok)}**. "
              f"Гонять нечего (все тесты другой метки): **{len(empty)}**. "
              f"С ошибкой: **{len(bad)}**.")
        print()
        if bad:
            print("| файл | код | итоговая строка |")
            print("|---|---|---|")
            for row in bad:
                print(f"| `{row['file']}` | {row['code']} | {row['verdict']} |")
            print()
        долгие = sorted(ok, key=lambda row: -float(row["seconds"]))[:6]
        if долгие:
            print("Самые долгие:")
            print()
            print("| файл | время | итоговая строка |")
            print("|---|---|---|")
            for row in долгие:
                print(f"| `{row['file']}` | {float(row['seconds']) / 60:.1f} мин | "
                      f"{row['verdict']} |")
            print()
    print("## Оговорки")
    print()
    print("- Предел времени файла считается по **процессорному** времени: машина "
          "уходит в сон, стенные часы идут, работа стоит.")
    print("- Файлы, у которых для метки нет тестов, помечены кодом 5 — это не "
          "ошибка, а «здесь гонять нечего».")
    print("- Сценарные скрипты pytest не собирает: у них ноль тестов, они "
          "запускаются как обычные программы и печатают `RESULT: PASSED`.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
