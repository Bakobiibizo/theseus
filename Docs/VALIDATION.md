# First playable validation

## Playtest and weapon-loss fix — 2026-09-11

Human playtest confirmed audible music, full movement, firing, part collection, multiple weapons firing, projectile collision, ship-to-ship collision and complete ship destruction. The reported defect was immediate weapon repair from a part spawned by damage.

Damage no longer creates salvage or triggers assembly from a stored pair. A subsequent enemy pickup is required to trigger rebuilding. The regression uses two installed weapons and one spare part, checks that no salvage is created, waits beyond the pickup/immunity window, and separately checks a full stored pair.

Before the fix, the regression produced three failed assertions covering dropped salvage, delayed self-repair and reserve auto-repair. The failing Unreal run still returned process code 0; the test tooling also checks the JSON outcome and assertion count, so this cannot be mistaken for a passing test. After the fix, editor and packaged runtime checks cover 17 assertions. See `Saved/Logs/damage-before.log`, `damage-validation.log` and `damage-package-validation.log` for this iteration.

## Initial baseline

Validated on 2026-09-10 with Unreal Engine 5.8.2, Windows, Development configuration.

## Verified

- Native editor and game targets compile successfully using the installed engine's default Live Coding support.
- `Theseus.Rules.SalvageAndAttachmentLoss`: 1 automated rules test passed, including slot capacity, reserve limits, consumption, attachment loss and reserve rebuild.
- Editor runtime smoke: 13 checks passed.
- Packaged Windows runtime smoke: the same 13 checks passed, process exit 0.
- Fresh 1280x720 captures from both runtime paths passed the sprite-visibility check and were visually inspected. Player and both enemies are visible in the correct arena positions.
- All eight selected source-file hashes match the import manifest.
- Repeating the editor import refreshed its eight managed texture/audio assets and preserved the map, material and Blueprint byte-for-byte (`Saved/Automation/import-repeat.json`). Runtime checks and packaging were refreshed after that import.

The runtime checks exercise asset loading, possession, normalized movement, camera-aligned movement direction, arena bounds, projectile/enemy collision, drop collection, assembly, extra projectiles from attachments, attachment protection, the damage grace period, death, and restart state cleanup.

## Evidence locations

- `Saved/Automation/Rules/index.json`
- `Saved/Automation/smoke.json`
- `Saved/Automation/Theseus.png`
- `Saved/Logs/validation-run.log`
- `Saved/Logs/package.log`
- `Saved/Logs/package-validation.log`
- `Saved/Logs/smoke-packaged.log`
- `Builds/Windows/theseus/Saved/Automation/smoke.json`
- `Builds/Windows/theseus/Saved/Automation/Theseus.png`

These outputs are local generated evidence, not files required by the game. Use `Tools/Theseus.ps1` to regenerate them. The validation scripts check process status, check count, fresh output timestamps and sprite visibility rather than accepting an old success file.

## Failures found and corrected

1. Gameplay checks initially passed with an invisible world. The manual exposure settings obscured the sprites, and the camera orientation put the player on the wrong side. Explicit camera settings corrected both. Capture validation now covers sprite visibility.
2. The first packaged executable crashed during native class registration. An attempted Live Coding lock workaround used `-NoLiveCoding` at build time. In a non-editor Development target this changes `WITH_RELOAD` and the layout of registration metadata, while the installed precompiled engine retains its original layout. Removing the override and rebuilding with the editor closed corrected the crash. Both packaged and editor runtime tests subsequently passed.

These are useful automation findings: compiler success, runtime logic success, visual correctness and packaged execution are separate checks.

## Still requires human judgment

Keyboard/mouse feel in an interactive session, sound balance, readability during normal combat, difficulty and comparison with the original game. Audio assets load in the automated checks, but those runs use `-nosound`; audible playback is a playtest item. The original results above describe the single-weapon baseline; see the arcade candidate below for the expanded build. No manual time baseline has been recorded, so there is no measured time-saving claim yet.

## Arcade candidate, 2026-09-11

### Dedicated boss art follow-up

Replaced the enlarged enemy placeholder with project-authored `T_Boss.png` (170×170 RGBA). Display size remains 170 units, collision radius 65; the material uses white tint and nearest-neighbor sampling. Vectorizer's current local pixel CLI imported the unchanged PNG into `SourceAssets/Pixel/T_Boss.json` and verified canonical RGBA equality: nine colours, 15,407 visible pixels, 2,029 blocks, zero mismatched pixels. See `Docs/PIXEL_ART.md` for the editing workflow.

Editor and packaged runtime each passed all 33 checks after the replacement, including loading the dedicated boss texture. Fresh boss captures were inspected in both runtime paths. All 20 source-manifest hashes match their files. Logs: `boss-art-build.log`, `boss-art-import.log`, `boss-art-editor-test.log`, `boss-art-package.log`, `boss-art-packaged-test.log` under Saved/Logs. Packaging recovered automatically from a transient local Zen connection failure and exited successfully. Human arcade balance review remains pending.

### Initial arcade candidate

Final candidate verified: native editor/game builds and Windows packaging succeeded; the rules test passed (1 succeeded, 0 failed); editor and packaged runtime each passed all 33 checks. Fresh gameplay/title/boss/victory captures from both paths were inspected. Both gameplay captures passed visibility checks with 942 player, 967 left-enemy and 895 right-enemy pixels. Final command logs are `Saved/Logs/arcade-editor-test.log`, `arcade-package.log` and `arcade-packaged-test.log`. A final-score guard prevents remaining splash hits from changing the result after victory has saved it.

Implemented three typed weapons and enemy roles, four 65-second sectors, a two-phase Warden boss, warning lanes, title/pause/result/replay controls, local best score and audio persistence, and recovered background/explosion/exhaust art. Original ending/defeat audio now replaces the combat loop at the result screen. The Warden uses an enlarged existing enemy sprite pending dedicated artwork.

The expanded smoke contains 33 checks. Added coverage includes typed asset loading, piercing aligned targets without hitting a neighboring lane, hunter salvage, off-axis missile homing and splash, typed pickup overlap, sector restoration, pause gating, boss arrival and second-phase warnings, boss victory, isolated save/load, replay cleanup, harmless warning time and active beam damage. The original no-free-repair regression remains covered. The rules test also verifies that unlike part families cannot combine and slots retain weapon identity.

Source preparation verifies 19 unchanged files against SHA-256 hashes. Three assets come from the local Theseus art archive; other art and audio come from the Unity checkout. Portable copies are checked in, so neither original source location is required to play. Editable source-art files are preserved in their original archive.

Additional captures: `Saved/Automation/Title.png`, `Boss.png`, and `Victory.png`, with corresponding packaged captures under `Builds/Windows/theseus/Saved/Automation`. The wrapper requires fresh captures and 33 passing checks. Captures exposed and corrected boss/HUD overlap and warning geometry hiding the player. The music component is retained across stop/replay to prevent automatic destruction when changing ending cues.

Progression tests accelerate the run controller and directly set boss health for the phase assertion. They verify transitions, not real-time survival or balance. The intended 5–8 minute duration, fair escape routes, full normal run and audible mix remain human playtest items in `Docs/ARCADE_PLAYTEST.md`. Automated save tests use and remove their own `TheseusAutomation` slot; they never overwrite `TheseusProgress`.
