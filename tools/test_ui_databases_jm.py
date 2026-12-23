"""Регрессия 29-Б: умолчания шести разделов заданы для всех 14 баз.

Дефект 28-й волны: в ``app/ThermoGar_app.py`` шесть обращений
``*_DEFAULTS[database_key]`` индексировали словарь ключом базы без проверки.
Для 11 баз ``jm_*`` ключей не было — выбор такой базы падал с ``KeyError``
ещё до отрисовки вкладок «Диаграммы», «Затвердевание», «Энергии».

Здесь проверяется не только наличие ключей, но и смысл значений по паспорту
и по самому TDB:
  * элементы умолчаний есть в ``configs/databases/<id>.json``;
  * единицы — только ``at``/``wt``; диапазоны и шаги положительны и упорядочены;
  * фазы существуют в соответствующем ``*.tdb`` (канонические объявления
    ``PHASE``, тот же разбор, что в ``thermogar_app_common``);
  * число фаз TDB совпадает с каталогом (52/31/35/20/56/69/45/20/17/23/91
    для ``jm_*``; ni=99, fe=132, al=195), чтобы регулярка не пропустила
    фазы молча.

Это лёгкий тест данных: он не запускает расчёт равновесий. Живой прогон
приложения — отдельный сценарий ``results/wave29_b/scripts/live_check.py``.
"""

from __future__ import annotations

import ast
import json
import math
import re
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
APP = ROOT / "app"
if str(APP) not in sys.path:
    sys.path.insert(0, str(APP))

import thermogar_app_texts as texts  # noqa: E402

SIX_DEFAULTS = {
    "BINARY_DIAGRAM_DEFAULTS": texts.BINARY_DIAGRAM_DEFAULTS,
    "ISOPLETH_DEFAULTS": texts.ISOPLETH_DEFAULTS,
    "TERNARY_DIAGRAM_DEFAULTS": texts.TERNARY_DIAGRAM_DEFAULTS,
    "TERNARY_PHASE_MAP_DEFAULTS": texts.TERNARY_PHASE_MAP_DEFAULTS,
    "SOLIDIFICATION_DEFAULTS": texts.SOLIDIFICATION_DEFAULTS,
    "ENERGY_DEFAULTS": texts.ENERGY_DEFAULTS,
}

# Тот же канонический разбор, что в app/thermogar_app_common.py
# (_TDB_PHASE_DECLARATION): только объявления PHASE в верхнем регистре.
_TDB_PHASE_DECLARATION = re.compile(
    r"(?m)^\s*PHASE\s+([A-Z][A-Z0-9_]*)\s"
)
_TDB_KINETIC_PARAMETER = re.compile(
    r"(?m)^\s*(?:PARAMETER\s+)?(?:MQ|MF|DQ|DF)\s*\("
)

EXPECTED_PHASE_COUNTS = {
    "ni": 99,
    "fe": 132,
    "al": 195,
    "jm_fe": 52,
    "jm_ss": 31,
    "jm_gs": 35,
    "jm_ci": 20,
    "jm_ni": 56,
    "jm_al": 69,
    "jm_mg": 45,
    "jm_ti": 20,
    "jm_zr": 17,
    "jm_co": 23,
    "jm_solder": 91,
}

JM_KEYS = tuple(key for key in texts.DATABASE_DEFINITIONS if key.startswith("jm_"))
ALL_KEYS = tuple(texts.DATABASE_DEFINITIONS)


def passport(key: str) -> dict:
    path = ROOT / "configs" / "databases" / f"{key}.json"
    return json.loads(path.read_text(encoding="utf-8"))


def declared_phases(key: str) -> set[str]:
    path = ROOT / passport(key)["relative_path"]
    return set(_TDB_PHASE_DECLARATION.findall(path.read_text(encoding="utf-8")))


def is_number(value: object) -> bool:
    return (
        isinstance(value, (int, float))
        and not isinstance(value, bool)
        and math.isfinite(float(value))
    )


