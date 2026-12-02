"""Check the frozen presentation sources against their recorded Git blob IDs."""
from pathlib import Path
import hashlib
import json

root = Path(__file__).resolve().parent
manifest = json.loads((root / "QUELLSTAND.json").read_text(encoding="utf-8"))
for name, expected in manifest["files"].items():
    payload = (root / name).read_bytes()
    actual = hashlib.sha1(b"blob " + str(len(payload)).encode("ascii") + b"\0" + payload).hexdigest()
    if actual != expected:
        raise SystemExit(f"Snapshot changed: {name}")
print(f"OK: {len(manifest['files'])} original files match frozen Git blobs.")
for path in [root / "CMakePresets.json", *sorted((root / ".vscode").glob("*.json"))]:
    json.loads(path.read_text(encoding="utf-8"))
print("OK: JSON files parse.")
