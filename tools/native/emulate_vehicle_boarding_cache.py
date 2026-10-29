#!/usr/bin/env python3
"""Original465740 cache,45f320 attachment and46a7b0 boarding boundaries.

Actual root/vehicle control/animation/motion methods execute. Controlled
filtered input and floor/body/platform/ledge/audio/draw leaves isolate the
cached controls and boarding phase; this is not a geometry or route replay.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_FPCW,UC_X86_REG_EIP
from emulate_particle_scheduler import machine
from emulate_player_ice import IceKernel,ROOT

KEYS={'FORW':(2,0x566bb4),'BACK':(4,0x565c70),'STRR':(8,0x566a74),'STRL':(16,0x566a3c),'TRNR':(32,0x566b4c),'TRNL':(64,0x566b54)}
class BoardingKernel:
 def __init__(self,binary):
  self.u,self.put,self.word,self.returned,self.call=machine(binary);self.u.mem_map(0x20000000,0x200000)
  self.hero=json.loads((ROOT/'public/assets/models/charact/denis.win/output.bin.json').read_text());self.ids={m['name']:i for i,m in enumerate(self.hero['motions'])}
  IceKernel.model(self,0x5660d0,0x20000000,0x20010000,self.hero)
  self.obj=0x30001000;self.vehicle=0x30002000;self.tables=json.loads((ROOT/'evidence/native/vehicle-input-boundary-emulated.json').read_text())['tables'];self.trace=[];self.flags=[];self.candidate=False;self.floor_candidate=False
  self.floor_stub=0x30008000;self.u.mem_write(self.floor_stub,b'\x68'+struct.pack('<I',self.obj)+b'\xb8'+struct.pack('<I',0x45f320)+b'\xff\xd0\x83\xc4\x04\xc3')
  self.u.reg_write(UC_X86_REG_FPCW,0x27f);self.call(0x4a56a0);self.u.reg_write(UC_X86_REG_FPCW,0x7f)
  leaves={0x4671c0:'platform',0x45f4b0:'floor',0x4689f0:'water',0x4603e0:'regions',0x466de0:'ledge',0x469380:'obstacles',0x46a490:'before-body',0x466300:'blink',0x467550:'after-move',0x4695f0:'draw',0x465cb0:'attack',0x4678f0:'pickups',0x4668c0:'catch',0x464b90:'ordinary-graph'}
  def hook(u,a,size,data):
   if a in [0x4644c0,0x465740,0x45f320,0x4681e0,0x467ce0]:self.observe({0x4644c0:'root',0x465740:'cache',0x45f320:'attach',0x4681e0:'vehicle-control',0x467ce0:'vehicle-hero-animation'}[a])
   elif a==0x45f4b0 and self.floor_candidate:
    self.floor_candidate=False;self.observe('floor');u.reg_write(UC_X86_REG_EIP,self.floor_stub)
   elif a==0x423820:
    sp=u.reg_read(UC_X86_REG_ESP);self.write(self.word(sp+4),'3f',0,0,0)
    if self.candidate:self.put(0x565948,self.obj);self.candidate=False
    self.observe('body');self.returned(1)
   elif a==0x45d6f0:
    for key,(_,address) in KEYS.items():self.put(address,int(key in self.flags))
    self.observe('input');self.returned(sum(KEYS[k][0]for k in self.flags))
   elif a in leaves and not(a==0x45f4b0 and getattr(self,'full_floor',False)):self.observe(leaves[a]);self.returned(1 if a==0x466de0 else 0)
  self.u.hook_add(UC_HOOK_CODE,hook)
 def write(self,a,fmt,*v):self.u.mem_write(a,struct.pack('<'+fmt,*v))
 def read(self,a,fmt):
  v=struct.unpack('<'+fmt,self.u.mem_read(a,struct.calcsize('<'+fmt)));return v[0] if len(v)==1 else list(v)
 def cache(self):return {'turn':self.read(0x5669f0,'i'),'forward':self.read(0x5661a4,'f'),'strafe':self.read(0x5661b4,'f')}
 def observe(self,name):self.trace.append({'call':name,'position':self.read(0x578d24,'3f'),'yaw':self.read(0x578d1e,'H'),'phase':self.word(0x566b40),'cache':self.cache(),'attached':bool(self.word(0x578de0))})
 def configure(self,c):
  self.trace=[];self.flags=c['flags'];self.candidate=c['boarding']=='body';self.floor_candidate=c['boarding']=='floor'
  self.u.mem_write(self.obj,b'\0'*0x800);self.u.mem_write(self.vehicle,b'\0'*0x800)
  self.put(self.obj,0x2000);self.put(self.obj+0x19c,self.vehicle);self.put(self.vehicle,self.obj);self.write(self.obj+0x14a,'H',0);self.write(self.obj+0x178,'3f',0,100,0)
  for kind,base in [('object',self.vehicle+0x18),('denis',self.vehicle+0x180)]:
   for i,row in enumerate(self.tables[kind]):self.put(base+i*24,row['motion'],row['interpolation'],row['count'],int(row['once']),0,int(row['fire']))
  self.put(self.vehicle+0x2ec,0,0,0,1,0,0,0);self.put(self.vehicle+0x3dc,0)
  for address,value in [(0x320,1.5),(0x324,3.5),(0x328,1),(0x330,1),(0x334,1),(0x338,.025),(0x33c,1.25),(0x340,0),(0x344,.5),(0x348,0),(0x30c,5)]:self.write(self.vehicle+address,'f',value)
  self.put(self.vehicle+0x318,int(.1*65536/360));self.put(self.vehicle+0x310,int(.3*65536/360));self.put(self.vehicle+0x31c,int(30*65536/360));self.put(self.vehicle+0x314,int(20*65536/360));self.write(self.vehicle+0x40c,'f',0)
  for i,m in enumerate(self.hero['motions']):
   self.put(0x565d5c+i*4,m['frameCount']);self.u.mem_write(0x578c98+i,bytes([0x20 if m['name']in['jmp1','jmp2','jmp3','jmp4']else 0]))
  for a,v in {0x55b07c:1,0x578d44:1,0x557d44:1,0x557d3c:100,0x4daad0:100,0x578d10:100,
   0x566b40:c['phase'],0x5660a4:self.ids['jmp2'],0x5660ac:self.ids['jmp2'],0x578d08:2,0x578d0c:3,0x566b70:0,0x578d18:0,
   0x5661c0:0,0x578de0:0,0x5669ec:1,0x5669e4:0,0x55a0d8:0,0x55a7c8:0,0x566c38:0,0x565a2c:0,0x565aac:0,
   0x578db0:0,0x578dbc:0,0x578d7c:0,0x578d78:0,0x5660c0:0,0x565914:3,0x566198:1,0x566c74:0,0x566c7c:1,
   0x566234:1,0x578ddc:0,0x566a1c:0,0x566b68:0xffffffff,0x566240:0xffffffff,0x5660b0:0xffffffff,
   0x565ffc:self.ids['falldie'],0x56619c:1000,0x566c70:0,0x565ab0:0,0x565a6c:0,0x578d9c:16 if'FORW'in self.flags else 0,
   0x578d98:16 if'BACK'in self.flags else 0,0x635758:0,0x566a18:0,0x565fec:1000000,0x565acc:0,0x565d54:3,0x565c74:5,
   0x566230:0,0x578e14:0,0x566bb0:10000,0x578dd0:0,0x578dd4:0}.items():self.put(a,v)
  #566bbc is the loader's integer angle-unit base;4681e0 uses FILD.
  self.put(0x566bbc,196)
  for a,v in [(0x565fdc,2.3),(0x566b48,2.3),(0x565c78,.8),(0x565d48,196),(0x566b60,2.3),(0x566a24,.8),(0x565fe8,2.3),(0x565950,1),(0x566bc4,0),(0x566b64,100),(0x578d00,100)]:self.write(a,'f',v)
  self.write(0x565ac4,'f',-3.25);self.write(0x566088,'3f',0,1,0);self.write(0x578d24,'3f',0,100,0);self.write(0x578d1c,'3H',0,0,0);self.write(0x57e5a8,'3f',0,0,0)
  for key,(_,address)in KEYS.items():self.put(address,int(key in self.flags))
  self.put(0x566b44,sum(KEYS[k][0]for k in self.flags));self.call(0x465740,self.word(0x566b44));self.trace=[]
 def run(self,c):
  self.configure(c);before=self.cache()
  if c['boarding']=='before':self.call(0x45f320,self.obj)
  after=self.cache();attachVelocity=self.read(0x565ac4,'f');rows=[]
  for step in range(6):
   self.trace=[];self.put(0x557d3c,100+step);self.call(0x46a7b0)
   rows.append({'tick':100+step,'trace':self.trace.copy(),'cache':self.cache(),'phase':self.word(0x566b40),'heroMotion':self.hero['motions'][self.word(0x5660ac)]['name'],'heroFrame':self.word(0x578d0c),'position':self.read(0x578d24,'3f')})
  return {'beforeAttach':before,'afterDirectAttach':after,'afterDirectAttachVelocity':attachVelocity,'rows':rows}

def main():
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();k=BoardingKernel(binary)
 cases=[{'name':f'{boarding}-phase{phase}-'+('-'.join(flags)),'boarding':boarding,'phase':phase,'flags':flags}for boarding in['before','body','floor']for phase in[0,1,2,3,4]for flags in[['FORW'],['BACK'],['FORW','TRNR','STRR']]]
 for c in cases:c['native']=k.run(c)
 boundaries=[];ik=IceKernel(binary)
 for enabled,loaded in[(0,1),(1,0),(1,1)]:
  for mode in['reset','archive']:
   ik.configure({});ik.write(0x55b07c,'I',enabled);ik.write(0x578d44,'I',loaded)
   ik.write(0x5669f0,'i',196);ik.write(0x5661a4,'f',2.3);ik.write(0x5661b4,'f',-.8)
   if mode=='reset':ik.call(0x460600)
   else:
    archive,data=ik.heap+0xa0000,ik.heap+0xa0100;ik.write(archive,'6I',1,0x10000,data,0,0,0);ik.write(data,'3fI3HI',10,20,30,7,0,12345,0,1);ik.call_args(0x46d2f0,archive,1)
   boundaries.append({'mode':mode,'enabled':enabled,'modelLoaded':loaded,'cache':{'turn':ik.read(0x5669f0,'i'),'forward':ik.read(0x5661a4,'f'),'strafe':ik.read(0x5661b4,'f')}})
 out={'boundaries':boundaries,'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','trigInitializationFpcw':'027f','scope':__doc__,'cases':cases}
 (ROOT/'evidence/native/vehicle-boarding-cache-emulated.json').write_text(json.dumps(out,indent=2)+'\n');print(f'Captured {len(cases)} boarding cases / {sum(len(c["native"]["rows"])for c in cases)} original full dispatcher updates')
if __name__=='__main__':main()
