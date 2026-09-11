# Direct pixel-art workflow

Vectorizer's `pixel` CLI creates transparent canvases and applies explicit pixel/block operations. It also imports existing PNGs into editable documents and verifies canonical RGBA equality. No image-generation service is involved.

The supplied boss sprite is `SourceAssets/Art/T_Boss.png`: 170Ã—170 cells, nine visible RGBA colours, 15,407 visible pixels. Its exact imported representation is `SourceAssets/Pixel/T_Boss.json` with 2,029 nonoverlapping blocks. Verification reported zero differing pixels. The supplied PNG remains unchanged.

From this project, with Vectorizer's `src` folder on PYTHONPATH and Python/Pillow available:

```powershell
python -m vectorizer.cli pixel schema
python -m vectorizer.cli pixel inspect SourceAssets/Pixel/T_Boss.json
python -m vectorizer.cli pixel verify SourceAssets/Pixel/T_Boss.json --against SourceAssets/Art/T_Boss.png
python -m vectorizer.cli pixel apply SourceAssets/Pixel/T_Boss.json --ops edits.json --output revised-boss.json
python -m vectorizer.cli pixel export revised-boss.json --output-dir revised-boss
```

Use `pixel new --width W --height H --output sprite.json` to author a new canvas. Consult `pixel schema` for supported operation batches. Outputs must use new paths unless intentional replacement is requested. Inspect the exported PNG before promoting it into SourceAssets/Art; regenerate the source manifest, import into Unreal and inspect a rendered scene after promotion.

When a PNG changes independently, regenerate its editable document with `pixel import` and verify it. The `pixel pixelize` command is explicitly lossy and is unnecessary for existing pixel sprites. Fully transparent hidden RGB normalizes to zero in canonical documents; original PNG bytes and metadata remain in SourceAssets/Art.

Boss integration uses nearest-neighbor filtering, no mipmaps, original RGBA colours, a 170-unit display size and the existing 65-unit collision radius. Runtime orientation comes from the enemy actor, without rewriting or rotating the source PNG.


The current boss is animated from the separate Aseprite export `SourceAssets/Art/T_BossAnimation.png` (1020×1020, 6×6 cells of 170×170). Its export JSON retains Idle, Charge, Fire and Recover tags. The Vectorizer document above describes the original static boss, not all animation frames. Runtime grid UVs select these authored cells without raster conversion. For new animations, keep editable layers in the art source and export a transparent fixed-cell sheet; horizontal strips are simplest, and grids are supported with explicit column/frame counts.
