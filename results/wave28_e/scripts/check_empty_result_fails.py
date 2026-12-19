#!/usr/bin/env python3
"""Волна 28-Е: доказать, что укреплённый test_kwn_module валит ПУСТОЙ расчёт.

Подменяем run_precipitation на результат-пустышку: 97 строк кинетики, все
проверки качества «пройдена», но итоговая доля 0, радиус 0 и плотность
частиц 0 (ровно подпись BL-28). Ожидаем AssertionError от проверок
обязательной ячейки Ni и обязательной ячейки Al (200 °C, 1000 с).
Код приложения не меняется; тяжёлого счёта нет.
"""

from __future__ import annotations

import importlib.util
import json
import sys
from pathlib import Path
from types import SimpleNamespace

import pandas as pd

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "app"))
sys.path.insert(0, str(ROOT / "tools"))

import thermogar_precipitation as tp

path = ROOT / "tools" / "test_backend_calculations.py"
spec = importlib.util.spec_from_file_location("tbc_wave28_e_empty_check", path)
tbc = importlib.util.module_from_spec(spec)
sys.modules[spec.name] = tbc
assert spec.loader is not None
spec.loader.exec_module(tbc)


def fake_empty_result(*args, **kwargs):
    rows = 97
    kinetics = pd.DataFrame({
        "Время, с": [1.0] * rows,
        "Объёмная доля, %": [0.0] * rows,
        "Средний радиус, нм": [0.0] * rows,
        "Плотность частиц, 1/м³": [0.0] * rows,
    })
    quality = pd.DataFrame({"Статус": ["пройдена", "пройдена"]})
    return SimpleNamespace(kinetics=kinetics, quality=quality)


def main() -> int:
    original = tp.run_precipitation
    tp.run_precipitation = fake_empty_result
    results = {}
    try:
        for key in ("ni", "al"):
            case = tbc.CASES[key]
            try:
                tbc.test_kwn_module(case)
            except AssertionError as error:
                results[key] = {"raised": "AssertionError", "message": str(error)}
                print(f"{key}: ASSERTION ERROR (ожидаемо): {error}")
            else:
                results[key] = {"raised": None}
                print(f"{key}: ОШИБКА — пустой расчёт прошёл тест")
    finally:
        tp.run_precipitation = original
    out = ROOT / "results/wave28_e/tables/empty_result_fails.json"
    out.write_text(json.dumps(results, ensure_ascii=False, indent=1), encoding="utf-8")
    ok = results["ni"].get("raised") == "AssertionError" and results["al"].get("raised") == "AssertionError"
    print("ИТОГ:", "пустой расчёт валит обе обязательные ячейки" if ok else "НЕ ВАЛИТ")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
