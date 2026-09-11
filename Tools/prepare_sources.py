"""Copy selected, unchanged original assets and record their hashes."""
from pathlib import Path
import argparse
import hashlib
import json
import shutil

root = Path(__file__).resolve().parents[1]
source = root.parent / "SpaceFireJam" / "Assets"
parser = argparse.ArgumentParser()
parser.add_argument('--art-root', type=Path, help='Optional original Theseus art folder')
args = parser.parse_args()
entries = [
    ("Art/Ships/Player Ship16.png", "T_Player", "Art"),
    ("Art/Ships/Enemy Ship.png", "T_Enemy", "Art"),
    ("Resources/BlasterL.png", "T_Part", "Art"),
    ("Resources/LazerL.png", "T_LaserPart", "Art"),
    ("Resources/MissleL.png", "T_MissilePart", "Art"),
    ("Art/Ships/EnemyShipLazer.png", "T_Hunter", "Art"),
    ("Art/Ships/EnemyShipMissile.png", "T_Bomber", "Art"),
    ("Art/Particles/weapon fire-sheet.png", "T_Shot", "Art"),
    ("Music/Fire Machine Gun.wav", "S_Fire", "Audio"),
    ("Music/Fire Lazer.wav", "S_Laser", "Audio"),
    ("Music/Fire Missle.wav", "S_Missile", "Audio"),
    ("Music/Hit Machine Gun.wav", "S_Hit", "Audio"),
    ("Music/Part Pick Up.wav", "S_Pickup", "Audio"),
    ("Music/Main Loop 1.wav", "S_Music", "Audio"),
    ("Music/MainOfEverything[Mix Down] - end Loop.wav", "S_Ending", "Audio"),
    ("Music/Killed.wav", "S_Defeat", "Audio"),
]
manifest = []
for original, name, group in entries:
    incoming = source / original
    relative = f"{group}/{name}{incoming.suffix}"
    destination = root / "SourceAssets" / relative
    destination.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(incoming, destination)
    manifest.append({"file": relative, "name": name, "destination": f"/Game/Theseus/{group}", "original": original, "sha256": hashlib.sha256(destination.read_bytes()).hexdigest()})
external = [
    ('Background/Scene/SpacePlanetBG.png', 'T_PlanetBackground'),
    ('Particles/Missle Hit6.png', 'T_Explosion'),
    ('Particles/Red engine exhaussinglet4.png', 'T_Exhaust'),
    ('Particles/Red engine exhaust.png', 'T_ExhaustAnimation'),
    ('Particles/Missle Hit.png', 'T_ImpactAnimation'),
    ('Particles/Destroy Ship.png', 'T_DestructionAnimation'),
    ('Particles/lazer.png', 'T_LaserAnimation'),
    ('Particles/Missle.png', 'T_MissileAnimation'),
    ('Particles/Red Weaponfire.png', 'T_EnemyShotAnimation'),
    ('Particles/lazer-red-down/lazer-red-down-sheet.png', 'T_BossLaserAnimation'),
]
for original, name in external:
    destination = root / 'SourceAssets' / 'Art' / (name + '.png')
    if args.art_root:
        shutil.copy2(args.art_root / original, destination)
    if destination.exists():
        manifest.append({'file': 'Art/' + destination.name, 'name': name,
                         'destination': '/Game/Theseus/Art',
                         'original': 'Local Theseus art/' + original,
                         'sha256': hashlib.sha256(destination.read_bytes()).hexdigest()})
# Authored directly in this project; never replace it from the old art archive.
for name in ('T_Boss',):
    authored = root / 'SourceAssets' / 'Art' / (name + '.png')
    if not authored.is_file():
        raise FileNotFoundError(f'Required project-authored sprite is missing: {authored}')
    manifest.append({'file': 'Art/' + authored.name, 'name': name,
                     'destination': '/Game/Theseus/Art',
                     'original': 'Project-authored/' + authored.name,
                     'sha256': hashlib.sha256(authored.read_bytes()).hexdigest()})
(root / "SourceAssets" / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
print(f"Copied {len(manifest)} unchanged source assets.")
