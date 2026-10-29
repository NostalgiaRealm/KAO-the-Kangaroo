#!/usr/bin/env python3
"""Read-only source/asset inventory of player gates relevant to footprint history.

No original instructions, product modules, search, tests or runtime are executed.
"""
import csv
import hashlib
import json
import mmap
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from kao_formats import decode_text, pak_members, read_level

def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()

inputs = {}
def bind(path):
    path = str(path)
    inputs[path] = sha(path)
    return Path(path)

bind(Path(__file__).relative_to(Path.cwd()))
bind('tools/kao_formats.py')
binary_path = bind('recovered-source/inputs/installed-kao.exe/kao.exe')
binary = binary_path.read_bytes()
assert sha(binary_path) == 'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
pe = struct.unpack_from('<I', binary, 0x3c)[0]
optional = pe + 24
base = struct.unpack_from('<I', binary, optional + 28)[0]
section_table = optional + struct.unpack_from('<H', binary, pe + 20)[0]
sections = []
for i in range(struct.unpack_from('<H', binary, pe + 6)[0]):
    offset = section_table + i * 40
    _, rva, size, raw = struct.unpack_from('<IIII', binary, offset + 8)
    sections.append((base + rva, size, raw))

def original(address, size):
    for start, length, raw in sections:
        if start <= address and address + size <= start + length:
            return binary[raw + address - start:raw + address - start + size]
    raise ValueError(f'Unmapped original range {address:08x}+{size}')

module = Path('recovered-source/modules/installed-kao.exe/attempt-0003/export')
function_names = [
    '00405e40', '00405ea0', '004062f0', '00406540', '004485b0',
    '0045b770', '004a4310', '004a4100', '004a41a0', '004a44f0',
    '0044d610', '004a6f20', '0046a7b0', '004695f0', '00477610',
    '00464b90', '004668c0', '004681e0', '00467ce0', '0045f320',
    '00463570', '00463690', '00469380', '0045f4b0', '00460600',
]
listings = []
for name in function_names:
    bind(module / 'functions' / f'{name}.c')
    path = bind(module / 'assembly' / f'{name}.asm')
    count = size = 0
    for line in path.read_text().splitlines():
        if line.startswith(';') or not line.strip():
            continue
        address, encoded, _ = line.split('\t', 2)
        payload = bytes.fromhex(encoded)
        assert original(int(address, 16), len(payload)) == payload, (name, address)
        count += 1
        size += len(payload)
    listings.append({'entry': name, 'instructions': count, 'bytes': size})

references_path = bind(module / 'references.tsv')
references = list(csv.DictReader(references_path.open(), delimiter='\t'))
gate_references = [row for row in references if row['to'] in ['004daacc', '0055b07c']]
keyboard_rows = []
for address, target, description in [
    (0x4cd030, 0x402194, 'Toggle player update'),
    (0x4cd198, 0x4021d5, 'Disable player and camera update'),
    (0x4cd1c0, 0x401672, 'Enable player/camera and relocate to camera'),
]:
    raw = original(address, 20)
    callback, release_allowed, camera_gate, edge_only, key = struct.unpack('<5I', raw)
    assert callback == target and release_allowed == 0
    keyboard_rows.append({'tableAddress': f'{address:08x}', 'bytes': raw.hex(),
                         'callback': f'{callback:08x}', 'allowInRelease': release_allowed,
                         'requiresDisabledCamera': camera_gate, 'edgeOnly': edge_only,
                         'keyIndex': key, 'description': description})

