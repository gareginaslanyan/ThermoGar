"""Каталог баз: паспорт — единственное место, где объявлена база (BL-6, 24-А).

Проверяется то, ради чего каталог и заводится: три отгружаемые базы объявлены
паспортами, каждый паспорт сходится со своим файлом, у каждой базы есть тексты
лицензий, карты ``thermogar_release_policy`` — производные от каталога, а
паспорт без лицензии, без файла или с путём за пределы дерева не принимается.
"""

from __future__ import annotations

import dataclasses
import json
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

import thermogar_database_catalog as catalog  # noqa: E402
import thermogar_release_policy as policy  # noqa: E402


class DatabaseCatalogTest(unittest.TestCase):
    def test_001_three_release_bases_in_order(self) -> None:
        passports = catalog.load_catalog(ROOT)
        self.assertEqual(list(passports), ["ni", "al", "fe"])
        self.assertEqual(list(passports), list(policy.RELEASE_DATABASE_KEYS))

    def test_002_every_passport_matches_its_file(self) -> None:
        for passport in catalog.load_catalog(ROOT).values():
            path = catalog.verify(passport, ROOT)
            self.assertTrue(path.is_file(), passport.id)
            self.assertEqual(path.stat().st_size, passport.size_bytes, passport.id)

    def test_003_every_base_has_license_texts(self) -> None:
        for passport in catalog.load_catalog(ROOT).values():
            texts = catalog.license_paths(passport, ROOT)
            self.assertGreaterEqual(len(texts), 1, passport.id)
            for path in texts:
                self.assertGreater(path.stat().st_size, 0, path)

    def test_004_release_policy_maps_are_derived_from_catalog(self) -> None:
        for key, passport in catalog.load_catalog(ROOT).items():
            self.assertEqual(policy.RELEASE_DATABASE_FILENAMES[key], passport.database_filename)
            self.assertEqual(policy.RELEASE_DATABASE_LABELS[key], passport.label)
            self.assertEqual(policy.RELEASE_DATABASE_RELATIVE_PATHS[key], passport.relative_path)
            self.assertEqual(policy.RELEASE_DATABASE_SHA256[key], passport.sha256)
            self.assertEqual(policy.RELEASE_DATABASE_ELEMENTS[key], passport.elements)

    def test_005_fe_exclusions_come_from_passport(self) -> None:
        passports = catalog.load_catalog(ROOT)
        self.assertEqual(set(policy.FE_EXCLUDED_PHASES), set(passports["fe"].excluded_phases))
        self.assertIn("C15_LAVES", policy.FE_EXCLUDED_PHASES)
        phases = policy.effective_release_phases("fe", ["C15_LAVES", "FCC_A1"])
        self.assertEqual(phases, ["FCC_A1"])
        self.assertEqual(policy.effective_release_phases("ni", ["C15_LAVES"]), ["C15_LAVES"])

    def test_006_empty_catalog_refuses(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            (Path(temporary) / catalog.CATALOG_RELATIVE_PATH).mkdir(parents=True)
            with self.assertRaises(catalog.DatabaseCatalogError):
                catalog.load_catalog(temporary)

    def test_007_passport_without_license_refuses(self) -> None:
        source = ROOT / catalog.CATALOG_RELATIVE_PATH / "ni.json"
        data = json.loads(source.read_text(encoding="utf-8"))
        data["licenses"] = []
        with tempfile.TemporaryDirectory() as temporary:
            folder = Path(temporary) / catalog.CATALOG_RELATIVE_PATH
            folder.mkdir(parents=True)
            (folder / "ni.json").write_text(
                json.dumps(data, ensure_ascii=False), encoding="utf-8"
            )
            with self.assertRaises(catalog.DatabaseCatalogError):
                catalog.load_catalog(temporary)

    def test_008_changed_file_refuses(self) -> None:
        passport = catalog.load_catalog(ROOT)["ni"]
        wrong = dataclasses.replace(passport, sha256="0" * 64)
        with self.assertRaises(catalog.DatabaseCatalogError):
            catalog.verify(wrong, ROOT)
        wrong_size = dataclasses.replace(passport, size_bytes=passport.size_bytes + 1)
        with self.assertRaises(catalog.DatabaseCatalogError):
            catalog.verify(wrong_size, ROOT)

    def test_009_path_outside_project_refuses(self) -> None:
        passport = catalog.load_catalog(ROOT)["ni"]
        for escape in ("../mc_ni_v2036_with_mobility.garcalc.tdb", "C:/Windows/win.ini"):
            broken = dataclasses.replace(passport, relative_path=escape)
            with self.assertRaises(catalog.DatabaseCatalogError):
                catalog.database_path(broken, ROOT)

    def test_010_wrong_schema_refuses(self) -> None:
        source = ROOT / catalog.CATALOG_RELATIVE_PATH / "ni.json"
        data = json.loads(source.read_text(encoding="utf-8"))
        data["schema_version"] = "OTHER-SCHEMA"
        with tempfile.TemporaryDirectory() as temporary:
            folder = Path(temporary) / catalog.CATALOG_RELATIVE_PATH
            folder.mkdir(parents=True)
            (folder / "ni.json").write_text(
                json.dumps(data, ensure_ascii=False), encoding="utf-8"
            )
            with self.assertRaises(catalog.DatabaseCatalogError):
                catalog.load_catalog(temporary)

    def test_011_overview_reports_installed_bases(self) -> None:
        rows = catalog.overview(ROOT)
        self.assertEqual([row.id for row in rows], ["ni", "al", "fe"])
        self.assertEqual([row.phases for row in rows], [99, 195, 132])
        self.assertEqual([row.elements for row in rows], [22, 12, 25])
        for row in rows:
            self.assertTrue(row.label)
            self.assertIn("ODbL-1.0", row.licenses)
            self.assertIn("DbCL-1.0", row.licenses)
            self.assertTrue(row.provenance, row.id)

    def test_012_overview_carries_patch_and_exclusions(self) -> None:
        rows = {row.id: row for row in catalog.overview(ROOT)}
        self.assertEqual(rows["fe"].patches, ("TG-FE-2062-C15-001",))
        self.assertEqual(rows["fe"].excluded_phases, ("C15_LAVES",))
        self.assertEqual(rows["ni"].patches, ())
        self.assertEqual(rows["ni"].excluded_phases, ())


if __name__ == "__main__":
    unittest.main()
