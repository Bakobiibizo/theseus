# Theseus validation
## Mounted weapon orientation and shared hit flash - 2026-09-11

Rotated all four player mount visuals by 180 degrees. Centralized damage visibility so hull and equipped weapons share the same flash phase, including loadout refreshes during damage immunity. Unequipped mounts remain hidden. Projectile orientation and collision positions are unchanged.

Editor rules and all 100 audio-enabled editor/runtime checks passed. Packaging succeeded and all 100 packaged checks passed, including new mount rotation and hidden/visible flash assertions. Existing render checks remain passing. The equipped-player capture was inspected. Evidence: Saved/Logs/mount-editor-test.log, mount-package.log, mount-packaged-test.log and fresh editor/packaged Saved/Automation/smoke.json. Ready for human visual confirmation.
## Alpha audit, world depth and control map - 2026-09-11

Audited all 37 shipped PNGs and their declared animation frames: all RGBA, with transparent pixels in every foreground frame. The full-screen background remains intentionally opaque. No source pixels changed. Existing sprite material graphs route texture alpha to opacity masks; shields use translucent alpha and laser charge uses additive radial opacity.

Corrected exhaust from below the hull to Z=10, all weapon fire/charge to Z=12, with impacts at Z=20 and ship destruction at Z=22. Ships/mounts/salvage remain Z=5/7/3. Replaced HUD stars with world stars at Z=-20 above the backdrop at Z=-30, preventing stars from drawing over foreground content. Laser hits now use the regular 11-frame impact. Added complete title/pause key maps with contextual restart and quit instructions.

Editor rules passed and editor and packaged audio-enabled runs each passed 97 checks. New checks verify both exhaust layers, every weapon-fire category, background depth and regular laser impacts. Existing rendered alpha, animation and muzzle-glow checks passed. Editor and packaged title captures were visually inspected. Evidence: Saved/Automation/sprite-alpha.json, Saved/Logs/layers-editor-test.log, layers-package.log, layers-packaged-test.log and fresh editor/packaged smoke.json. See Docs/RENDER_LAYERS.md for the depth table and audit procedure.
## Original soundtrack sections - 2026-09-11

Restored two intro loops as a 64-second menu cycle, two main loops as a 43.636-second wave cycle, and the 72-second MainOfEverything loop for boss arrival. Original audio samples are joined without resampling or inserted silence. Section transitions crossfade over 0.6 seconds; victory and defeat retain their cues with a 0.25-second transition. Pause and mute affect both sides of a crossfade; replay restores the main arrangement.

Editor rules passed, and editor and packaged runs each passed 92 runtime checks with audio enabled. Tests verify loop flags/durations, menu/main/boss/victory/replay selection, actual audio component playback and pause/resume. Existing animation, alpha and muzzle-glow render checks passed. All 48 source asset hashes match. Package succeeded. Evidence: Saved/Logs/music-import.log, music-editor-test.log, music-package.log, music-packaged-test.log, and fresh editor/packaged Saved/Automation/smoke.json. Human listening remains for the authored loop joins and combat mix; automation does not assess musical quality. See Docs/MUSIC.md for preparation and test commands.
## One hull HP, salvage bombs and boss entrance - 2026-09-11

Boss health is now 16000 * 2/3 (approximately 10,667). The player starts with one hull HP and receives no hull healing at sector transitions; equipped weapon bays retain their damage absorption behavior. Eight pickups that cannot improve a full loadout earn one banked bomb. Useful upgrades retain priority. B consumes a bomb, destroys ordinary enemies with their normal explosions, score and salvage, clears hostile shots and charge cues, and removes 5% of maximum boss health. Pause prevents activation and replay clears the inventory.

The boss enters from Y=465 to Y=120 over approximately 2.9 seconds without firing. Existing enemies and shots remain during arrival. Attached exhaust and the entering boss survive offscreen culling. HUD and title show bomb controls and progress.

Validation: the editor rules test and all 82 editor runtime checks passed. Packaging succeeded and all 82 packaged runtime checks passed, including bomb banking, upgrade priority, damage, pause/reset behavior, retained enemies, entrance movement and victory. Existing animation, transparency and muzzle-glow render checks passed. Editor BossEntry, Bomb and Title captures were visually inspected. Human playtesting remains for balance and bomb feel.