scenes = ['level.06', 'level.08', 'level.09', 'level.10', 'level.11', 'extra']
members, scene_rows, vehicle_rows = [], [], []
pak = Path('/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.pak')
with pak.open('rb') as handle, mmap.mmap(handle.fileno(), 0, access=mmap.ACCESS_READ) as data:
    table = {name.lower(): (name, start, size) for name, start, size in pak_members(data)}
    def source_member(relative):
        name, start, size = table[relative.lower()]
        path = bind(Path('extracted') / name)
        raw = path.read_bytes()
        assert raw == data[start:start + size]
        members.append({'member': name, 'offset': start, 'bytes': size, 'sha256': sha(path)})
        return raw
    for scene in scenes:
        save = source_member(f'world/{scene}/savegame.bin')
        raw_misc = source_member(f'world/{scene}/misc.def')
        raw_map = source_member(f'world/{scene}/map-win.bin')
        text = decode_text(raw_misc).decode('cp1252')
        prepared_text = bind(f'public/assets/text/world/{scene}/misc.def')
        assert prepared_text.read_text() == text
        denis = [line for line in text.splitlines() if re.search(r'\bdenis\.enable\b', line, re.I)]
        assert not denis
        enabled = struct.unpack_from('<I', save, 18)[0]
        assert enabled == 1
        prepared_path = bind(f'public/assets/scenes/{scene}.json')
        prepared = json.loads(prepared_path.read_text())
        assert prepared['spawn']['enabled'] == enabled
        raw_scene = read_level(raw_map)
        selected = [o for o in raw_scene['objectStates'] if o['kind'] == 'proxy' and o['flags'] & 0x2000]
        for owner in selected:
            assert owner == next(o for o in prepared['objectStates'] if o['id'] == owner['id'])
            proxy = next(o for o in prepared['proxies'] if o['sourceOffset'] == owner['id'])
            vehicle_rows.append({'scene': scene, 'owner': owner['id'], 'object': owner['object'],
                                 'flags': owner['flags'], 'model': proxy['model']})
        scene_rows.append({'scene': scene, 'playerUpdateDwordOffset18': enabled,
                           'denisEnableSetting': 'omitted; native default1',
                           'vehicleFlaggedProxyCount': len(selected)})
    vehicle_controls = []
    for name in ['decha', 'decha_ex']:
        raw = source_member(f'objects/{name}/control.def')
        text = decode_text(raw).decode('cp1252')
        path = bind(f'public/assets/text/objects/{name}/control.def')
        assert path.read_text() == text
        vehicle_controls.append({'model': name, 'denisAnimationFields': [line.strip() for line in text.splitlines()
                                 if re.match(r'\s*(?:[12]\.)?denis\.', line, re.I)]})

for path in ['src/game/player.js', 'src/game/player-particles.js', 'src/game/particle-scheduler.js',
             'src/game/death-angel.js', 'src/scene-events.js', 'src/main.js',
             'public/assets/text/charact/denis.win/anim3.def',
             'public/assets/models/charact/denis.win/output.bin.json',
             'docs/menu-character-update.md', 'docs/native-vehicle-kernels.md',
             'evidence/native/footprint-lifetime-selection-20261026.json',
             'evidence/native/footprint-stale-slot-independent-companion-20261026.json']:
    bind(path)

