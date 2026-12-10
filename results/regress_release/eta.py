"""ETA выпускной регрессии по замеру, а не по ощущению.

Считает так:

* файл уже прогнан — берётся **фактическое** время из журнала;
* файл не прогнан, но есть замер прошлой регрессии — берётся он, умноженный на
  измеренный коэффициент загрузки машины (сегодня: 802/649 и 660/465 — около
  1,33);
* замера нет — берётся статический счёт ``def test_`` в файле, умноженный на
  измеренную цену одного теста у лёгких файлов (около 3 с).

Полоса: для второго и третьего случая цена неизвестна, поэтому ETA печатается
как интервал — внизу 60 % оценки, вверху 170 %.

Запуск::

    python results/regress_release/eta.py [--marker notslow]
"""

from __future__ import annotations

import argparse
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
JOURNAL = HERE / "zhurnal.txt"

# Измеренный коэффициент: сегодняшние замеры против приёмки 07.12.2026.
ZAGRUZKA = 1.33

# Измеренный рост матрицы интерфейса: test_ui_f сегодня 2156 с против 756 с в
# 11-Р при том же числе тестов (38 passed, 21 deselected). Отношение и есть
# поправка для соседних матриц, чей собственный замер сегодня не снят.
ROST_UI = 2156.0 / 755.83

# Замеры (не-slow), секунды. Источник — задача, а не догадка.
ZAMER: dict[str, tuple[float, str]] = {
    "test_backend_calculations.py": (802.0, "сегодня"),
    "test_database_repair.py": (660.0, "сегодня"),
    "test_database_issues.py": (92.0, "сегодня"),
    "test_database_catalog.py": (46.0, "сегодня"),
    "test_chart_theme_21e.py": (84.0, "сегодня"),
    "test_phase_preset.py": (41.0, "сегодня"),
    "test_chart_celsius_ticks.py": (19.0, "сегодня"),
    "test_chart_legend_theme.py": (16.0, "сегодня"),
    "test_density.py": (454.0, "приёмка 07.12"),
    # 11-Р, пофайлово, умножено на измеренную загрузку 1,33.
    "test_parallel_engine.py": (69.0 * ZAGRUZKA, "11-Р ×1,33"),
    "test_parallel_integration.py": (69.0 * ZAGRUZKA, "11-Р ×1,33"),
    "test_phase_presets.py": (38.0 * ZAGRUZKA, "11-Р ×1,33"),
    # Матрицы интерфейса: замер 11-Р × измеренный рост матрицы (ROST_UI).
    "test_ui_f.py": (755.83 * ROST_UI, "11-Р ×2,85"),
    "test_ui_g.py": (205.17 * ROST_UI, "11-Р ×2,85"),
    "test_ui_h.py": (323.21 * ROST_UI, "11-Р ×2,85"),
}

# Замеры медленного прохода (-m slow), секунды.
ZAMER_SLOW: dict[str, tuple[float, str]] = {
    "test_backend_calculations.py": (1377.0, "сегодня"),
    "test_equilibrium_solidus_fallback.py": (944.0, "сегодня"),
    "test_phase_presets.py": (459.0, "сегодня"),
    "test_liquidus_bisection.py": (390.0, "сегодня"),
    "test_density_thermal_expansion.py": (61.0, "сегодня"),
    "test_phase_presets_control.py": (829.0 * ZAGRUZKA, "11-Р ×1,33"),
    # Медленные ячейки интерфейса — диаграммы; рост взят тот же измеренный,
    # что у быстрой части матрицы.
    "test_ui_f.py": (1370.56 * ROST_UI, "11-Р ×2,85"),
    "test_ui_g.py": (2515.81 * ROST_UI, "11-Р ×2,85"),
    "test_ui_h.py": (49.94 * ROST_UI, "11-Р ×2,85"),
}

# Цена одного теста у лёгких файлов, секунды (замерено сегодня).
CENA_TESTA = 3.0


def zamer_zhurnala(marker: str) -> dict[str, float]:
    result: dict[str, float] = {}
    if not JOURNAL.exists():
        return result
    for line in JOURNAL.read_text(encoding="utf-8").splitlines():
        parts = line.split("\t")
        if len(parts) != 5 or parts[1] != marker:
            continue
        try:
            result[parts[0]] = float(parts[3].removesuffix(" с"))
        except ValueError:
            continue
    return result


