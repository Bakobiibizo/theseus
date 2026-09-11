param(
    [ValidateSet('Build','Import','Test','Package','PackagedTest','Play')][string]$Action = 'Test',
    [string]$EngineRoot = 'C:\Program Files\Epic Games\UE_5.8',
    [switch]$EnableAudio
)
$ErrorActionPreference = 'Stop'
$AudioFlag = if ($EnableAudio) { '' } else { '-nosound' }
$MinimumChecks = if ($EnableAudio) { 100 } else { 97 }
$ProjectRoot = Split-Path $PSScriptRoot -Parent
$ProjectFile = Join-Path $ProjectRoot 'theseus.uproject'
$Editor = Join-Path $EngineRoot 'Engine\Binaries\Win64\UnrealEditor-Cmd.exe'
$BuildTool = Join-Path $EngineRoot 'Engine\Build\BatchFiles\Build.bat'
$AutomationTool = Join-Path $EngineRoot 'Engine\Build\BatchFiles\RunUAT.bat'
$LogRoot = Join-Path $ProjectRoot 'Saved\Logs'
New-Item -ItemType Directory -Force -Path $LogRoot | Out-Null

function Build-Target([string]$Target) {
    # Keep engine compile-time defaults: disabling Live Coding here changes the
    # non-editor WITH_RELOAD ABI relative to Epic's precompiled engine objects.
    & $BuildTool $Target Win64 Development "-Project=$ProjectFile" -WaitMutex -NoHotReloadFromIDE
    if ($LASTEXITCODE -ne 0) { throw "Build failed for $Target" }
}

function Run-Editor([string]$Arguments) {
    $run = Start-Process -FilePath $Editor -ArgumentList "`"$ProjectFile`" $Arguments" -WindowStyle Hidden -Wait -PassThru
    if ($run.ExitCode -ne 0) { throw "Unreal exited with code $($run.ExitCode)" }
}

function Check-RunCaptures([string]$Root, [datetime]$Started) {
    foreach ($Name in @('Title','Boss','Victory','EffectsA','EffectsB','PlayerWeapons','PlayerWeaponsFlight','LaserCharge','BossEntry','Bomb')) {
        $Image = Get-Item (Join-Path $Root "Saved\Automation\$Name.png")
        if ($Image.LastWriteTime -lt $Started -or $Image.Length -lt 1000) { throw "Missing or stale $Name capture" }
    }
    python (Join-Path $PSScriptRoot 'verify_animation.py') (Join-Path $Root 'Saved\Automation\EffectsA.png') (Join-Path $Root 'Saved\Automation\EffectsB.png')
    if ($LASTEXITCODE -ne 0) { throw 'Rendered effect animation check failed' }
    python (Join-Path $PSScriptRoot 'verify_transparency.py') (Join-Path $Root 'Saved\Automation\EffectsB.png')
    if ($LASTEXITCODE -ne 0) { throw 'Rendered sprite transparency check failed' }
    python (Join-Path $PSScriptRoot 'verify_laser_charge.py') (Join-Path $Root 'Saved\Automation\LaserCharge.png')
    if ($LASTEXITCODE -ne 0) { throw 'Laser muzzle glow render check failed' }
}

switch ($Action) {
    Build { Build-Target 'theseusEditor' }
    Import {
        Run-Editor "-run=pythonscript -script=`"$PSScriptRoot\import_assets.py`" -unattended -NullRHI -abslog=`"$LogRoot\import.log`""
    }
    Test {
        Build-Target 'theseusEditor'
        Run-Editor "-NullRHI -unattended -ExecCmds=`"Automation RunTests Theseus`" -TestExit=`"Automation Test Queue Empty`" -ReportExportPath=`"$ProjectRoot\Saved\Automation\Rules`" -abslog=`"$LogRoot\rules.log`""
        $Rules = Get-Content (Join-Path $ProjectRoot 'Saved\Automation\Rules\index.json') -Raw | ConvertFrom-Json
        if ($Rules.succeeded -lt 1 -or $Rules.failed -gt 0) { throw 'Rules tests failed or no tests ran' }
        $Started = Get-Date
        Run-Editor "/Game/Theseus/Maps/Arena -game -RenderOffscreen -windowed -ResX=1280 -ResY=720 $AudioFlag -unattended -TheseusSmokeTest -abslog=`"$LogRoot\smoke-render.log`""
        $ReportFile = Get-Item (Join-Path $ProjectRoot 'Saved\Automation\smoke.json')
        $Capture = Get-Item (Join-Path $ProjectRoot 'Saved\Automation\Theseus.png')
        if ($ReportFile.LastWriteTime -lt $Started -or $Capture.LastWriteTime -lt $Started) { throw 'Smoke evidence is stale' }
        $Report = Get-Content $ReportFile.FullName -Raw | ConvertFrom-Json
        if (!$Report.passed -or $Report.checks -lt $MinimumChecks) { throw 'Gameplay smoke failed or is incomplete' }
        Check-RunCaptures $ProjectRoot $Started
        python (Join-Path $PSScriptRoot 'verify_capture.py') $Capture.FullName
        if ($LASTEXITCODE -ne 0) { throw 'Sprite visibility check failed' }
    }
    Package {
        Build-Target 'theseusEditor'
        Build-Target 'theseus'
        & $AutomationTool BuildCookRun "-project=$ProjectFile" -noP4 -platform=Win64 -clientconfig=Development -skipbuildeditor -nocompileeditor -cook -map=/Game/Theseus/Maps/Arena -stage -pak -package -archive "-archivedirectory=$ProjectRoot\Builds" -unattended -utf8output
        if ($LASTEXITCODE -ne 0) { throw 'Packaging failed' }
    }
    PackagedTest {
        $GameRoot = Join-Path $ProjectRoot 'Builds\Windows\theseus'
        $Game = Join-Path $GameRoot 'Binaries\Win64\theseus.exe'
        $Started = Get-Date
        $Run = Start-Process -FilePath $Game -ArgumentList "-RenderOffscreen -windowed -ResX=1280 -ResY=720 $AudioFlag -unattended -TheseusSmokeTest -abslog=`"$LogRoot\smoke-packaged.log`"" -WindowStyle Hidden -Wait -PassThru
        if ($Run.ExitCode -ne 0) { throw "Packaged game exited with code $($Run.ExitCode)" }
        $ReportFile = Get-Item (Join-Path $GameRoot 'Saved\Automation\smoke.json')
        $Capture = Get-Item (Join-Path $GameRoot 'Saved\Automation\Theseus.png')
        if ($ReportFile.LastWriteTime -lt $Started -or $Capture.LastWriteTime -lt $Started) { throw 'Packaged evidence is stale' }
        $Report = Get-Content $ReportFile.FullName -Raw | ConvertFrom-Json
        if (!$Report.passed -or $Report.checks -lt $MinimumChecks) { throw 'Packaged gameplay smoke failed or is incomplete' }
        Check-RunCaptures $GameRoot $Started
        python (Join-Path $PSScriptRoot 'verify_capture.py') $Capture.FullName
        if ($LASTEXITCODE -ne 0) { throw 'Packaged sprite visibility check failed' }
    }
    Play {
        # Visible window is intentional: this action is the human playtest entrypoint.
        Start-Process -FilePath $Editor -ArgumentList "`"$ProjectFile`" /Game/Theseus/Maps/Arena -game -windowed -ResX=1280 -ResY=720"
    }
}