record = {
    'schema': 1,
    'status': 'Shipped release-entry dispatcher freeze route not selected; hidden-body consumption is a source-backed candidate, without an admitted stale dual-trigger hidden-entry sequence.',
    'scope': __doc__,
    'nativeInstructionIdentity': {'listings': listings, 'instructionCount': sum(x['instructions'] for x in listings),
                                  'byteCount': sum(x['bytes'] for x in listings), 'allMatchOriginalPE': True},
    'sourceAssets': {'pak': str(pak), 'members': members, 'allSelectedRangesMatch': True},
    'sceneGates': scene_rows,
    'keyboardTable': keyboard_rows,
    'gateReferences': gate_references,
    'gateFindings': [
        '4485b0 calls477610 on world quarter0 before testing4daacc for46a7b0.477610 dispatches existing40/41 before its55b07c gate for extra player-only producers.40/41 share suspension/culling admission, as separately inventoried.',
        '55b07c is denis.enable:45b770 stores1 before parsing that property. All six original misc.def members omit it. Canonical direct references reveal no separate ordinary writer; indirect arbitrary memory writes are not claimed excluded.',
        '4a4310 reads the player update flag from savegame.bin offset18. All six supplied normal startup saves contain1.4a4100 can restore it from an archive; arbitrary nonstandard archive contents are not inspected or ruled out.',
        'The three explicit4daacc code writers are keyboard callbacks405e40/405ea0/4062f0. Their real table rows all disallow release use.406540 calls a row only if557d44==0 or its allow-in-release DWORD is nonzero.44d610 forces ReleaseVersion55a0c0=1 after INI parsing;4a6f20 copies this to557d44. No ordinary release key path to those callbacks is established.',
        '46a7b0 has one top-level early return at55b07c==0. Every other normal tail reaches4695f0 and increments local phase. Non-quarter updates skip464b90 but publish a draw; their regular four-step quotient is already retained.',
        'On quarter updates, modes1/3 advance both frames directly; mode2 bypasses464b90 but4681e0 calls467ce0, which advances/selects vehicle hero keys. A successful4668c0 ledge catch replaces target/blend before skipping ordinary graph. These are alternate animation paths, not evidence of an unchanged infinite dual-trigger snapshot.',
    ],
    'retainedBodyBoundary': {
        'native': '46968c..469692 skips body publication when578d7c!=0. Otherwise469698..4696da computes raw body fade inESI;4696f1 computes final hurt-scaled AL,4696f8 stores opacity, and4696f6/4696fd test ESI>0 before469703..46978d publishes pose/source/target/frames. The gate is not final opacity.',
        'nativeFootprints': '48d6b0 tests source/target keys from566040/44/48/4c, but places children using live578d24/28/2c and578d1e yaw. It is a mixed snapshot/live consumer; substituting the entire completedDraw object would move emission origins incorrectly.',
        'port': 'NativePlayer.snapshotDraw preserves body fields when final heroAlpha is0, while NativePlayerParticles.state reads live player source/target/frames and position/yaw. SceneEvents supplies the live player and main passes it to the scheduler before the next player update. Hidden-body keys can therefore use a different source boundary even while ordinary visible keys agree.',
        'opacityQualification': 'Healthy hurt multiplier is0.7..1 and cannot reduce body255 to0. Positive raw fade1 can mathematically truncate to final0; the shipped41-frame falldie late fade is after ordinary62*4 immunity unless another damage-time condition is admitted. No normal hurt-blink defect is demonstrated.',
        'frozenTriggerExample': 'Repeated sourceRun/frame7,targetBack/frame0 can alternate the shared previousFootFrame7/0 in the literal controller loop. This is conditional branch algebra, not an authored hidden-entry or scheduler execution.',
    },
    'selectedVehicleOwners': vehicle_rows,
    'vehicleControlFields': vehicle_controls,
    'hiddenEntryLimits': [
        'Vehicle fatal floor/obstacle/damage paths45f4b0/469380/463570/463690 set578d7c=2. Only Level10 DECHA and EXTRA DECHA_EX are vehicle-flagged among these six supplied scenes. Their source controls select dedicated decha/boardjmp/fallfrnt motions, not ordinary run/back targets.',
        'A same-tick boarding/fatal-detach before vehicle pose publication is only a source-order candidate. No actual supplied contact geometry or admitted prior dual-trigger pose has been established; no assertion that this path occurs.',
        'Ordinary death eventually retains its last body snapshot after raw fade reaches0. Its preceding death-animation progression does not by itself establish retained run/back triggers.',
        'This packet does not prove all hidden poses harmless or prove all excluded paths unreachable. The exact first hidden entry, its retained keys, continued40/41 cadence and any subsequent child expiry/slot reuse remain separate obligations.',
        'The port live-key consumer boundary and the conditional cross-manager stale-handle exception are distinct. No product correction is proposed or authorized by this inventory, and no blanket completedDraw substitution is supported.',
    ],
    'inputs': dict(sorted(inputs.items())),
}
assert len(vehicle_rows) == 2
for path, digest in inputs.items():
    assert sha(path) == digest, path
output = Path('evidence/native/footprint-player-gates-source-review-20261026.json')
with output.open('x') as handle:
    json.dump(record, handle, indent=2)
    handle.write('\n')
print(json.dumps({'path': str(output), 'sha256': sha(output), 'boundFiles': len(inputs),
                  'instructions': record['nativeInstructionIdentity']['instructionCount'],
                  'sourceMembers': len(members)}))