Evidence: Saved/Logs/bomb-editor-test.log, bomb-package.log and bomb-packaged-test.log; fresh Saved/Automation/smoke.json and BossEntry.png/Bomb.png captures in both editor and packaged output.

## Both blaster sprites flipped — 2026-09-11

Applied the latest human correction: player and enemy blaster projectiles are each rotated 180 degrees from the previous playable build. This also covers boss blaster volleys. Updated the existing orientation assertions to match. Movement, collision, weapon sequences, exhaust and laser charge behavior are unchanged.

Editor rules and all 67 editor/runtime checks passed. The Windows package built successfully and passed the same 67 runtime checks, including existing animation, alpha and muzzle-glow render checks. Evidence: Saved/Logs/blaster-editor-test.log, blaster-package.log, blaster-packaged-test.log and the fresh editor/packaged Saved/Automation reports. Human confirmation of sprite facing remains the next playtest step.


## Player orientation and muzzle charge glow — 2026-09-11

Flipped the player blue exhaust and base blaster sprites according to the human playtest. Missile and laser orientations are unchanged. Replaced full-length laser warning bars and active lane borders with an additive radial muzzle glow: blue on hunters, red on the Warden. It grows from 14 to 24 units and brightens during the existing charge interval. The charge visual returns to the beam center when firing begins. Hunters hold their firing position through the volley; the boss retains its existing movement lock. Damage delay remains 0.95 seconds.

An initial rendered preview caught an invisible glow despite passing gameplay assertions. Corrected the material's single-input connections and added a mandatory screenshot regression. It requires bright pixels at both muzzle positions and rejects full-length warning bars below them. The corrected editor render found 232 bright boss pixels and 233 hunter pixels; packaged output found 232 and 234 respectively. Both renders were visually inspected.

Validation: one rules test and all 67 runtime checks passed in editor and packaged execution. The new checks cover compact muzzle placement, preserved warning safety and corrected player blaster/exhaust orientation. The existing animation comparison and alpha probes pass; player visibility measured 1,291 pixels and enemies 967/895. Package succeeded. Evidence: Saved/Logs/charge-build.log, charge-import.log, charge-editor-test.log, charge-package.log and charge-packaged-test.log; LaserCharge.png, Boss.png and standard captures in editor and packaged Saved/Automation directories. Human playtest remains for the cue's feel and sprite orientation.


## Weapon sequences, exhaust, layering and bay collision — 2026-09-11

The authored GIFs were inspected across their timelines and preserved under SourceAssets/Reference with hashes. Missile launch now plays the nine-frame Missle.png once, transitions to the sixteen-frame Missle-sheet.png, and uses Missle Hit.png on impact. The Aseprite source confirms the flight cells are 20x180 at 100 ms/frame. Their baked rocket movement is compensated on a child visual, preserving the independent actor/hitbox position. Player projectile art faces upward; enemy rockets face along their downward course. Laser damage follows the visible growing beam and applies once per target.

Lazer-Hit.png contains an opaque RGB 41 grey background. Its visible pixels exactly match transparent Lazer Hit.png; the latter is retained for rendering without source edits. Missle Hit.png now supplies the base non-laser impact/weapon-loss explosion, while Destroy Ship.png is used for ship destruction. Salvage is at Z=3, normal ship/mount geometry around Z=5–7, impacts at Z=20 and ship destruction at Z=22. Blue exhaust follows the player; red exhaust follows enemy ships and is destroyed with them.

Weapon bays use 12-unit collision circles while equipped. Swept bullets and ship collisions select the first struck circle; laser rectangles also test the bays. A bay hit removes that bay, and an empty bay stops colliding. Central hull hits retain the existing attachment-first damage behavior and brief immunity window. Automatic shield cues are removed; shield assets are reserved for the later shielded-miniboss reward.

Validation: one rules test passed; 64 editor runtime checks and the same 64 packaged runtime checks passed. New checks cover delayed laser impact without repeat damage, launch-to-flight transition with stable actor position, exhaust color/location/cleanup, explosion-over-salvage depth, swept bay collisions, laser/bay overlap, destruction of the exact struck bay, inactive empty-bay collision and absence of automatic shield visuals. Rendered animation comparison found 4,376 changed explosion pixels; four colored-background alpha probes passed. Sprite counts: player 1,275, enemies 967 and 895. Player launch, flight and boss captures were inspected, including the packaged flight capture. All 45 runtime source hashes and both reference GIF hashes match.

