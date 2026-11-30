#!/usr/bin/env bash
# macOS / Linux counterpart of Theseus.ps1 for building, packaging and playing.
# Usage: Tools/Theseus.sh [Build|Package|Play] [engine-root]
# The engine root can also be supplied through UE_ROOT.
set -euo pipefail

ACTION="${1:-Build}"
PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PROJECT_FILE="$PROJECT_ROOT/theseus.uproject"

case "$(uname -s)" in
    Darwin)
        PLATFORM=Mac
        DEFAULT_ENGINE="/Users/Shared/Epic Games/UE_5.8"
        EDITOR_REL="Engine/Binaries/Mac/UnrealEditor.app/Contents/MacOS/UnrealEditor"
        ;;
    Linux)
        PLATFORM=Linux
        DEFAULT_ENGINE="$HOME/UnrealEngine"
        EDITOR_REL="Engine/Binaries/Linux/UnrealEditor"
        ;;
    *)
        echo "Unsupported host. On Windows use Tools/Theseus.ps1." >&2
        exit 1
        ;;
esac

ENGINE_ROOT="${2:-${UE_ROOT:-$DEFAULT_ENGINE}}"
BUILD_TOOL="$ENGINE_ROOT/Engine/Build/BatchFiles/$PLATFORM/Build.sh"
AUTOMATION_TOOL="$ENGINE_ROOT/Engine/Build/BatchFiles/RunUAT.sh"

if [ ! -f "$AUTOMATION_TOOL" ]; then
    echo "Unreal Engine 5.8 not found at: $ENGINE_ROOT" >&2
    echo "Pass the engine folder as the second argument or set UE_ROOT." >&2
    exit 1
fi

build_target() {
    "$BUILD_TOOL" "$1" "$PLATFORM" Development "-Project=$PROJECT_FILE" -WaitMutex
}

case "$ACTION" in
    Build)
        build_target theseusEditor
        ;;
    Package)
        build_target theseusEditor
        "$AUTOMATION_TOOL" BuildCookRun "-project=$PROJECT_FILE" -noP4 "-platform=$PLATFORM" \
            -clientconfig=Development -build -skipbuildeditor -nocompileeditor \
            -cook -map=/Game/Theseus/Maps/Arena -stage -pak -package -archive \
            "-archivedirectory=$PROJECT_ROOT/Builds" -unattended -utf8output
        echo "Packaged game is under: $PROJECT_ROOT/Builds/$PLATFORM"
        ;;
    Play)
        build_target theseusEditor
        "$ENGINE_ROOT/$EDITOR_REL" "$PROJECT_FILE" /Game/Theseus/Maps/Arena -game -windowed -ResX=1280 -ResY=720
        ;;
    *)
        echo "Unknown action '$ACTION'. Use Build, Package or Play." >&2
        exit 1
        ;;
esac
