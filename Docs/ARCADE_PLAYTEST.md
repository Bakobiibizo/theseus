# Arcade run playtest

Launch the packaged `Builds/Windows/theseus.exe`, or press Play in the editor and Enter on the title screen. Use P for pause inside the editor because Escape stops editor play. See README for the complete controls.

## The run

Four 65-second sectors lead to the Warden. Each new sector restores one hull point, up to three; entering the boss fight also restores one. Damage removes the outermost weapon first. When no attachment remains, three hull hits end the run. The grace period prevents a collision pileup from removing several pieces at once.

Two matching salvage parts build one attachment in the first free slot. Four attachments fit. Full slots allow a reserve of two parts per family. Damage never produces salvage or spends that reserve; a later matching pickup triggers assembly.

| Family | Weapon | Enemy | Identification |
| --- | --- | --- | --- |
| Blaster | Rapid shots | Scout drifts and aims shots | Mint HUD indicator |
| Laser | Pierces aligned targets | Hunter tracks horizontally and fires faster | Purple HUD indicator |
| Missile | Homes toward nearby enemies, 85-unit splash | Armoured bomber fires three-shot spreads | Amber HUD indicator |

The Warden alternates aimed spreads with warning lanes. Move out of the dark red lane before it lights up after 0.95 seconds. Below half health it attacks faster and marks two lanes. Destroying it awards 5,000 bonus points plus 500 per remaining hull point. Local best score and mute preference persist between sessions.

## Feedback needed

1. Play a normal run without changing defaults. Report sector reached, approximate time, loadout and cause of death or victory.
2. Check whether the weapon families, pickups, warning lanes and loss of a weapon are clear while moving.
3. Check whether the boss takes too long or dies too quickly, and whether its attacks leave fair escape routes.
4. Try P/resume, mute, death/replay, and close/relaunch to confirm best score and audio preference.
5. Listen to blaster, laser, missile and ending audio. Automated tests verify asset loading but run without audible sound.

The 5–8 minute duration is a design target. Sectors take 4:20; boss duration depends on aim and remaining weapons. Human balance testing is still required.

## Recovered art

The additional local Theseus art archive contains ship combinations, editable Aseprite/Clip Studio files, particles, shield animations, health bars and planet backgrounds. This build incorporates the unchanged planet backdrop, one explosion frame and one exhaust frame. SourceAssets records portable copies and hashes; the external archive is not required to play or reimport.

The Warden uses the dedicated `SourceAssets/Art/T_Boss.png`, a 170×170 RGBA sprite displayed on a 170×170-unit plane with its original colours. Its collision radius remains 65 units. `SourceAssets/Pixel/T_Boss.json` is an exact editable cell/block representation produced by Vectorizer. Full particle animation remains a presentation improvement, not a restored original feature.

## Automation boundary

Rules tests cover matching part families and capacity. Runtime smoke exercises real projectile/pickup collisions, missile homing and splash, piercing lasers, the weapon-loss regression, sector transitions, boss phases and beam damage, save/load, endings and replay. It accelerates progression by calling the run controller; it does not establish that a human can complete the run at default difficulty. Save tests use a separate slot and do not overwrite the player's best score. Captures include gameplay, title, boss and victory. A packaged test repeats the checks against cooked assets.
