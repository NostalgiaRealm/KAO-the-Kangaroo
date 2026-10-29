"""Format, corpus and adversarial boundary tests; run python3 -m unittest discover -s tests."""
import json, math, struct, subprocess, sys, tempfile, unittest, wave
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from kao_formats import Reader,FormatError,pak_members,decode_text,read_level,read_model,read_camera,read_savegame,camera_matrix,pose_vertices,read_procedural,read_sound_events,read_wave_metadata
ROOT=Path(__file__).resolve().parents[1]
class ArchiveTests(unittest.TestCase):
    def fixture(self,name='test/file',offset=0,size=3):return b'abc'+struct.pack('<80sII',name.encode(),offset,size)+struct.pack('<II4s',1,3,b'T8FM')
    def test_complete_member(self):self.assertEqual(pak_members(self.fixture()),[('test/file',0,3)])
    def test_unsafe_paths_rejected(self):
        for p in ('../bad','/absolute','C:\\file','a/../../bad'):
            with self.subTest(p=p),self.assertRaises(FormatError):pak_members(self.fixture(p))
    def test_out_of_range(self):
        with self.assertRaises(FormatError):pak_members(self.fixture(size=99))
    def test_truncated(self):
        with self.assertRaises(FormatError):Reader(b'a').read(2)
    def test_authored_camera_truncation(self):
        for count in (0,17,19,41,42,111):
            with self.subTest(count=count),self.assertRaises(FormatError):read_savegame(bytes(count))
        self.assertNotIn('authoredCamera',read_savegame(bytes(18)))
    def test_native_text_transform(self):
        plain=b'LEVEL.01\n';prev=0x12;c=[]
        for i,b in enumerate(plain):prev=((b+prev)&255)^b'tate'[i%4];c.append(prev)
        self.assertEqual(decode_text(bytes(c)),plain)
    def test_camera_identity_axes(self):
        m=camera_matrix([0,0,0,0,0,1,2,3]);self.assertEqual(m[12:15],[1,3,-2])
        # World-to-view matrix is a proper rotation after both handedness changes.
        rows=[m[i:i+3] for i in (0,4,8)]
        for row in rows:self.assertAlmostEqual(sum(x*x for x in row),1)
        a,b,c=rows;det=a[0]*(b[1]*c[2]-b[2]*c[1])-a[1]*(b[0]*c[2]-b[2]*c[0])+a[2]*(b[0]*c[1]-b[1]*c[0]);self.assertAlmostEqual(det,1)
    def test_model_group_word_and_reversal(self):
        groups=[[[0,0,0]] for _ in range(257)];groups[256]=[[2,3,4]]
        obj={'name':'part','groups':groups}
        self.assertEqual(pose_vertices([obj],[[0,129,0,0,0,10,0,0]]),[[8,-4,3]])
        point=pose_vertices([obj],[[0,1,0,0,16384,0,0,0]])[0]
        for actual,expected in zip(point,[-3,4,-2]):self.assertAlmostEqual(actual,expected,places=5)
    def test_sound_reference_frames_and_overwrite(self):
        motions=[{'name':'run','frameCount':15}]
        events,warnings=read_sound_events('run 10/20 first\n#0 7/15 second\nmtn#0000 0/15 start\nrun 15/15 invalid',motions,'charact/')
        self.assertEqual([(v['frame'],v['sample']) for v in events],[(7,'charact/second'),(0,'charact/start')]);self.assertEqual(len(warnings),1)
class AudioTests(unittest.TestCase):
    def test_stereo_plane_and_low_nibble_order(self):
        with tempfile.TemporaryDirectory() as td:
            td=Path(td);exe=td/'decode';subprocess.run(['cc','-O2','-std=c99',str(ROOT/'tools/adp_decode.c'),'-o',str(exe)],check=True)
            # First channel +7 nibble followed +1; other channel -7 then -1.
            src=td/'test.adp';dst=td/'test.wav';src.write_bytes(b'tadp'+struct.pack('<I',1)+bytes([0x17,0x9f]));subprocess.run([str(exe),str(src),str(dst)],check=True)
            with wave.open(str(dst)) as w:
                self.assertEqual((w.getframerate(),w.getnchannels(),w.getnframes()),(44100,2,2));self.assertEqual(struct.unpack('<4h',w.readframes(2)),(11,-11,17,-17))
class PreparedCorpusTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        if not (ROOT/'public/assets/manifest.json').exists():raise unittest.SkipTest('Prepare owned assets first')
        cls.manifest=json.loads((ROOT/'public/assets/manifest.json').read_text())
    def test_hero_object_parent_indices_preserve_original_header_dword(self):
        raw=(ROOT/'extracted/charact/denis.win/output.bin').read_bytes();parsed=read_model(raw);prepared=json.loads((ROOT/'public/assets/models/charact/denis.win/output.bin.json').read_text())
        for i,(source,export) in enumerate(zip(parsed['objects'],prepared['objects'])):
            parent=struct.unpack_from('<i',raw,76+i*44+40)[0]
            self.assertEqual(source['parentIndex'],parent);self.assertEqual(export['parentIndex'],parent)
            self.assertTrue(parent==-1 or 0<=parent<i)
    def test_all_maps_consumed(self):
        paths=list((ROOT/'extracted').rglob('map-win.bin'));self.assertEqual(len(paths),65)
        for p in paths:
            with self.subTest(p=p):self.assertEqual(read_level(p.read_bytes(),str(p))['sourceBytesConsumed'],p.stat().st_size)
    def test_world_display_flags_and_strip_alpha_preserve_source_bytes(self):
        # Independently inspect recorded source offsets, including additive,
        # multiply, alpha and opaque double-sided blocks in the shipped maps.
        modes=set();partial=0
        for p in (ROOT/'extracted').rglob('map-win.bin'):
            raw=p.read_bytes();scene=read_level(raw,str(p))
            for part in scene['meshes']:
                texture,info=struct.unpack_from('<HH',raw,part['displaySourceOffset'])
                self.assertEqual((part['texture'],part['rawDisplayInfo']),(texture,info))
                self.assertEqual(part['blendMode'],(info>>1)&3);self.assertEqual(part['doubleSided'],bool(info&1));self.assertNotIn('opacity',part)
                self.assertEqual(len(part['strips']),info>>3);self.assertEqual(len(part['alphaBytes']),len(part['positions'])//3)
                self.assertEqual(sum(strip['count'] for strip in part['strips']),len(part['indices']))
                modes.add((part['displayPass'],part['blendMode'],part['doubleSided']))
                for strip in part['strips']:
                    n,alpha=struct.unpack_from('<BB',raw,strip['sourceOffset'])
                    self.assertEqual((strip['vertexCount'],strip['alpha']),(n,alpha))
                    self.assertEqual(part['alphaBytes'][strip['vertexStart']:strip['vertexStart']+n],[alpha]*n)
                    partial+=alpha!=255
        self.assertTrue({(0,0,False),(0,0,True),(1,1,False),(1,2,False),(1,2,True),(1,3,False)}.issubset(modes));self.assertGreater(partial,1000)
        level=read_level((ROOT/'extracted/world/level.04/map-win.bin').read_bytes())
        canopy=next(part for part in level['meshes'] if part['displaySourceOffset']==69010)
        self.assertEqual((canopy['name'],canopy['rawDisplayInfo'],canopy['blendMode'],canopy['doubleSided']),('temp1',69,2,True))
        self.assertEqual({s['alpha'] for s in canopy['strips']},{182})
    def test_authored_camera_state_and_source_fixture(self):
        reference=json.loads((ROOT/'evidence/reference/camera-level01-authored-state.json').read_text());state=read_savegame((ROOT/reference['source']).read_bytes())['authoredCamera']
        self.assertEqual({k:state[k]for k in reference['camera']},reference['camera']);self.assertEqual(state['sourceSha256'],reference['sha256'])
        saves=list((ROOT/'extracted/world').rglob('savegame.bin'));self.assertEqual(len(saves),53)
        for p in saves:
            with self.subTest(p=p):
                parsed=read_savegame(p.read_bytes(),p.relative_to(ROOT/'extracted').as_posix());scene=json.loads((ROOT/'public/assets/scenes'/(p.parent.relative_to(ROOT/'extracted/world').as_posix()+'.json')).read_text())
                self.assertEqual(scene['authoredCamera'],parsed['authoredCamera']);self.assertEqual(scene['spawn'],parsed['spawn']);self.assertEqual(parsed['authoredCamera']['sourceOffset'],42)
    def test_environment_uv_indices_preserve_original_display_vertices(self):
        owners=set();parts=0
        for info in self.manifest['scenes']:
            raw=(ROOT/'extracted'/info['source']).read_bytes();scene=json.loads((ROOT/'public/assets'/info['url'].removeprefix('/assets/')).read_text())
            collisions={c['sourceOffset']:c for c in scene['collisions']}
            for part in scene['meshes']:
                if not part['flags']&16:continue
                parts+=1;owners.add((info['id'],part['sourceOffset']));expected=[]
                for strip in part['strips']:
                    n=raw[strip['sourceOffset']]
                    expected.extend(struct.unpack_from('<H',raw,strip['sourceOffset']+2+i*6)[0]for i in range(n))
                self.assertEqual(part['sourceIndices'],expected)
                positions=collisions[part['sourceOffset']]['positions']
                self.assertEqual(part['positions'],[value for index in expected for value in positions[index*3:index*3+3]])
        self.assertEqual(len(owners),150);self.assertEqual(parts,160)
    def test_all_model_indices_and_consumption(self):
        count=0
        for p in (ROOT/'extracted').rglob('*'):
            if p.suffix not in ('.bin','.msh'):continue
            d=p.read_bytes()
            if d[:4]!=b'T83d':continue
            with self.subTest(p=p):
                m=read_model(d,str(p));self.assertEqual(m['sourceBytesConsumed'],len(d));self.assertTrue(all(i<len(m['mesh']['positions'])//3 for i in m['mesh']['indices']));count+=1
                self.assertEqual(m['modelFlags'],struct.unpack_from('<I',d,8)[0])
                vertices=sum(o['vertexCount'] for o in m['objects']);self.assertEqual(len(m['mesh']['sourcePositions']),vertices*3)
                self.assertTrue(all(0<=i<vertices for face in m['normalFaces'] for i in face))
        self.assertEqual(count,303)
    def test_root_motion_fixture(self):
        p=ROOT/'extracted/charact/denis.win/output.bin';m=read_model(p.read_bytes());run=next(x for x in m['motions'] if x['name']=='run');self.assertAlmostEqual(run['rootMotion'][0][1],-6.66261434555,places=5)
        stop=next(x for x in m['motions'] if x['name']=='stop');v=pose_vertices(m['objects'],stop['keys'][0]);self.assertGreater(max(x[1] for x in v),100);self.assertLess(min(x[1] for x in v),1)
    def test_procedural_corpus_and_native_water_fields(self):
        all_pt=[read_procedural(p.read_bytes(),str(p)) for p in (ROOT/'extracted/world/textures/8bit').glob('*.pt')]
        self.assertEqual(len(all_pt),20);self.assertEqual(sum(p['supported'] for p in all_pt),16)
        p=read_procedural((ROOT/'extracted/world/textures/8bit/720.pt').read_bytes())
        self.assertEqual((p['width'],p['height'],p['speed']),(128,128,46));self.assertEqual(p['amplitude'],[7,5]);self.assertEqual(p['frequency'],[1,1]);self.assertEqual(len(p['paletteRGB']),768)
    def test_native_moving_object_placement_and_tangents(self):
        s=read_level((ROOT/'extracted/world/level.01/map-win.bin').read_bytes());m=next(x for x in s['motionObjects'] if x['name']=='stalaktyt1')
        self.assertEqual(m['position'],[-1617,201,-760]);self.assertEqual(m['tracks'][0]['frameCount'],20)
        self.assertEqual(m['tracks'][0]['positionMode'],1);self.assertTrue(m['tracks'][0]['loop'])
        self.assertTrue(any(x.get('motionId')==m['id'] for x in s['meshes']));self.assertTrue(any(x.get('motionId')==m['id'] for x in s['collisions']))
        # Loop tangents are recomputed by the native loader, not stored as nonzero floats.
        rock=next(x for x in s['motionObjects'] if x['name']=='skala_02')
        self.assertAlmostEqual(rock['tracks'][0]['positionKeys'][1]['incoming'][1],-307.125)
        sound=next(x for x in s['soundObjects'] if x['name']=='stalaktyt1')
        self.assertEqual((sound['sample'],sound['near'],sound['far']),('stalakty',500,1000));self.assertTrue(sound['local'])
        state=next(x for x in s['objectStates'] if x['name']=='stalaktyt1');self.assertEqual(state['id'],m['id']);self.assertTrue(state['local']);self.assertEqual(len(state['bounds']['min']),3)
        self.assertEqual(state['damage'],20)
        source=(ROOT/'extracted/world/level.01/map-win.bin').read_bytes()
        for part in s['collisions']:
            self.assertEqual(part['damage'],struct.unpack_from('<I',source,part['sourceOffset']+4)[0])
            self.assertEqual(part['types'],[x&0xbfff for x in part['typesRaw']])
            self.assertEqual(len(part['planes']),len(part['indices'])//3)
            self.assertEqual(len(part['faceIndices']),len(part['planes']))
            for tri,face in enumerate(part['faceIndices']):
                self.assertIn(len(part['polygons'][face]),(3,4))
                self.assertTrue(set(part['indices'][tri*3:tri*3+3]).issubset(part['polygons'][face]))
    def test_sea_textures_independent_of_map_materials(self):
        from PIL import Image
        self.assertEqual(set(self.manifest['seaTextures']),{'722','926'})
        for name,descriptor in self.manifest['seaTextures'].items():
            source=ROOT/'extracted'/descriptor['source'];native=read_procedural(source.read_bytes());palette=native.pop('paletteRGB')
            prepared=descriptor['procedural'];self.assertEqual(prepared['mode'],1)
            self.assertEqual((prepared['width'],prepared['height']),(native['width'],native['height']))
            bmp=Image.open(ROOT/f'extracted/world/textures/8bit/{name}.bmp');bmp.putpalette(palette)
            png=Image.open(ROOT/'public'/prepared['baseUrl'].lstrip('/'));self.assertEqual(png.tobytes(),bmp.convert('RGBA').tobytes())
            record=next(r for r in self.manifest['records'] if r['source']==descriptor['source'])
            self.assertIn(prepared['baseUrl'].removeprefix('/assets/'),record['outputs'])
    def test_original_sound_cues_loops_and_font_metrics(self):
        model=json.loads((ROOT/'public/assets/models/charact/denis.win/output.bin.json').read_text())
        run=[(x['frame'],x['sample']) for x in model['soundEvents'] if x['motion']=='run']
        self.assertEqual(run,[(0,'charact/steps3'),(8,'charact/steps2')])
        asset=next(x for x in self.manifest['audio'] if x['source']=='waves.win/amb1l1.wav')
        self.assertTrue(asset['loop']);self.assertEqual(asset['sourceLoopStart'],0)
        self.assertEqual(read_wave_metadata((ROOT/'extracted'/asset['source']).read_bytes())['sourceLoopEnd'],186878)
        self.assertEqual((self.manifest['fontGlyphs']['1']['left'],self.manifest['fontGlyphs']['1']['advance']),(14,18))
    def test_native_sky_padding_and_pickup_key(self):
        from PIL import Image
        raw=Image.open(ROOT/'extracted/misc/sky/alladyn.bmp').convert('RGBA');atlas=Image.open(ROOT/'public/assets/images/misc/sky/alladyn.bmp.sky.png')
        self.assertEqual(atlas.size,(256,256))
        for y in (0,63,127):
            self.assertEqual(atlas.getpixel((0,y)),raw.getpixel((497,y)));self.assertEqual(atlas.getpixel((3,y)),raw.getpixel((0,y)));self.assertEqual(atlas.getpixel((253,y)),raw.getpixel((250,y)))
            self.assertEqual(atlas.getpixel((3,y+128)),raw.getpixel((250,y)));self.assertEqual(atlas.getpixel((253,y+128)),raw.getpixel((0,y)))
        for kind in ('0','1','4','6'):
            entry=self.manifest['pickupTextures'][kind];self.assertEqual(entry['width'],32 if kind in ('0','4') else 64)
            image=Image.open(ROOT/'public'/entry['frames'][0]['url'].lstrip('/')).convert('RGBA')
            pixels=image.get_flattened_data() if hasattr(image,'get_flattened_data') else image.getdata()
            self.assertTrue(any(a==0 for r,g,b,a in pixels));self.assertFalse(any(r==g==b==0 and a for r,g,b,a in pixels))
    def test_character_alpha_texture_mode(self):
        from PIL import Image
        for name in ('motyl1','motyl2'):
            source=f'charact/{name}/output.bin';model=json.loads((ROOT/'public/assets/models'/(source+'.json')).read_text())
            self.assertEqual(model['nativeTextureMode'],1);self.assertEqual(model['textureColorKey'],[0,0,0]);self.assertEqual(self.manifest['models'][source]['texture'],model['texture'])
            raw=Image.open(ROOT/f'extracted/charact/{name}/texture.bmp').convert('RGBA');prepared=Image.open(ROOT/'public'/model['texture'].lstrip('/')).convert('RGBA')
            raw_pixels=list(raw.get_flattened_data());pixels=list(prepared.get_flattened_data())
            self.assertEqual(pixels,[(r,g,b,0 if r==g==b==0 else a) for r,g,b,a in raw_pixels]);self.assertEqual(sum(p[3]==0 for p in pixels),1901)
            original=Image.open(ROOT/f'public/assets/images/charact/{name}/texture.bmp.png').convert('RGBA');self.assertEqual(list(original.get_flattened_data()),raw_pixels)
    def test_runtime_assets_present(self):
        m=self.manifest;self.assertEqual(len(m['scenes']),65);self.assertEqual(len(m['models']),303)
        for s in m['scenes']:
            data=json.loads((ROOT/'public'/s['url'].lstrip('/')).read_text())
            for t in data['textures']:
                self.assertTrue(t['url']);self.assertTrue((ROOT/'public'/t['url'].lstrip('/')).is_file(),t['url'])
        self.assertEqual(len(m['audio']),363);self.assertEqual(len(m['videos']),2)
    def test_music_samples_match_source(self):
        for q in self.manifest['audio']:
            if 'samples' not in q:continue
            with wave.open(str(ROOT/'public'/q['url'].lstrip('/'))) as w:
                self.assertEqual(w.getnframes(),q['samples']);self.assertEqual(w.getnchannels(),q['channels']);self.assertEqual(w.getframerate(),q['sampleRate'])
if __name__=='__main__':unittest.main()
