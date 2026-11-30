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

## Build from a fresh clone

You need Unreal Engine 5.8 (Epic Games Launcher install) and the native toolchain for your platform:

- **Windows:** Visual Studio 2022 or later with the *Game development with C++* workload. Opening the folder in Visual Studio offers to install the exact components listed in `.vsconfig`.
- **macOS:** the Xcode version Epic lists for UE 5.8, opened once so its licence and command-line tools are set up. The project targets Metal SM6, so use a recent Apple Silicon Mac.
- **Linux:** an Unreal Engine 5.8 source or prebuilt Linux install with its bundled clang toolchain.

```
git clone https://github.com/Bakobiibizo/theseus.git
cd theseus
```

Windows (PowerShell):

```powershell
.\Tools\Theseus.ps1 -Action Build      # compile the editor module
.\Tools\Theseus.ps1 -Action Play       # run the game in a window
.\Tools\Theseus.ps1 -Action Package    # standalone game in Builds\Windows
```

macOS or Linux:

```bash
Tools/Theseus.sh Build      # compile the editor module
Tools/Theseus.sh Play       # run the game in a window
Tools/Theseus.sh Package    # standalone game in Builds/Mac or Builds/Linux
```

If the engine is not in the default location, pass it: `-EngineRoot 'D:\UE_5.8'` on Windows, or `Tools/Theseus.sh Build "/path/to/UE_5.8"` (or set `UE_ROOT`) elsewhere. Defaults are `C:\Program Files\Epic Games\UE_5.8`, `/Users/Shared/Epic Games/UE_5.8` and `~/UnrealEngine`.

You can also double-click `theseus.uproject` and accept the prompt to rebuild the missing modules. All imported assets are in the repository, so no import step is needed. A packaged Mac app is unsigned: on another Mac, right-click it and choose Open, or run `xattr -cr theseus.app` first.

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