def kody_zhurnala(marker: str) -> dict[str, str]:
    result: dict[str, str] = {}
    if not JOURNAL.exists():
        return result
    for line in JOURNAL.read_text(encoding="utf-8").splitlines():
        parts = line.split("\t")
        if len(parts) == 5 and parts[1] == marker:
            result[parts[0]] = parts[2]
    return result


def test_files() -> list[Path]:
    names = {path.name: path for path in (ROOT / "tools").glob("test_*.py")}
    names.update({path.name: path for path in (ROOT / "tools").glob("*_test.py")})
    return [names[name] for name in sorted(names)]


def schet(path: Path) -> int:
    text = path.read_text(encoding="utf-8", errors="replace")
    return sum(1 for line in text.splitlines() if line.lstrip().startswith("def test_"))


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--marker", default="notslow")
    parser.add_argument("--pessimizma", type=float, default=1.7)
    parser.add_argument("--optimizma", type=float, default=0.6)
    args = parser.parse_args()

    sdelano = zamer_zhurnala(args.marker)
    tablica = ZAMER_SLOW if args.marker == "slow" else ZAMER
    # На медленной метке у большинства файлов медленных тестов нет вовсе:
    # прогон упирается в сборку, а не в расчёт.
    cena_prostoya = 5.0 if args.marker == "slow" else None
    rows: list[tuple[str, float, str, bool]] = []
    for path in test_files():
        name = path.name
        if name in sdelano:
            rows.append((name, sdelano[name], "пройден", True))
        elif name in tablica:
            seconds, source = tablica[name]
            rows.append((name, seconds, source, False))
        else:
            seconds = (cena_prostoya if cena_prostoya is not None
                       else max(5.0, schet(path) * CENA_TESTA))
            rows.append((name, seconds,
                         "пусто" if cena_prostoya is not None else "счёт тестов",
                         False))

    sdelano_sum = sum(seconds for name, seconds, source, done in rows if done)
    ostalos = [(name, seconds, source) for name, seconds, source, done in rows if not done]
    ostalos_sum = sum(seconds for name, seconds, source in ostalos)

    print(f"файлов {len(rows)}, пройдено {len(sdelano)}, осталось {len(ostalos)}")
    kody = kody_zhurnala(args.marker)
    pustye = sorted(name for name, code in kody.items() if code == "5")
    if pustye:
        print(f"код 5 (нечего гонять: все тесты помечены slow) — {len(pustye)}: "
              + ", ".join(pustye))
    slomannye = sorted(name for name, code in kody.items()
                       if code not in ("0", "5", "таймаут"))
    if slomannye:
        print(f"С ОШИБКОЙ — {len(slomannye)}: " + ", ".join(slomannye))
    if any(code == "таймаут" for code in kody.values()):
        print("ТАЙМАУТ: " + ", ".join(sorted(n for n, c in kody.items() if c == "таймаут")))
    print(f"пройдено по замеру: {sdelano_sum / 60:.1f} мин")
    print(f"осталось по оценке: {ostalos_sum / 60:.1f} мин "
          f"(полоса {ostalos_sum * args.optimizma / 60:.0f}–"
          f"{ostalos_sum * args.pessimizma / 60:.0f} мин)")
    print()
    for name, seconds, source in ostalos:
        print(f"  {name:46} {seconds / 60:7.1f} мин   {source}")

    (HERE / "eta.json").write_text(
        json.dumps(
            {
                "marker": args.marker,
                "fajlov": len(rows),
                "projdeno": len(sdelano),
                "projdeno_sekund": round(sdelano_sum, 1),
                "ostalos": [
                    {"fajl": name, "sekund": round(seconds, 1), "istochnik": source}
                    for name, seconds, source in ostalos
                ],
                "ostalos_sekund": round(ostalos_sum, 1),
                "polosa_sekund": [round(ostalos_sum * args.optimizma, 1),
                                  round(ostalos_sum * args.pessimizma, 1)],
            },
            ensure_ascii=False, indent=2,
        ) + "\n",
        encoding="utf-8",
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
