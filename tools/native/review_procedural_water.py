#!/usr/bin/env python3
"""Execute the original stateless water kernel over controlled indexed pixels."""
import argparse, base64, hashlib, json, struct, sys
from pathlib import Path
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32
from unicorn.x86_const import UC_X86_REG_ESP, UC_X86_REG_EIP, UC_X86_REG_FPCW
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from kao_formats import read_procedural

def run(binary, descriptor, source, tick):
    u = Uc(UC_ARCH_X86, UC_MODE_32); u.reg_write(UC_X86_REG_FPCW, 0x007f)
    pe = struct.unpack_from('<I', binary, 60)[0]
    count = struct.unpack_from('<H', binary, pe+6)[0]; opt = struct.unpack_from('<H', binary, pe+20)[0]
    base = struct.unpack_from('<I', binary, pe+52)[0]; size = struct.unpack_from('<I', binary, pe+80)[0]
    u.mem_map(base, (size+4095)&~4095); u.mem_write(base, binary[:4096])
    for i in range(count):
        _, rva, n, raw = struct.unpack_from('<4I', binary, pe+24+opt+i*40+8)
        if n: u.mem_write(base+rva, binary[raw:raw+n])
    stack, heap, finish = 0x10000000, 0x20000000, 0x30000000
    u.mem_map(stack, 0x20000); u.mem_map(heap, 0x40000); u.mem_map(finish, 0x1000)
    u.mem_write(heap, descriptor)
    u.mem_write(heap+0x244c, descriptor[0x205d:0x205f])
    u.mem_write(heap+0x2048, struct.pack('<I', heap+0x20000))
    u.mem_write(heap+0x815c, struct.pack('<I', heap+0x10000))
    u.mem_write(heap+0x10000, source); u.mem_write(0x5b4584, struct.pack('<I', tick))
    sp = stack+0x1f000; u.mem_write(sp, struct.pack('<2I', finish, heap)); u.reg_write(UC_X86_REG_ESP, sp)
    u.emu_start(0x4946d0, finish, timeout=10000000, count=3000000)
    if u.reg_read(UC_X86_REG_EIP) != finish: raise RuntimeError('Original water kernel did not return')
    return bytes(u.mem_read(heap+0x20000, len(source)))

def main():
    p=argparse.ArgumentParser(); p.add_argument('--output', required=True, type=Path)
    p.add_argument('--names',nargs='+',default=['362','722','934','1001','1176','926','1165','720'])
    p.add_argument('--ticks',nargs='+',type=int,default=[0,8,1024,65528]);a=p.parse_args()
    exe=Path('recovered-source/inputs/installed-kao.exe/kao.exe'); binary=exe.read_bytes()
    expected='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
    assert hashlib.sha256(binary).hexdigest()==expected
    cases=[]
    for name in a.names:
        path=Path('extracted/world/textures/8bit')/(name+'.pt'); raw=path.read_bytes(); d=read_procedural(raw,str(path)); d.pop('paletteRGB')
        source=bytes(((i//d['width'])*37+(i%d['width'])*13)%256 for i in range(d['width']*d['height']))
        for tick in a.ticks:
            assert 0<=tick<=65535
            native=run(binary,raw,source,tick)
            cases.append({'name':name,'tick':tick,'descriptor':d,'sourceDescriptorSha256':hashlib.sha256(raw).hexdigest(),
                          'sourceBase64':base64.b64encode(source).decode(),'nativeBase64':base64.b64encode(native).decode()})
    report={'schema':1,'scope':'Unmodified 004946d0 plus original integer conversion, controlled indexed pixels and original shipped descriptors; no runtime or campaign claim',
            'inputSha256':expected,'toolSha256':hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),'fpcw':'0x007f','cases':cases}
    with a.output.open('x') as out: json.dump(report,out,indent=2);out.write('\n')
    print(json.dumps({'cases':len(cases),'pixels':sum(len(base64.b64decode(c['nativeBase64'])) for c in cases),'output':str(a.output)}))

if __name__=='__main__':main()
