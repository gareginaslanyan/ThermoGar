"""Автонабор фаз и приоритет рукописного набора (BL-6, 24-А, шаг 2).

Проверяется: база без переопределения получает все свои фазы (кроме
исключённых паспортом), рукописный быстрый набор по-прежнему главнее,
пустой или непересекающийся набор не оставляет расчёт без фаз, а три
отгружаемых набора — строгие подмножества автонабора и не называют фаз,
которых в базе нет.
"""

from __future__ import annotations

import json
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

import thermogar_database_catalog as catalog  # noqa: E402
import thermogar_phase_preset as preset_module  # noqa: E402
import thermogar_release_policy as policy  # noqa: E402
from pycalphad import Database  # noqa: E402


class PhasePresetTest(unittest.TestCase):
    def test_001_auto_preset_without_passport_keeps_everything(self) -> None:
        self.assertEqual(
            preset_module.auto_preset(None, ["B", "A", "B"]),
            ["B", "A"],
        )

    def test_002_auto_preset_drops_passport_exclusions(self) -> None:
        passport = catalog.load_catalog(ROOT)["fe"]
        self.assertEqual(
            preset_module.auto_preset(passport, ["C15_LAVES", "FCC_A1"]),
            ["FCC_A1"],
        )

    def test_003_base_without_override_gets_all_phases(self) -> None:
        self.assertEqual(
            policy.preset_phases({}, "ni", ["FCC_A1", "BCC_A2"]),
            ["FCC_A1", "BCC_A2"],
        )
        self.assertEqual(
            policy.preset_phases({"al": ["LIQUID"]}, "newbase", ["X", "Y"]),
            ["X", "Y"],
        )

    def test_004_override_wins(self) -> None:
        self.assertEqual(
            policy.preset_phases({"ni": ["bcc_a2"]}, "ni", ["FCC_A1", "BCC_A2"]),
            ["BCC_A2"],
        )

    def test_005_empty_or_disjoint_override_does_not_starve(self) -> None:
        self.assertEqual(
            policy.preset_phases({"ni": []}, "ni", ["FCC_A1", "BCC_A2"]),
            ["FCC_A1", "BCC_A2"],
        )
        self.assertEqual(
            policy.preset_phases({"ni": ["NOPE"]}, "ni", ["FCC_A1"]),
            ["FCC_A1"],
        )

    def test_006_auto_preset_skips_excluded_phase_of_steel(self) -> None:
        passports = catalog.load_catalog(ROOT)
        phases = ["C15_LAVES", "FCC_A1", "BCC_A2"]
        self.assertEqual(policy.preset_phases({}, "fe", phases), ["FCC_A1", "BCC_A2"])
        self.assertIn("C15_LAVES", passports["fe"].excluded_phases)

    def test_007_shipped_presets_are_subsets_of_auto_and_exist_in_base(self) -> None:
        presets = policy.load_phase_presets(ROOT)
        passports = catalog.load_catalog(ROOT)
        duplicated = {key: ["FCC_A1"] for key in presets}
        for key in ("ni", "al", "fe"):
            self.assertEqual(preset_module.preset_source(key, duplicated), "override")
            database = Database.from_file(ROOT / passports[key].relative_path)
            phases = {str(name).upper() for name in database.phases}
            override = [str(name).upper() for name in presets[key]]
            auto = preset_module.auto_preset(passports[key], sorted(phases))
            self.assertTrue(set(override) <= set(phases), key)
            self.assertTrue(set(override) <= set(auto), key)

    def test_008_override_file_has_three_bases(self) -> None:
        presets = policy.load_phase_presets(ROOT)
        self.assertEqual(sorted(presets), ["al", "fe", "ni"])
        raw = json.loads(
            (ROOT / "configs" / "phase_presets.json").read_text(encoding="utf-8")
        )
        self.assertEqual(sorted(raw), ["al", "fe", "ni"])
        self.assertEqual(preset_module.preset_source("zzz", presets), "auto")


if __name__ == "__main__":
    unittest.main()
