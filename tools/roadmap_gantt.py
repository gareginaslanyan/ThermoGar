"""Диаграмма Ганта дорожной карты выпуска 0.7.0.

Рисует две дорожки явно разными цветами: цепочку (последовательно, ничего не
обойти) и параллельные задачи (между собой независимы и идут одновременно).
Сложность — по времени: 1/3 до 2 часов, 2/3 от 2 часов до дня, 3/3 больше дня.

Запуск::

    python tools/roadmap_gantt.py
"""

from __future__ import annotations

from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Patch

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "tasks" / "dorozhnaya_karta_gant.png"

# (имя, часы, сложность). Цепочка — строго друг за другом.
CEP = [
    ("Слияние 26-А: пять наборов тестов", 2.0, "1/3"),
    ("Версия 0.7.0 + сборка + чистая папка", 4.0, "2/3"),
    ("Выпуск 0.7.0: тег, публикация", 0.5, "1/3"),
    ("BL-81: кадры + пересборка", 16.0, "3/3"),
]

# Параллельные — начинаются сразу, друг от друга не зависят.
PAR = [
    ("BL-51 воспроизводимость 14-й знак", 4.0, "1/3"),
    ("BL-86 DP(HCP_A3,CR:N)", 8.0, "2/3"),
    ("BL-85 Fe2Mo −7,5 %", 10.0, "3/3"),
    ("BL-28 KWN 246 против 97", 12.0, "3/3"),
]

ZELENYJ = "#2e7d32"
SINIJ = "#1565c0"
ZAMEDLENIE = "#ef6c00"
SERYJ = "#9e9e9e"


def draw() -> Path:
    vysota = 0.62
    fig, ax = plt.subplots(figsize=(13.5, 6.6), dpi=150)

    rows: list[tuple[str, float, float, str, str]] = []
    t = 0.0
    for name, hours, level in CEP:
        rows.append((name, t, hours, level, "cep"))
        t += hours
    konec_cep = t

    # Параллельные идут с нуля, каждая в своей строке.
    for name, hours, level in PAR:
        rows.append((name, 0.0, hours, level, "par"))

    # Порядок сверху вниз: сначала цепочка, потом параллельные.
    rows.sort(key=lambda item: (item[4] != "cep",))

    for index, (name, start, hours, level, kind) in enumerate(rows):
        y = len(rows) - index - 1
        colour = SINIJ if kind == "par" else ZAMEDLENIE
        ax.barh(y, hours, left=start, height=vysota, color=colour,
                edgecolor="black", linewidth=0.6, alpha=0.9)
        ax.text(start + hours + 0.25, y, f"{hours:g} ч · [сложность {level}]",
                va="center", fontsize=8.5, color="#212121")
        ax.text(-0.4, y, name, va="center", ha="right", fontsize=9)

    ax.axvline(konec_cep, color=ZELENYJ, linestyle="--", linewidth=1.4)
    ax.text(konec_cep + 0.3, len(rows) - 0.25,
            f"ворот пройден: {konec_cep:g} ч\n(выпуск 0.7.0)",
            color=ZELENYJ, fontsize=8.5, va="top")

    ax.set_yticks([])
    ax.set_xlabel("часы работы от начала", fontsize=9)
    ax.set_xlim(0, max(konec_cep, max(h for _, h, _ in PAR)) * 1.18)
    ax.set_ylim(-0.7, len(rows) - 0.2)
    ax.grid(axis="x", linestyle=":", color=SERYJ, alpha=0.6)
    ax.set_axisbelow(True)
    ax.set_title(
        "Дорожная карта 0.7.0: цепочка и независимые ветки\n"
        "сложность по времени: 1/3 — до 2 ч, 2/3 — до дня, 3/3 — больше дня",
        fontsize=10.5,
    )
    ax.legend(
        handles=[
            Patch(facecolor=ZAMEDLENIE, edgecolor="black",
                  label="цепочка: последовательно, не обойти"),
            Patch(facecolor=SINIJ, edgecolor="black",
                  label="параллельно: независимы между собой"),
            Patch(facecolor="none", edgecolor=ZELENYJ, linestyle="--",
                  label="граница ворот выпуска"),
        ],
        loc="lower right", fontsize=8.5, framealpha=0.95,
    )
    fig.tight_layout()
    OUT.parent.mkdir(parents=True, exist_ok=True)
    fig.savefig(OUT)
    plt.close(fig)
    return OUT


if __name__ == "__main__":
    print(draw())
