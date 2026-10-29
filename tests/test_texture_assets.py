"""Focused shared texture preparation checks; no full extraction required."""
import json,sys,tempfile,unittest
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from prepare_assets import prepare_shared_model_textures
from kao_formats import FormatError
ROOT=Path(__file__).resolve().parents[1]

class SharedTextureTests(unittest.TestCase):
    def fixture(self,root):
        path=root/'models/bonus/3-active/output.bin.json';path.parent.mkdir(parents=True);path.write_text(json.dumps({'texture':None,'mesh':{'indices':[1,2,3]}}))
        image=root/'images/bonus/3-avail/texture.bmp.png';image.parent.mkdir(parents=True);image.write_bytes(b'fixture')
        return {'models':{'bonus/3-active/output.bin':{'url':'/assets/'+path.relative_to(root).as_posix()},'bonus/3-avail/output.bin':{'texture':'/assets/'+image.relative_to(root).as_posix()}}}
    def test_shared_checkpoint_texture_and_geometry_preserved(self):
        with tempfile.TemporaryDirectory()as directory:
            root=Path(directory);manifest=self.fixture(root)
            changed=prepare_shared_model_textures(root,manifest)
            self.assertEqual(changed,['models/bonus/3-active/output.bin.json'])
            model=json.loads((root/changed[0]).read_text())
            self.assertEqual(model['texture'],manifest['models']['bonus/3-avail/output.bin']['texture'])
            self.assertEqual(model['mesh'],{'indices':[1,2,3]})
            self.assertEqual(model['textureAlias']['owner'],'bonus/3-avail/output.bin')
    def test_missing_owner_is_an_error(self):
        with tempfile.TemporaryDirectory()as directory:
            root=Path(directory);manifest=self.fixture(root);manifest['models'].pop('bonus/3-avail/output.bin')
            with self.assertRaisesRegex(FormatError,'owner is unresolved'):prepare_shared_model_textures(root,manifest)
    def test_missing_shared_image_is_an_error(self):
        with tempfile.TemporaryDirectory()as directory:
            root=Path(directory);manifest=self.fixture(root);(root/'images/bonus/3-avail/texture.bmp.png').unlink()
            with self.assertRaisesRegex(FormatError,'image is missing'):prepare_shared_model_textures(root,manifest)
    def test_prepared_checkpoint_uses_real_available_checkpoint_image(self):
        root=ROOT/'public/assets';manifest=json.loads((root/'manifest.json').read_text())
        active=manifest['models']['bonus/3-active/output.bin'];available=manifest['models']['bonus/3-avail/output.bin']
        self.assertEqual(active['texture'],available['texture']);self.assertTrue((root/active['texture'].removeprefix('/assets/')).is_file())
        model=json.loads((root/active['url'].removeprefix('/assets/')).read_text());self.assertEqual(model['texture'],active['texture'])
    def test_prepared_windows_accessories_share_hero_texture(self):
        root=ROOT/'public/assets';manifest=json.loads((root/'manifest.json').read_text());owner=manifest['models']['charact/denis.win/output.bin']
        for kind in ['cosmos','bottle']:
            child=manifest['models'][f'charact/denis.win/{kind}/output.bin'];model=json.loads((root/child['url'].removeprefix('/assets/')).read_text())
            self.assertEqual(child['texture'],owner['texture']);self.assertEqual(model['texture'],owner['texture'])
            self.assertEqual(model['textureAlias']['owner'],'charact/denis.win/output.bin')

if __name__=='__main__':unittest.main()
