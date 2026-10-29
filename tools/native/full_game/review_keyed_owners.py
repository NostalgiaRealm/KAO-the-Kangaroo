#!/usr/bin/env python3
"""Source-bound keyed-owner inventory plus four original blend-state calls.

No product changes, game launch, process attachment or old fixture reruns.
The composite blend result is an explicit fixed-function equation, not a
claim to have rasterized the native butterfly or completed campaign checks.
"""
import argparse
import collections
import hashlib
import json
from pathlib import Path
import struct

import pefile
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP, UC_X86_REG_EIP, UC_X86_REG_EAX

ROOT = Path(__file__).resolve().parents[3]
SHA = '7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f'
sha = lambda p: hashlib.sha256(p.read_bytes()).hexdigest()
load = lambda p: json.loads((ROOT / p).read_text())


def blend_calls(binary):
    pe = pefile.PE(str(binary))
    u = Uc(UC_ARCH_X86, UC_MODE_32)
    u.mem_map(0x10000000, (pe.OPTIONAL_HEADER.SizeOfImage + 4095) & ~4095)
    u.mem_write(0x10000000, pe.get_memory_mapped_image())
    u.mem_map(0x20000000, 0x20000)
    def put(a, *v): u.mem_write(a, struct.pack('<'+'I'*len(v), *v))
    def get(a, n): return list(struct.unpack('<'+'I'*n, u.mem_read(a, n*4)))
    device, table, stub, stack, stop = 0x20001000, 0x20002000, 0x20003000, 0x20018000, 0x20000000
    put(device, table); put(0x100bed48, device)
    put(table+0x58, stub); put(table+0xa0, stub+0x20); put(table+0x98, stub+0x40)
    calls = []
    methods = {stub: ('SetRenderState', 3), stub+0x20: ('SetTextureStageState', 4), stub+0x40: ('SetTexture', 3)}
    for addr, (_, count) in methods.items(): u.mem_write(addr, bytes((0xc2, count*4, 0)))
    def hook(uc, addr, size, unused):
        if addr in methods:
            name, count = methods[addr]
            calls.append({'method': name, 'args': get(uc.reg_read(UC_X86_REG_ESP)+4, count)[1:]})
            uc.reg_write(UC_X86_REG_EAX, 0)
    u.hook_add(UC_HOOK_CODE, hook)
    def call(addr, *args):
        calls.clear(); put(stack, stop, *args); u.reg_write(UC_X86_REG_ESP, stack)
        u.emu_start(addr, stop, count=20000, timeout=1000000)
        assert u.reg_read(UC_X86_REG_EIP) == stop
        return list(calls)
    put(0x10025e10, 0)
    initialization = call(0x100054f0)
    assert [c['args'] for c in initialization if c['method']=='SetTextureStageState'][:3] == [[0,6,0],[0,4,4],[0,5,2]]
    rows = []
    for mode, factors in enumerate(((0,2,1),(1,2,2),(1,5,6),(1,1,3))):
        put(0x100de144+5*4, 0xffffffff)
        trace = call(0x10005760, 5, mode)
        states = {c['args'][0]:c['args'][1] for c in trace if c['method']=='SetRenderState'}
        assert tuple(states[n] for n in (27,19,20)) == factors
        assert not any(c['method']=='SetTextureStageState' for c in trace)
        rows.append({'mode': mode, 'calls': trace, 'blendEnableSrcDst': list(factors), 'alphaStageUnchanged': True})
    return {'initialization': initialization, 'modes': rows, 'method': 'Original100054f0/10005760 instructions; only COM calls use callee-popping stdcall stubs.'}


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--output', type=Path, default=ROOT/'evidence/native/keyed-owner-policy-review-20261026.json')
    args = ap.parse_args()
    assert not args.output.exists(), 'Never overwrite retained evidence'
    binary = ROOT/'recovered-source/inputs/installed-rdx6f.dll/rdx6f.dll'
    assert sha(binary) == SHA
    manifest = load('public/assets/manifest.json')
    source_records = {x['source']: x for x in manifest['records']}
    world, boards, characters, skies, assets, scene_hashes = [], [], [], [], set(), []
    frame_source_mismatches = []
    script_alpha = []
    for entry in manifest['scenes']:
        path = ROOT/'public'/entry['url'].lstrip('/')
        d = json.loads(path.read_text())
        scene_hashes.append({'scene':entry['id'], 'path':str(path.relative_to(ROOT)), 'sha256':sha(path)})
        for i,t in enumerate(d['textures']):
            if not t['transparent']: continue
            for url in [t['url']]+[x['url'] for x in t.get('animation',{}).get('frames',[])]:
                if url.endswith('.keyed.png'): assets.add(url[len('/assets/images/'):-len('.keyed.png')])
            if t['type']==1:
                for frame in t['animation']['frames']:
                    prepared=frame['url'][len('/assets/images/'):].removesuffix('.keyed.png').removesuffix('.png')
                    expected=str(Path(prepared).with_suffix('.bmp'))
                    assert (ROOT/'extracted'/expected).is_file()
                    assets.add(expected)
                    if prepared!=expected:
                        frame_source_mismatches.append({'scene':entry['id'],'texture':t['name'],'preparedSource':prepared,'nativeSource':expected,
                                                        'nativeLoader':'004549c0 ->00454590(param5=1) ->00453440(format0 indexedBMP)'})
        for mesh in d['meshes']:
            if mesh['texture']&0x8000: continue
            t = d['textures'][mesh['texture']]
            if not t['transparent']: continue
            assert not t.get('procedural')
            # Static TGA overrides the map key flag and selects mode2. Animated
            # records instead select indexedBMP in454590, even if aTGA also ships.
            if t['type']==0 and '.tga.png' in t['url']: continue
            world.append({'scene':entry['id'], 'name':mesh['name'], 'kind':mesh['kind'], 'sourceOffset':mesh['sourceOffset'],
                          'texture':t['name'], 'blendMode':mesh['blendMode'], 'pass':mesh['displayPass'],
                          'stripAlphaCounts':dict(collections.Counter(x['alpha'] for x in mesh['strips']))})
        for i,b in enumerate(d['billboards']):
            if b['texture']&0x8000: continue
            if not d['textures'][b['texture']]['transparent']: continue
            boards.append({'scene':entry['id'], 'index':i, 'texture':d['textures'][b['texture']]['name'],
                           'blendMode':b['unknown'][1]&255, 'alpha':b['unknown'][1]>>8})
        for i,e in enumerate(d['enemies']):
            if e['id'] in ('motyl1','motyl2'):
                characters.append({'scene':entry['id'], 'index':i, 'model':e['id'], 'name':e['enemyname'], 'position':e['position'],
                                   'enabledWin':e['enabledWin'], 'difficultyMask':e['difficultyMask'],
                                   'fadeMin':d['config'].get('enemies.mesh.blend.min','1024'), 'fadeMax':d['config'].get('enemies.mesh.blend.max','2048')})
        for key in ('sky.tex1alpha','sky.tex2alpha'):
            if str(d['config'].get(key,'0')).lower() not in ('0','f','false'):
                skies.append({'scene':entry['id'], 'key':key, 'value':d['config'][key]})
        for name,text in d.get('scripts',{}).items():
            if 'alpha' in text.lower(): script_alpha.append({'scene':entry['id'], 'script':name})
    models = []
    for source, entry in manifest['models'].items():
        if entry.get('nativeTextureMode') != 1: continue
        path = ROOT/'public'/entry['url'].lstrip('/')
        d = json.loads(path.read_text())
        models.append({'source':source, 'sha256':sha(path), 'alphaTextureDefinition':str(Path('decoded')/Path(source).parent/'enemy.def'),
                       'commandAlphas':sorted(set(x['alpha'] for x in d['commands'])), 'textureMode':1})
        assets.add(entry['texture'][len('/assets/images/'):-len('.keyed.png')])
    assert [x['source'] for x in models] == ['charact/motyl1/output.bin','charact/motyl2/output.bin']
    for d in manifest['pickupTextures'].values():
        for f in d['frames']: assets.add(f['url'][len('/assets/images/'):-len('.keyed.png')])
    assets.add('particle/bomb.bmp')
    bmp = []
    for source in sorted(assets):
        path = ROOT/'extracted'/source; b = path.read_bytes()
        assert sha(path) == source_records[source]['sha256']
        assert b[:2] == b'BM'
        offset = struct.unpack_from('<I',b,10)[0]
        width,height = struct.unpack_from('<ii',b,18)
        bits = struct.unpack_from('<H',b,28)[0]
        assert bits == 8 and width > 0 and height > 0
        stride = (width+3)&~3
        black = [b[54+i*4:57+i*4] == b'\0\0\0' for i in range(256)]
        pixels = [[black[b[offset+y*stride+x]] for x in range(width)] for y in range(height)]
        boundaries = sum(pixels[y][x]!=pixels[y][x+1] for y in range(height) for x in range(width-1))
        boundaries += sum(pixels[y][x]!=pixels[y+1][x] for y in range(height-1) for x in range(width))
        bmp.append({'source':source, 'sha256':sha(path), 'matchesPreparedPakRecord':True, 'bits':bits,
                    'size':[width,height], 'blackPixels':sum(map(sum,pixels)), 'adjacentKeyBoundaries':boundaries})
    prior_paths = ['evidence/native/keyed-alpha-audit-20261026.json','evidence/native/world-draw-order-emulated.json',
                   'evidence/native/character-fade-emulated.json','evidence/native/pickup-popups-emulated.json',
                   'evidence/native/authored-billboards-emulated.json','evidence/native/ballistic-hazards-emulated.json',
                   'evidence/reference/keyed-renderer32-20261026-a/report.json']
    receipts = {p:{'sha256':sha(ROOT/p)} for p in prior_paths}
    key = load(prior_paths[0]); order = load(prior_paths[1]); popups = load(prior_paths[3]); live = load(prior_paths[-1])
    assert live['status']=='captured' and live['ownedProcessExited'] and live['protectedAfter']['allUnchanged']
    assert live['renderer']['legacyHardwareColorKey']==0 and live['renderer']['keyedFormatFallback']==0
    assert live['renderer']['formats'][1]['surfacePixelFormat']['alphaMask']==0x8000
    assert live['renderer']['formats'][1]['surfacePixelFormat']['rgbBitCount']==16
    selected_character = [x for x in order['characters'] if x['ownerAlpha'] in (128,255) and not x['hasAlpha'] and not x['reflection']]
    selected_popup = [x for x in popups['cases'] if x['kind']=='random' and x['type']==0 and x['age'] in (0,31,62,200,250)]
    assert all(all(e[2]==0 for e in x['events'] if e[:2]==['state',5]) for x in selected_popup)
    packing = [x for x in key['keyPacking'] if x['formatFixture']=='A1R5G5B5' and x['mode']==1]
    upload = [x for x in key['priorDiffuseUpload']['cases'] if x['mode']==2 and x['input']>>24==128]
    assert upload and all(x['output'] == x['input'] for x in upload)
    assert any(x['rgb']==[255,255,255] and x['storedAlpha']==0 for x in packing)
    trace = blend_calls(binary)
    funcs = {'installed-kao.exe/attempt-0003':['0040fb60','00419260','0041a410','0043c040','0043cb50','004549c0','00454590','00485ee0','004860b0','00492d00','004960c0','004973e0'],
             'installed-rdx6f.dll/attempt-0002':['100054f0','10005680','10005760','10005d50','10005f50','100064e0','100069b0','10007070']}
    native = []
    for prefix, addresses in funcs.items():
        for address in addresses:
            p=ROOT/'recovered-source/modules'/prefix/'export/functions'/(address+'.c')
            native.append({'path':str(p.relative_to(ROOT)),'sha256':sha(p)})
    report = {'schema':1,'scope':__doc__,'toolSha256':sha(Path(__file__)), 'rendererSha256':SHA,
      'method':'Inventory reads and four new bounded DLL state5 executions; old model/packing/upload/fade receipts reused without rerunning.',
      'preparedSceneCount':len(scene_hashes),'sceneHashes':scene_hashes,'nativeFunctions':native,'priorEvidence':receipts,
      'keyedWorld':world,'keyedAuthoredBillboards':boards,'keyedCharacterModels':models,'keyedCharacterPlacements':characters,
      'enabledKeyedSkyProperties':skies,'literalAlphaScriptReferences':script_alpha,'keyedSourceImages':bmp,
      'preparedFrameSourceMismatches':frame_source_mismatches,
      'counts':{'keyedWorldBlocks':len(world),'worldByBlend':dict(collections.Counter(x['blendMode'] for x in world)),
                'authoredBillboards':len(boards),'billboardsByBlend':dict(collections.Counter(x['blendMode'] for x in boards)),
                'characterPlacements':len(characters),'characterScenes':len(set(x['scene'] for x in characters)),
                'keyedImages':len(bmp),'sourceBitmapBitCounts':sorted(set(x['bits'] for x in bmp))},
      'actualNative32Selection':{'menuSnapshot':live['menuSnapshot'],'renderer':live['renderer']},
      'newBlendStateExecution':trace,'retainedCharacterOwnerCases':selected_character,'retainedOpaqueSpritePopupCases':selected_popup,
      'retainedKeyPackingCases':packing,'retainedMode2DiffuseCases':upload,
      'deterministicComposite':{'scope':'Exact nonkey texel interior; fixed-function equation after executed original packing/upload/state and actual selected format. No native raster capture.',
         'sourceTextureAlpha':0,'uploadedDiffuseAlphaByte':128,'stageAlpha':0,'alphaTest':'0 <= 8/255 passes',
         'blendMode':2,'sourceFactor':0,'destinationFactor':1,'result':'Destination is unchanged for every nonkey interior texel throughout a partial butterfly fade; at255 owner switches to blend0 and RGB becomes visible.'},
      'recommendation':{'opaqueAndMultiply':'For verified mode1 owners retain filtered coverage C separately and discard when (1-C)*uploadedDiffuseAlpha >8/255. Preserve RGB precision.',
        'additive':'Use uploaded diffuse alpha1 for key comparison before native-additive forces fragment alpha1; retain its existing RGB byte conversion and ONE/ONE.',
        'blend2Section8':'Separate correction: test the key mask independently of fading opacity, then blend using source diffuse alpha, so a nonkey butterfly texel fades instead of vanishing. Register explicitly as an original defect correction.',
        'popupSprites':'Keep original forced255/blend0; these are NOT part of the blend2 defect.',
        'bomb':'Original mode0 still uses its descriptor alpha in key comparison; port currently forces bomb vertex alpha1, which must be considered when introducing the key hook.',
        'animated1146':'Original animated loader selects the shipped indexedBMP frames; preparation instead selected coexistingTGA frames for25worldblocks. Correct this separately before claiming their mode1 key coverage matches.',
        'nativeVisualNeeded':'Not necessary for the exact-zero composite proof. A matched native butterfly clip is useful corroboration, not a prerequisite to the narrowly registered source-proven correction.'},
      'limits':['No all-device claim: legacy hardware key and indexed32 uploads differ; this actual renderer selects neither.',
        'Prepared scene inventory is65 scene entries, not65 unique map binaries and not runtime reachability of every object.',
        'No authored keyed blend2 world block is present; dynamic world owner-alpha transitions are not excluded by this inventory.',
        'No literal alpha in shipped scene scripts is a narrow text observation, not proof excluding every computed gameplay transition.',
        'No screenshot pixel parity, exact filtered equality rounding, native butterfly fade image or campaign validation is claimed.',
        'Never quantize port textureRGB/framebuffer to the selected16bit formats; use full sourceRGB with separate key mask.']}
    assert sha(binary)==SHA
    with args.output.open('x') as f: json.dump(report,f,indent=2); f.write('\n')
    print(json.dumps({'path':str(args.output),'sha256':sha(args.output),'counts':report['counts']},indent=2))


if __name__=='__main__': main()
