"""Раздел «Базы» рисуется из паспортов (BL-6, 24-А, шаг 4).

Проверяется не функция, а экран: Streamlit прогоняет модуль раздела так же, как
это делает приложение. Ожидания — числа и строки из паспортов: четырнадцать баз
в порядке каталога, 99/195/132/… фаз, лицензии (ODbL+DbCL у прежних, атрибуция
JMatPro у новых), происхождение; по кнопке открывается текст лицензий.
"""

from __future__ import annotations

import ast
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

EXPECTED_PHASES = ["99", "195", "132", "52", "31", "35", "20", "56", "69", "45", "20", "17", "23", "91"]
EXPECTED_ELEMENTS = ["22", "12", "25", "21", "21", "21", "21", "23", "25", "17", "21", "12", "23", "11"]


def run_section() -> AppTest:
    # 28-А: загрузка 14 баз в overview (в т.ч. Ni ~51 с, Co ~39 с) занимает
    # дольше прежних 180 с; лимит поднят, чтобы первый прогон не срывался.
    return AppTest.from_string(SCRIPT, default_timeout=900).run()


class DatabasesSectionTest(unittest.TestCase):
    def test_001_fourteen_bases_with_numbers_from_passports(self) -> None:
        screen = run_section()
        self.assertFalse(screen.exception, screen.exception)
        self.assertEqual([item.value for item in screen.subheader], ["Базы данных"])
        self.assertEqual(len(screen.dataframe), 1)
        frame = screen.dataframe[0].value
        self.assertEqual(len(frame), 14)
        self.assertEqual(list(frame["База"])[0][:12], "Никелевые сп")
        self.assertEqual(list(frame["Фаз"]), EXPECTED_PHASES)
        self.assertEqual(list(frame["Элементов"]), EXPECTED_ELEMENTS)
        for cell in frame["Лицензия"][:3]:
            self.assertIn("ODbL-1.0", cell)
            self.assertIn("DbCL-1.0", cell)
        for cell in frame["Лицензия"][3:]:
            self.assertIn("JMatPro 7 attribution", cell)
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

    def test_005_new_session_defaults_to_jm_ni(self) -> None:
        """30-Е: выбор по умолчанию — никелевая JMatPro, не первая строка списка.

        Поведенческая проверка нового сеанса — в ``test_wave21_m.py``
        (AppTest). Здесь лёгкая сверка: имя умолчания, подпись/файл базы и
        то, что selectbox действительно получает ``index`` по этому ключу,
        а не молчаливое «первое в списке» (то была бы mc_ni).
        """

        sys.path.insert(0, str(APP))
        import thermogar_app_texts as texts

        self.assertEqual(texts.DEFAULT_DATABASE_KEY, "jm_ni")
        definition = texts.DATABASE_DEFINITIONS[texts.DEFAULT_DATABASE_KEY]
        self.assertEqual(definition["label"], "Никелевые сплавы — база Ni")
        self.assertEqual(definition["relative_path"], "databases/jmatpro/Ni.tdb")
        self.assertNotEqual(
            texts.DEFAULT_DATABASE_KEY, next(iter(texts.DATABASE_DEFINITIONS))
        )
        tree = ast.parse((APP / "ThermoGar_app.py").read_text("utf-8"))
        selectors = [
            node
            for node in ast.walk(tree)
            if isinstance(node, ast.Call)
            and isinstance(node.func, ast.Attribute)
            and node.func.attr == "selectbox"
            and node.args
            and isinstance(node.args[0], ast.Constant)
            and node.args[0].value == "База материалов"
        ]
        self.assertEqual(len(selectors), 1)
        keywords = {item.arg: item.value for item in selectors[0].keywords}
        self.assertIn("index", keywords)
        index_source = ast.unparse(keywords["index"])
        self.assertIn("DATABASE_DEFINITIONS", index_source)
        self.assertIn("DEFAULT_DATABASE_KEY", index_source)
        self.assertEqual(ast.literal_eval(keywords["key"]), "thermogar_database_key")


if __name__ == "__main__":
    unittest.main()
