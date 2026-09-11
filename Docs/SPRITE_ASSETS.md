# Authored sprite inventory

Searched the local Theseus art archive's Particles, Sprites/Ships, HealthBar, Background and Animation directories. Exact source PNG copies and SHA-256 provenance are in SourceAssets/manifest.json. No original pixels were edited.

| Sheet | Frames / frame size | Use |
| --- | --- | --- |
| Boss Ship Animated-sheet.png | 36 / 170x170, 6x6 grid | Warden idle 0–11, charge 12–23, fire 24–26, recover 27–35 |
| Weapon Part2.png | 15 / 10x8 | Blaster salvage |
| LazerPart.png | 12 / 10x10 | Laser salvage |
| MissilePart.png | 12 / 10x10 | Missile salvage |
| Weapon Hit.png | 5 / 6x7 | Blaster impact |
| Lazer Hit.png | 8 / 20x20 | Laser impact |
| Missle Hit.png | 11 / 23x23 | Missile impact |
| Destroy Ship.png | 8 / 23x23 | Ship destruction |
| Shields Hit.png | 22 / 20x20 | Player damage cue |
| Shields Down.png | 19 / 20x20 | Final hull destruction cue |
| Shields Up.png | 18 / 20x20 | Sector/boss hull reinforcement cue |
| Weapon upgrade.png | 12 / 16x16 | Attachment assembly/upgrade cue |
| Red engine exhaust.png | 10 / 6x6 | Player exhaust |
| weapon fire-sheet.png | 6 / 4x7, stride 6 | Player blaster |
| Red Weaponfire.png | 6 / 4x7 | Enemy blaster |
| lazer.png | 11 / 16x180 | Player and blue-enemy lasers |
| lazer-red-down-sheet.png | 11 / 16x180 | Warden red laser |
| Missle.png | 9 / 20x20 | Player and enemy rockets |

The six static Machine Gun, Lazer and Missle/Missile L/R PNGs supply player attachment artwork. SourceAssets/Art/T_BossAnimation.json preserves the boss's Aseprite export metadata. The animation material now supports rows and columns directly, so this grid needs no re-export into a strip. Ordinary effect sheets remain horizontal strips with fixed-size cells.

Other assets found: Blue engine exhaust.png is an alternate exhaust; Weapon Part.png is an alternate blaster pickup; enemyWeaponhit.png is an alternate red hit; Missle-sheet.png is a 320x180 composition rather than the nine-frame rocket strip. The health-bar sheet and restart art are UI alternatives; current HUD remains native. Weapon combo sheet.png is a hull/mount composition sheet. Animation directories contain full 320x180 scene frames with opaque backgrounds; these are not transparent combat effects. GIFs and individual PNG frames duplicate many sheet exports, and original Aseprite files retain editable layers.

M_AnimatedSprite masks on source alpha. M_AnimatedEffect blends source alpha for the partially transparent shields. Both generated graphs are refreshed by the importer; the static sprite material, map and Blueprint are preserved. Runtime tests exercise grid selection, tagged boss states, typed salvage and equipped-player firing; colored-background render probes catch opaque frame corners that black space could conceal.
