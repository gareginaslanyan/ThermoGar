"""Волна 25-В (BL-50), шаг 3: поведение интерфейса в текущем состоянии ветки.

Решением мастера поправка по азоту снята до сверки таблицы 3 статьи по PDF,
поэтому сейчас на экране должно быть **прежнее** поведение:

1. с включённой галочкой плотность 316L при 25 °C не выводится, на экране
   отказ «Без данных остались: BCC_DISL», в предупреждениях — «нет плотности
   элемента N», и текста поправки по азоту нет (её нет в файле поправок);
2. со снятой галочкой — то же плюс отметка «выключены пользователем», в которой
   назван только `DTCRBCC`;
3. с `THERMOGAR_PHYSICAL_OVERRIDES=off` — то же, но без отметки «выключено
   пользователем».

Состояние «с возвращённой поправкой» снято раньше и лежит рядом:
`results/wave25_v/ui_proverka_s_popravkoy.txt` (плотность 7925,32 кг/м³,
покрытие 100 %, обе строки поправок).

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

COMPOSITION = "C=0.015,CR=18,MO=2.625,N=0.05,NI=14"
SINGLE_STATE = "_thermogar_vlb_b4b_result_property_density_single"
TOGGLE = "physical_overrides_enabled"
CR_PREFIX = "Плотность хрома посчитана по поправке проекта ThermoGar"
N_PREFIX = "Плотность азота в твёрдом растворе — поправка проекта ThermoGar"
OFF_PREFIX = "Поправки проекта ThermoGar к физической базе выключены"


def start(extra: dict | None = None):
    from streamlit.testing.v1 import AppTest

    at = AppTest.from_file(str(APP), default_timeout=1800)
    state = {
        "thermogar_database_key": "fe",
        "thermogar_composition_fe": COMPOSITION,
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


def errors(at) -> list[str]:
    return [element.value for element in at.error]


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
        lines.append(f"    предупреждение: {note[:240]}")


def main() -> int:
    lines: list[str] = []
    lines.append("Волна 25-В (BL-50). Интерфейс в текущем состоянии ветки")
    lines.append("Поправка по азоту снята до сверки PDF (решение мастера).")
    lines.append(f"Состав 316L, масс.%: {COMPOSITION}, баланс FE; 25 °C")
    lines.append("")

    at = start()
    on = calculate(at)
    dump(lines, "по умолчанию (поправки проекта включены)", on, errors(at))
    lines.append("")
    assert on["alloy_density_kg_m3"] is None, (
        "без поправки по азоту плотности 316L быть не должно")
    assert any(note.startswith(CR_PREFIX) for note in on["warnings"]), on["warnings"]
    assert not any(note.startswith(N_PREFIX) for note in on["warnings"]), (
        "текста поправки по азоту в ветке быть не должно")
    assert any("нет плотности элемента N" in note for note in on["warnings"])
    assert any("BCC_DISL" in text for text in errors(at)), errors(at)

    at.checkbox(key=TOGGLE).uncheck().run()
    assert not at.exception, [str(e.value) for e in at.exception]
    off = calculate(at)
    dump(lines, "галочка снята", off, errors(at))
    lines.append("")
    assert off["alloy_density_kg_m3"] is None
    assert any(note.startswith(OFF_PREFIX) for note in off["warnings"]), off["warnings"]
    assert any("Не применены: DTCRBCC." in note for note in off["warnings"]), (
        off["warnings"])

    os.environ["THERMOGAR_PHYSICAL_OVERRIDES"] = "off"
    try:
        import thermogar_verified_loaders as verified_loaders

        verified_loaders.invalidate_binding_generation()
        at = start()
        env_off = calculate(at)
        dump(lines, "переменная окружения THERMOGAR_PHYSICAL_OVERRIDES=off", env_off,
             errors(at))
        lines.append("")
        assert env_off["alloy_density_kg_m3"] is None
        assert not any(note.startswith(OFF_PREFIX) for note in env_off["warnings"])
        assert not any(note.startswith(N_PREFIX) for note in env_off["warnings"])
    finally:
        os.environ.pop("THERMOGAR_PHYSICAL_OVERRIDES", None)

    lines.append("ИТОГ: поведение ветки прежнее — 316L без плотности, причина названа")
    OUT.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("\n".join(lines))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
