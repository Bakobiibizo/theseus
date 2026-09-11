"""Verify blue/red muzzle glows are rendered and the old warning lanes are absent."""
import sys
from PIL import Image

im = Image.open(sys.argv[1]).convert("RGB")
assert im.size == (1280, 720)
for name, box, channel in [("boss", (631, 306, 649, 324), 0), ("hunter", (851, 235, 869, 253), 2)]:
    pixels = list(im.crop(box).get_flattened_data())
    bright = sum(p[channel] > 180 for p in pixels)
    assert bright >= 12, (name, "missing bright muzzle glow", bright)
    # The locked lane below each muzzle should contain only sparse stars.
    x = (box[0] + box[2]) // 2
    lane = list(im.crop((x - 3, 410, x + 3, 520)).get_flattened_data())
    assert sum(p[channel] > 70 for p in lane) < len(lane) // 10, (name, "warning bar remains")
    print(f"PASS: {name} muzzle glow visible ({bright} bright pixels), no warning bar")

