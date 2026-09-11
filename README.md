# Theseus

A small Unreal Engine 5.8 arcade shooter rebuilt from SpaceFireJam to explore game-development automation. Recover parts, assemble weapons, and keep the hull alive.

Open `theseus.uproject`, press Play, click the viewport, then press Enter to launch. Four 32.5-second sectors lead to the Warden boss at 2:10. Two matching parts assemble a weapon; full slots upgrade in the order laser > missile > blaster. Damage tears attachments away before hitting the one-HP hull. Eight parts that cannot improve a full loadout earn a bomb; press B to clear enemies and hostile fire and deal 5% of maximum boss health. The boss flies in from above without removing existing enemies.

- **WASD / arrows:** move
- **Space / left mouse, held:** fire
- **Enter:** launch / replay
- **B:** use a salvage bomb (eight excess parts)
- **P:** pause / resume (also Escape in standalone)
- **R:** restart from pause or the result screen
- **M:** toggle sound
- **Q:** quit standalone from title, pause or results
- **Escape in the editor:** stop Play in Editor

See [the arcade playtest guide](Docs/ARCADE_PLAYTEST.md), [the editor guide](Docs/FIRST_PLAYABLE.md), and [validation evidence](Docs/VALIDATION.md).

## Repeatable workflows

From the project folder in PowerShell:

```powershell
.\Tools\Theseus.ps1 -Action Build
.\Tools\Theseus.ps1 -Action Import
.\Tools\Theseus.ps1 -Action Test
.\Tools\Theseus.ps1 -Action Package
.\Tools\Theseus.ps1 -Action PackagedTest
.\Tools\Theseus.ps1 -Action Play
```

Pass `-EngineRoot` if Unreal is installed somewhere else. The Test action needs Python and Pillow for screenshot analysis; Unreal supplies its own Python runtime for asset import. Import updates known textures/audio and the two generated animation-material graphs. It preserves static materials, maps and Blueprint defaults.

The Package action builds both native targets before cooking and outputs `Builds/Windows/theseus.exe`. Close the editor before Build, Test or Package so its active Live Coding session does not lock the native build. Keep the engine's compile-time Live Coding defaults; overriding them can break compatibility with its precompiled runtime. Reopen the editor after native changes.

`SourceAssets/manifest.json` records the unchanged original source files and hashes. Existing imported `.uasset` files are included so ordinary play does not need the neighboring Unity repository or the import tools.

The current build has three weapons, enemies that fire the weapon family they drop, four sectors, a two-phase boss, animated effects, victory/defeat/replay, and locally saved best score and audio preference. The Warden uses a dedicated 170×170 pixel sprite, with an exact editable Vectorizer document in SourceAssets/Pixel. The latest pacing and enemy weapons need human balance and sound review. This is a complete arcade-loop candidate, not a claim of release certification.

Soundtrack: the original intro and main-loop variations now alternate, with a separate boss track and crossfades. See [music notes](Docs/MUSIC.md).
