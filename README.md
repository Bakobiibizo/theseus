# Theseus

A small Unreal Engine 5.8 arcade shooter rebuilt from SpaceFireJam to explore game-development automation. Recover parts, assemble weapons, and keep the hull alive.

Open `theseus.uproject`, press Play, and click the viewport. If the project was already open during its initial conversion to C++, restart the editor first.

- **WASD / arrows:** move
- **Space / left mouse, held:** fire
- **R:** restart
- **M:** toggle sound
- **Escape:** stop editor play / quit standalone

See [the playtest and editor guide](Docs/FIRST_PLAYABLE.md) and [validation evidence](Docs/VALIDATION.md).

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

The current game is one deliberately bounded playable slice. It does not reproduce every original weapon, animation or rhythm feature. See the scope and design decisions in the guide.
