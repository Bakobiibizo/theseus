# Theseus: first playable

Historical baseline guide. For the current arcade run and controls, use [ARCADE_PLAYTEST.md](ARCADE_PLAYTEST.md) and README. The editor asset locations below remain useful.

## Purpose and scope

Rebuild the recognizable SpaceFireJam combat/salvage loop in Unreal 5.8, while evaluating repeatable AI-assisted development workflows. The first deliverable is a playable Windows arena and an inspectable Unreal project. Human review is required for feel, audio balance and fidelity to the remembered game.

Included: original pixel ship art and selected audio; fixed camera; normalized keyboard movement; firing with cooldown; moving enemies and aimed projectiles; damage; part collection; four weapon attachments; weapon loss; three-hit hull; escalating spawns; HUD; restart; repeatable asset import; rules and runtime tests; packaged build.

Initial design decisions: one salvage/weapon type, hold-to-fire, circular hit areas, brief damage immunity, attachments absorb hits before hull, and one spare pair stored when all slots are full. These are deliberate first-slice choices, not claims of exact Unity parity. Multiple weapon types, rhythm synchronization, animated effects, menus, controller support and final balancing are outside this slice.

The Unity sources remain untouched in the neighboring SpaceFireJam checkout. Selected source files are copied unchanged into SourceAssets, with SHA-256 hashes and original names in its manifest. No external asset services are needed.

## Playtest

1. Restart the editor after the initial C++ conversion, then open theseus.uproject.
2. The startup map is Content/Theseus/Maps/Arena. Press Play and click the viewport to capture input.
3. WASD or arrows move. Hold Space or left mouse to fire. R restarts; M toggles audio. Escape stops PIE or exits the standalone game.
4. Destroy enemies and approach their dropped parts. Two parts assemble one attachment. A hit removes an attachment before damaging the hull. Lost attachments do not drop salvage or trigger an automatic rebuild; another enemy pickup is needed to trigger assembly, including when a spare pair is stored. After three unprotected hits, press R for another run.

Report whether the movement feels controllable, enemies and bullets are readable, collection makes sense, and sound levels are comfortable. Also report the first confusing or broken thing, with a screenshot if useful. Automated checks do not establish that the game is enjoyable.

## Where to look in Unreal

- Content/Theseus/Blueprints/BP_TheseusGameMode: open Class Defaults to tune Fire Interval, Spawn Interval, Enemy Speed and Drop Chance. Compile/save after changes.
- Content/Theseus/Art: source textures and the masked, unlit sprite material. Nearest-neighbor filtering preserves the original pixels.
- Content/Theseus/Audio: imported sound effects and loop.
- Content/Theseus/Maps/Arena: the arena map. Ships, camera and combat actors are created when Play starts; the edit-time level is intentionally empty.
- C++ Classes/theseus: Pawn handles movement; GameMode runs combat; Entity displays a sprite; HUD draws interface; Rules implements salvage capacity.

Keep the editor closed for full native rebuilds and the Build/Test/Package actions. Keep compile-time Live Coding settings at the engine defaults: disabling them for a Development game target caused an ABI mismatch with the installed engine's precompiled objects. Reopen the editor after changes to native class declarations. Do not save stale editor settings over externally changed config files.

## Automation experiments

| Workflow | Input | Output | Check |
| --- | --- | --- | --- |
| Asset preparation | selected original files | portable SourceAssets and manifest | hashes match originals |
| Editor import | source manifest | textures, sounds, material, Blueprint, map | commandlet success and imported assets load at runtime |
| Gameplay implementation | behavior checklist | C++ classes with editable defaults | compiler, rules tests, actual runtime collisions |
| Windows delivery | project and map | standalone packaged executable | packaged runtime test and rendered screenshot |

The import script updates its named textures/audio and preserves existing material, Blueprint and map assets. It does not overwrite hand-edited level design or Blueprint defaults. SourceAssets must remain available to rerun imports; packaged builds use cooked assets.

## Evidence

Validation outputs are regenerated under Saved/Automation and Saved/Logs, excluded from Git. A compact verified result is recorded in Docs/VALIDATION.md. Rendering must be inspected separately: the initial gameplay smoke passed while the sprites were not visible, demonstrating why logic tests alone are insufficient.

## Next decision

After the first human playtest, choose the most useful next iteration: improve the feel, restore the original distinct weapon types, or automate creation of designer-controlled enemy variants. Avoid expanding all three directions at once.
