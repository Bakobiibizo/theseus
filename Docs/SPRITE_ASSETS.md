# Authored sprite inventory

Searched the local Theseus art archive's Particles, Sprites/Ships, HealthBar, Background and Animation directories. Exact source PNG copies and SHA-256 provenance are in SourceAssets/manifest.json. No original pixels were edited.

| Sheet | Frames / frame size | Use |
| --- | --- | --- |
| Boss Ship Animated-sheet.png | 36 / 170x170, 6x6 grid | Warden idle 0–11, charge 12–23, fire 24–26, recover 27–35 |
| Weapon Part2.png | 15 / 10x8 | Blaster salvage |
| LazerPart.png | 12 / 10x10 | Laser salvage |
| MissilePart.png | 12 / 10x10 | Missile salvage |
| Weapon Hit.png | 5 / 6x7 | Retained alternate; base explosion now used for blaster hits |
| Lazer Hit.png | 8 / 20x20 | Laser impact |
| Missle Hit.png | 11 / 23x23 | Base explosion, non-laser hits and weapon loss |
| Destroy Ship.png | 8 / 23x23 | Ship destruction |
| Shields Hit.png | 22 / 20x20 | Reserved for future earned shields |
| Shields Down.png | 19 / 20x20 | Reserved for future earned shields |
| Shields Up.png | 18 / 20x20 | Reserved for future earned shields |
| Weapon upgrade.png | 12 / 16x16 | Attachment assembly/upgrade cue |
| Red engine exhaust.png | 10 / 6x6 | Enemy exhaust |
| Blue engine exhaust.png | 10 / 6x6 | Player exhaust |
| weapon fire-sheet.png | 6 / 4x7, stride 6 | Player blaster |
| Red Weaponfire.png | 6 / 4x7 | Enemy blaster |
| lazer.png | 11 / 16x180 | Player and blue-enemy lasers |
| lazer-red-down-sheet.png | 11 / 16x180 | Warden red laser |
| Missle.png | 9 / 20x20 | Rocket launch, played once |
| Missle-sheet.png | 16 / 20x180 | Rocket flight, then holds the last frame until impact/expiry |

The six static Machine Gun, Lazer and Missle/Missile L/R PNGs supply player attachment artwork. SourceAssets/Art/T_BossAnimation.json preserves the boss's Aseprite export metadata. The animation material now supports rows and columns directly, so this grid needs no re-export into a strip. Ordinary effect sheets remain horizontal strips with fixed-size cells.

Other assets found: Weapon Part.png is an alternate blaster pickup; enemyWeaponhit.png is an alternate red hit. The health-bar sheet and restart art are UI alternatives; current HUD remains native. Weapon combo sheet.png is a hull/mount composition sheet. Animation directories contain full 320x180 scene frames with opaque backgrounds; these are not transparent combat effects. GIFs and individual PNG frames duplicate many sheet exports, and original Aseprite files retain editable layers.

M_AnimatedSprite masks on source alpha. M_AnimatedEffect supports partial alpha for future shields, but no shield effect is spawned by current player gameplay. Both generated graphs are refreshed by the importer; the static sprite material, map and Blueprint are preserved. Runtime tests exercise grid selection, tagged boss states, typed salvage and equipped-player firing; colored-background render probes catch opaque frame corners that black space could conceal.

## Reference clarification

Animation.gif (80 frames, 9.6 seconds) and Animation2.gif (16 frames, 1.92 seconds) are retained under SourceAssets/Reference with hashes. They demonstrate blue player exhaust, upward weapon travel, growing lasers and overlapping explosion/salvage presentation. The shield shown in the first reference is intentionally not equipped in the current game, per the later shield-miniboss plan.

Missle.ase confirms that Missle-sheet.png is a horizontal strip of sixteen 20x180 frames at 100 ms/frame, not a composition image. Its embedded rocket motion must be compensated when the game moves the projectile actor. Missle.aseprite separately contains the nine 20x20 launch frames. Runtime launch is 0.3 seconds followed by the authored 10-fps flight sequence; gameplay trajectory and hitbox remain on the rocket.

Lazer-Hit.png has an opaque grey background (RGB 41,41,41). Its visible pixels exactly match Lazer Hit.png, whose alpha is transparent outside the artwork. The transparent export is used directly; neither source file was modified.


Laser charge warnings now use M_LaserCharge, an additive radial glow at the muzzle that grows and brightens over the existing warning interval. The blue hunter and red boss share this cue; full-lane warning geometry and active beam borders are removed. The player blue exhaust and base blaster orientations follow the latest human playtest correction (exhaust yaw 180, player and enemy blaster yaw 180); missile and laser orientation is unchanged.
