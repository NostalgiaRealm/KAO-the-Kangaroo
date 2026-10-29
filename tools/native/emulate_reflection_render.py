#!/usr/bin/env python3
"""Execute original mirror matrix and character reflection buffer handoff.

The original43c040 actor/pass traversal,42db20 mirror matrix,42cbd0 matrix
product, and494f00 projected-vertex writes execute. Normal model pose/lighting,
floor query, and graphics submission are captured leaves. Allocator-origin RGB
is seeded with distinct sentinels, never claimed to predict actual heap bytes.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine
IDENTITY=[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1]
def hero_cases(binary):
 u,put,word,ret,call=machine(binary)
 for address in[0x4a09f0,0x45b090,0x45ada0]:u.hook_add(UC_HOOK_CODE,lambda u,a,s,d:ret(),begin=address,end=address)
 put(0x565d5c,1);put(0x578de0,0x30030000);put(0x3003019c,0x30031000);put(0x30031000,0x30032000)
 cases=[]
 for normal in[1,.9,.1,0,-1]:
  for enabled,reflective,hidden in[(1,1,False),(0,1,False),(1,0,False),(1,1,True)]:
   position=[12.125,30,-40.375];plane=[.125,normal,-.3,-4.5]
   put(0x635730,enabled);put(0x56622c,reflective);put(0x578d7c,int(hidden));u.mem_write(0x566059,b'\x01');u.mem_write(0x56605c,struct.pack('<f',123.5));put(0x30032090,1);put(0x30032094,123)
   u.mem_write(0x578d24,struct.pack('<3f',*position));u.mem_write(0x566088,struct.pack('<4f',*plane));call(0x4695f0)
   position=list(struct.unpack('<3f',struct.pack('<3f',*position)));plane=list(struct.unpack('<4f',struct.pack('<4f',*plane)))
   cases.append({'position':[position[0],position[1],-position[2]],'floorPlane':[plane[0],plane[1],-plane[2],plane[3]],'mapReflective':bool(enabled),'surfaceFlags':0x2000 if reflective else 0,'bodyVisible':not hidden,'initial':{'enabled':True,'height':123.5},'native':{'enabled':bool(u.mem_read(0x566059,1)[0]),'height':struct.unpack('<f',u.mem_read(0x56605c,4))[0],'vehicleEnabled':bool(word(0x30032090)),'vehicleHeight':struct.unpack('<i',u.mem_read(0x30032094,4))[0]}})
 return cases

def pickup_cases(binary):
 u,put,word,ret,call=machine(binary);captures=[];callback=0x30001000;put(0x5ccda8,callback);u.mem_write(callback,b'\xc3')
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x494f00:
   out,inp,n=word(sp+4),word(sp+8),word(sp+16);captures.append([list(struct.unpack('<3f',u.mem_read(inp+i*16,12)))for i in range(n)]);u.mem_write(out,b'\0'*(n*32));ret()
  else:ret()
 for address in[0x494f00,0x439550,callback]:u.hook_add(UC_HOOK_CODE,hook,begin=address,end=address)
 cases=[]
 for view in[IDENTITY,[.8,.123,.6,0,.3,.9,.4,0,.1,-.4,.8,0,17.25,-3.625,70.125,1]]:
  for position in[[12.125,25.75,100.375],[5.5,-70.25,200.75],[0,0,1]]:
   for height in[0,30.125,-42.5]:
    captures.clear();u.mem_write(0x57d728,struct.pack('<16f',*view));u.mem_write(0x30010000,struct.pack('<3f',*position))
    bits=lambda v:struct.unpack('<I',struct.pack('<f',v))[0]
    call(0x4441e0,0x30010000,1,bits(height),bits(32),bits(64),0,0xffffffff)
    cases.append({'position':[position[0],position[1],-position[2]],'width':32,'height':64,'planeHeight':height,'view':list(struct.unpack('<16f',struct.pack('<16f',*view))),'vertices':captures[0]if captures else None})
 return cases

def lifecycle_cases(binary):
 u,put,word,ret,call=machine(binary);fields=[];probe=[]
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x418140:
   addr,n=word(sp+4),word(sp+8);fields.append({'address':hex(addr),'bytes':n,'value':bytes(u.mem_read(addr,n)).hex()});ret();u.reg_write(UC_X86_REG_ESP,u.reg_read(UC_X86_REG_ESP)+8)
  elif address==0x444650:
   point=word(sp+4);probe.append(list(struct.unpack('<3f',u.mem_read(point,12))));u.mem_write(point+4,struct.pack('<f',7.25));ret(1)
  else:ret()
 addresses=[0x418140,0x444650,0x42ebd0,0x4182d0,0x4922e0,0x4ac1d0,0x46d2f0,0x40ef50,0x443620,0x429bf0,0x43d260,0x4a0a80,0x45c340,0x4764e0]
 hooks=[u.hook_add(UC_HOOK_CODE,hook,begin=addr,end=addr)for addr in addresses]
 put(0x52366c,0x30010000);put(0x566b74,3);put(0x63578c,1);put(0x635790,0x30020000);u.mem_write(0x578d24,struct.pack('<3f',10,20,30));u.mem_write(0x523618,struct.pack('<3f',1,2,3));u.mem_write(0x523640,b'\x00\x01');u.mem_write(0x52363c,struct.pack('<f',123));call(0x41b9a0,1)
 checkpoint={'archivedFields':fields.copy(),'reflectionQueries':probe,'graphicPosition':list(struct.unpack('<3f',u.mem_read(0x523618,12))),'reflectionEnabled':bool(u.mem_read(0x523640,1)[0]),'visible':bool(u.mem_read(0x523641,1)[0]),'height':struct.unpack('<f',u.mem_read(0x52363c,4))[0],'type':word(0x523628)}
 for h in hooks:u.hook_del(h)
 fields.clear();u.hook_add(UC_HOOK_CODE,hook,begin=0x418140,end=0x418140)
 owner=0x30030000;wrapper=0x30031000;put(owner+0x19c,wrapper);put(owner+0x90,1);put(owner+0x94,137);put(owner+0x34,0x2002);put(0x635798,1);put(0x635794,owner);put(0x635750,1);put(0x635754,owner);put(0x4d2d48,2)
 call(0x4abf20,0x30010000,owner);archived=fields.copy();call(0x4a8310)
 return{'checkpoint':checkpoint,'proxy':{'owner':hex(owner),'wrapper':hex(wrapper),'archiveFields':archived,'fullObjectReset':{'enabled':bool(word(owner+0x90)),'height':word(owner+0x94)}}}

def main():
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();u,put,word,ret,call=machine(binary)
 def floats(addr,values):u.mem_write(addr,struct.pack('<'+'f'*len(values),*values))
 matrices=[]
 for h in[0,1,-1,123.375,-524.2,1e7]:
  hb=struct.unpack('<I',struct.pack('<f',h))[0];call(0x42db20,0x30010000,hb);matrices.append({'height':struct.unpack('<f',struct.pack('<I',hb))[0],'matrix':list(struct.unpack('<16f',u.mem_read(0x30010000,64)))})
 actor=0x52b2f8;model=0x30020000;positions=0x30021000;mainbuf=0x30022000;mirrorbuf=0x30023000;face=0x30024000;state=0x30001000
 put(0x5ccda8,state);u.mem_write(state,b'\xc3');put(0x53eb78,1);put(actor+8,model);put(model,3);put(model+0xac,1)
 put(actor+0x70,positions);put(actor+0x74,mainbuf);put(actor+0x78,mirrorbuf);floats(actor+0x188,[1]);u.mem_write(actor+1,b'\x01');u.mem_write(actor+0x7f,b'\xff')
 floats(actor+0x44,[10,50,100]);floats(0x57d728,IDENTITY)
 for i,v in enumerate([[0,10,100],[20,30,100],[40,50,100]]):floats(positions+i*16,v+[0])
 maincolors=[0x102030,0x405060,0x708090];sentinels=[0x112233,0x445566,0x778899];captures=[];states=[]
 floats(0x5b45a0,[320,300,320,240,0,0,640,480]);floats(0x5b45c0,[1,1])
 def hook(uc,addr,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if addr==state:states.append([word(sp+4),word(sp+8)]);ret();return
  if addr==0x444d60:
   point,hit=word(sp+4),word(sp+8);floats(point+4,[25]);put(hit+16,face);put(face+24,0x2000);ret(1);return
  if addr==0x413a60:
   for i,c in enumerate(maincolors):put(mainbuf+i*32+28,c)
   ret(1);return
  if addr==0x413f60:
   buf=word(model+24);captures.append({'reflected':word(sp+8),'alpha':word(sp+12)&255,'passMask':word(sp+16)&255,'buffer':'mirror'if buf==mirrorbuf else'main','colors':[word(buf+i*32+28)for i in range(3)],'positions':[list(struct.unpack('<3f',u.mem_read(buf+i*32,12)))for i in range(3)]});ret();return
 for addr in[state,0x444d60,0x413a60,0x413f60]:u.hook_add(UC_HOOK_CODE,hook,begin=addr,end=addr)
 cases=[]
 for alpha in[255,128]:
  u.mem_write(actor+0x7f,bytes([alpha]));captures.clear();states.clear()
  for i,c in enumerate(sentinels):put(mirrorbuf+i*32+28,c)
  call(0x43c040,0);call(0x43c040,1);cases.append({'alpha':alpha,'mainColors':maincolors,'initialMirrorColors':sentinels,'draws':captures.copy(),'states':states.copy(),'finalMirrorColors':[word(mirrorbuf+i*32+28)for i in range(3)]})
 out={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':__doc__,'matrices':matrices,'characters':cases,'heroCases':hero_cases(binary),'pickupCases':pickup_cases(binary),'lifecycle':lifecycle_cases(binary)}
 Path('evidence/native/reflection-render-emulated.json').write_text(json.dumps(out,indent=2)+'\n');print(json.dumps(out['characters'],indent=2))
if __name__=='__main__':main()
