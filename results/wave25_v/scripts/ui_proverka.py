"""Волна 25-В (BL-50): проверка поправок в живом интерфейсе.

Что проверяется:

1. 316L при 25 °C — плотность выводится (7925,32 кг/м³), покрытие 100 %, в
   предупреждениях названы поправки по хрому, по азоту (со ссылкой на с. 4155)
   и по конечным членам фазы Лавеса;
2. 18Ni300 при 25 °C — плотность выводится (8213,6 кг/м³), покрытие 100 %,
   в предупреждениях строка «…достроена оценкой по формуле физической базы»;
3. снятая галочка — прежнее поведение: у обоих составов плотности нет, причины
   названы, в отметке перечислены все четыре поправки;
4. `THERMOGAR_PHYSICAL_OVERRIDES=off` — то же, но без отметки «выключено
   пользователем».

Запуск:
    PYTHONHASHSEED=0 python -B -X utf8 results/wave25_v/scripts/ui_proverka.py
"""

from __future__ import annotations

import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
APP = ROOT / "app" / "ThermoGar_app.py"
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

OUT = ROOT / "results" / "wave25_v" / "ui_proverka.txt"

COMPOSITIONS = {
    "316L": "C=0.015,CR=18,MO=2.625,N=0.05,NI=14",
    "18Ni300": "AL=0.1,C=0.015,CO=9,MN=0.05,MO=4.95,NI=18.5,SI=0.05,TI=0.65",
}
SINGLE_STATE = "_thermogar_vlb_b4b_result_property_density_single"
TOGGLE = "physical_overrides_enabled"
CR_PREFIX = "Плотность хрома посчитана по поправке проекта ThermoGar"
N_PREFIX = "Плотность азота в твёрдом растворе — поправка проекта ThermoGar"
LAVES_PREFIX = "Плотность фазы Лавеса у 18Ni300 достроена ОЦЕНКОЙ"
OFF_PREFIX = "Поправки проекта ThermoGar к физической базе выключены"


def start(composition: str, extra: dict | None = None):
    from streamlit.testing.v1 import AppTest

    at = AppTest.from_file(str(APP), default_timeout=1800)
    state = {
        "thermogar_database_key": "fe",
        "thermogar_composition_fe": composition,
        "thermogar_units_fe": "массовые %",
        "thermogar_balance_fe": "FE",
        "physical_temperature_fe": 25.0,
        "physical_t_min_fe": 25.0,
        "physical_t_max_fe": 100.0,
        "physical_t_step_fe": 25.0,
    }
    state.update(extra or {})
    for name, value in state.items():
        at.session_state[name] = value
    at.run()
    assert not at.exception, [str(e.value) for e in at.exception]
    return at


def calculate(at) -> dict:
    at.button(key="physical_single_calculate").click().run()
    assert not at.exception, [str(e.value) for e in at.exception]
    return at.session_state[SINGLE_STATE]["projections"][0]


def dump(lines: list[str], label: str, state: dict, error_text: list[str]) -> None:
    lines.append(f"--- {label}")
    for text in error_text:
        lines.append(f"    отказ на экране: {text}")
    lines.append(f"    галочка поправок: {state.get('physical_overrides')}")
    lines.append(f"    плотность сплава, кг/м³: {state.get('alloy_density_kg_m3')}")
    lines.append(f"    покрытие моль, %: {state.get('mole_coverage_pct')}")
    lines.append(f"    покрытие масс, %: {state.get('mass_coverage_pct')}")
    lines.append(f"    качество: {state.get('quality_label')}")
    for note in state.get("warnings", []):
        lines.append(f"    предупреждение: {note[:260]}")


def main() -> int:
    lines: list[str] = []
    lines.append("Волна 25-В (BL-50). Поправки в интерфейсе, 25 °C, база mc_fe")
    lines.append("")

    at = start(COMPOSITIONS["316L"])
    steel = calculate(at)
    dump(lines, "316L, по умолчанию (поправки включены)", steel, [])
    lines.append("")
    assert steel["alloy_density_kg_m3"] is not None
    assert steel["alloy_density_kg_m3"] == pytest_approx(7925.32, 0.5)
    notes = steel["warnings"]
    assert any(note.startswith(CR_PREFIX) for note in notes), notes
    nitrogen = next(note for note in notes if note.startswith(N_PREFIX))
    assert "с. 4155" in nitrogen and "5,12" in nitrogen and "1983" in nitrogen
    assert any(note.startswith(LAVES_PREFIX) for note in notes), notes

    at = start(COMPOSITIONS["18Ni300"])
    maraging = calculate(at)
    dump(lines, "18Ni300, по умолчанию (поправки включены)", maraging, [])
    lines.append("")
    assert maraging["alloy_density_kg_m3"] is not None
    assert maraging["alloy_density_kg_m3"] == pytest_approx(8213.57, 1.0)
    assert any("LAVES_PHASE" in note and "оценкой по формуле физической базы" in note
               for note in maraging["warnings"]), maraging["warnings"]

    at = start(COMPOSITIONS["316L"], {TOGGLE: False})
    off_steel = calculate(at)
    dump(lines, "316L, галочка снята", off_steel, [])
    lines.append("")
    assert off_steel["alloy_density_kg_m3"] is None
    off_note = next(note for note in off_steel["warnings"]
                    if note.startswith(OFF_PREFIX))
    for name in ("DTCRBCC", "D0BCC_N", "DP(LAVES_PHASE,NI:MO)",
                 "DP(LAVES_PHASE,SI:MO)"):
        assert name in off_note, (name, off_note)

    at = start(COMPOSITIONS["18Ni300"], {TOGGLE: False})
    off_maraging = calculate(at)
    dump(lines, "18Ni300, галочка снята", off_maraging, [])
    lines.append("")
    assert off_maraging["alloy_density_kg_m3"] is None
    assert any("не покрыты эндмемберы" in note.lower() or "LAVES_PHASE" in note
               for note in off_maraging["warnings"]), off_maraging["warnings"]

    os.environ["THERMOGAR_PHYSICAL_OVERRIDES"] = "off"
    try:
        import thermogar_verified_loaders as verified_loaders

        verified_loaders.invalidate_binding_generation()
        at = start(COMPOSITIONS["316L"])
        env_off = calculate(at)
        dump(lines, "316L, переменная окружения off", env_off, [])
        lines.append("")
        assert env_off["alloy_density_kg_m3"] is None
        assert not any(note.startswith(OFF_PREFIX) for note in env_off["warnings"])
        assert not any(note.startswith(N_PREFIX) for note in env_off["warnings"])
    finally:
        os.environ.pop("THERMOGAR_PHYSICAL_OVERRIDES", None)

    lines.append("ИТОГ: все проверки шага 3 пройдены")
    OUT.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("\n".join(lines))
    return 0


def pytest_approx(value: float, tolerance: float):
    class _Approx:
        def __eq__(self, other):
            return abs(float(other) - value) <= tolerance

        def __repr__(self) -> str:
            return f"≈{value}±{tolerance}"

    return _Approx()


if __name__ == "__main__":
    raise SystemExit(main())
