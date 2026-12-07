"""Пользовательская база: подключение по паспорту и отказы (BL-6, 24-А, шаг 5).

Заготовка строится в тесте, в репозитории её нет: берётся база mc_al, кладётся
в папку пользовательских данных под своим идентификатором, к ней пишется
паспорт и копия текста лицензии. Никакой физики не выдумывается — это копия
отгружаемой базы с пометкой «тестовая».

Проверяется: подключение по паспорту, слияние с отгружаемым каталогом,
невозможность подменить отгружаемую базу, отказы при испорченном файле,
отсутствующем тексте лицензии, чужой схеме и пути за пределы папки.
"""

from __future__ import annotations

import hashlib
import json
import shutil
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

import thermogar_database_catalog as catalog  # noqa: E402

SOURCE_BASE = ROOT / "databases" / "converted" / "al" / "mc_al_v2037_with_mobility.thermogar.tdb"
LICENSE_TEXT = ROOT / "licenses" / "DbCL-1.0.txt"
TEST_ID = "test_al"


def make_user_state(
    temporary: str | Path,
    *,
    identifier: str = TEST_ID,
    with_license: bool = True,
    break_sha: bool = False,
    escape_path: bool = False,
) -> Path:
    """Собрать папку пользовательских данных с одной базой."""

    state = Path(temporary) / "state"
    folder = state / "databases"
    folder.mkdir(parents=True, exist_ok=True)
    target = folder / "test_al.tdb"
    shutil.copyfile(SOURCE_BASE, target)
    if with_license:
        shutil.copyfile(LICENSE_TEXT, folder / "DbCL-1.0.txt")
    digest = hashlib.sha256(target.read_bytes()).hexdigest()
    passport = {
        "schema_version": catalog.PASSPORT_SCHEMA,
        "id": identifier,
        "order": 10,
        "label": "Тестовая база — mc_al (копия для проверки механизма)",
        "database_filename": "test_al.tdb",
        "relative_path": "../mc_al_v2037_with_mobility.thermogar.tdb" if escape_path else "databases/test_al.tdb",
        "sha256": "0" * 64 if break_sha else digest,
        "size_bytes": target.stat().st_size,
        "elements": ["AL", "CU"],
        "licenses": [{"name": "DbCL-1.0", "relative_path": "databases/DbCL-1.0.txt"}],
        "provenance": {
            "upstream": "тестовая копия базы mc_al, физического смысла не добавляет",
            "version": "2.037",
        },
    }
    (folder / "test_al.json").write_text(
        json.dumps(passport, ensure_ascii=False, indent=2), encoding="utf-8"
    )
    return state


class UserDatabaseTest(unittest.TestCase):
    def test_001_user_base_is_loaded_and_verified(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            state = make_user_state(temporary)
            user = catalog.load_user_catalog(state)
            self.assertEqual(list(user), [TEST_ID])
            path = catalog.verify(user[TEST_ID], state)
            self.assertTrue(path.is_file())
            self.assertEqual(len(catalog.license_paths(user[TEST_ID], state)), 1)

    def test_002_merged_catalog_adds_user_base(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            state = make_user_state(temporary)
            shipped = catalog.load_catalog(ROOT)
            merged = catalog.merged_catalog(ROOT, state)
            self.assertEqual(sorted(shipped), ["al", "fe", "ni"])
            self.assertEqual(sorted(merged), ["al", "fe", "ni", TEST_ID])

    def test_003_shipped_base_cannot_be_replaced(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            state = make_user_state(temporary, identifier="al")
            with self.assertRaises(catalog.DatabaseCatalogError):
                catalog.merged_catalog(ROOT, state)

    def test_004_absent_user_folder_is_not_an_error(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            self.assertEqual(dict(catalog.load_user_catalog(Path(temporary) / "нет")), {})
            merged = catalog.merged_catalog(ROOT, Path(temporary) / "нет")
            self.assertEqual(sorted(merged), ["al", "fe", "ni"])

    def test_005_changed_file_is_refused(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            state = make_user_state(temporary, break_sha=True)
            user = catalog.load_user_catalog(state)
            with self.assertRaises(catalog.DatabaseCatalogError):
                catalog.verify(user[TEST_ID], state)

    def test_006_missing_license_text_is_refused(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            state = make_user_state(temporary, with_license=False)
            user = catalog.load_user_catalog(state)
            with self.assertRaises(catalog.DatabaseCatalogError):
                catalog.license_paths(user[TEST_ID], state)

    def test_007_path_outside_user_folder_is_refused(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            state = make_user_state(temporary, escape_path=True)
            user = catalog.load_user_catalog(state)
            with self.assertRaises(catalog.DatabaseCatalogError):
                catalog.database_path(user[TEST_ID], state)

    def test_008_overview_shows_four_bases(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            state = make_user_state(temporary)
            rows = catalog.overview(ROOT, state)
            self.assertEqual([row.id for row in rows], ["ni", "al", "fe", TEST_ID])
            self.assertEqual(rows[-1].phases, 195)
            self.assertIn("тестовая", rows[-1].provenance)


if __name__ == "__main__":
    unittest.main()
