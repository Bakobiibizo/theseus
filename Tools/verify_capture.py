"""Reject a valid-looking HUD screenshot with missing world sprites."""
import argparse
import json
from pathlib import Path
from PIL import Image

parser = argparse.ArgumentParser()
parser.add_argument("image", nargs="?", default=str(Path(__file__).resolve().parents[1] / "Saved/Automation/Theseus.png"))
args = parser.parse_args()
image = Image.open(args.image).convert("RGB")
sx, sy = image.width / 1280, image.height / 720
regions = {
    "player": (600, 550, 680, 615),
    "enemy_left": (405, 230, 475, 295),
    "enemy_right": (785, 155, 855, 225),
}
counts = {}
for name, bounds in regions.items():
    crop = image.crop(tuple(int(value * (sx if index % 2 == 0 else sy)) for index, value in enumerate(bounds)))
    pixels = crop.get_flattened_data() if hasattr(crop, "get_flattened_data") else crop.getdata()
    counts[name] = sum(1 for red, green, blue in pixels if max(red, green, blue) > 100)
    if counts[name] < 80 * sx * sy:
        raise SystemExit(f"FAIL: {name} is not visibly rendered ({counts[name]} bright pixels)")
print(json.dumps({"passed": True, "visible_sprite_pixels": counts}))
