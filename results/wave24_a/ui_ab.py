"""24-А, приёмка: A/B экрана приложения — что именно изменил раздел «Базы».

Снимок вкладок 20-А для этой проверки не годится: он снят до воли 21 (дизайн),
и сравнение с ним показало бы разницу всего дизайна, а не этой волны. Поэтому
сравниваются два состояния одного и того же дерева: головной сценарий до
раздела и после. Печатается устойчивый список элементов экрана по порядку —
подзаголовки, подписи, таблицы (форма и столбцы), кнопки и списки выбора.

    python results/wave24_a/ui_ab.py --out results/wave24_a/ui_posle.txt
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def snapshot() -> list[str]:
    from streamlit.testing.v1 import AppTest

    app = AppTest.from_file(str(ROOT / "app" / "ThermoGar_app.py"), default_timeout=900)
    screen = app.run()
    lines: list[str] = []
    if screen.exception:
        lines.append(f"ИСКЛЮЧЕНИЙ: {len(screen.exception)}")
    for item in screen.subheader:
        lines.append(f"subheader: {item.value}")
    for item in screen.caption:
        lines.append(f"caption: {item.value}")
    for index, item in enumerate(screen.dataframe):
        value = item.value
        columns = ",".join(str(name) for name in getattr(value, "columns", []))
        rows = getattr(value, "shape", ("?", "?"))[0]
        lines.append(f"dataframe[{index}]: rows={rows} columns={columns}")
    for item in screen.button:
        lines.append(f"button: {item.label}")
    for item in screen.selectbox:
        lines.append(f"selectbox: {item.label} options={len(item.options)}")
    for family in ("warning", "error", "info", "success"):
        for item in getattr(screen, family):
            lines.append(f"{family}: {item.value}")
    return lines


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--out", required=True)
    args = parser.parse_args()
    lines = snapshot()
    Path(args.out).write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"строк: {len(lines)} -> {args.out}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
