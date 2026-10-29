#!/usr/bin/env python3
"""Six labeled ordinary-plane branch controls through unchanged native code."""
import hashlib,json,struct
from pathlib import Path
from emulate_particle_scheduler import machine
from unicorn.x86_const import UC_X86_REG_EBX,UC_X86_REG_EDI,UC_X86_REG_ESP,UC_X86_REG_EIP

source=Path('recovered-source/inputs/installed-kao.exe/kao.exe')
sha=lambda p:hashlib.sha256(Path(p).read_bytes()).hexdigest()
assert sha(source)=='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
specs=[
 ('coincident',[[1,2,3],[1,2,3],[1,2,3]]),
 ('collinear',[[10,20,30],[11,22,33],[12,24,36]]),
 ('horizontal-up',[[0,5,0],[1,5,0],[0,5,1]]),
 ('horizontal-down',[[0,5,0],[0,5,1],[1,5,0]]),
 ('sloped-offset',[[-7315,52,8043],[-7300,65,8050],[-7310,57,8060]]),
 ('signed-zero',[[-0.,0.,-0.],[0.,0.,1.],[1.,0.,0.]]),
]
cases=[]
for name,vertices in specs:
 u,put,word,ret,call=machine(source.read_bytes());owner=0x20000000;points=owner+0x1000;face=owner+0x2000;u.mem_map(owner,0x10000)
 for i,v in enumerate(vertices):u.mem_write(points+i*16,struct.pack('<4f',*v,1))
 u.mem_write(face+16,struct.pack('<3H',0,2,1));put(owner+0x38,points);put(owner+0x4c,face);put(owner+0x58,1)
 stack=0x100ff000;finish=0x30000000;put(stack,0,0,0,0,0,0,0,finish)
 u.reg_write(UC_X86_REG_ESP,stack);u.reg_write(UC_X86_REG_EBX,owner);u.reg_write(UC_X86_REG_EDI,0)
 u.emu_start(0x4acae5,finish,count=10000,timeout=3000000);assert u.reg_read(UC_X86_REG_EIP)==finish
 native=list(struct.unpack('<4f',u.mem_read(face,16)));prepared=[native[0],native[1],-native[2],native[3]]
 cases.append(dict(name=name,nativeVertices=vertices,preparedVertices=[[x,y,-z]for x,y,z in vertices],nativePlane=native,preparedPlane=prepared,preparedBits=list(struct.unpack('<4I',struct.pack('<4f',*prepared)))))
out=Path('evidence/native/proxy-collision-plane-controls-original-20261026.json')
report=dict(schema=1,scope=__doc__,fpcw='007f',originalCode='004acae5..004acbf6',cases=cases,inputs={str(p):sha(p)for p in [source,Path(__file__),Path('tools/native/emulate_particle_scheduler.py')]},limits=['Controlled geometry only; no new shipped-content or gameplay claim.','Existing enabled/degenerate policy is not changed or adjudicated by these arithmetic controls.'])
with out.open('x')as f:json.dump(report,f,indent=2);f.write('\n')
print(json.dumps(dict(output=str(out),cases=len(cases),sha256=sha(out))))
