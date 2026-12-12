#!/usr/bin/env python3
import copy
import json
from pathlib import Path
import runpy
import unittest

ROOT = Path(__file__).resolve().parents[1]
validate = runpy.run_path(str(ROOT / "scripts/check-ab51-evidence.py"))["validate"]

class EvidenceTests(unittest.TestCase):
    def setUp(self):
        self.data = json.loads((ROOT / "docs/schule/AB51_NACHWEISE.json").read_text(encoding="utf-8"))

    def test_complete(self):
        self.assertEqual(validate(self.data, ROOT), [])

    def test_rejects_missing_group(self):
        self.data["requirements"].pop()
        self.assertTrue(validate(self.data, ROOT))

    def test_rejects_missing_evidence(self):
        self.data["requirements"][0]["evidence"] = ["does-not-exist"]
        self.assertTrue(validate(self.data, ROOT))

    def test_rejects_missing_manual_gate(self):
        self.data["requirements"][0]["manual"] = ""
        self.assertTrue(validate(self.data, ROOT))

    def test_rejects_escape_path(self):
        self.data["requirements"][0]["evidence"] = ["../outside.txt"]
        self.assertTrue(validate(self.data, ROOT))

if __name__ == "__main__":
    unittest.main(verbosity=2)
