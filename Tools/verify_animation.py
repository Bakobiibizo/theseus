"""Verify actual rendered effects change, excluding the scrolling star field."""
import json
import sys
from PIL import Image

first, second = [Image.open(path).convert('RGB') for path in sys.argv[1:3]]
assert first.size == second.size == (1280, 720), 'Expected 1280x720 captures'
changed = 0
for x in range(475, 565):
    for y in range(315, 405):
        a, b = first.getpixel((x, y)), second.getpixel((x, y))
        warm = lambda p: p[0] > 60 and p[0] > p[1] * 1.4 and p[0] > p[2] * 1.2
        if (warm(a) or warm(b)) and sum(abs(a[i] - b[i]) for i in range(3)) > 60:
            changed += 1
passed = changed >= 100
print(json.dumps({'passed': passed, 'changed_explosion_pixels': changed}))
sys.exit(0 if passed else 1)
