#!/usr/bin/env python3
"""Run isolated original 0x423820 in Unicorn, without launching the game.

The sphere broadphase is a controlled harness hook; the original CRT qsort,
polygon clip, cylinder/cone root test, direction, separation and ceiling
calculation execute original x86 instructions. Original files are read-only.
Requires the installed re-python environment (unicorn).
"""
import argparse, hashlib, json, math, struct
from pathlib import Path
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP, UC_X86_REG_EIP, UC_X86_REG_EAX,UC_X86_REG_FPCW

def floats(data): return list(struct.unpack('<'+'f'*(len(data)//4),data))
def run(binary, case):
    u=Uc(UC_ARCH_X86,UC_MODE_32);u.reg_write(UC_X86_REG_FPCW,0x007f)
    pe=struct.unpack_from('<I',binary,60)[0]; count=struct.unpack_from('<H',binary,pe+6)[0]; opt=struct.unpack_from('<H',binary,pe+20)[0]
    base=struct.unpack_from('<I',binary,pe+24+28)[0]; size=struct.unpack_from('<I',binary,pe+24+56)[0]
    u.mem_map(base,(size+4095)&~4095); u.mem_write(base,binary[:4096])
    for i in range(count):
        vs,rva,raw_size,raw=struct.unpack_from('<4I',binary,pe+24+opt+i*40+8)
        if raw_size:u.mem_write(base+rva,binary[raw:raw+raw_size])
    stack=0x10000000;u.mem_map(stack,0x200000)
    heap=0x20000000;u.mem_map(heap,0x200000)
    callback=0x30000000;finish=callback+0x10;u.mem_map(callback,4096);u.mem_write(callback,b'\xc3')
    def write_float(address,values):u.mem_write(address,struct.pack('<'+'f'*len(values),*values))
    def words(address,n):return struct.unpack('<'+'I'*n,u.mem_read(address,n*4))
    current=heap;previous=heap+16;result=heap+32
    write_float(current,case.get('current',[0,0,0]));write_float(previous,case.get('previous',case.get('current',[0,0,0])))
    faces=[];cursor=heap+256
    for face in case.get('faces',[]):
        vertices=cursor;cursor+=len(face['vertices'])*16
        for i,p in enumerate(face['vertices']):write_float(vertices+i*16,[*p,0])
        record=cursor;cursor+=32
        write_float(record,face['plane']);u.mem_write(record+16,struct.pack('<4H',*(list(range(len(face['vertices'])))+[0]*(4-len(face['vertices'])))))
        u.mem_write(record+24,struct.pack('<HHI',face.get('type',0)|(0x40 if len(face['vertices'])==4 else 0),0,0xffffffff))
        owner=cursor;cursor+=512
        faces.append(struct.pack('<4f5I',*face['plane'],record,vertices,owner,0,0))
    contacts=[]
    def returned(value):
        esp=u.reg_read(UC_X86_REG_ESP);ret=words(esp,1)[0]
        u.reg_write(UC_X86_REG_EAX,value);u.reg_write(UC_X86_REG_ESP,esp+4);u.reg_write(UC_X86_REG_EIP,ret)
    def hook(uc,address,size,data):
        esp=uc.reg_read(UC_X86_REG_ESP)
        if address==0x425240:
            output,capacity=words(esp+4,2)
            uc.mem_write(output,b''.join(faces[:capacity]));returned(min(len(faces),capacity))
        elif address==callback:
            face,direction,mode=words(esp+4,3)
            contacts.append({'face':words(face+16,1)[0],'direction':floats(uc.mem_read(direction,12)) if direction else None,'mode':mode})
        elif address==finish:uc.emu_stop()
    u.hook_add(UC_HOOK_CODE,hook)
    if 'sortValues' in case:
        for i,value in enumerate(case['sortValues']):u.mem_write(heap+i*36,struct.pack('<I7If',i,*([0]*7),value))
        sp=stack+0x1f0000;u.mem_write(sp,struct.pack('<5I',finish,heap,len(case['sortValues']),36,0x4237d0));u.reg_write(UC_X86_REG_ESP,sp)
        u.emu_start(0x4b3c4e,finish,timeout=3000000,count=2000000)
        return [words(heap+i*36,1)[0] for i in range(len(case['sortValues']))]
    shape=case.get('shape',[25,100,40,20]);sp=stack+0x1f0000
    u.mem_write(sp,struct.pack('<II4f4I',finish,result,*shape,current,previous,9,callback));u.reg_write(UC_X86_REG_ESP,sp)
    u.emu_start(0x423820,finish,timeout=3000000,count=2000000)
    if u.reg_read(UC_X86_REG_EIP)!=finish:raise RuntimeError(f"Native narrowphase did not return: {u.reg_read(UC_X86_REG_EIP):x}")
    return {'success':bool(u.reg_read(UC_X86_REG_EAX)),'offset':floats(u.mem_read(result,12)),
            'contacts':[{k:v for k,v in c.items() if k!='face'} for c in contacts]}

def fixtures():
    wall={'vertices':[[0,-100,-100],[0,200,-100],[0,200,100],[0,-100,100]],'plane':[1,0,0,0]}
    ceiling={'vertices':[[-100,100,-100],[100,100,-100],[100,100,100],[-100,100,100]],'plane':[0,-1,0,100]}
    wall_z={'vertices':[[-100,-100,0],[100,-100,0],[100,200,0],[-100,200,0]],'plane':[0,0,1,0]}
    ledge={'vertices':[[0,0,-100],[0,30,-100],[0,30,100],[0,0,100]],'plane':[1,0,0,0]}
    ramp={'vertices':[[-100,-80,-100],[100,80,-100],[100,80,100],[-100,-80,100]],'plane':[-.6246950475544243,.7808688094430303,0,0],'type':0x80}
    def rotated(face,angle):
        c,s=math.cos(angle),math.sin(angle)
        return {**face,'vertices':[[c*x-s*z,y,s*x+c*z] for x,y,z in face['vertices']],
                'plane':[c*face['plane'][0]-s*face['plane'][2],face['plane'][1],s*face['plane'][0]+c*face['plane'][2],face['plane'][3]]}
    opposite={**wall,'vertices':[[40-x,y,z] for x,y,z in reversed(wall['vertices'])],'plane':[-1,0,0,40]}
    sloped_ceiling={'vertices':[[-100,80,-100],[100,120,-100],[100,120,100],[-100,80,100]],'plane':[1/math.sqrt(26),-5/math.sqrt(26),0,500/math.sqrt(26)]}
    return [
      {'name':'wall-front','current':[20,0,0],'previous':[28,0,0],'faces':[wall]},
      {'name':'wall-back-one-sided','current':[-20,0,0],'faces':[wall]},
      {'name':'wall-back-two-sided','current':[-20,0,0],'faces':[{**wall,'type':0x80}]},
      {'name':'orthogonal-corner','current':[20,0,20],'faces':[wall,wall_z]},
      {'name':'lower-cone-ledge','current':[7,0,0],'faces':[ledge]},
      {'name':'lower-cone-clear','current':[15,0,0],'faces':[ledge]},
      {'name':'ceiling-contact','current':[0,0,0],'previous':[0,-20,0],'faces':[ceiling]},
      {'name':'ceiling-too-deep','current':[0,18,0],'faces':[ceiling]},
      {'name':'steep-ramp','current':[10,0,0],'faces':[ramp]},
      {'name':'wall-radius-boundary','current':[25,0,0],'faces':[wall]},
      {'name':'wall-radius-outside','current':[25.0001,0,0],'faces':[wall]},
      {'name':'wall-correction-over-limit','current':[-26,0,0],'previous':[28,0,0],'faces':[wall]},
      {'name':'narrow-corridor-rollback','current':[20,0,0],'previous':[20,0,110],'faces':[wall,opposite]},
      {'name':'diagonal-wall','current':[10,0,10],'faces':[rotated(wall,math.pi/4)]},
      {'name':'obtuse-corner','current':[20,0,20],'faces':[wall,rotated(wall,2*math.pi/3)]},
      {'name':'acute-corner','current':[10,0,10],'faces':[wall,rotated(wall,math.pi/3)]},
      {'name':'sloping-ceiling','current':[0,0,0],'faces':[sloped_ceiling]},
      {'name':'ceiling-contact-upper-boundary','current':[0,17.999,0],'faces':[ceiling]},
      {'name':'ceiling-contact-lower-boundary','current':[0,-2,0],'faces':[ceiling]},
      {'name':'cone-apex-edge','current':[0,0,0],'faces':[{**ledge,'vertices':[[0,0,-100],[0,20,-100],[0,20,100],[0,0,100]]}]},
    ]
if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('exe',type=Path);parser.add_argument('--output',type=Path,default=Path('evidence/native/player-collision-emulated.json'));args=parser.parse_args()
    binary=args.exe.read_bytes();cases=fixtures()
    for case in cases:case['native']=run(binary,case)
    sort_cases=[{'sortValues':values} for values in [[1,1],[2,1,2,1,2,1,2,1],[1]*9,list(range(20)),list(reversed(range(20))),[i%7 for i in range(128)]]]
    for case in sort_cases:case['nativeOrder']=run(binary,case)
    args.output.write_text(json.dumps({'fpcw':'0x007f','fpcwEvidence':'evidence/reference/fpu-timer.txt','binarySha256':hashlib.sha256(binary).hexdigest(),'method':'Unicorn x86 original423820 with hooked sphere broadphase only; original CRT qsort and all narrowphase instructions','cases':cases,'sortCases':sort_cases},indent=2)+'\n')
    print(json.dumps({'cases':len(cases),'output':str(args.output)}))
