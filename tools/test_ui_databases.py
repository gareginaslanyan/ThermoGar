"""Раздел «Базы» рисуется из паспортов (BL-6, 24-А, шаг 4).

Проверяется не функция, а экран: Streamlit прогоняет модуль раздела так же, как
это делает приложение. Ожидания — числа и строки из паспортов: три базы в
порядке каталога, 99/195/132 фазы, обе лицензии, происхождение; по кнопке
открывается текст лицензий.
"""

from __future__ import annotations

import sys
import unittest
from pathlib import Path

from streamlit.testing.v1 import AppTest

ROOT = Path(__file__).resolve().parent.parent
APP = ROOT / "app"

SCRIPT = f"""
import sys
sys.path.insert(0, {str(APP)!r})
from thermogar_tab_databases import render_databases_section

render_databases_section({str(ROOT)!r})
"""


def run_section() -> AppTest:
    return AppTest.from_string(SCRIPT, default_timeout=180).run()


class DatabasesSectionTest(unittest.TestCase):
    def test_001_three_bases_with_numbers_from_passports(self) -> None:
        screen = run_section()
        self.assertFalse(screen.exception, screen.exception)
        self.assertEqual([item.value for item in screen.subheader], ["Базы данных"])
        self.assertEqual(len(screen.dataframe), 1)
        frame = screen.dataframe[0].value
        self.assertEqual(len(frame), 3)
        self.assertEqual(list(frame["База"])[0][:12], "Никелевые сп")
        self.assertEqual(list(frame["Фаз"]), ["99", "195", "132"])
        self.assertEqual(list(frame["Элементов"]), ["22", "12", "25"])
        for cell in frame["Лицензия"]:
            self.assertIn("ODbL-1.0", cell)
            self.assertIn("DbCL-1.0", cell)
        for cell in frame["Происхождение"]:
            self.assertTrue(cell)

    def test_002_captions_and_labels(self) -> None:
        screen = run_section()
        captions = [item.value for item in screen.caption]
        self.assertIn("Установленные базы", captions)
        self.assertIn(
            "Базы распространяются по лицензиям ODbL-1.0 и DbCL-1.0; "
            "тексты лицензий входят в поставку",
            captions,
        )
        self.assertEqual([item.label for item in screen.selectbox], ["База"])
        self.assertEqual([item.label for item in screen.button], ["Открыть текст лицензии"])

    def test_003_license_text_opens(self) -> None:
        screen = run_section()
        screen.button[0].click().run()
        self.assertFalse(screen.exception, screen.exception)
        self.assertEqual(len(screen.text_area), 1)
        text = screen.text_area[0].value
        self.assertIn("ODC Open Database License (ODbL)", text)
        self.assertIn("Database Contents License (DbCL)", text)

    def test_004_every_failure_kind_has_its_own_phrase(self) -> None:
        """BL-83: причина отказа выходит на экран своим текстом, а не общей фразой.

        Проверяется связка, а не рендер: у каждой разновидности
        ``DatabaseCatalogError.kind`` обязана быть своя фраза, и все фразы
        разные — иначе смысл правки пропадает.
        """

        sys.path.insert(0, str(APP))
        import thermogar_database_catalog as catalog
        import thermogar_tab_databases as section

        self.assertEqual(set(section.REASON_BY_KIND), set(catalog.DatabaseCatalogError.KINDS))
        phrases = list(section.REASON_BY_KIND.values())
        self.assertEqual(len(set(phrases)), len(phrases), phrases)
        for kind in catalog.DatabaseCatalogError.KINDS:
            error = catalog.DatabaseCatalogError("технический текст", kind=kind)
            self.assertEqual(error.kind, kind)
            self.assertEqual(section.REASON_BY_KIND[kind], section.REASON_BY_KIND[error.kind])
        unknown = catalog.DatabaseCatalogError("технический текст", kind="чужой")
        self.assertEqual(unknown.kind, "passport")


if __name__ == "__main__":
    unittest.main()
