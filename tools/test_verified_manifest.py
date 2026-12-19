"""Манифест проверяемых артефактов собирается из паспортов базы (BL-6, 24-А).

До 24-А путь, SHA-256 и размер файла каждой базы были вписаны в
``thermogar_verified_loaders`` второй раз — своя копия рядом с картами
``thermogar_release_policy``. Теперь копия одна: паспорт. Этот тест держит два
свойства:

* содержимое манифеста не изменилось ни на байт (закреплён SHA-256 канонической
  записи) — значит, проверка байтов при чтении базы осталась прежней;
* числа в манифесте берутся именно из паспорта: путь, SHA-256 и размер каждого
  файла совпадают с паспортом, а ключи баз — с каталогом.
"""

from __future__ import annotations

import hashlib
import json
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

import thermogar_database_catalog as catalog  # noqa: E402
import thermogar_verified_loaders as loaders  # noqa: E402

# 28-А: в манифест вошли 11 баз JMatPro (jm_*), дайджест пересчитан от
# канонической записи; содержимое прежних трёх баз не изменилось.
MANIFEST_SHA256 = "eaea78622e631ffbffccf52021e580b65f09535eaa8ae1244321eb541d2b4dc4"


class VerifiedManifestTest(unittest.TestCase):
    def test_001_manifest_is_pinned(self) -> None:
        record = loaders.canonical_release_manifest()
        compact = json.dumps(record, ensure_ascii=False, sort_keys=True, separators=(",", ":"))
        self.assertEqual(hashlib.sha256(compact.encode()).hexdigest(), MANIFEST_SHA256)

    def test_002_each_database_comes_from_passport(self) -> None:
        passports = catalog.load_catalog(ROOT)
        record = loaders.canonical_release_manifest()
        self.assertEqual(sorted(record["databases"]), sorted(passports))
        for key, passport in passports.items():
            tdb = record["databases"][key]["tdb"]
            self.assertEqual(tdb["logical_path"], passport.relative_path)
            self.assertEqual(tdb["sha256"], passport.sha256)
            self.assertEqual(tdb["size_bytes"], passport.size_bytes)
            self.assertEqual(tdb["media_type"], "application/vnd.thermogar.tdb")

    def test_003_steel_patch_is_named_once(self) -> None:
        record = loaders.canonical_release_manifest()
        self.assertEqual(record["databases"]["fe"]["patch_id"], loaders.FE_PATCH_ID)
        self.assertEqual(record["databases"]["fe"]["profile_key"], "thermogar_patch")
        self.assertIsNotNone(record["databases"]["fe"]["passport"])
        self.assertIsNone(record["databases"]["ni"]["passport"])
        self.assertIsNone(record["databases"]["ni"]["patch_id"])


if __name__ == "__main__":
    unittest.main()
