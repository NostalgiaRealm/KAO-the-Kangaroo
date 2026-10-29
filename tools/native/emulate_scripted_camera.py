#!/usr/bin/env python3
"""Original camera spline construction/sampling and scripted camera updates."""
import argparse,hashlib,json,struct,re
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP
from emulate_particle_scheduler import machine
f=lambda x:struct.unpack('<f',struct.pack('<f',x))[0]
def paths():
 out=[]
 for p in Path('decoded/world').rglob('cmapaths.def'):
  lines=[s.strip()for s in p.read_text().splitlines()if s.strip()]
  if not lines:continue
  i=1
  while i<len(lines):
   name=lines[i].split('=',1)[1].strip();n=int(lines[i+1].split('=',1)[1]);keys=[[f(float(v))for v in lines[i+2+j].split(',')]for j in range(n)];i+=n+2
   out.append({'source':str(p),'name':name,'keys':keys})
 return out

def setup(binary,path):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x100000);cursor=0x20010000;descriptor=0x20000000;inputs=0x20001000;errors=[]
 u.mem_write(0x628c7c,Path('evidence/reference/native-sine-table.bin').read_bytes())
 def alloc(n):
  nonlocal cursor
  a=cursor;cursor+=(n+15)&~15;return a
 def hook(uc,a,n,d):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a==0x49a540:ret(alloc(word(sp+4)))
  elif a in[0x49a740,0x42ebd0,0x426e90]:ret()
  elif a==0x42ec60:errors.append(hex(a));ret()
 u.hook_add(UC_HOOK_CODE,hook)
 def floats(a,*v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def vals(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 u.mem_write(descriptor,path['name'].encode()+b'\0');floats(inputs,*sum(path['keys'],[]))
 call(0x450cc0,descriptor+0x40,inputs,len(path['keys']),0,0,1)
 return u,put,word,ret,call,floats,vals,descriptor,errors

def main():
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();cases=[]
 for path in paths():
  u,put,word,ret,call,floats,vals,d,errors=setup(binary,path);keybase=word(d+0x40);nativeKeys=[vals(keybase+i*36,9)for i in range(len(path['keys']))];samples=[]
  for t in[0,.1,.5,.99,1,1.125,len(path['keys'])-1.5,len(path['keys'])-1,len(path['keys'])-.1]:
   if t<0:continue
   call(0x450fd0,d+0x40,0x20004000,struct.unpack('<I',struct.pack('<f',t))[0]);samples.append({'time':f(t),'position':vals(0x20004000,3)})
  hero=[f(v+delta)for v,delta in zip(path['keys'][0],[20,-70,30])];floats(0x578d24,*hero);put(0x524860,1);put(0x52483c,d);floats(0x5248c0,*hero);call(0x426920,0)
  def state():return{'active':word(0x524838)!=0,'time':vals(0x52490c,1)[0],'point':vals(0x524850,3),'distance':vals(0x524894,1)[0],'endpoint':vals(0x524910,3),'endpointYaw':word(0x52491c)&65535,'smoothYaw':word(0x52492c)&65535}
  attached=state();steps=[]
  for index in range(40):
   hero=[f(v+delta)for v,delta in zip(hero,[-1.25,.5,4.5])];floats(0x578d24,*hero);floats(0x5248c0,*hero)
   if word(0x524838):call(0x426aa0)
   steps.append({'hero':hero,'native':state()})
  cases.append({**path,'nativeKeys':nativeKeys,'samples':samples,'heroAtAttach':[f(v+delta)for v,delta in zip(path['keys'][0],[20,-70,30])],'attached':attached,'steps':steps,'errors':errors})
 controls=[]
 for rel in[0,1]:
  for enabled in[0,1]:
   for yaw in[0,12345,65535]:
    u,put,word,ret,call,floats,vals,d,errors=setup(binary,{'name':'test','keys':[[0,0,0],[100,0,100]]});put(0x55a0d8,rel);put(0x52486c,enabled);u.mem_write(0x578d1e,struct.pack('<H',yaw));u.mem_write(0x5248de,struct.pack('<H',10000));u.mem_write(0x5248e0,struct.pack('<H',15000));put(0x578d64,0)
    call(0x43ed70,0,int(not enabled));call(0x43ef20,0,1);call(0x43ec30)
    controls.append({'relative':rel,'follow':enabled,'yaw':yaw,'native':{'follow':word(0x52486c),'currentAngle':word(0x5248dc)>>16,'targetAngle':word(0x5248e0)&65535,'invertY':word(0x578d64),'forceHome':word(0x524938)}})
 origins=[]
 for hero in[[0,0,0],[-3024.3667,77.5133,-6370.231],[10000,-400,-2300]]:
  for point in[[200,0,300],[-350,999,-800],[0,200,0]]:
   u,put,word,ret,call,floats,vals,d,errors=setup(binary,{'name':'test','keys':[[0,0,0],[100,0,100]]});floats(0x578d24,*hero);floats(0x524888,hero[0],f(hero[1]+180),hero[2]);floats(0x5248fc,250);floats(0x20004000,*point);call(0x429f50,0x20004000)
   origins.append({'hero':list(map(f,hero)),'point':point,'base':[f(hero[0]),f(hero[1]+180),f(hero[2])],'distance':250,'native':{'endpoint':vals(0x524910,3),'smooth':vals(0x524920,3),'currentYaw':word(0x5248ec)&65535,'endpointYaw':word(0x52491c)&65535,'smoothYaw':word(0x52492c)&65535,'currentHeight':vals(0x5248cc,1)[0],'currentDistance':vals(0x524898,1)[0],'currentAngle':word(0x5248dc)>>16,'targetAngle':word(0x5248e0)&65535}})
 out={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','sineTable':'live native initialized027f; original bytes','scope':__doc__+' Original450cc0/450a40/44ef30/450b60 path arithmetic and426920/426aa0 tracking run unchanged. Only heap allocation/free and diagnostic logging hooked. All authored camera paths; controlled hero samples, no world collision.', 'paths':cases,'controls':controls,'origins':origins}
 Path('evidence/native/scripted-camera-emulated.json').write_text(json.dumps(out,indent=2)+'\n');print('paths',len(cases),'tracking samples',sum(len(c['steps'])for c in cases),'control',len(controls),'origin',len(origins))
if __name__=='__main__':main()