class JmDefaultsTest(unittest.TestCase):
    def assertNumber(self, value: object, label: str) -> float:
        self.assertTrue(is_number(value), f"{label}: не число: {value!r}")
        return float(value)

    def assertRange(self, defaults: dict, label: str, *, max_c: float = 100.0) -> None:
        c_min = self.assertNumber(defaults["c_min"], f"{label}.c_min")
        c_max = self.assertNumber(defaults["c_max"], f"{label}.c_max")
        c_step = self.assertNumber(defaults["c_step"], f"{label}.c_step")
        t_min = self.assertNumber(defaults["t_min"], f"{label}.t_min")
        t_max = self.assertNumber(defaults["t_max"], f"{label}.t_max")
        t_step = self.assertNumber(defaults["t_step"], f"{label}.t_step")
        self.assertGreaterEqual(c_min, 0.0, label)
        self.assertLessEqual(c_max, max_c, label)
        self.assertLess(c_min, c_max, label)
        self.assertGreater(c_step, 0.0, label)
        self.assertLessEqual(c_step, c_max - c_min, label)
        self.assertLess(t_min, t_max, label)
        self.assertGreater(t_step, 0.0, label)

    def test_001_all_fourteen_bases_have_six_defaults(self) -> None:
        self.assertEqual(len(texts.DATABASE_DEFINITIONS), 14)
        self.assertEqual(len(JM_KEYS), 11)
        self.assertEqual(set(SIX_DEFAULTS), {
            "BINARY_DIAGRAM_DEFAULTS",
            "ISOPLETH_DEFAULTS",
            "TERNARY_DIAGRAM_DEFAULTS",
            "TERNARY_PHASE_MAP_DEFAULTS",
            "SOLIDIFICATION_DEFAULTS",
            "ENERGY_DEFAULTS",
        })
        for name, mapping in SIX_DEFAULTS.items():
            self.assertEqual(
                set(mapping), set(ALL_KEYS),
                f"{name}: состав ключей не совпадает с DATABASE_DEFINITIONS",
            )
            for key in ALL_KEYS:
                with self.subTest(defaults=name, database=key):
                    # Ровно то обращение, которое падало KeyError в приложении.
                    value = mapping[key]
                    self.assertIsInstance(value, dict)

    def test_002_binary_defaults_are_valid(self) -> None:
        for key in ALL_KEYS:
            with self.subTest(database=key):
                elements = set(passport(key)["elements"])
                definition = texts.DATABASE_DEFINITIONS[key]
                defaults = texts.BINARY_DIAGRAM_DEFAULTS[key]
                self.assertEqual(
                    set(defaults),
                    {"left", "right", "units", "c_min", "c_max", "c_step",
                     "t_min", "t_max", "t_step"},
                )
                self.assertIn(defaults["left"], elements)
                self.assertIn(defaults["right"], elements)
                self.assertNotEqual(defaults["left"], defaults["right"])
                self.assertEqual(defaults["left"], definition["default_balance"])
                self.assertIn(defaults["units"], {"at", "wt"})
                self.assertRange(defaults, f"BINARY[{key}]")

    def test_003_isopleth_defaults_are_valid(self) -> None:
        from thermogar_app_common import parse_composition

        for key in ALL_KEYS:
            with self.subTest(database=key):
                elements = set(passport(key)["elements"])
                definition = texts.DATABASE_DEFINITIONS[key]
                balance = definition["default_balance"]
                defaults = texts.ISOPLETH_DEFAULTS[key]
                self.assertEqual(
                    set(defaults),
                    {"variable", "fixed", "c_min", "c_max", "c_step",
                     "t_min", "t_max", "t_step"},
                )
                self.assertIn(defaults["variable"], elements)
                self.assertNotEqual(defaults["variable"], balance)
                fixed = parse_composition(defaults["fixed"])
                self.assertTrue(fixed, f"{key}: пустые постоянные добавки")
                for element, value in fixed.items():
                    self.assertIn(element, elements)
                    self.assertNotIn(element, {balance, defaults["variable"]})
                    self.assertNumber(value, f"ISOPLETH[{key}].fixed[{element}]")
                    self.assertGreater(value, 0.0)
                    self.assertLess(value, 100.0)
                self.assertRange(defaults, f"ISOPLETH[{key}]", max_c=99.999)

    def test_004_ternary_diagram_defaults_are_valid(self) -> None:
        for key in ALL_KEYS:
            with self.subTest(database=key):
                elements = set(passport(key)["elements"])
                defaults = texts.TERNARY_DIAGRAM_DEFAULTS[key]
                self.assertEqual(
                    set(defaults),
                    {"x", "y", "dependent", "temperature", "step", "tieline_every"},
                )
                vertices = [defaults["x"], defaults["y"], defaults["dependent"]]
                self.assertEqual(len(set(vertices)), 3)
                for element in vertices:
                    self.assertIn(element, elements)
                self.assertNumber(defaults["temperature"], f"TERNARY[{key}].temperature")
                self.assertNumber(defaults["step"], f"TERNARY[{key}].step")
                self.assertGreaterEqual(defaults["step"], 0.5)
                self.assertLessEqual(defaults["step"], 10.0)
                self.assertIsInstance(defaults["tieline_every"], int)
                self.assertGreaterEqual(defaults["tieline_every"], 1)
                self.assertLessEqual(defaults["tieline_every"], 50)

    def test_005_ternary_phase_map_defaults_are_valid(self) -> None:
        for key in ALL_KEYS:
            with self.subTest(database=key):
                elements = set(passport(key)["elements"])
                phases = declared_phases(key)
                defaults = texts.TERNARY_PHASE_MAP_DEFAULTS[key]
                self.assertEqual(
                    set(defaults),
                    {"x", "y", "dependent", "temperature", "step", "phase",
                     "units", "appearance_threshold"},
                )
                vertices = [defaults["x"], defaults["y"], defaults["dependent"]]
                self.assertEqual(len(set(vertices)), 3)
                for element in vertices:
                    self.assertIn(element, elements)
                self.assertIn(defaults["phase"], phases)
                self.assertIn(defaults["units"], {"at", "wt"})
                self.assertNumber(defaults["temperature"], f"MAP[{key}].temperature")
                self.assertNumber(defaults["step"], f"MAP[{key}].step")
                self.assertGreaterEqual(defaults["step"], 2.0)
                self.assertLessEqual(defaults["step"], 20.0)
                threshold = self.assertNumber(
                    defaults["appearance_threshold"], f"MAP[{key}].appearance_threshold"
                )
                self.assertGreaterEqual(threshold, 0.0)
                self.assertLessEqual(threshold, 100.0)

    def test_006_solidification_defaults_are_valid(self) -> None:
        for key in ALL_KEYS:
            with self.subTest(database=key):
                definition = texts.DATABASE_DEFINITIONS[key]
                defaults = texts.SOLIDIFICATION_DEFAULTS[key]
                self.assertEqual(
                    set(defaults), {"start_temperature_c", "step_temperature_c"},
                )
                start = self.assertNumber(
                    defaults["start_temperature_c"], f"SOLID[{key}].start"
                )
                step = self.assertNumber(
                    defaults["step_temperature_c"], f"SOLID[{key}].step"
                )
                self.assertGreater(step, 0.0)
                self.assertGreater(start, step)
                self.assertGreater(start, float(definition["default_temperature"]))
                self.assertLessEqual(start, 3000.0)

    def test_007_energy_defaults_are_valid(self) -> None:
        for key in ALL_KEYS:
            with self.subTest(database=key):
                elements = set(passport(key)["elements"])
                phases = declared_phases(key)
                definition = texts.DATABASE_DEFINITIONS[key]
                defaults = texts.ENERGY_DEFAULTS[key]
                self.assertEqual(
                    set(defaults),
                    {"phases", "driving_phase", "tzero_phases", "variable_element",
                     "c_min", "c_max", "c_step", "units", "t_min", "t_max",
                     "t_step", "tzero_t_min", "tzero_t_max"},
                )
                listed = defaults["phases"]
                self.assertIsInstance(listed, list)
                self.assertGreaterEqual(len(listed), 2)
                self.assertLessEqual(len(listed), 8)
                self.assertEqual(len(listed), len(set(listed)))
                for phase in listed:
                    self.assertIn(phase, phases, f"ENERGY[{key}]: нет фазы {phase}")
                self.assertIn(defaults["driving_phase"], listed)
                tzero = defaults["tzero_phases"]
                self.assertIsInstance(tzero, list)
                self.assertGreaterEqual(len(tzero), 2)
                self.assertEqual(len(tzero), len(set(tzero)))
                for phase in tzero:
                    self.assertIn(phase, listed)
                self.assertIn(defaults["variable_element"], elements)
                self.assertNotEqual(
                    defaults["variable_element"], definition["default_balance"]
                )
                self.assertIn(defaults["units"], {"at", "wt"})
                self.assertRange(defaults, f"ENERGY[{key}]")
                tzero_min = self.assertNumber(
                    defaults["tzero_t_min"], f"ENERGY[{key}].tzero_t_min"
                )
                tzero_max = self.assertNumber(
                    defaults["tzero_t_max"], f"ENERGY[{key}].tzero_t_max"
                )
                self.assertLess(tzero_min, tzero_max)

    def test_008_tdb_phase_inventory_matches_catalog(self) -> None:
        for key in ALL_KEYS:
            with self.subTest(database=key):
                phases = declared_phases(key)
                self.assertEqual(
                    len(phases), EXPECTED_PHASE_COUNTS[key],
                    f"{key}: разобрано {len(phases)} фаз из TDB",
                )

    def test_009_app_defaults_lookups_are_covered(self) -> None:
        """Все ``*_DEFAULTS[database_key]`` приложения закрыты умолчаниями.

        Единственное исключение — ``CONCENTRATION_SCAN_DEFAULTS``: её
        обращение в приложении охранено ``.get(database_key, {})`` и для
        ``jm_*`` осознанно использует прежние 0 / 20 / шаг 1.
        """
        tree = ast.parse(
            (APP / "ThermoGar_app.py").read_text(encoding="utf-8")
        )
        looked_up: set[str] = set()
        for node in ast.walk(tree):
            if not isinstance(node, ast.Subscript):
                continue
            if not isinstance(node.value, ast.Name) or not isinstance(node.slice, ast.Name):
                continue
            if (
                node.value.id.endswith("_DEFAULTS")
                and node.slice.id == "database_key"
            ):
                looked_up.add(node.value.id)
        self.assertEqual(
            looked_up,
            set(SIX_DEFAULTS) | {"CONCENTRATION_SCAN_DEFAULTS"},
        )
        for name in looked_up - {"CONCENTRATION_SCAN_DEFAULTS"}:
            mapping = getattr(texts, name)
            self.assertEqual(set(mapping), set(ALL_KEYS), name)

    def test_010_default_database_is_jm_ni(self) -> None:
        """30-Е: у нового сеанса по умолчанию — никелевая JMatPro (jm_ni)."""
        key = texts.DEFAULT_DATABASE_KEY
        self.assertEqual(key, "jm_ni")
        self.assertIn(key, texts.DATABASE_DEFINITIONS)
        self.assertEqual(
            texts.DATABASE_DEFINITIONS[key]["label"],
            "Никелевые сплавы — база Ni",
        )
        self.assertEqual(
            texts.DATABASE_DEFINITIONS[key]["relative_path"],
            "databases/jmatpro/Ni.tdb",
        )
        self.assertEqual(texts.DATABASE_DEFINITIONS[key]["default_balance"], "NI")
        self.assertEqual(texts.DATABASE_DEFINITIONS[key]["default_composition"], "")

    def test_011_default_database_has_no_mobility_parameters(self) -> None:
        """У базы по умолчанию нет ни одного параметра подвижности.

        Паспорт jm_ni говорит «Без mobility». Это же видно в самом TDB:
        ни одной строки MQ/MF/DQ/DF. Для контраста у mc_ni такие строки есть —
        значит, отказ Кинетики на jm_ni не вызван регуляркой теста.
        """
        key = texts.DEFAULT_DATABASE_KEY
        path = ROOT / texts.DATABASE_DEFINITIONS[key]["relative_path"]
        text = path.read_text(encoding="utf-8")
        self.assertEqual(_TDB_KINETIC_PARAMETER.findall(text), [])
        restrictions = " ".join(passport(key)["restrictions"]).lower()
        self.assertIn("без mobility", restrictions)
        control = ROOT / texts.DATABASE_DEFINITIONS["ni"]["relative_path"]
        control_text = control.read_text(encoding="utf-8")
        self.assertGreater(len(_TDB_KINETIC_PARAMETER.findall(control_text)), 0)


if __name__ == "__main__":
    unittest.main()
