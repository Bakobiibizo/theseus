"""Create a clean, verified partner ZIP from the tested Windows package."""
from pathlib import Path
import hashlib
import json
import zipfile

root = Path(__file__).resolve().parents[1]
build = root / 'Builds/Windows'
release = root / 'Builds/Releases'
release.mkdir(parents=True, exist_ok=True)
archive = release / 'Theseus-Windows.zip'
files = {}
for path in build.rglob('*'):
    if not path.is_file():
        continue
    relative = path.relative_to(build)
    if 'Saved' in relative.parts or path.suffix.lower() in ('.pdb', '.log') or path.name.startswith('Manifest_'):
        continue
    files['Theseus/' + relative.as_posix()] = path
redist = Path(r'C:\Program Files\Epic Games\UE_5.8\Engine\Extras\Redist\en-us')
for name in ('vc_redist.x64.exe', 'GameInputRedist.msi'):
    path = redist / name
    assert path.is_file(), path
    files['Theseus/Prerequisites/' + name] = path
instructions = '''THESEUS - WINDOWS PLAYTEST

1. Right-click Theseus-Windows.zip and choose Extract All.
2. Open the extracted Theseus folder.
3. Double-click theseus.exe. Keep the Engine and theseus folders beside it.

No Unreal Editor or Epic Games Launcher installation is needed.
This is the Windows x64 build. It does not run in a browser or on macOS.

If Windows reports a missing Visual C++ runtime, run
Prerequisites/vc_redist.x64.exe, then launch the game again.
If it reports missing GameInput, run Prerequisites/GameInputRedist.msi.

CONTROLS
Enter: launch / replay
WASD or arrow keys: move
Space or left mouse button: fire
B: use a bomb (eight surplus parts earn one)
P or Escape: pause / resume
M: toggle audio
R: restart while paused or on the results screen
Q: quit from the title, pause or results menu

Cross four sectors and defeat the Warden. Two matching parts build a weapon.
The hull has one HP; equipped weapons absorb damage. Lasers upgrade missiles,
and missiles upgrade blasters. Surplus parts charge bombs when fully equipped.

Best score and audio preference are saved locally. This download contains no
developer saves, test screenshots, logs or debug symbols.
'''
with zipfile.ZipFile(archive, 'w', zipfile.ZIP_DEFLATED, compresslevel=6) as z:
    for name, path in sorted(files.items()):
        z.write(path, name)
    z.writestr('Theseus/START HERE.txt', instructions)
with zipfile.ZipFile(archive) as z:
    assert z.testzip() is None
    for name, path in files.items():
        assert hashlib.sha256(z.read(name)).digest() == hashlib.sha256(path.read_bytes()).digest(), name
    assert 'Theseus/theseus.exe' in z.namelist()
digest = hashlib.sha256(archive.read_bytes()).hexdigest()
archive.with_suffix('.zip.sha256').write_text(digest + '  ' + archive.name + '\n')
print(json.dumps(dict(archive=str(archive), files=len(files)+1, bytes=archive.stat().st_size, sha256=digest, verified=True)))
