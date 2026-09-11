"""Audit every shipped sprite; the full-screen background is intentionally opaque."""
from pathlib import Path
import json
from PIL import Image

root = Path(__file__).resolve().parents[1]
report = []
frames = dict(T_ExhaustAnimation=10, T_PlayerExhaustAnimation=10,
              T_ImpactAnimation=11, T_DestructionAnimation=8, T_LaserAnimation=11,
              T_BossLaserAnimation=11, T_MissileAnimation=9, T_MissileFlightAnimation=16,
              T_EnemyShotAnimation=6, T_BlasterPartAnimation=15, T_LaserPartAnimation=12,
              T_MissilePartAnimation=12, T_BlasterImpactAnimation=6, T_LaserImpactAnimation=8,
              T_ShieldHitAnimation=22, T_ShieldUpAnimation=18, T_ShieldDownAnimation=19,
              T_UpgradeAnimation=12, T_BossAnimation=36, T_Shot=6)
for entry in json.loads((root / 'SourceAssets/manifest.json').read_text()):
    if not entry['file'].endswith('.png'):
        continue
    image = Image.open(root / 'SourceAssets' / entry['file'])
    assert image.mode == 'RGBA', (entry['name'], image.mode)
    histogram = image.getchannel('A').histogram()
    background = entry['name'] == 'T_PlanetBackground'
    assert background or histogram[0] > 0, f"Opaque sprite rectangle: {entry['name']}"
    count = frames.get(entry['name'], 1)
    columns = 6 if entry['name'] == 'T_BossAnimation' else count
    rows = count // columns
    for index in range(count):
        width, height = image.width // columns, image.height // rows
        x, y = (index % columns) * width, (index // columns) * height
        if entry['name'] == 'T_Shot':
            x, width = index * 6, 4
        alpha = image.crop((x, y, x + width, y + height)).getchannel('A').histogram()
        assert background or alpha[0] > 0, (entry['name'], 'opaque animation frame', index)
    report.append(dict(name=entry['name'], size=image.size, transparent=histogram[0],
                       partial=sum(histogram[1:255]), opaque=histogram[255], background=background, frames=count))
output = root / 'Saved/Automation/sprite-alpha.json'
output.parent.mkdir(parents=True, exist_ok=True)
output.write_text(json.dumps(dict(passed=True, textures=report), indent=2) + '\n')
print(f'PASS: {len(report)} RGBA textures; all foreground sprites contain transparent pixels')
