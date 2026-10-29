#!/usr/bin/env python3
"""Complete45f4b0 admission/gravity tail,444d60 query and45f320 attachment.

Only444e90's selected polygon/owner is controlled. Original444d60 clears
its output, computes the query ceiling and mutates point.Y on a hit.
No keyboard, Wine, GPU or real-scene admission is claimed.
"""
import argparse,hashlib,json
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_vehicle_boarding_cache import BoardingKernel,ROOT

class FloorKernel(BoardingKernel):
 def __init__(self,binary):
  super().__init__(binary);self.full_floor=True;self.case={};self.queries=[];self.attachments=[]
  self.first_face=0x30009000;self.second_face=0x30009100;self.other_owner=0x3000a000
  def hook(u,a,size,data):
   if a==0x444d60:
    sp=u.reg_read(UC_X86_REG_ESP);point,normal,mask=self.read(sp+4,'3I');above=self.read(sp+16,'f');before=self.read(point,'3f')
    first=len(self.queries)==0
    self.query={'point':point,'normal':normal,'first':first,'injected':False}
    self.queries.append({'mask':mask,'above':above,'before':before})
   elif a==0x444e90:
    q=self.query;first=q['first']
    if not q['injected']:
     q['injected']=True
     height=self.case.get('firstY'if first else'secondY',100 if first else 99)
     found=self.case.get('firstFound'if first else'secondFound',True)and height<=self.read(0x54dd64,'f')
     self.queries[-1]['found']=found
     if found:
      face=self.first_face if first else self.second_face;owner=self.obj if first else self.other_owner
      self.write(0x54dd6c,'f',height)
      self.write(q['normal'],'4f3I',0,1,0,-height,face,self.case.get('category',1)if first else 0,owner)
    self.returned(0)
   elif a in[0x444e09,0x444e48]:self.queries[-1]['after']=self.read(self.query['point'],'3f')
   elif a==0x45f320:self.attachments.append({'position':self.read(0x578d24,'3f'),'velocity':self.read(0x565ac4,'f'),'queryCount':len(self.queries)})
   elif a in[0x4a09f0,0x42ebd0,0x49e950,0x463690,0x4ab700]:self.returned(0)
  self.u.hook_add(UC_HOOK_CODE,hook)
 def run_floor(self,c):
  self.configure({'boarding':'none','phase':c.get('phase',0),'flags':[]});self.case=c;self.queries=[];self.attachments=[]
  self.u.mem_write(self.first_face,b'\0'*0x100);self.u.mem_write(self.second_face,b'\0'*0x100);self.u.mem_write(self.other_owner,b'\0'*0x800)
  self.put(self.obj+0x34,c.get('ownerFlags',0x2000));self.put(self.obj+0x6c,0);self.put(self.obj+0x80,0)
  self.write(self.obj+0x178,'3f',10,c.get('placementY',100),20)
  #Gravity is selected before45f320 changes mode/profile. Keep the new ride
  #deliberately different from ordinary.2 so final velocity proves ordering.
  self.write(self.vehicle+0x32c,'f',.75)
  self.write(self.first_face+0x18,'H',c.get('firstMaterial',0)<<2);self.write(self.second_face+0x18,'H',c.get('secondMaterial',3)<<2)
  self.write(0x578d24,'3f',1,c.get('playerY',100),2);self.write(0x565ac4,'f',c.get('velocity',-3));self.write(0x566a30,'f',.2)
  self.write(0x578de8,'f',0);self.write(0x569c90,'f',10)
  for a,v in {0x566230:int(c.get('descending',True)),0x565908:0,0x566c5c:0,0x56609c:0,0x5660a0:0,0x4d2d48:2,0x578da0:0,0x566008:0}.items():self.put(a,v)
  self.call(0x45f4b0)
  return {'queries':self.queries,'attachments':self.attachments,'attached':bool(self.word(0x578de0)),
   'position':self.read(0x578d24,'3f'),'velocity':self.read(0x565ac4,'f'),'grounded':bool(self.word(0x566198)),
   'floorHeight':self.read(0x566b64,'f'),'floorOwner':bool(self.word(0x5660a0)),'material':self.word(0x565914)}

def main():
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();k=FloorKernel(binary)
 cases=[]
 for y in[99,100,101,109.999,110,110.001,111]:
  for second in[99,100,140,150,150.001]:cases.append({'name':f'height{y}-under{second}','playerY':y,'secondY':second})
 for name,fields in [('phase1',{'phase':1}),('phase4',{'phase':4}),('category0',{'category':0}),('no-ride-flag',{'ownerFlags':0}),('used-ride',{'ownerFlags':0x80002000}),('first-miss',{'firstFound':False}),('second-miss',{'secondFound':False})]:cases.append({'name':name,**fields})
 for material in[0,1,2,3,4,5]:cases.append({'name':f'material{material}','secondMaterial':material})
 for placement in[80,99,100,101,110]:
  for velocity in[-3,0,2]:cases.append({'name':f'placement{placement}-velocity{velocity}','placementY':placement,'velocity':velocity})
 for c in cases:c['native']=k.run_floor(c)
 out={'binarySha256':hashlib.sha256(binary).hexdigest(),'scope':__doc__,'fpcw':'007f','ordinaryGravity':.2,'attachedProfileGravity':.75,'cases':cases}
 (ROOT/'evidence/native/vehicle-floor-admission-emulated.json').write_text(json.dumps(out,indent=2)+'\n');print(f'Captured{len(cases)} complete native floor-admission/tail cases')
if __name__=='__main__':main()
