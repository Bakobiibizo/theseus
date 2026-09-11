"""Copy selected, unchanged original assets and record their hashes."""
from pathlib import Path
import hashlib
import json
import shutil

root = Path(__file__).resolve().parents[1]
source = root.parent / "SpaceFireJam" / "Assets"
entries = [
    ("Art/Ships/Player Ship16.png", "T_Player", "Art"),
    ("Art/Ships/Enemy Ship.png", "T_Enemy", "Art"),
    ("Resources/BlasterL.png", "T_Part", "Art"),
    ("Art/Particles/weapon fire-sheet.png", "T_Shot", "Art"),
    ("Music/Fire Machine Gun.wav", "S_Fire", "Audio"),
    ("Music/Hit Machine Gun.wav", "S_Hit", "Audio"),
    ("Music/Part Pick Up.wav", "S_Pickup", "Audio"),
    ("Music/Main Loop 1.wav", "S_Music", "Audio"),
]
manifest = []
for original, name, group in entries:
    incoming = source / original
    relative = f"{group}/{name}{incoming.suffix}"
    destination = root / "SourceAssets" / relative
    destination.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(incoming, destination)
    manifest.append({"file": relative, "name": name, "destination": f"/Game/Theseus/{group}", "original": original, "sha256": hashlib.sha256(destination.read_bytes()).hexdigest()})
(root / "SourceAssets" / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
print(f"Copied {len(manifest)} unchanged source assets.")
