"""Automated repository, UI asset, localization, and core data integrity tests.

Run locally with zero third-party dependencies:
    python -m unittest discover -s tests -v
"""

from pathlib import Path
import re
import unittest
import xml.etree.ElementTree as ET


REPO_ROOT = Path(__file__).resolve().parent.parent


class TestProjectIntegrity(unittest.TestCase):
    """Verifies build configurations, XML UI assets, translations, and core tables."""

    def test_cmake_version_matches_latest(self):
        cmake_text = (REPO_ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
        latest_version = (REPO_ROOT / "LATEST").read_text(encoding="utf-8").strip()

        match = re.search(r"SET\(PACKAGE_VERSION\s+([0-9]+\.[0-9]+\.[0-9]+)\)", cmake_text)
        self.assertIsNotNone(match, "PACKAGE_VERSION must be defined in CMakeLists.txt")
        self.assertEqual(
            match.group(1),
            latest_version,
            "CMakeLists.txt PACKAGE_VERSION should match LATEST file",
        )

    def test_qt_and_gtk_ui_forms_are_valid_xml(self):
        qt_forms = list((REPO_ROOT / "qt" / "data").glob("*.ui"))
        gtk_forms = list((REPO_ROOT / "gtk" / "data").glob("*.ui"))
        self.assertGreater(len(qt_forms), 5, "Expected Qt Designer .ui files")
        self.assertGreater(len(gtk_forms), 5, "Expected GTK Builder .ui files")

        for ui_file in qt_forms + gtk_forms:
            with self.subTest(ui_file=str(ui_file.relative_to(REPO_ROOT))):
                tree = ET.parse(ui_file)
                self.assertIsNotNone(tree.getroot())

    def test_gtk_gresource_files_exist(self):
        gresource_path = REPO_ROOT / "gtk" / "data" / "gimagereader.gresource.xml"
        tree = ET.parse(gresource_path)
        file_nodes = tree.findall(".//file")
        self.assertGreater(len(file_nodes), 10, "Expected bundled files in gresource XML")

        for node in file_nodes:
            rel_target = (node.text or "").strip()
            resolved = (gresource_path.parent / rel_target).resolve()
            with self.subTest(resource=rel_target):
                self.assertTrue(resolved.is_file(), f"Missing gresource asset: {rel_target}")

    def test_gsettings_and_appdata_xml_validity(self):
        gschema_path = REPO_ROOT / "gtk" / "data" / "org.gnome.gimagereader.gschema.xml"
        appdata_path = REPO_ROOT / "data" / "gimagereader.appdata.xml.in"

        gschema_root = ET.parse(gschema_path).getroot()
        self.assertEqual(gschema_root.tag, "schemalist")

        appdata_root = ET.parse(appdata_path).getroot()
        self.assertEqual(appdata_root.tag, "component")
        self.assertIsNotNone(appdata_root.find("id"))
        self.assertIsNotNone(appdata_root.find("project_license"))

    def test_translation_catalogs_match_linguas(self):
        linguas_text = (REPO_ROOT / "po" / "LINGUAS").read_text(encoding="utf-8")
        langs = re.findall(r"[a-zA-Z_]+", linguas_text)
        self.assertGreater(len(langs), 20, "Expected localization entries in po/LINGUAS")
        self.assertTrue((REPO_ROOT / "po" / "gimagereader.pot").is_file())

        for lang in langs:
            po_file = REPO_ROOT / "po" / f"{lang}.po"
            with self.subTest(lang=lang):
                self.assertTrue(po_file.is_file(), f"Missing translation catalog: po/{lang}.po")

    def test_common_papersize_definitions(self):
        papersize_src = (REPO_ROOT / "common" / "PaperSize.cc").read_text(encoding="utf-8")
        entries = re.findall(
            r'\{"([^"]+)",\s*Size<int>\s*\(\s*(\d+)\s*,\s*(\d+)\s*\)\s*\}',
            papersize_src,
        )
        self.assertGreaterEqual(len(entries), 100, "Expected standard paper size definitions")

        formats = {}
        for name, width_str, height_str in entries:
            width, height = int(width_str), int(height_str)
            self.assertGreater(width, 0, f"Paper width must be > 0 for {name}")
            self.assertGreater(height, 0, f"Paper height must be > 0 for {name}")
            formats[name] = (width, height)

        self.assertEqual(formats.get("A4"), (210, 297))
        self.assertEqual(formats.get("Letter"), (216, 279))

    def test_common_langtables_definitions(self):
        langtables_src = (REPO_ROOT / "common" / "LangTables.hh").read_text(encoding="utf-8")
        entries = re.findall(
            r'\{"([a-z_]+)",\s*"([a-zA-Z_]*)",\s*utf8str\("([^"]+)"\)\s*\}',
            langtables_src,
        )
        self.assertGreaterEqual(len(entries), 120, "Expected Tesseract language mappings")

        prefixes = [prefix for prefix, _, _ in entries]
        self.assertEqual(len(prefixes), len(set(prefixes)), "Duplicate language prefixes found")
        self.assertIn("eng", prefixes)
        self.assertIn("deu", prefixes)
        self.assertIn("hin", prefixes)
        self.assertIn("tel", prefixes)

    def test_readme_local_links_resolve(self):
        svg_demo = REPO_ROOT / "docs" / "img" / "ocr-workflow-demo.svg"
        self.assertTrue(svg_demo.is_file(), "Expected SVG workflow visual asset")
        self.assertIsNotNone(ET.parse(svg_demo).getroot())

        for doc_name in ("README.md", "CONTRIBUTING.md", "tests/README.md"):
            doc_path = REPO_ROOT / doc_name
            if not doc_path.is_file():
                continue
            content = doc_path.read_text(encoding="utf-8")
            # Strip fenced code blocks before extracting markdown and HTML image links
            stripped = re.sub(r"```.*?```", "", content, flags=re.DOTALL)
            targets = [
                m.group(1).strip().split()[0]
                for m in re.finditer(r"!?\[[^\]]*\]\(([^)]+)\)", stripped)
            ]
            targets.extend(
                m.group(1).strip()
                for m in re.finditer(r'<img\s+[^>]*src=["\']([^"\']+)["\']', stripped)
            )
            for raw_target in targets:
                if raw_target.startswith(("http://", "https://", "mailto:", "#")):
                    continue
                clean_rel = raw_target.split("#")[0]
                if not clean_rel:
                    continue
                target_path = (doc_path.parent / clean_rel).resolve()
                with self.subTest(doc=doc_name, link=clean_rel):
                    self.assertTrue(
                        target_path.exists(),
                        f"Broken relative link in {doc_name}: {clean_rel}",
                    )


if __name__ == "__main__":
    unittest.main()
