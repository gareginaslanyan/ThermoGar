"""Структурные наблюдения по базе и сверка с паспортом (BL-6, 24-А, шаг 3).

Проверяется: пары «порядок/беспорядок» берутся из ``model_hints`` базы, пара,
которая не строится на наборе компонентов, называется (никель с углеродом —
документированный случай ``BCC_B2``), реципрокные параметры считаются по тексту
TDB, а исключение ``C15_LAVES`` у стали подтверждается самой базой: в
поставляемом файле параметра нет, в непатченном двойнике он есть.
"""

from __future__ import annotations

import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

import thermogar_database_catalog as catalog  # noqa: E402
import thermogar_database_issues as issues  # noqa: E402
from pycalphad import Database  # noqa: E402

TWIN = "databases/diagnostic/fe/mc_fe_v2062_unpatched_with_mobility.thermogar.tdb"


def database_for(key: str):
    passports = catalog.load_catalog(ROOT)
    return Database.from_file(ROOT / passports[key].relative_path)


class DatabaseIssuesTest(unittest.TestCase):
    def test_001_order_disorder_pairs_from_base(self) -> None:
        self.assertEqual(issues.order_disorder_pairs(database_for("ni")), [("BCC_B2", "BCC_A2")])
        self.assertEqual(issues.order_disorder_pairs(database_for("fe")), [("BCC_B2", "BCC_A2")])
        self.assertEqual(issues.order_disorder_pairs(database_for("al")), [("GP_MAT", "FCC_A1")])

    def test_002_broken_pair_depends_on_components(self) -> None:
        database = database_for("ni")
        self.assertIn("BCC_B2", issues.broken_pairs(database, ["NI", "CR", "AL", "C"]))
        self.assertEqual(issues.broken_pairs(database, ["NI", "CR", "AL"]), {})

    def test_003_reciprocal_parameters_by_phase(self) -> None:
        passports = catalog.load_catalog(ROOT)
        shipped = (ROOT / passports["fe"].relative_path).read_text(encoding="utf-8-sig")
        counts = issues.reciprocal_parameters(shipped)
        self.assertNotIn("C15_LAVES", counts)
        self.assertGreater(len(counts), 0)
        twin = (ROOT / TWIN).read_text(encoding="utf-8-sig")
        self.assertEqual(issues.reciprocal_parameters(twin).get("C15_LAVES"), 1)

    def test_004_passport_patch_is_confirmed_by_base(self) -> None:
        passports = catalog.load_catalog(ROOT)
        report = issues.database_issues(passports["fe"], ROOT)
        self.assertEqual(report["excluded_phases"], ["C15_LAVES"])
        self.assertEqual(report["patches"], ["TG-FE-2062-C15-001"])
        self.assertNotIn("C15_LAVES", report["reciprocal_phases"])
        self.assertIn(("BCC_B2", "BCC_A2"), [tuple(pair) for pair in report["pairs"]])

    def test_005_passport_without_exclusions_is_clean(self) -> None:
        passports = catalog.load_catalog(ROOT)
        for key in ("ni", "al"):
            report = issues.database_issues(passports[key], ROOT)
            self.assertEqual(report["excluded_phases"], [], key)
            self.assertEqual(report["excluded_present_in_base"], [], key)
            self.assertGreater(report["reciprocal_count"], 0, key)


if __name__ == "__main__":
    unittest.main()
