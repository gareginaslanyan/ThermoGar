"""Каталог баз: паспорт — единственное место, где объявлена база (BL-6, 24-А).

Проверяется то, ради чего каталог и заводится: базы объявлены паспортами,
каждый паспорт сходится со своим файлом, у каждой базы есть тексты лицензий,
карты ``thermogar_release_policy`` — производные от каталога, а паспорт без
лицензии, без файла или с путём за пределы дерева не принимается.

С 28-А отгружается 14 баз: три прежних (ni/al/fe) и одиннадцать JMatPro
(jm_*). Дополнительно проверяется, что элементы каждой JMatPro-базы взяты из
её TDB (строки ``ELEMENT <SYM> SER``) без вакансии ``VA`` и сходятся с числом
фаз, которое видит pycalphad.
"""

from __future__ import annotations

import dataclasses
import hashlib
import json
import re
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

import thermogar_database_catalog as catalog  # noqa: E402
import thermogar_release_policy as policy  # noqa: E402

# 28-А: 14 баз в порядке каталога (order), затем id.
EXPECTED_IDS = [
    "ni", "al", "fe",
    "jm_fe", "jm_ss", "jm_gs", "jm_ci", "jm_ni", "jm_al", "jm_mg",
    "jm_ti", "jm_zr", "jm_co", "jm_solder",
]
# Числа фаз (pycalphad) и элементов (паспорт, без VA) в том же порядке.
EXPECTED_PHASES = [99, 195, 132, 52, 31, 35, 20, 56, 69, 45, 20, 17, 23, 91]
EXPECTED_ELEMENTS = [22, 12, 25, 21, 21, 21, 21, 23, 25, 17, 21, 12, 23, 11]
LEGACY_IDS = frozenset({"ni", "al", "fe"})
JMATPRO_IDS = frozenset(EXPECTED_IDS) - LEGACY_IDS

ELEMENT_SER = re.compile(r"^ELEMENT\s+([A-Z][A-Z0-9]*)\s+SER\s", re.M)


def _tdb_elements(relative_path: str) -> frozenset[str]:
    text = (ROOT / relative_path).read_text(encoding="utf-8")
    return frozenset(ELEMENT_SER.findall(text))


class DatabaseCatalogTest(unittest.TestCase):
    def test_001_fourteen_release_bases_in_order(self) -> None:
        passports = catalog.load_catalog(ROOT)
        self.assertEqual(list(passports), EXPECTED_IDS)
        self.assertEqual(list(passports), list(policy.RELEASE_DATABASE_KEYS))
        self.assertEqual(len(passports), 14)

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
        self.assertEqual([row.id for row in rows], EXPECTED_IDS)
        self.assertEqual([row.phases for row in rows], EXPECTED_PHASES)
        self.assertEqual([row.elements for row in rows], EXPECTED_ELEMENTS)
        for row in rows:
            self.assertTrue(row.label)
            self.assertTrue(row.provenance, row.id)
            if row.id in LEGACY_IDS:
                self.assertIn("ODbL-1.0", row.licenses)
                self.assertIn("DbCL-1.0", row.licenses)
            else:
                self.assertIn("JMatPro 7 attribution", row.licenses)

    def test_012_overview_carries_patch_and_exclusions(self) -> None:
        rows = {row.id: row for row in catalog.overview(ROOT)}
        self.assertEqual(rows["fe"].patches, ("TG-FE-2062-C15-001",))
        self.assertEqual(rows["fe"].excluded_phases, ("C15_LAVES",))
        self.assertEqual(rows["ni"].patches, ())
        self.assertEqual(rows["ni"].excluded_phases, ())

    def test_013_jmatpro_elements_are_from_tdb_without_va(self) -> None:
        passports = catalog.load_catalog(ROOT)
        for identifier in JMATPRO_IDS:
            passport = passports[identifier]
            self.assertTrue(passport.elements, identifier)
            self.assertNotIn("VA", passport.elements, identifier)
            self.assertEqual(
                passport.elements,
                _tdb_elements(passport.relative_path),
                identifier,
            )

    def test_014_jmatpro_sha_and_size_are_computed_from_files(self) -> None:
        passports = catalog.load_catalog(ROOT)
        for identifier in JMATPRO_IDS:
            passport = passports[identifier]
            data = (ROOT / passport.relative_path).read_bytes()
            self.assertEqual(len(data), passport.size_bytes, identifier)
            self.assertEqual(
                hashlib.sha256(data).hexdigest(),
                passport.sha256,
                identifier,
            )
            self.assertEqual(
                passport.database_filename,
                Path(passport.relative_path).name,
                identifier,
            )


if __name__ == "__main__":
    unittest.main()
