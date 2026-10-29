#!/usr/bin/env python3
"""Read-only selected delayed-action queue-boundary inventory.

Reads retained script inventory, PE bytes, exported instructions and port source.
Does not import/run product code, emulate native code or follow arbitrary indirect
calls. A direct-reference inventory is not an exhaustive callgraph proof.
"""
import csv
import hashlib
import json
import re
import struct
from pathlib import Path

OUT = Path('evidence/native/delayed-event-queue-boundary-review-20261026.json')
assert not OUT.exists(), 'Preserve previous evidence.'
ROOT = Path('recovered-source/modules/installed-kao.exe/attempt-0003/export')
EXE = Path('recovered-source/inputs/installed-kao.exe/kao.exe')
sha = lambda p: hashlib.sha256(Path(p).read_bytes()).hexdigest()
inputs = {}
def bind(path):
    path = str(path)
    inputs[path] = sha(path)
    return Path(path)
bind(Path(__file__).resolve().relative_to(Path.cwd()))
bind(EXE)
assert inputs[str(EXE)] == 'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
binary = EXE.read_bytes()
pe = struct.unpack_from('<I', binary, 60)[0]
opt = pe + 24
base = struct.unpack_from('<I', binary, opt + 28)[0]
section_table = opt + struct.unpack_from('<H', binary, pe + 20)[0]
def read(va, size):
    for i in range(struct.unpack_from('<H', binary, pe + 6)[0]):
        _, start, length, offset = struct.unpack_from('<4I', binary, section_table + i * 40 + 8)
        rva = va - base
        if start <= rva and rva + size <= start + length:
            return binary[offset + rva - start:offset + rva - start + size]
    raise ValueError(hex(va))
def resolve_ilt(address):
    chain = []
    while 0x401000 <= address < 0x405000 and read(address, 1) == b'\xe9':
        data = read(address, 5)
        target = address + 5 + struct.unpack('<i', data[1:])[0]
        chain.append({'address': f'{address:08x}', 'bytes': data.hex(), 'target': f'{target:08x}'})
        address = target
        assert len(chain) < 16
    return address, chain

audit_path = bind('evidence/native/shipped-script-verb-audit.json')
registry_path = bind('evidence/native/script-functions.json')
audit = json.loads(audit_path.read_text())
registry = json.loads(registry_path.read_text())
selected = []
for verb in audit['verbs']:
    calls = [c for c in verb['calls'] if verb['kind'] == 'actions' and any(d > 0 for d in c['delays'])]
    if not calls:
        continue
    row = next(r for r in registry['actions'] if r['targetPrefix'] == verb['prefix'] and r['name'].lower() == verb['method'])
    signature, name_pointer, thunk = struct.unpack('<III', read(row['tableAddress'], 12))
    assert signature == row['signature'] and thunk == row['thunk']
    name = bytearray()
    while read(name_pointer + len(name), 1) != b'\0':
        name.extend(read(name_pointer + len(name), 1))
    assert name.decode('ascii') == row['name']
    handler, chain = resolve_ilt(thunk)
    assert handler == row['handler'] == int(verb['nativeHandler'], 16)
    selected.append({'prefix': verb['prefix'], 'method': verb['method'], 'count': len(calls),
                     'handler': f'{handler:08x}', 'registration': {
                         'address': f"{row['tableAddress']:08x}", 'bytes': read(row['tableAddress'], 12).hex(),
                         'signature': signature, 'argumentTypes': row['arguments'], 'thunkChain': chain},
                     'calls': calls})
assert len(selected) == 29 and sum(r['count'] for r in selected) == 1738

functions = {}
def inspect(address):
    name = f'{address:08x}'
    if name in functions:
        return functions[name]
    asm = bind(ROOT / 'assembly' / f'{name}.asm')
    bind(ROOT / 'functions' / f'{name}.c')
    rows, calls, indirect = [], [], []
    for line in asm.read_text().splitlines():
        m = re.fullmatch(r'([0-9a-f]{8})\t([0-9a-f]+)\t(.+)', line)
        if not m:
            continue
        pc, data, instruction = int(m[1], 16), bytes.fromhex(m[2]), m[3]
        assert read(pc, len(data)) == data, (name, m[1])
        rows.append((pc, data, instruction))
        if instruction.startswith('CALL '):
            if len(data) == 5 and data[0] == 0xe8:
                target = pc + 5 + struct.unpack('<i', data[1:])[0]
                resolved, chain = resolve_ilt(target)
                calls.append({'site': f'{pc:08x}', 'bytes': data.hex(), 'target': f'{target:08x}',
                              'resolved': f'{resolved:08x}', 'thunkChain': chain})
            else:
                indirect.append({'site': f'{pc:08x}', 'bytes': data.hex(), 'instruction': instruction})
    assert rows
    functions[name] = {'address': name, 'instructions': len(rows), 'bytes': sum(len(r[1]) for r in rows),
                       'originalBytesMatch': True, 'directCalls': calls, 'indirectCalls': indirect}
    return functions[name]

