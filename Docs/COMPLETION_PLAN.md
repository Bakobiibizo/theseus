# Theseus completion plan

## Approved direction

Latest playtest update: halve the four sectors to 32.5 seconds each, retain the current difficulty ceiling, upgrade full slots by laser > missile > blaster, animate the original effects, and make enemy attacks match salvaged weapon families. One/two/four mount support prepares future enemy variants; normal waves keep one mount pending balance review. This supersedes the original duration target below.

A compact 5–8 minute arcade run ending in a boss battle. Preserve the original pixel art, sound and ship-rebuilding identity. A complete playable game is the objective; store publication and monetization are separate decisions.

## Finish line

- Title, controls, pause/resume, defeat, victory, replay and exit flows.
- Three recognizable weapons: rapid blaster, piercing laser, homing missile. Four attachment slots; two matching parts build a weapon. Damage cannot generate free repair.
- Three enemy roles with distinct silhouettes/colours and attack patterns. Drops are identifiable by shape, colour and HUD labels.
- Four escalating combat sectors lasting roughly one minute each, then a boss. Boss attacks are telegraphed, change as health falls, and end in a clear victory.
- Score and locally saved best score. Audio preference survives restart.
- Original music used with appropriate beginning, combat and ending transitions where practical; readable impacts, exhaust, collection and weapon-loss feedback.
- A packaged Windows build that passes rules, runtime, save/load and visual checks, followed by human balance/readability testing. Human review determines whether the run is enjoyable; automation verifies behavior.

## Sequence

1. Arsenal and encounters: typed salvage, three weapons, three enemies, combat regressions.
2. Complete run: sector progression, boss, menus, pause, victory/defeat, persistent best score.
3. Presentation and delivery: effects, audio, UI polish, packaged verification, playtest guide and findings.

Each stage keeps a playable game. Native builds use engine-default compile settings and require the editor closed. Do not disable Live Coding at compile time to bypass an active-session lock.

## Scope controls

Single-player Windows, keyboard and mouse. No multiplayer, online services, economy, procedural campaign, new 3D art pipeline or store integration. All gameplay art and audio originate from the existing project unless separately agreed. Missile behavior and the boss are new implementations, not claims of completed Unity code.

## Automation evidence

Track repeatable asset import, code implementation, behavioral tests, screenshots and packaging. Record failures as well as successes. Do not claim a time saving without a measured manual comparison. Preserve the human-confirmed baseline and weapon-loss regression.


## Later earned-shield encounter

The player currently has no shield visuals. After the combat/weapon-bay playtest, design a dedicated shielded miniboss and an earned shield pickup. Existing shield sheets remain available for that encounter. This work is scheduled later and is not included in the current correction build.
