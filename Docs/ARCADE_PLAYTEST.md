# Arcade run playtest

Launch the packaged `Builds/Windows/theseus.exe`, or press Play in the editor and Enter on the title screen. Use P for pause inside the editor because Escape stops editor play. See README for the complete controls.

## The run

Four 32.5-second sectors lead to the Warden at 2:10, half the original travel time. Spawn rates, ordinary enemy health/movement, boss health and boss attack cadence retain the prior settings. The player has one hull HP; sectors and boss arrival do not add hull health. Hits on an equipped weapon bay destroy that particular attachment. Bullets use swept collision, and ships and laser lanes also hit the bays. Hits on the central hull remove the outermost remaining weapon first. When no attachment remains, one hull hit ends the run. The grace period prevents a collision pileup from removing several pieces at once.

Two matching salvage parts build one attachment in the first free slot. Four attachments fit. When full, a matching pair replaces the weakest lower-tier weapon: laser > missile > blaster. A missile cannot replace a laser, and blasters never downgrade another weapon. A single part cannot upgrade a slot. If a pickup cannot improve a full loadout, it becomes bomb salvage instead. Every eight such pickups award one bomb; different families contribute to the same meter. Useful upgrades still consume their matching pairs normally, and previously stored reserves remain available after losing an attachment. Damage never produces salvage or spends that reserve; a later matching pickup triggers assembly.

| Family | Weapon | Enemy | Identification |
| --- | --- | --- | --- |
| Blaster | Rapid shots | Grey scout; aimed, fan or alternating shots | Mint HUD indicator |
| Laser | Pierces aligned targets | Blue hunter; locks a warning lane, then fires an animated beam | Blue HUD indicator |
| Missile | Homes toward nearby enemies, 85-unit splash | Red bomber; animated missiles track briefly then commit to a course | Red HUD indicator |

Enemy lasers show a bright glow at the gun tip before firing. Blue hunters hold position through the charge and beam. Damage begins after 0.95 seconds, allowing time to move clear. Enemy missiles travel at 160 units/second and track for only the first 0.7 seconds. These new attack families need human fairness testing; replacing blasters with lasers/missiles changes their feel even with conservative timings.

Native enemy spawning supports one, two or four mounts, with pattern selected separately. `MaxEnemyMounts` in the game mode defaults to 1. Setting it to 2 enables twin mounts from sector three; 4 enables four mounts in sector four. More mounts multiply the time between volleys. These heavier loadouts are opt-in pending balance review; distinct hull artwork for them remains future work.

The Warden has 10,666.67 HP (two thirds of its previous 16,000). It flies down from above the screen for about 2.9 seconds, then begins its combat cycle. Existing enemies and shots stay in play during arrival. The Warden alternates aimed spreads with charged lasers. A bright red muzzle glow builds before firing; move out from under the charged gun before damage begins after 0.95 seconds. The red beam grows downward from its gun; the boss holds position while firing, then resumes movement smoothly. Full beam art is held during the original 0.95–1.35 second damage window, followed by a harmless fade. Below half health it attacks faster and uses both side guns. Destroying it awards 5,000 bonus points plus 500 per remaining hull point. Local best score and mute preference persist between sessions.

## Feedback needed

1. Play a normal run without changing defaults. Report sector reached, approximate time, loadout and cause of death or victory.
2. Check whether the weapon families, pickups, warning lanes and loss of a weapon are clear while moving.
3. Check whether the boss takes too long or dies too quickly, and whether its attacks leave fair escape routes.
4. Try P/resume, mute, death/replay, and close/relaunch to confirm best score and audio preference.
5. Listen to blaster, laser, missile and ending audio. Automated tests verify asset loading but run without audible sound.

The first playtest found the sectors too long, so they now take 2:10. Boss duration depends on aim and remaining weapons. Human balance testing is still required, especially with fewer encounters before the boss.

## Recovered art

The local Theseus art archive contains ship combinations, editable Aseprite/Clip Studio files, particles, shield animations, health bars and planet backgrounds. This build uses the planet backdrop plus original horizontal animation sheets for exhaust, blaster shots, missiles, blue lasers, impacts and destruction. UV frame selection preserves the PNGs unchanged, including the two-pixel spacing in the six-frame blaster atlas. Exhaust loops behind the ship, and destruction finishes on result screens. SourceAssets records portable copies and hashes; the external archive is not required to play or reimport.

The Warden uses the dedicated `SourceAssets/Art/T_Boss.png`, a 170×170 RGBA sprite displayed on a 170×170-unit plane with its original colours. Its collision radius remains 65 units. `SourceAssets/Pixel/T_Boss.json` is an exact editable cell/block representation produced by Vectorizer. Its red laser uses the supplied `lazer-red-down-sheet.png`, preserved as `T_BossLaserAnimation.png`. Shield and pickup effect animations remain future presentation work.

## Automation boundary

Rules tests cover matching part families and capacity. Runtime smoke exercises real projectile/pickup collisions, missile homing and splash, piercing lasers, the weapon-loss regression, sector transitions, boss phases and beam damage, save/load, endings and replay. It accelerates progression by calling the run controller; it does not establish that a human can complete the run at default difficulty. Save tests use a separate slot and do not overwrite the player's best score. Captures include gameplay, title, boss and victory. A packaged test repeats the checks against cooked assets.

## Authored sprite integration

The Warden uses the 36-frame, 6-by-6 authored atlas. Idle loops; charge, firing and recovery frames follow the existing attack windows. Salvage spins using its matching weapon-family sheet. Missle Hit.png supplies the base explosion for non-laser impacts and weapon loss. Lasers use the matching transparent Lazer Hit.png sequence, and Destroy Ship.png is reserved for destroyed ships. Explosions render above weapon parts and mounts. The player has no shield visuals or shield resource; the existing brief damage grace period remains. Shields are planned as a later reward from a dedicated shielded miniboss.

Player attachments use the authored left/right mount artwork with white tint. Laser HUD indicators are blue and missile indicators red. Equipped rockets and lasers fire normally with Space/click after collecting two matching parts; the starting weapon is still the base blaster. Rockets face along their course and play Missle.png once, transition to the 16-frame Missle-sheet.png flight sequence, then explode on impact. The flight canvas contains baked motion; the visual is offset to keep the visible rocket aligned with its moving collision position. Player laser art lasts about a third of a second; its damage and firing cooldown are unchanged, but damage now follows the growing beam and hits each aligned target once.

Enemy laser warnings are compact additive glows at the gun tips. Brightness and size increase during the charge; there are no full-lane warning bars or borders. A controlled colored-background render confirms transparent explosion corners; the source images already have alpha. If a square is still visible in play, identify the specific effect and when it appears so it can be reproduced.

Blue engine exhaust.png is attached behind the player with the orientation corrected by playtest; Red engine exhaust.png is attached behind enemies and cleaned up with them. The supplied Animation.gif and Animation2.gif are preserved as visual references under SourceAssets/Reference.

See SPRITE_ASSETS.md for the searched art and remaining alternatives. During the next playtest, check the boss charge animation, weapon identification and any remaining square backgrounds.

## Salvage bombs

Press B during play to spend one banked bomb. It destroys ordinary enemies with their destruction effects and drops, clears hostile projectiles and laser attacks, and deals 5% of maximum health to the Warden (about 533.33 damage). Existing salvage and player projectiles remain. Bombs can be banked, cannot be spent while paused or on results, and reset on replay. The HUD shows bomb count and progress toward the next eight-part charge. Review whether excess salvage now feels useful and whether one hull HP plus destructible attachments gives a fair run.
