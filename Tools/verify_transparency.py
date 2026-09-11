"""Check rendered transparent corners against a bright backing, not black space."""
import sys
from PIL import Image

im = Image.open(sys.argv[1]).convert("RGB")
assert im.size == (1280, 720), im.size
backing = im.getpixel((470, 310))
assert backing[1] > 80 and backing[2] > 80, "Missing colored test backing"
# Inside the 80x80 explosion frame, in authored transparent corner pixels.
probes = [(482, 322), (557, 322), (482, 397), (557, 397)]
for xy in probes:
    actual = im.getpixel(xy)
    assert max(abs(a - b) for a, b in zip(actual, backing)) < 10, (xy, actual, backing)
print(f"PASS: {len(probes)} transparent frame corners preserve the colored background")
