#!/usr/bin/env python3
"""Execute original model shade table/normal arithmetic, without a game runtime."""
import argparse, hashlib, json, math, random, struct
from pathlib import Path
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP, UC_X86_REG_EIP, UC_X86_REG_ESI, UC_X86_REG_FPCW, UC_X86_REG_FPSW, UC_X86_REG_FPTAG

SHA='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def f(x):return struct.unpack('<f',struct.pack('<f',x))[0]

class Original:
    def __init__(self,binary):
        self.u=u=Uc(UC_ARCH_X86,UC_MODE_32)
        pe=struct.unpack_from('<I',binary,60)[0];count=struct.unpack_from('<H',binary,pe+6)[0];opt=struct.unpack_from('<H',binary,pe+20)[0]
        base=struct.unpack_from('<I',binary,pe+52)[0];size=struct.unpack_from('<I',binary,pe+80)[0]
        u.mem_map(base,(size+4095)&~4095);u.mem_write(base,binary[:4096])
        for i in range(count):
            _,rva,n,raw=struct.unpack_from('<4I',binary,pe+24+opt+i*40+8)
            if n:u.mem_write(base+rva,binary[raw:raw+n])
        self.stack,self.heap,self.end=0x10000000,0x20000000,0x30000000
        u.mem_map(self.stack,0x20000);u.mem_map(self.heap,0x100000);u.mem_map(self.end,4096)
        self.injection=None;self.indices=[]
        def observe(uc,address,size,data):
            if address==0x41571b and self.injection is not None:
                for i,n in enumerate(self.injection):self.write(self.heap+0x50000+i*16,'3f',*n)
            elif address==0x415773:self.indices.append(self.read(0x647e38,'i'))
        u.hook_add(UC_HOOK_CODE,observe,begin=0x41571b,end=0x415773)
    def write(self,p,fmt,*v):self.u.mem_write(p,struct.pack('<'+fmt,*v))
    def read(self,p,fmt):
        v=struct.unpack('<'+fmt,self.u.mem_read(p,struct.calcsize('<'+fmt)));return v[0]if len(v)==1 else list(v)
    def fpu(self,word):
        self.u.reg_write(UC_X86_REG_FPCW,word);self.u.reg_write(UC_X86_REG_FPSW,0);self.u.reg_write(UC_X86_REG_FPTAG,0xffff)
    def table(self,word):
        values=[]
        for index in range(-252,253):
            self.fpu(word);sp=self.stack+0x1f000;self.write(sp+0x10,'i',index)
            self.u.reg_write(UC_X86_REG_ESP,sp);self.u.reg_write(UC_X86_REG_ESI,0x521954+(index+256)*4)
            self.u.emu_start(0x4102e7,0x410336,timeout=3000000,count=100000)
            assert self.u.reg_read(UC_X86_REG_EIP)==0x410336
            values.append(self.read(0x521954+(index+256)*4,'f'))
        return values
    def run(self,positions,faces,base,normal_input=None):
        self.fpu(0x007f);self.injection=normal_input;self.indices=[]
        count=len(positions)//3;record=self.heap;projected=self.heap+0x10000;triangles=self.heap+0x30000;normals=self.heap+0x50000
        self.u.mem_write(record,bytes(0x100));self.u.mem_write(projected,bytes(count*32))
        for i in range(count):self.write(projected+i*32,'3f',positions[i*3],positions[i*3+1],-positions[i*3+2])
        for i,face in enumerate(faces):self.write(triangles+i*16,'8H',face[0],0,face[1],0,face[2],0,0,0)
        self.write(record,'2I',count,len(faces));self.write(record+24,'2I',projected,triangles);self.write(record+36,'I',normals)
        self.write(record+0xa4,'4B',base[2],base[1],base[0],255);self.write(0x578e20,'I',0)
        sp=self.stack+0x1f000;self.write(sp,'2I',self.end,record);self.u.reg_write(UC_X86_REG_ESP,sp)
        self.u.emu_start(0x415580,self.end,timeout=3000000,count=3000000)
        assert self.u.reg_read(UC_X86_REG_EIP)==self.end
        return {'normalSums':[self.read(normals+i*16,'3f') for i in range(count)],'rgba':[self.read(projected+i*32+28,'4B')[2::-1]+[self.read(projected+i*32+31,'B')] for i in range(count)],'nondegenerateTableIndices':self.indices.copy()}

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--output',type=Path,required=True);a=ap.parse_args()
    exe=Path('recovered-source/inputs/installed-kao.exe/kao.exe');assert digest(exe)==SHA
    kernel=Original(exe.read_bytes())
    tables={f'{cw:04x}':kernel.table(cw)for cw in (0x027f,0x037f,0x007f)}
    # PC24 is the bounded render arithmetic assumption. PC53/64 tables are kept
    # separately so an unobserved initialization control word is not hidden.
    base=[255,191,73];randomizer=random.Random(0x415580)
    vectors=[[0,0,0],[1,0,0],[-1,0,0],[0,1,0],[0,0,1]]
    vectors += [[f(randomizer.uniform(-8,8))for _ in range(3)]for _ in range(256)]
    # Inputs adjacent to every table-bin boundary, using representable floats.
    for index in range(-251,252):
        x=f(index/252);y=f(math.sqrt(1-x*x));vectors.append([x,y,0])
    normal_case=kernel.run([0.0]*(len(vectors)*3),[],base,vectors)
    cases=[]
    synthetic=[('degenerate',[0,0,0,1,0,0,2,0,0],[[0,1,2]]),('shared-edge',[0,0,0,10,0,0,0,10,0,0,0,10],[[0,1,2],[0,3,1]]),('oblique',[12.125,-5.75,8.5,-7.25,21.5,2.125,4.75,9.875,-13.25,19.5,5.125,17.25],[[0,1,2],[0,3,1],[1,3,2]])]
    for name,positions,faces in synthetic:
        cases.append({'name':name,'positions':positions,'faces':faces,'base':base,'native':kernel.run(positions,faces,base)})
    for model in ('denis.win','boss2','boss3'):
        path=Path('public/assets/models/charact')/model/'output.bin.json'
        if not path.is_file():continue
        data=json.loads(path.read_text());positions=data['mesh']['sourcePositions'];faces=data['normalFaces']
        cases.append({'name':model,'source':str(path),'sourceSha256':digest(path),'positions':positions,'faces':faces,'base':base,'sourceIndices':data['mesh']['sourceIndices'],'native':kernel.run(positions,faces,base)})
    report={'schema':1,'scope':'Original4102e7..410336 table row instructions (including CRTacos),415580 normal accumulation/shading and418100 reciprocal sqrt execute unchanged. Model inputs are controlled or shipped prepared positions reflected into native view axes; no full pose/camera/GPU/runtime parity.','input':str(exe),'inputSha256':SHA,'toolSha256':digest(Path(__file__)),'sourceSha256':digest(Path('src/model-lighting.js')),'normalFpcw':'007f','tableIndices':[-252,252],'tables':tables,'normalArithmetic':{'base':base,'inputs':vectors,'native':normal_case,'injectionBoundary':'Only the already-accumulated normal buffer is populated at41571b for this separate normal-only case; whole model cases have no injection.'},'models':cases,'limits':['Model transforms use controlled identity in this first comparison; normal calculation and table response are isolated from transform/pose precision.','First table initialization precision is not a newly observed runtime fact; all three common control words are reported separately.','Invalid-domain padding indices outside±252 are not executed or reconstructed.']}
    with a.output.open('x')as out:json.dump(report,out,indent=2,allow_nan=False);out.write('\n')
    print(json.dumps({'output':str(a.output),'normals':len(vectors),'modelCases':len(cases),'tablePC24vs53Differences':sum(a!=b for a,b in zip(tables['007f'],tables['027f'])),'tablePC53vs64Differences':sum(a!=b for a,b in zip(tables['027f'],tables['037f']))}))

if __name__=='__main__':main()
