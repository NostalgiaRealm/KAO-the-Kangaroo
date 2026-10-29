#!/usr/bin/env python3
"""Read-only closure of shipped procedural mode0 owners, not dynamic coverage."""
import argparse
import collections
import csv
import hashlib
import json
import mmap
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from kao_formats import pak_members, decode_text, read_procedural

EXE_SHA = 'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
DEFAULT_PAK = Path('/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.pak')

def sha(data):
    return hashlib.sha256(data).hexdigest()

def file_record(path):
    return {'path': str(path), 'bytes': path.stat().st_size, 'sha256': sha(path.read_bytes())}

def cstring(binary, address):
    pe = struct.unpack_from('<I', binary, 60)[0]
    count, optional = struct.unpack_from('<H', binary, pe + 6)[0], struct.unpack_from('<H', binary, pe + 20)[0]
    base = struct.unpack_from('<I', binary, pe + 52)[0]
    rva = address - base
    for i in range(count):
        _, start, size, offset = struct.unpack_from('<4I', binary, pe + 24 + optional + 40*i + 8)
        if start <= rva < start+size:
            raw = offset + rva - start
            return binary[raw:binary.index(b'\0', raw)].decode('cp1252')
    raise ValueError(f'Address {address:x} is not initialized')

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--pak', type=Path, default=DEFAULT_PAK)
    ap.add_argument('--output', type=Path, required=True)
    a = ap.parse_args()
    exe = Path('recovered-source/inputs/installed-kao.exe/kao.exe')
    binary = exe.read_bytes()
    assert sha(binary) == EXE_SHA
    latest_path = Path('recovered-source/modules/installed-kao.exe/latest.json')
    latest = json.loads(latest_path.read_text())
    assert latest['state'] == 'export_verified' and latest['input_sha256'] == EXE_SHA
    export = Path(latest['attempt_path'])/'export'
    with (export/'references.tsv').open() as f:
        references = list(csv.DictReader(f, delimiter='\t'))
    names = {
        0x4de794: 'world/textures/8bit/%s.pt',
        0x4de510: '362',
        0x4da788: '722',
    }
    constants = {f'{k:08x}': cstring(binary, k) for k in names}
    assert all(constants[f'{k:08x}'].lower() == v.lower() for k, v in names.items()), constants
    incoming = {addr: [r for r in references if r['to'] == addr] for addr in ('00494050','00401159','00496410','00402c2a','0055af68')}
    assert [(r['from'], r['type']) for r in incoming['00494050']] == [('00401159','UNCONDITIONAL_JUMP')]
    assert {(r['from'],r['from_function'],r['type']) for r in incoming['00401159']} == {
        ('00454d92','004549c0','UNCONDITIONAL_CALL'),
        ('0049644d','00496410','UNCONDITIONAL_CALL'),
        ('004a02b3','0049ffc0','UNCONDITIONAL_CALL')}
    assert [(r['from'],r['type']) for r in incoming['00496410']] == [('00402c2a','UNCONDITIONAL_JUMP')]
    assert [(r['from'],r['from_function'],r['type']) for r in incoming['00402c2a']] == [('00492fbe','00492d00','UNCONDITIONAL_CALL')]
    assert {r['from_function'] for r in incoming['0055af68']} == {'0045b770','0049ffc0'}

    maps, descriptors, definitions, selected = [], [], [], collections.defaultdict(list)
    with a.pak.open('rb') as f, mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ) as pak:
        pak_hash = sha(pak)
        members = pak_members(pak)
        member_map = {name.lower(): (name, offset, size) for name, offset, size in members}
        def member(name):
            original, offset, size = member_map[name.lower()]
            raw = pak[offset:offset+size]
            extracted = Path('extracted')/original.lower()
            assert extracted.is_file() and sha(extracted.read_bytes()) == sha(raw), original
            return raw, {'path': original, 'offset': offset, 'bytes': size, 'sha256': sha(raw), 'extractedMatches': True}
        for name, offset, size in members:
            if name.lower().endswith('.pt'):
                raw, record = member(name)
                pt = read_procedural(raw, name)
                record.update({k:pt[k] for k in ('mode','width','height','supported')})
                descriptors.append(record)
            # Scan the prefix of EVERY archive member, not just expected filenames.
            if pak[offset:offset+4] == b'T8LM':
                raw, record = member(name)
                assert struct.unpack_from('<I',raw,4)[0] == 70 and raw[8:12] == b'TEXN'
                count = struct.unpack_from('<I',raw,12)[0]
                assert raw[16+count*16:20+count*16] == b'smpl'
                textures = []
                for i in range(count):
                    n,w,h,alpha,kind,res = struct.unpack_from('<8sHHBBH',raw,16+i*16)
                    n = n.split(b'\0')[0].decode('cp1252').lower()
                    assert kind in (0,1,2)
                    textures.append({'index':i,'name':n,'kind':kind,'width':w,'height':h,'alpha':alpha})
                    if kind == 2: selected[n].append({'owner':'map','path':name,'textureIndex':i})
                record.update(textureCount=count, textures=textures)
                maps.append(record)
            if name.lower().endswith('/misc.def'):
                raw, record = member(name)
                lines = decode_text(raw).decode('cp1252').splitlines()
                # Match native first-key lookup; retain every relevant line to reveal duplicates.
                sea = [{'line':i+1,'key':line.split('=',1)[0].strip().lower(),'value':line.split('=',1)[1].strip()}
                       for i,line in enumerate(lines) if '=' in line and line.split('=',1)[0].strip().lower() in ('sea.enable','sea.texname')]
                props = {}
                for line in sea: props.setdefault(line['key'],line['value'])
                enable = props.get('sea.enable','0')
                assert enable in ('0','1'), (name,enable)
                texture = props.get('sea.texname',constants['004da788']).lower()
                record.update(seaLines=sea, seaEnabled=enable=='1', selectedTexture=texture, usesDefaultTexture='sea.texname' not in props)
                definitions.append(record)
                if enable == '1':selected[texture].append({'owner':'sea','path':name,'defaultTexture':'sea.texname' not in props})
        selected[constants['004de510']].append({'owner':'shield','callSite':'00492fbe','argumentAddress':'004de510'})
        desc_by_name = {Path(d['path']).stem.lower():d for d in descriptors if d['path'].lower().startswith('world/textures/8bit/')}
        loaded = [{'name':n,'mode':desc_by_name[n]['mode'],'descriptor':desc_by_name[n]['path'],'owners':owners} for n,owners in sorted(selected.items())]
        mode0 = [d['path'] for d in descriptors if d['mode']==0]
        assert len(mode0)==4 and all(d['mode']==1 for d in loaded)
        mode0_names = {Path(p).stem.lower() for p in mode0}
        any_map_kind = [{'map':m['path'],'texture':t} for m in maps for t in m['textures'] if t['name'] in mode0_names]
        assert not any_map_kind
        # The installed directory contains no loose map/config/PT override of the PAK.
        overrides = [str(p) for p in a.pak.parent.rglob('*') if p.is_file() and p != a.pak and p.suffix.lower() in ('.pt','.def','.bin','.pak')]
        assert not overrides, overrides
        preserved = sha(pak) == pak_hash
    inputs = [exe, latest_path, export/'references.tsv', export/'calls.tsv']
    for address in ('00494050','004549c0','00496410','00492d00','0049ffc0','0045b770','00473140','00494c00'):
        inputs += [export/'functions'/f'{address}.c',export/'assembly'/f'{address}.asm']
    inputs += [Path(__file__),Path('tools/kao_formats.py')]
    report = {
        'schema':1,
        'scope':'Static procedural-owner closure for the supplied Windows executable and original installed PAK; no game execution, product edit, or proof for modified content',
        'result':'No shipped owner selects mode0 through the recovered procedural loader. The four mode0 descriptors are present in the archive but are unreferenced by every shipped map TEXN list, enabled sea configuration, and fixed shield owner.',
        'originalPak':{'path':str(a.pak),'bytes':a.pak.stat().st_size,'sha256':pak_hash,'memberCount':len(members),'preservedBeforeAfter':preserved,'looseContentOverrides':overrides},
        'inputs':[file_record(p) for p in inputs],
        'native':{
            'constants':constants,'incomingReferences':incoming,
            'mapOwner':'004549c0 reads every TEXN entry; only kind2 sets flag2 and calls494050 at454d92. Kind0/1 use separate static/animated loaders.',
            'shieldOwner':'496410 forwards its second argument to494050; only caller492d00 pushes literal362 at492fb4 before call492fbe. particle/shield/shield.pt is therefore not the selected shield descriptor.',
            'seaOwner':'45b770 copies default722 then reads sea.enable and sea.texname from misc configuration.49ffc0 only calls494050 when55ad34 is nonzero, using55af68. All recovered references to that name buffer belong to those two functions.',
            'kernelSelection':'494050 reads the PT structure unchanged, selects946d0 only for mode1 or94980 otherwise;494c00 repeats that choice for registered active textures. The mode0 kernel remains real engine functionality despite no shipped selector.',
            'referenceBoundary':'Final recovered references show no DATA/address-escape reference to494050 or its thunk, nor to496410 or its thunk. This is static call-chain evidence, not a general proof against unknown computed-address calls, arbitrary memory writes, mods or corrupted input.'
        },
        'counts':{'mapHeaders':len(maps),'windowsMaps':sum(m['path'].lower().endswith('map-win.bin')for m in maps),'dcMaps':sum(m['path'].lower().endswith('map-dc.bin')for m in maps),'textureDescriptors':sum(m['textureCount']for m in maps),'proceduralMapReferences':sum(len([t for t in m['textures']if t['kind']==2])for m in maps),'miscDefinitions':len(definitions),'enabledSeaDefinitions':sum(d['seaEnabled']for d in definitions),'allProceduralResources':len(descriptors),'worldProceduralResources':len(desc_by_name),'mode0Resources':len(mode0),'selectedUniqueNames':len(loaded)},
        'mode0Resources':mode0,'mode0ReferencesInAnyMapTextureKind':any_map_kind,
        'selectedProceduralTextures':loaded,'proceduralResources':descriptors,'maps':maps,'miscDefinitions':definitions,
        'additionalCoverageNote':'The prior eight-descriptor water kernel sample omits pw-6 and p-morze, selected by shipped intro and outro maps. Both are mode1. This report verifies their reachability and bytes, not their pixel output.',
        'limits':['All maps, including cinematics and unused authored map directories, are scanned; selection is a conservative superset of ordinary campaign reachability.','The four authored mode0 resources remain unsupported by the port. This does not establish a broken shipped scene, and does not justify removing their preserved assets.','This audit does not exercise native mode0 animation, reconstruct its random/diffusion kernel, or claim runtime/full-scene parity.'],
    }
    assert preserved
    with a.output.open('x') as f: json.dump(report,f,indent=2);f.write('\n')
    print(json.dumps({'output':str(a.output),'sha256':sha(a.output.read_bytes()),'counts':report['counts'],'selected':[r['name']for r in loaded],'mode0':mode0}))

if __name__ == '__main__':main()
