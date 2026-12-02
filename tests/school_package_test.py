#!/usr/bin/env python3
"""Regression tests for the school ZIP and its mandatory metadata."""
from pathlib import Path
import runpy
import tempfile
import unittest
import zipfile

ROOT = Path(__file__).resolve().parents[1]
PACKAGE = runpy.run_path(str(ROOT / "scripts/package-school-console.py"))
validate = PACKAGE["validate_project_info"]
write_zip = PACKAGE["write_zip"]
verify_zip = PACKAGE["verify_zip"]


class SchoolPackageTests(unittest.TestCase):
    def test_metadata_required_fields(self):
        actual = (ROOT / "PROJEKTINFO.txt").read_bytes()
        fields = validate(actual)
        self.assertEqual(fields["Klasse"], "ITA 09/25")
        self.assertEqual(fields["Programm"], "Vier gewinnt in C++")
        self.assertTrue(fields["Name"])
        self.assertEqual(fields["GitHub-Benutzer"], "Julik527")
        self.assertIn("cmake -S .", fields["Starten"])
        self.assertNotIn("--preset", fields["Starten"])
        self.assertIn("KI_PROMPT_DOKUMENTATION.md", fields["KI-Nutzung"])

    def test_invalid_metadata(self):
        for bad in (b"Name: X\nKlasse: Y", b"Name: X\nName: Y\n",
                    b"Name: \nKlasse: Y\nProgramm: Z", b"Name X", b"\xff"):
            with self.subTest(bad=bad):
                with self.assertRaises((ValueError, UnicodeError)):
                    validate(bad)

    def test_zip_identity_and_determinism(self):
        with tempfile.TemporaryDirectory() as folder:
            a = Path(folder) / "a.zip"
            b = Path(folder) / "b.zip"
            write_zip(a)
            write_zip(b)
            verify_zip(a)
            verify_zip(b)
            self.assertEqual(a.read_bytes(), b.read_bytes())
            with zipfile.ZipFile(a) as archive:
                self.assertEqual(archive.read("PROJEKTINFO.txt"),
                                 (ROOT / "PROJEKTINFO.txt").read_bytes())
                for source, target in PACKAGE["PACKAGE_FILES"].items():
                    self.assertEqual(archive.read(target), (ROOT / source).read_bytes())
                self.assertNotIn("src/gui/Main.cpp", archive.namelist())
                self.assertNotIn("data/savegame.txt", archive.namelist())

    def test_external_checksum_required_and_verified(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "school.zip"
            write_zip(path)
            signature = path.with_name(path.name + ".sha256")
            signature.unlink()
            with self.assertRaises(FileNotFoundError):
                verify_zip(path)
            signature.write_text("0" * 64 + "  school.zip\n", encoding="ascii")
            with self.assertRaises(ValueError):
                verify_zip(path)

    def test_changed_archive_entry_rejected(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "school.zip"
            write_zip(path)
            with zipfile.ZipFile(path) as archive:
                entries = {name: archive.read(name) for name in archive.namelist()}
            entries["PROJEKTINFO.txt"] += b"\n# changed"
            with zipfile.ZipFile(path, "w") as archive:
                for name, payload in entries.items():
                    archive.writestr(name, payload)
            with self.assertRaises(ValueError):
                verify_zip(path)


if __name__ == "__main__":
    unittest.main(verbosity=2)
