import copy,json,sys,tempfile,unittest
from pathlib import Path
from PIL import Image
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'tools'))
from prepare_assets import prepare_animated_world_texture
from refresh_animated_world_textures import original_bmp_rgba
from kao_formats import FormatError

class AnimatedWorldPreparation(unittest.TestCase):
    def setUp(self):
        self.raw=ROOT/'extracted';self.out=ROOT/'public/assets'
        manifest=json.loads((self.out/'manifest.json').read_text())
        self.records={r['source']:r for r in manifest['records']};self.index={n.lower():n for n in self.records}
        self.textures={}
        for path in (self.out/'scenes').rglob('*.json'):
            for t in json.loads(path.read_text())['textures']:
                if t.get('type')==1:self.textures[(t['name'],t['transparent'])]=t
    def test_all_five_authored_animations_use_native_pixels_and_original_schedule(self):
        self.assertEqual(len(self.textures),5);count=0
        with tempfile.TemporaryDirectory() as temp:
            for original in self.textures.values():
                t=copy.deepcopy(original);frames=prepare_animated_world_texture(self.raw,Path(temp),self.index,t,self.records)
                self.assertEqual(t['animation'],original['animation'])
                for frame in frames:
                    rel=frame['url'].removeprefix('/assets/');src=rel.removeprefix('images/').removesuffix('.keyed.png').removesuffix('.png')
                    size,pixels=original_bmp_rgba((self.raw/src).read_bytes(),t['transparent'])
                    generated=Image.open(Path(temp)/rel).convert('RGBA');current=Image.open(self.out/rel).convert('RGBA')
                    self.assertEqual(generated.size,size);self.assertEqual(generated.tobytes(),pixels);self.assertEqual(current.tobytes(),pixels);count+=1
        self.assertEqual(count,69)
    def test_tga_cannot_substitute_for_missing_native_bmp(self):
        t=copy.deepcopy(self.textures[('1146',True)]);index=dict(self.index)
        self.assertIn('world/textures/8bit/1146-00.tga',index)
        del index['world/textures/8bit/1146-00.bmp']
        with tempfile.TemporaryDirectory() as temp:
            with self.assertRaisesRegex(FormatError,'Missing native animated BMP'):
                prepare_animated_world_texture(self.raw,Path(temp),index,t,self.records)
            self.assertEqual(list(Path(temp).rglob('*')),[])

if __name__=='__main__':unittest.main()
