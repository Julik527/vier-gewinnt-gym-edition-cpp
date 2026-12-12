#!/usr/bin/env python3
"""Check AB51 mapping and evidence paths; never claim functional or human acceptance."""
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
MATRIX = ROOT / "docs/schule/AB51_NACHWEISE.json"

def validate(data, root):
    errors = []
    if data.get("format") != "ab51-v1":
        errors.append("Unexpected matrix format")
    rows = data.get("requirements", [])
    ids = [row.get("id") for row in rows]
    if ids != [f"AB51-{i:02}" for i in range(1, 14)]:
        errors.append("Missing, duplicate or reordered requirement IDs")
    for row in rows:
        for key in ("pages", "title", "manual"):
            if not isinstance(row.get(key), str) or not row[key].strip():
                errors.append(f"{row.get('id')}: missing {key}")
        for key in ("implementation", "evidence"):
            refs = row.get(key)
            if not isinstance(refs, list) or not refs:
                errors.append(f"{row.get('id')}: empty {key}")
                continue
            for ref in refs:
                if not isinstance(ref, str):
                    errors.append("Invalid reference")
                    continue
                path = (root / ref).resolve()
                if not path.is_relative_to(root.resolve()) or not path.is_file():
                    errors.append(f"{row.get('id')}: missing or unsafe reference {ref}")
    return errors

def main():
    data = json.loads(MATRIX.read_text(encoding="utf-8"))
    errors = validate(data, ROOT)
    if errors:
        print("\n".join(errors), file=sys.stderr)
        return 1
    print("AB51: 13 requirement groups and referenced files verified. No claim of CTest or personal acceptance.")
    return 0

if __name__ == "__main__":
    sys.exit(main())
