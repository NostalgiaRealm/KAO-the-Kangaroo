#!/usr/bin/env python3
"""Capture supplemental ordinary proxy group/motion boundaries without replacing instructions.

Extends the source-bound15-case PD015 probe with read-only call/return captures
for4980a0 quaternion matrices,42cef0 translation,42cbd0 composition and494e60
world vertices. Projected rendering and plane refresh remain disabled.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from emulate_particle_scheduler import machine
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
SHA='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()

def main():
 ap=argparse.ArgumentParser();ap.add_argument('--output',type=Path,required=True);args=ap.parse_args()
 exe=Path('recovered-source/inputs/installed-kao.exe/kao.exe');assert sha(exe)==SHA
 sine=Path('evidence/reference/native-sine-table.bin');assert sha(sine)=='9b7e3d537cafbc7e5e13d1484e337bcd9395f797c9069363d311e854f1ba3703'
 files={exe,sine,Path(__file__),Path('tools/native/emulate_particle_scheduler.py')};cases=[]
 specs=[('bonus.14','box_01',4,1,False,False,2,'source',False),('bonus.14','box_01',4,1,False,False,2,'clear',False),('level.01','maxobj14',4,3,False,False,2,'enable',False),('level.01','maxobj14',4,3,False,False,2,'source',False),('bonus.02','maxobj9',5,1,True,False,0,'enable',False),('bonus.14','box_01',4,3,False,False,2,'source',True)]
 for sceneid,name,frame,quarter,reverse,paused,motion,flagmode,reversal in specs:
  scene_path=Path(f'public/assets/scenes/{sceneid}.json');scene=json.loads(scene_path.read_text());placement=next(p for p in scene['proxies'] if p['name']==name)
  model_path=Path(f'public/assets/models/objects/{placement["model"].lower()}/output.bin.json');data=json.loads(model_path.read_text());files.update([scene_path,model_path]);flags=placement['flags'];flags=(flags|0x100000)if flagmode=='enable'else(flags&~0x100000)if flagmode=='clear'else flags
  if reversal:data['motions'][motion]['keys'][frame][0][1]^=128
  u,put,word,ret,call=machine(exe.read_bytes());u.mem_map(0x20000000,0x1000000);cursor=0x20000000
  def alloc(size):
   nonlocal cursor
   at=cursor;cursor+=(size+15)&~15;assert cursor<0x21000000;return at
  def floats(at,values):u.mem_write(at,struct.pack('<'+'f'*len(values),*values))
  owner=alloc(0x200);model=alloc(0x200);objects=alloc(len(data['objects'])*0x60);motions=alloc(len(data['motions'])*40)
  keybytes=b''.join(struct.pack('<BB3H3f',*key)for m in data['motions']for row in m['keys']for key in row);keys=alloc(len(keybytes));u.mem_write(keys,keybytes)
  count=sum(o['vertexCount']for o in data['objects']);vertices=alloc((count+1)*16)
  for i,obj in enumerate(data['objects']):
   buf=alloc((sum(len(group)for group in obj['groups'])+1)*16)
   floats(buf,[v for group in obj['groups']for p in group for v in [*p,1]])
   put(objects+i*0x60,obj['vertexCount']);put(objects+i*0x60+0x2c,buf)
  prefix=0
  for i,m in enumerate(data['motions']):put(motions+i*40,m['frameCount']);put(motions+i*40+36,prefix);prefix+=m['frameCount']
  put(model+0x38,motions,len(data['objects']),objects,keys,0)
  put(owner+0x18c,model);put(owner+0x38,vertices);put(owner+0xf8,len(data['motions']));put(owner+0x100,frame,motion,0,int(paused));put(owner+0x8c,int(reverse));put(owner+0x34,flags)
  put(owner+0x28,0xffffffff,0xffffffff,0xffffffff);put(owner+0x144,6);u.mem_write(owner+0x148,struct.pack('<3H',*placement['rotationRaw']))
  floats(owner+0x178,[placement['position'][0],placement['position'][1],-placement['position'][2]]);floats(owner+0x188,[placement['scale']]);put(0x557d3c,quarter);u.mem_write(0x628c7c,sine.read_bytes())
  trace=[];pending=[]
  def readfloats(at,count):return list(struct.unpack('<'+'f'*count,u.mem_read(at,count*4)))
  def hook(uc,address,size,unused):
   if pending and address==pending[-1]['returnAt']:
    record=pending.pop();kind=record['function'];out=record['outputPointer']
    record['output']=readfloats(out,record['outputCount']);trace.append(record)
   if address not in [0x4980a0,0x42cef0,0x42cbd0,0x494e60]:return
   sp=u.reg_read(UC_X86_REG_ESP);args=[word(sp+i*4)for i in range(1,5)]
   record={'function':f'{address:08x}','returnAt':word(sp),'outputPointer':args[0],'outputCount':16,'ordinal':len(trace)+len(pending)}
   if address==0x4980a0:record['quaternion']=readfloats(args[1],4)
   elif address==0x42cef0:record.update(matrixBefore=readfloats(args[0],16),translation=readfloats(args[1],3))
   elif address==0x42cbd0:record.update(left=readfloats(args[1],16),right=readfloats(args[2],16))
   else:record.update(inputVertices=[readfloats(args[1]+i*16,3)for i in range(args[3])],matrix=readfloats(args[2],16),outputCount=args[3]*4)
   pending.append(record)
  u.hook_add(UC_HOOK_CODE,hook)
  call(0x4ac6e0,owner,0)
  assert not pending

  output=[list(struct.unpack('<3f',u.mem_read(vertices+i*16,12)))for i in range(count)]
  #4136d0 leaves exact selected motions, integer frames and blend in model+8c.
  selected={'sourceMotion':word(model+0x8c),'sourceFrame':struct.unpack('<f',u.mem_read(model+0x90,4))[0],'targetMotion':word(model+0x94),'targetFrame':struct.unpack('<f',u.mem_read(model+0x98,4))[0],'weight':struct.unpack('<f',u.mem_read(model+0x9c,4))[0]}
  cases.append({'scene':sceneid,'name':name,'modelPath':str(model_path),'placement':{k:placement[k]for k in ['sourceOffset','flags','scale','position','rotationRaw','model']},'frame':frame,'quarter':quarter,'reverse':reverse,'paused':paused,'motion':motion,'appliedFlags':flags,'controlledInput':{'flagMode':flagmode,'sourceReversalToggle':reversal},'selected':selected,'arithmeticTrace':trace,'nativeWorldVertices':output,'sourceScripts':[line.strip()for line in scene['scripts'].get('prog_ini','').splitlines()if f'a_{name}.'in line.lower()]})
 for address in ['004ad5c0','004ac6e0','004ac660','00413360','004136d0','00415ad0','00411d70','0042dc50','0042cbd0','00494e60','004980a0','0042cef0']:
  files.add(Path('recovered-source/modules/installed-kao.exe/attempt-0003/export/functions')/(address+'.c'))
 report={'schema':1,'scope':__doc__,'fpcw':'007f','cases':cases,'inputs':{str(p):sha(p)for p in sorted(files)},'captureOnly':True,'limitations':['No live gameplay, full collision-plane generation, floor selection or GPU projection.','State/frame/motion inputs are explicit controlled samples, not claimed live observation. Flag override and source reversal toggles are listed per case; prepared asset files remain unmodified.','The Level3/8 cases compare the actual render/collider pose callback, independently from the support-key path used in prior carry evidence.']}
 with args.output.open('x')as stream:json.dump(report,stream,indent=2);stream.write('\n')
 print(json.dumps({'output':str(args.output),'cases':len(cases),'vertices':sum(len(c['nativeWorldVertices'])for c in cases)}))
if __name__=='__main__':main()
