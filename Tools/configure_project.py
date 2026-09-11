"""One-time, non-destructive conversion of the blank project to a C++ project."""
import json
from pathlib import Path

root = Path(__file__).resolve().parents[1]
project_path = root / "theseus.uproject"
project = json.loads(project_path.read_text(encoding="utf-8-sig"))
project["Modules"] = [{"Name": "theseus", "Type": "Runtime", "LoadingPhase": "Default"}]
plugins = {entry["Name"]: entry for entry in project.get("Plugins", [])}
for name in ["PythonScriptPlugin", "EditorScriptingUtilities"]:
    plugins[name] = {"Name": name, "Enabled": True, "TargetAllowList": ["Editor"]}
project["Plugins"] = list(plugins.values())
project_path.write_text(json.dumps(project, indent=2) + "\n", encoding="utf-8")

def settings(filename, section, values):
    path = root / "Config" / filename
    lines = path.read_text(encoding="utf-8-sig").splitlines()
    start = next((i for i, line in enumerate(lines) if line == f"[{section}]"), None)
    if start is None:
        lines.extend(["", f"[{section}]"])
        start = len(lines) - 1
    end = next((i for i in range(start + 1, len(lines)) if lines[i].startswith("[")), len(lines))
    middle = [line for line in lines[start + 1:end] if line.split("=", 1)[0] not in values]
    middle.extend(f"{key}={value}" for key, value in values.items())
    lines[start + 1:end] = middle + [""]
    path.write_text("\n".join(lines).rstrip() + "\n", encoding="utf-8")

settings("DefaultEngine.ini", "/Script/EngineSettings.GameMapsSettings", {
    "GameDefaultMap": "/Game/Theseus/Maps/Arena",
    "EditorStartupMap": "/Game/Theseus/Maps/Arena",
    "GlobalDefaultGameMode": "/Script/theseus.TheseusGameMode",
})
settings("DefaultEngine.ini", "/Script/Engine.RendererSettings", {
    "r.DynamicGlobalIlluminationMethod": "0", "r.ReflectionMethod": "0",
    "r.RayTracing": "False", "r.GenerateMeshDistanceFields": "False",
    "r.DefaultFeature.AutoExposure": "False", "r.DefaultFeature.Bloom": "False",
    "r.DefaultFeature.MotionBlur": "False", "r.AntiAliasingMethod": "0",
})
settings("DefaultGame.ini", "/Script/EngineSettings.GeneralProjectSettings", {
    "ProjectName": "Theseus", "Description": "Recover. Rebuild. Keep flying.",
})
settings("DefaultGame.ini", "/Script/UnrealEd.ProjectPackagingSettings", {
    "+MapsToCook": '(FilePath="/Game/Theseus/Maps/Arena")',
    "+DirectoriesToAlwaysCook": '(Path="/Game/Theseus")',
    "BuildConfiguration": "PPBC_Development", "FullRebuild": "False",
})
print("Configured C++ module, editor automation, arena defaults and 2D rendering.")
