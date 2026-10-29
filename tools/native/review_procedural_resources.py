#!/usr/bin/env python3
"""Bounded original procedural resource loader/update/activation/upload trace.

Original 494050, 4946d0, 494c00, 494c90, 494cc0, ASCII strcmpi, BMP
loader524a0 and supporting CRT arithmetic execute unchanged. Controlled heap,
archive file IO, filename formatting and renderer interfaces are substituted.
"""
import argparse,base64,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_EAX
from emulate_particle_scheduler import machine
SHA='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
def run(binary):
 u,put,word,ret,_=machine(binary);u.mem_map(0x20000000,0x1000000);cursor=0x20001000
 files={};input_files={};allocations=[];freed=[];events=[];images={};generated={};created={};rows=[]
 create_cb,upload_cb=0x30001000,0x30002000
 for a in [create_cb,upload_cb]:u.mem_write(a,b'\xc3')
 put(0x5ccdb4,create_cb);put(0x5ccdb0,upload_cb)
 def alloc(n):
  nonlocal cursor
  a=cursor;cursor+=(n+15)&~15;assert cursor<0x21000000
  allocations.append({'address':a,'bytes':n});return a
 def string(a):
  b=bytearray()
  while True:
   c=u.mem_read(a+len(b),1)[0]
   if not c:return bytes(b).decode('ascii')
   b.append(c);assert len(b)<4096
 def phase():return word(0x5b4584)&65535
 def image(pixels,palette,n):
  idx=bytes(u.mem_read(pixels,n));pal=bytes(u.mem_read(palette,1024))
  rgba=bytes(v for i in idx for v in (pal[i*4+2],pal[i*4+1],pal[i*4],pal[i*4+3]))
  key=hashlib.sha256(rgba).hexdigest()
  images.setdefault(key,{'rgbaBase64':base64.b64encode(rgba).decode(),'pixelCount':n})
  return key
 def resource_for_pixels(p):
  for i in range(word(0x5b4580)+1):
   r=word(0x5b4554+i*4)
   if r and word(r+0x2048)==p:return r
  raise RuntimeError('Renderer pixels have no resource')
 def hook(uc,a,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a in (0x49a380,0x49a540):ret(alloc(word(sp+4)))
  elif a==0x49a740:freed.append(word(sp+4));ret()
  elif a==0x4b364e:
   dst,fmt,arg=[word(sp+i)for i in(4,8,12)];fmt=string(fmt);assert fmt.count('%s')==1 and '%'not in fmt.replace('%s','')
   value=fmt.replace('%s',string(arg)).encode()+b'\0';u.mem_write(dst,value);ret(len(value)-1)
  elif a==0x49ac00:
   name=string(word(sp+4)).replace('\\','/').lower();path=Path('extracted')/name;raw=path.read_bytes();handle=len(files)+1
   files[handle]={'name':name,'data':raw,'offset':0};input_files[str(path)]={'sha256':hashlib.sha256(raw).hexdigest(),'bytes':len(raw)};ret(handle)
  elif a==0x49a830:
   dst,n,h=[word(sp+i)for i in(4,8,12)];record=files[h];start=record['offset'];raw=record['data'][start:start+n];assert len(raw)==n
   u.mem_write(dst,raw);record['offset']+=n;ret(n)
  elif a==0x49aa80:ret()
  elif a==0x42ec60:raise RuntimeError('Original fatal error: '+string(word(sp+4)))
  elif a==0x4946d0:
   r=word(sp+4);generated[r]=phase();events.append({'kind':'generate','name':string(r+0x8164),'phase':phase()})
  elif a==create_cb:
   w,h,p,pal=[word(sp+i)for i in(4,8,12,16)];r=resource_for_pixels(p);handle=100+len(created);created[r]={'handle':handle,'width':w,'height':h,'uploadedPhase':generated.get(r),'image':image(p,pal,w*h)}
   events.append({'kind':'create','name':string(r+0x8164),'phase':phase(),'handle':handle});ret(handle)
  elif a==upload_cb:
   p,pal,handle=[word(sp+i)for i in(4,8,12)];r=resource_for_pixels(p);c=created[r];assert handle==c['handle'];c['uploadedPhase']=generated.get(r);c['image']=image(p,pal,c['width']*c['height'])
   events.append({'kind':'upload','name':string(r+0x8164),'phase':phase(),'generatedPhase':generated.get(r),'handle':handle});ret()
 for a in (0x49a380,0x49a540,0x49a740,0x4b364e,0x49ac00,0x49a830,0x49aa80,0x42ec60,0x4946d0,create_cb,upload_cb):u.hook_add(UC_HOOK_CODE,hook,begin=a,end=a)
 def call(a,*args):
  sp=0x100ff000;put(sp,0x30000000,*args);u.reg_write(UC_X86_REG_ESP,sp);u.emu_start(a,0x30000000,timeout=20000000,count=20000000)
  if u.reg_read(UC_X86_REG_EIP)!=0x30000000:raise RuntimeError(f'Original {a:x} did not return; EIP={u.reg_read(UC_X86_REG_EIP):x}')
  return u.reg_read(UC_X86_REG_EAX)
 def sample(label):
  rs=[]
  for i in range(word(0x5b4580)):
   r=word(0x5b4554+i*4);c=created[r]
   rs.append({'index':i,'name':string(r+0x8164),'active':word(r+0x8158),'clean':word(r+0x8154),'generatedPhase':generated.get(r),'uploadedPhase':c['uploadedPhase'],'imageSha256':c['image']})
  rows.append({'label':label,'phase':phase(),'cadence':word(0x5b457c),'resources':rs,'eventCount':len(events),'allocationCount':len(allocations),'freedCount':len(freed)})
 def acquire(name):
  p=alloc(len(name)+1);u.mem_write(p,name.encode()+b'\0');return call(0x494050,p)
 def ticks(n):
  for _ in range(n):call(0x494c00)
 call(0x493ef0);put(0x5b4584,13);sample('initial-phase13')
 assert acquire('pw-6')==0;sample('new-resource-warm13')
 before=len(events);assert acquire('PW-6')==0;assert len(events)==before;sample('duplicate-case-insensitive')
 call(0x494cc0);sample('initial-upload-clears-active')
 call(0x494c90,0);sample('first-draw-activation')
 ticks(8);sample('visible-eight-calls-generates21')
 call(0x494cc0);sample('hidden-after-upload21')
 ticks(16);call(0x494cc0);sample('hidden16-retains21')
 call(0x494c90,0);sample('return-draw-still21')
 ticks(1);call(0x494cc0);sample('clean-active-render-retained')
 ticks(7);call(0x494cc0);sample('return-next-cadence45')
 ticks(4);assert acquire('362')==1;sample('on-demand-new-warm49')
 before=len(events);assert acquire('Pw-6')==0;assert len(events)==before;sample('shared-owner-duplicate-does-not-reactivate')
 call(0x494cc0);sample('new-resource-only-upload49')
 call(0x494c90,0);call(0x494c90,1);ticks(20);sample('multiple-cadences-before-upload69')
 call(0x494cc0);sample('one-upload-publishes-last69')
 sample('pause-no-native-calls')
 call(0x493f10);sample('active-resource-cleanup-retains69')
 call(0x493ef0);assert acquire('362')==0;sample('new-collection-warms69')
 descriptors=[]
 for name in ['pw-6','362']:
  raw=Path(f'extracted/world/textures/8bit/{name}.pt').read_bytes();bmp=Path(f'extracted/world/textures/8bit/{name}.bmp').read_bytes();offset=struct.unpack_from('<I',bmp,10)[0];w,h=struct.unpack_from('<2i',bmp,18)
  assert h>0 and w%4==0;source=b''.join(bmp[offset+y*w:offset+(y+1)*w]for y in reversed(range(h)));pal=raw[0x2450:0x2750];rgba=bytes(v for i in source for v in(*pal[i*3:i*3+3],255))
  descriptors.append({'name':name,'width':w,'height':h,'rgbaBase64':base64.b64encode(rgba).decode(),'descriptorSource':f'world/textures/8bit/{name}.pt'})
 return {'rows':rows,'events':events,'images':images,'sources':descriptors,'inputFiles':input_files,'allocationCount':len(allocations),'freedCount':len(freed)}
def main():
 p=argparse.ArgumentParser();p.add_argument('--out',type=Path,required=True);a=p.parse_args();binary=Path('recovered-source/inputs/installed-kao.exe/kao.exe').read_bytes();assert hashlib.sha256(binary).hexdigest()==SHA
 report={'schema':1,'scope':__doc__,'inputSha256':SHA,'toolSha256':hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),'fpcw':'007f','native':run(binary)}
 with a.out.open('x')as out:json.dump(report,out,indent=2);out.write('\n')
 print(json.dumps({'out':str(a.out),'rows':len(report['native']['rows']),'events':len(report['native']['events']),'images':len(report['native']['images'])}))
if __name__=='__main__':main()