direct_targets = set()
for row in selected:
    f = inspect(int(row['handler'], 16))
    direct_targets.update(int(c['resolved'], 16) for c in f['directCalls'])
for target in sorted(direct_targets):
    inspect(target)

# Additional specifically read consumers; this is not recursive closure.
supplemental = ['00443080', '0043ca30', '0043cac0', '004790a0', '0045ac80',
                '004ab350', '004a8a60', '0049e620', '0049e950', '0041b7a0',
                '0046d750', '00457b10']
queue_owners = ['004429a0', '00442ea0', '00443150', '00443290', '00443340', '00443620']
for name in supplemental + queue_owners:
    inspect(int(name, 16))

# Record the exact lexical search boundary and retain all matching instructions.
# Pointer aliases or indirect stores are not ruled out by this search.
listing = bind(ROOT / 'assembly.tsv')
queue_literals = re.compile(r'0x0?05495c4\b|0x0?054a06[048c]\b', re.I)
references = []
with listing.open() as handle:
    for row in csv.DictReader(handle, delimiter='\t'):
        if queue_literals.search(row['instruction']):
            data = bytes.fromhex(row['bytes'])
            assert read(int(row['address'], 16), len(data)) == data
            references.append(row)
assert sorted({r['function'] for r in references}) == queue_owners

port_files = ['src/game/events.js', 'src/scene-events.js', 'src/main.js', 'src/scene.js',
              'src/object-state.js', 'src/game/particle-emitters.js', 'src/game/particle-scheduler.js',
              'src/game/enemies.js', 'src/game/character-particle-attachments.js',
              'src/game/player-effects.js', 'src/game/sound-events.js', 'src/game/vehicles.js',
              'src/game/camera.js', 'src/game/pickups.js']
for path in port_files:
    bind(path)
for path in ['evidence/native/barrel-completion-latch-source-review-20261026.json',
             'docs/native-event-controls.md', 'tools/audit_script_verbs.mjs']:
    bind(path)

queue_set = set(queue_owners)
selected_calls_queue_owner = [dict(handler=r['handler'], call=c) for r in selected
                             for c in functions[r['handler']]['directCalls'] if c['resolved'] in queue_set]
assert not selected_calls_queue_owner

