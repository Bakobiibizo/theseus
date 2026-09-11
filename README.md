# Theseus

A small Unreal Engine 5.8 arcade shooter rebuilt from SpaceFireJam to explore game-development automation. Recover parts, assemble weapons, and keep the hull alive.

Open `theseus.uproject`, press Play, click the viewport, then press Enter to launch. Four 65-second sectors lead to the Warden boss. Two matching parts assemble a weapon; damage tears attachments away before hitting the hull.

- **WASD / arrows:** move
- **Space / left mouse, held:** fire
- **Enter:** launch / replay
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

Pass `-EngineRoot` if Unreal is installed somewhere else. The Test action needs Python and Pillow for screenshot analysis; Unreal supplies its own Python runtime for asset import. Import only updates its known textures/audio and preserves hand-edited materials, maps and Blueprint defaults.

The Package action builds both native targets before cooking and outputs `Builds/Windows/theseus.exe`. Close the editor before Build, Test or Package so its active Live Coding session does not lock the native build. Keep the engine's compile-time Live Coding defaults; overriding them can break compatibility with its precompiled runtime. Reopen the editor after native changes.

`SourceAssets/manifest.json` records the unchanged original source files and hashes. Existing imported `.uasset` files are included so ordinary play does not need the neighboring Unity repository or the import tools.

The current build has three weapons, three enemy roles, four sectors, a two-phase boss, victory/defeat/replay, and locally saved best score and audio preference. The Warden uses a dedicated 170×170 pixel sprite, with an exact editable Vectorizer document in SourceAssets/Pixel. Difficulty, sound balance and the intended 5–8 minute duration still need a full human playtest. This is a complete arcade-loop candidate, not a claim of release certification.