Evidence: Saved/Logs/sequence-build.log, sequence-import.log, sequence-editor-test.log, sequence-package.log, sequence-packaged-test.log; Saved/Automation/smoke.json and Rules/index.json; PlayerWeapons.png, PlayerWeaponsFlight.png, Boss.png and effect captures in editor and packaged Saved/Automation folders. Sound, visual pacing and the increased exposed collision area still need human playtesting. The reference GIFs guide this correction; their scrolling planet compositions have not been implemented as gameplay backgrounds.


## Authored sheets, boss animation and player weapon presentation — 2026-09-11

Integrated 16 additional exact PNGs: the 36-frame boss grid, three salvage loops, blaster/laser impacts, three shield cues, weapon assembly, and six left/right attachment sprites. All 43 manifest source hashes match. The boss's Aseprite export JSON is retained alongside its sheet. No original artwork was changed. Docs/SPRITE_ASSETS.md records the inventory and unused alternatives.

The animation material supports both horizontal strips and grids. The boss's idle/charge/fire/recovery frame ranges follow its existing attack cadence. Shields use a separate translucent material to preserve partial alpha. Player rocket and laser attachments use matching authored artwork, and normal Fire() is tested with two of each equipped. Rockets are larger and face their flight direction; player beams are more visible for roughly one third of a second. Damage, cooldowns and progression are preserved.

Transparency investigation: the source PNGs already contained alpha, and existing material/texture settings retained it. A pre-change colored-background render confirmed explosion transparency. Active laser guides did retain a solid backplate, now replaced by thin edges; pre-fire warnings remain filled lanes. The exact reported square was not conclusively reproduced, so another human check remains necessary. A render regression now verifies four transparent explosion-frame corners against a colored backing, which black space alone could not test.

Validation passed: one rules test; 53 editor runtime checks; the same 53 packaged runtime checks. Both rendered animation comparisons found 4,376 changed explosion pixels. Both transparency checks passed all four probes. Sprite visibility counts were 1,309 player, 967 left enemy, 895 right enemy. Fresh packaged boss, effects and equipped-player captures were visually inspected. The boss shows its red reactor and muzzle animation, active beams have narrow lane edges, and player rockets and lasers are visible together. Sound and subjective playability require the human playtest.

Evidence: Saved/Logs/sprite-build.log, sprite-import.log, sprite-editor-test.log, sprite-package.log, sprite-packaged-test.log; Saved/Automation/smoke.json and Rules/index.json; EffectsA.png, EffectsB.png, Boss.png and PlayerWeapons.png in both editor and packaged Saved/Automation folders. Package completed successfully; all prior no-free-repair, collisions, typed salvage, progression, boss, save/load and replay checks remain passing.


## Pacing, upgrades and animated weapon families â€” 2026-09-11

Human feedback: the four sectors were too long, the late run was already difficult, the boss was not cleared, and taking damage to free weapon slots was frustrating. Enemy attacks also needed to match the weapons they drop. This iteration halves sectors to 32.5 seconds, replaces lower-tier full-slot weapons with matching higher-tier pairs (laser > missile > blaster), restores frame playback and attaches correctly oriented exhaust to the ship. Enemy blue ships fire warned lasers; red ships fire briefly guided missiles; grey ships retain aimed/fan/alternating blaster patterns. Native one/two/four-mount support is available, with regular waves still capped at one by default.

The supplied red-down laser atlas drives the boss beam. Its warning delay and 38-unit lane width remain; damage stays within 0.95â€“1.35 seconds. Frame 8 stays visible during damage, followed by harmless fading frames. The beam begins below the gun and points downward. The boss holds its firing position and resumes movement smoothly. Its health and attack cadence remain unchanged. These weapon-family changes require another human fairness review; automated tests do not certify identical subjective difficulty.

Verified final build: one rules test passed, with priority/no-downgrade/part-consumption regressions; all 43 runtime checks passed in both editor and packaged Windows execution. Runtime assertions cover 130-second boss arrival, atlas loading, looping and one-shot frames, correct enemy weapon families, opt-in four mounts, and the fully visible boss beam during its active window. The existing loss/no-free-repair, collision, save/load and replay checks remain.