record = {
 'schema': 1,
 'status': 'Source-order difference confirmed; no selected synchronous queue-mutating callback demonstrated at the reviewed boundaries. No product correction proposed.',
 'scope': __doc__,
 'selection': 'Retained Windows shipped-script inventory:29 typed action registrations and1738 authored call records with at least one positive delay. Counts are inventory records across all difficulty delays/masks, not1738 observed runtime invocations or proof every call is admitted.',
 'counts': {'typedHandlers': len(selected), 'positiveDelayCallRecords': sum(r['count'] for r in selected),
            'distinctHandlerDirectCallees': len(direct_targets), 'verifiedFunctions': len(functions),
            'verifiedInstructions': sum(f['instructions'] for f in functions.values()),
            'verifiedInstructionBytes': sum(f['bytes'] for f in functions.values()),
            'explicitQueueReferenceInstructions': len(references)},
 'orderDifference': {
   'native': '00443150 invokes the registry callback with(object index,arg1,arg2), then reloads the global count, decrements it and copies the new last16-byte entry over the completed slot. It revisits that slot.',
   'port': 'NativeEvents.update saves current, pops/swaps the last entry, then invokes current.command. It also revisits that index.',
   'observablePrecondition': 'A synchronous callback must read/mutate/reenter this delayed queue, or fail in a way where retained queue state is subsequently observed. The ordering difference alone does not establish a shipped functional defect.',
   'queueGlobal': '005495c4 is count;0054a060..0054c05f is512entries x16bytes.005495c8 used by vCountStop is a distinct stopwatch field, not the queue count.'},
 'registrations': selected,
 'originalFunctions': list(functions.values()),
 'directHandlerCallsToKnownQueueOwners': selected_calls_queue_owner,
 'explicitQueueReferences': references,
 'queueOwnerRoles': {
   '004429a0': 'Program evaluation appends positive-delay commands; immediate registered callbacks are indirect.',
   '00442ea0': 'Program load/parse initializes count0.',
   '00443150': 'Due callback dispatch then swap/removal.',
   '00443290': 'Clear count0.',
   '00443340': 'World/event reset clears count, resets systems, then evaluates initial program.',
   '00443620': 'Archive transfer passes count and queued records to418140; load/save direction depends on archive mode.'},
 'semanticGroups': [
   {'handlers': 'a_/o_/x_ vCollide; a_/o_ vPause/vPlay; x_ vVisible; b_ vSet; z_ vEnable',
    'native': 'Direct indexed object/Boolean/zone field writes. vPlay validates keys and may invoke diagnostic code; a_ frame count accessor413dd0 reads model metadata.',
    'port': 'NativeEvents Boolean handler, NativeObjectStates and SceneEvents update the corresponding record, visual or motion state. No event-queue access in these selected bodies or scene onApply callback.',
    'boundary': 'Invalid authored keys and diagnostic/exception behavior are not certified.'},
   {'handlers': 'a_/o_/x_ vExplode',
    'native': '43fdd0/43daf0/43e000 call4ab700; it updates object activation, optionally computes deformation4a8a60, emits particles through4ab350 and starts sound49e620.4ab350 selects particle class19 or30 through4764e0.',
    'port': 'NativeObjectStates.activate invokes the actual scene callback: sound play, actor/mover pause, explosion particle spawn; no script reentry or queue mutation is present in that callback.',
    'boundary': 'Particle constructor/render/audio internals are not exhaustively traversed. The textual branch description does not claim runtime explosion parity.'},
   {'handlers': 'c_ vActivate/vVisible',
    'native': '40ec10/40ece0 update actor flags and43ca30/43cac0 attachment activation; off may request particle removal, on marks attachment pending.',
    'port': 'Enemy flags/frame and NativeCharacterParticleAttachments on/off; selected scene attachment callbacks operate on ballistics groups, not EventSys.',
    'boundary': 'Group-removal subtrees and backend resources are distinct from an exhaustively proven event callgraph.'},
   {'handlers': 'p_ vOn/vOff',
    'native': '4916c0 dispatches by named emitter class through a computed jump table to constructors;491640 requests4790a0 removal.4790a0 handles particle children, sound/light/render resources and named Active fields.',
    'port': 'NativeParticleEmitters uses scene spawn/remove callbacks and the particle manager selected by class; the displayed event queue is not passed as an argument.',
    'boundary': 'All constructor branches and arbitrary callbacks are not certified. This is an explicit remaining indirect/subtree boundary, not proof of universal non-mutation.'},
   {'handlers': 'a_/o_/x_ vPlaySound; o_/z_ vStopSound',
    'native': '4ab900/4ab9e0/4abaa0 use the separate positional sound emitter table through49e620/49e950. Selected sound constructors pass immediate-recording argument0; stop clears its owner active pointer.',
    'port': 'NativeSoundEvents resolveScript calls playObject/stop. No NativeEvents.queue mutation in these adapter bodies.',
    'boundary': 'Audio backend/COM and asynchronous completion behavior are not exhaustively reviewed.'},
   {'handlers': 's_ vNext/vBonus',
    'native': '44cd20/44cf00 select departure state/name/timer,46d750 begins leave state and457b10 sets fade state. No world reset or queue clear is called in this selected synchronous path.',
    'port': 'Handlers append SceneEvents.requests; dispatchSceneTick calls acceptSceneRequests only after scene.events.update returns. Queue replacement by later world lifecycle is outside the due callback.',
    'boundary': 'String/diagnostic library paths and actual scene transition runtime are not newly tested.'},
   {'handlers': 's_ vCameraAngle/vCameraTarget/vSetDSPLevels/vCountStop; z_ vHideBonuses',
    'native': 'Camera field setters; Windows DSP49ff80 isRET; stopwatch uses5495c8 and5455b0; pickup visibility iterates zone bounds through4a61d0. No reviewed body directly changes delayed queue globals.',
    'port': 'Camera config, Windows no-op, vehicle stopwatch and pickup hidden flags. Distinct state domains; no queue mutation in these supplied handlers.',
    'boundary': 'Repeated invalid stopwatch stop reaches diagnostics; exception continuation is not compared.'}],
 'limits': [
   'No product imports, tests, original instruction execution, browser, Wine, saves or campaign traversal. PE byte checks are read-only provenance verification, not runtime validation.',
   'All29 registrations and their immediate direct callees are inventoried and byte-verified. Additional named consumer bodies were read; this is deliberately not a recursive whole-program callgraph closure.',
   'The six explicit queue-reference owners are a literal instruction listing inventory. Pointer aliases, computed branches/calls, library/COM callbacks, error paths and nonlocal control transfer remain qualified.',
   'No selected callback with synchronous queue interaction has been established. Changing removal order now would exceed the demonstrated functional finding; the candidate remains conditional.',
   'Historical barrel comparison remains scoped to its non-mutating Boolean rearm callbacks. This receipt does not retroactively broaden it.'],
 'inputs': dict(sorted(inputs.items()))}
for path, digest in inputs.items():
    assert sha(path) == digest, path
with OUT.open('x') as handle:
    json.dump(record, handle, indent=2)
    handle.write('\n')
print(json.dumps({'path': str(OUT), 'sha256': sha(OUT), 'inputs': len(inputs), 'counts': record['counts']}))
