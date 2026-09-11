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

Keyboard/mouse feel in an interactive session, sound balance, readability during normal combat, difficulty and comparison with the original game. Audio assets load in the automated checks, but those runs use `-nosound`; audible playback is a playtest item. This is a single-weapon prototype, not full feature parity or release certification. No manual time baseline has been recorded, so there is no measured time-saving claim yet.