Fresh gameplay, title, boss, victory and two effect-frame captures were produced. Editor and packaged effect comparison each found 3,706 changed warm explosion pixels, excluding scrolling stars. Gameplay sprite visibility measured 1,017 player, 967 left-enemy and 895 right-enemy pixels. Packaged boss and effect captures were inspected. All 27 source asset hashes match. The original atlases are unchanged; UVs select their frames, including the blaster atlas's two-pixel gaps.

Evidence: `Saved/Logs/pace-build.log`, `pace-import.log`, `pace-editor-test.log`, `pace-package.log`, `pace-packaged-test.log`; `Saved/Automation/smoke.json`, `EffectsA.png`, `EffectsB.png`, `Boss.png`; equivalent packaged captures under `Builds/Windows/theseus/Saved/Automation`. Shader animation and the corrected exhaust direction were checked in rendered output. Shield/pickup effects and distinct heavier enemy hull artwork remain later presentation work. See `Docs/ARCADE_PLAYTEST.md` for the current behavior and playtest criteria.

## Playtest and weapon-loss fix â€” 2026-09-11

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

Replaced the enlarged enemy placeholder with project-authored `T_Boss.png` (170Ã—170 RGBA). Display size remains 170 units, collision radius 65; the material uses white tint and nearest-neighbor sampling. Vectorizer's current local pixel CLI imported the unchanged PNG into `SourceAssets/Pixel/T_Boss.json` and verified canonical RGBA equality: nine colours, 15,407 visible pixels, 2,029 blocks, zero mismatched pixels. See `Docs/PIXEL_ART.md` for the editing workflow.

Editor and packaged runtime each passed all 33 checks after the replacement, including loading the dedicated boss texture. Fresh boss captures were inspected in both runtime paths. All 20 source-manifest hashes match their files. Logs: `boss-art-build.log`, `boss-art-import.log`, `boss-art-editor-test.log`, `boss-art-package.log`, `boss-art-packaged-test.log` under Saved/Logs. Packaging recovered automatically from a transient local Zen connection failure and exited successfully. Human arcade balance review remains pending.

### Initial arcade candidate

Final candidate verified: native editor/game builds and Windows packaging succeeded; the rules test passed (1 succeeded, 0 failed); editor and packaged runtime each passed all 33 checks. Fresh gameplay/title/boss/victory captures from both paths were inspected. Both gameplay captures passed visibility checks with 942 player, 967 left-enemy and 895 right-enemy pixels. Final command logs are `Saved/Logs/arcade-editor-test.log`, `arcade-package.log` and `arcade-packaged-test.log`. A final-score guard prevents remaining splash hits from changing the result after victory has saved it.

Implemented three typed weapons and enemy roles, four 65-second sectors, a two-phase Warden boss, warning lanes, title/pause/result/replay controls, local best score and audio persistence, and recovered background/explosion/exhaust art. Original ending/defeat audio now replaces the combat loop at the result screen. The Warden uses an enlarged existing enemy sprite pending dedicated artwork.

The expanded smoke contains 33 checks. Added coverage includes typed asset loading, piercing aligned targets without hitting a neighboring lane, hunter salvage, off-axis missile homing and splash, typed pickup overlap, sector restoration, pause gating, boss arrival and second-phase warnings, boss victory, isolated save/load, replay cleanup, harmless warning time and active beam damage. The original no-free-repair regression remains covered. The rules test also verifies that unlike part families cannot combine and slots retain weapon identity.

Source preparation verifies 19 unchanged files against SHA-256 hashes. Three assets come from the local Theseus art archive; other art and audio come from the Unity checkout. Portable copies are checked in, so neither original source location is required to play. Editable source-art files are preserved in their original archive.

Additional captures: `Saved/Automation/Title.png`, `Boss.png`, and `Victory.png`, with corresponding packaged captures under `Builds/Windows/theseus/Saved/Automation`. The wrapper requires fresh captures and 33 passing checks. Captures exposed and corrected boss/HUD overlap and warning geometry hiding the player. The music component is retained across stop/replay to prevent automatic destruction when changing ending cues.

Progression tests accelerate the run controller and directly set boss health for the phase assertion. They verify transitions, not real-time survival or balance. The intended 5â€“8 minute duration, fair escape routes, full normal run and audible mix remain human playtest items in `Docs/ARCADE_PLAYTEST.md`. Automated save tests use and remove their own `TheseusAutomation` slot; they never overwrite `TheseusProgress`.
