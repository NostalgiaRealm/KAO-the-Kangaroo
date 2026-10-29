#!/usr/bin/env python3
"""Original47 and52 kernels with controlled geometry/damage output leaves."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,c):
 u,put,word,ret,call=machine(binary);cursor=0x20000000;u.mem_map(cursor,0x400000);removed=False;events=[];textures={77:1,78:2,79:1}
 def allocate(n):
  nonlocal cursor
  a=cursor;cursor+=(n+15)&~15;return a
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,4*n)))
 def hook(uc,address,size,data):
  nonlocal removed
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x49a380:ret(allocate(word(sp+4)))
  elif address==0x496250:
   a=allocate(64);put(a+0x18,word(sp+8));u.mem_write(a+0x3f,b'\x01');ret(a)
  elif address==0x4969b0:ret(1)
  elif address==0x496c30:ret()
  elif address==0x4790a0:removed=True;ret()
  elif address==0x444d60:
   d=word(sp+4);events.append({'type':'floor','position':floats(d,3),'objectMask':word(sp+12)});
   if c['floor'] is not None:u.mem_write(d+4,struct.pack('<f',c['floor']))
   ret(int(c['floor'] is not None))
  elif address==0x425240:
   events.append({'type':'sphere','position':floats(word(sp+12),3),'radius':floats(sp+16,1)[0],'objectMask':word(sp+20)});ret(c['blocked'])
  elif address==0x463690:events.append({'type':'damage','power':word(sp+8),'direction':word(sp+4)&65535,'mode':word(sp+12)});ret(c['damageResult'])
 for address in[0x49a380,0x496250,0x4969b0,0x496c30,0x4790a0,0x444d60,0x425240,0x463690]:u.hook_add(UC_HOOK_CODE,hook,begin=address,end=address)
 d=allocate(104);r=c['record']
 for key,off in [('position',0),('min',12),('max',24)]:u.mem_write(d+off,struct.pack('<3f',*r.get(key,[0,0,0])))
 put(d+0x34,r.get('param1',0),r.get('param2',0),0,0,r.get('color',0),0);put(0x5ccd24,c['seed']);put(0x58cc00,77);put(0x4dc86c,78);put(0x58ccb0,79);u.mem_write(0x578d24,struct.pack('<3f',*c['player']));u.mem_write(0x578d1e,struct.pack('<H',33051));slot=call(int(c['constructor'],16),r['classId'],d,0,0);g=0x58d5a8+slot*0xe0;samples=[]
 for step in range(c['steps']+1):
  if step in c.get('removeAt',[]):put(g+0xdc,1)
  ps=[]
  if not removed:
   for i in range(word(g)):
    a=word(g+0x14)+i*0x60;b=word(a+0x54);p={'position':floats(a,3),'velocity':floats(a+12,3),'acceleration':floats(a+24,3),'age':word(a+0x48),'lifetime':word(a+0x4c),'growth':floats(a+0x3c,1)[0],'color':word(a+0x44),'mode':textures[word(b+0x18)],'size':floats(b+0x1c,1)[0],'rgba':word(b+0x34),'rotation':list(struct.unpack('<3H',u.mem_read(b+0x38,6))),'drawPosition':floats(b+12,3),'drawFlags':u.mem_read(b+0x3f,1)[0]}
    if r['classId']==47:p['height']=floats(a+0x34,1)[0]
    ps.append(p)
  if step<5 or step%10==0 or removed or r['classId']==47:samples.append({'step':step,'removed':removed,'age':word(g+0x88),'counter':word(g+0x94),'capacity':word(g+4),'spawnInterval':word(g+0x90),'lifetime':word(g+0x84),'randomState':word(0x5ccd24),'dying':bool(word(g+0xdc)),'particles':ps,'events':events.copy()})
  events.clear()
  if removed:break
  call(0x48f380 if r['classId']==47 else 0x491230,g)
 return samples
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();b=a.exe.read_bytes();cases=[]
 for creator in['4764e0','477a10']:
  for blocked,damage in[(0,0),(1,0),(0,1)]:
   cases.append({'constructor':creator,'seed':197,'record':{'classId':47,'min':[12.5,41,-33.75],'max':[-210,-209,61],'color':0},'floor':0,'blocked':blocked,'damageResult':damage,'player':[12.5,10,-33.75]if damage else[1000,1000,1000],'steps':450})
  for seed in[197,4]:cases.append({'constructor':creator,'seed':seed,'record':{'classId':52,'position':[12.5,41,-33.75],'color':0xff5050},'player':[1000,1000,1000],'steps':700 if seed==4 else 100,'removeAt':[40]if seed==4 else[]})
 cases.append({'constructor':'477a10','seed':197,'record':{'classId':47,'min':[0,100,0],'max':[200,100,0]},'floor':None,'blocked':0,'damageResult':0,'player':[1000,1000,1000],'steps':20})
 for c in cases:c['native']=run(b,c)
 Path('evidence/native/boss-particles-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(b).hexdigest(),'fpuControlWord':'007f','scope':'Original47/52 creators,initializers and updates. Renderer allocation/destructor captured;47 floor/sphere/damage leaves controlled and recorded;52 deferredstop atstep40. Fresh heap controlledzero.','cases':cases},separators=(',',':'))+'\n');print('Captured',len(cases),'boss particle cases')
