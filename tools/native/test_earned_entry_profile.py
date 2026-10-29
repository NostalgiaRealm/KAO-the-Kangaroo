"""Offline guard fixtures only; synthetic bytes never leave a temporary folder."""
import hashlib,json,struct,tempfile,unittest
from pathlib import Path
from tools.native.earned_entry_profile import load_profile
from tools.native.saved_map_observer import expected_map,read_saved_map,validate_saved_map

class ProfileGuards(unittest.TestCase):
    def setUp(self):
        self.temp=tempfile.TemporaryDirectory();self.addCleanup(self.temp.cleanup);self.root=Path(self.temp.name)
        (self.root/'evidence/browser').mkdir(parents=True)
        self.payload=bytearray(1168);self.payload[:16]=b'[kao] Save Game\n'
        struct.pack_into('<IHH',self.payload,16,4,31|(1<<14),11)
        struct.pack_into('<HBB',self.payload,28,587,0,2)
        struct.pack_into('<I',self.payload,32+11*36,1)
        struct.pack_into('<I',self.payload,24,(-sum(struct.unpack('<292I',self.payload)))&0xffffffff)
        self.sha=lambda b:hashlib.sha256(b).hexdigest()
        (self.root/'evidence/browser/unit.sav').write_bytes(self.payload)
        self.profile={'schema':1,'scene':'level.12','mapIndex':11,'difficulty':2,'save':'evidence/browser/unit.sav','saveBytes':len(self.payload),'saveSha256':self.sha(self.payload),'completionSummary':'evidence/browser/unit.json','inventory':{'health':100,'coins':587,'lives':2}}
        self.summary={'scope':'Actual original-exit world map and ordinary named save; read-only export, no storage/state injection.','mode':'worldmap','nativeSave':{'bytes':len(self.payload),'sha256':self.sha(self.payload)},'map':{'sceneId':'level.12','selected':11,'inventory':{'coins':587,'lives':2}},'campaign':{'cheated':False,'currentLevel':11,'difficulty':2}}
        self.write()
    def write(self):
        data=json.dumps(self.summary).encode();(self.root/self.profile['completionSummary']).write_bytes(data)
        self.profile['completionSummarySha256']=self.sha(data);self.file=self.root/'profile.json';self.file.write_text(json.dumps(self.profile))
    def test_bound_header_and_receipt(self):
        self.assertEqual(load_profile(self.root,self.file)[2],self.payload)
    def test_changed_save_rejected(self):
        (self.root/self.profile['save']).write_bytes(self.payload+b'\0'*4)
        with self.assertRaisesRegex(ValueError,'identity'):load_profile(self.root,self.file)
    def test_inventory_rejected(self):
        self.profile['inventory']['lives']=3;self.write()
        with self.assertRaisesRegex(ValueError,'inventory'):load_profile(self.root,self.file)
    def test_noncompletion_rejected(self):
        self.summary['mode']='paused';self.write()
        with self.assertRaisesRegex(ValueError,'receipt'):load_profile(self.root,self.file)
    def test_path_escape_rejected(self):
        self.profile['save']='evidence/browser/../../outside.sav';self.write()
        with self.assertRaisesRegex(ValueError,'escaped'):load_profile(self.root,self.file)
    def test_level12_profile_reaches_exact_saved_map_guard(self):
        # Synthetic contract data remain inside TemporaryDirectory. No native
        # profile, earned save, or capture receipt is created in the workspace.
        profile,save,payload=load_profile(self.root,self.file)
        expected=expected_map(payload)
        self.assertEqual(expected['selected'],11)
        self.assertEqual((expected['coins'],expected['lives']),(587,2))
        values={0x6473c0:31,0x6473c4:11,0x4d2d48:2,0x647340:0,
                0x644dd8:587,0x647344:0,0x644f74:2,0x644f70:0,
                0x566080:0,0x56600c:0}
        values.update({0x645264+i*0x110:int(i==11) for i in range(31)})
        actual=read_saved_map(lambda address,fmt:values[address])
        self.assertTrue(validate_saved_map(actual,expected))
        # The old Level11 selection/inventory must not leak into the profile.
        for address,value in [(0x6473c4,10),(0x644dd8,544),(0x644f74,0),
                              (0x645264+11*0x110,0),(0x644f70,1)]:
            changed={**values,address:value}
            with self.subTest(address=hex(address)),self.assertRaisesRegex(RuntimeError,'differs from genuine save'):
                validate_saved_map(read_saved_map(lambda a,f:changed[a]),expected)

if __name__=='__main__':unittest.main()
