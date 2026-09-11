"""Join original loop pairs without resampling; preserve all other manifest entries."""
from pathlib import Path
import hashlib
import json
import struct

root = Path(__file__).resolve().parents[1]
source = root.parent / 'SpaceFireJam' / 'Assets' / 'Music'
tracks = {
    'S_MenuMusic': ['Intro Loop.wav', 'Into Loop 2.wav'],
    'S_WaveMusic': ['Main Loop 1.wav', 'Main Loop 2.wav'],
    'S_BossMusic': ['MainOfEverything[Mix Down] - Loop.wav'],
}

def read_chunks(path):
    raw = path.read_bytes()
    assert raw[:4] == b'RIFF' and raw[8:12] == b'WAVE'
    chunks = {}
    pos = 12
    while pos + 8 <= len(raw):
        size = struct.unpack_from('<I', raw, pos + 4)[0]
        chunks[raw[pos:pos+4]] = raw[pos+8:pos+8+size]
        pos += 8 + size + size % 2
    return chunks

manifest_path = root / 'SourceAssets' / 'manifest.json'
manifest = json.loads(manifest_path.read_text())
manifest = [entry for entry in manifest if entry['name'] not in tracks]
for name, filenames in tracks.items():
    sources = [read_chunks(source / filename) for filename in filenames]
    fmt = sources[0][b'fmt ']
    assert all(item[b'fmt '] == fmt for item in sources), 'Loop formats must match'
    pcm = b''.join(item[b'data'] for item in sources)
    def chunk(tag, data):
        return tag + struct.pack('<I', len(data)) + data + b'\0' * (len(data) % 2)
    block_align = struct.unpack_from('<H', fmt, 12)[0]
    payload = b'WAVE' + chunk(b'fmt ', fmt) + chunk(b'fact', struct.pack('<I', len(pcm) // block_align)) + chunk(b'data', pcm)
    output = root / 'SourceAssets' / 'Audio' / (name + '.wav')
    output.write_bytes(b'RIFF' + struct.pack('<I', len(payload)) + payload)
    assert read_chunks(output)[b'data'] == pcm
    seconds = len(pcm) / struct.unpack_from('<I', fmt, 8)[0]
    manifest.append(dict(file='Audio/' + output.name, name=name, destination='/Game/Theseus/Audio',
                         original='Music/' + ' + Music/'.join(filenames), sha256=hashlib.sha256(output.read_bytes()).hexdigest()))
    print(f'{name}: {seconds:.3f}s, original samples preserved')
manifest_path.write_text(json.dumps(manifest, indent=2) + '\n')
