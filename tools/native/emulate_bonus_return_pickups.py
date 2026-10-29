#!/usr/bin/env python3
"""Execute original4b06b0 optional parent pickup restoration; no Wine/files writes.

Both cases supply a restored parent pickup archive and collected bitmap. Only
logging is intercepted. Caller apply flag is the native5581ec value:0 on bonus
entry,1 when state7 is consumed while a parent archive exists.
"""
import argparse,hashlib,json
from pathlib import Path
from unicorn import UC_HOOK_CODE
from emulate_particle_scheduler import machine


def capture(binary, apply):
    u,put,word,ret,call=machine(binary)
    def hook(uc,address,size,data):
        if address==0x42ebd0:ret()
        elif address==0x42ec60:raise RuntimeError('Original rejected fixture')
    u.hook_add(UC_HOOK_CODE,hook)
    base=0x30001000
    types=[0,1,2,3,4,5,6,7,8,9,10]
    items=[]
    for index,kind in enumerate(types):
        address=base+index*48
        put(address+12,2);put(address+16,kind)
        u.mem_write(address+0x29,bytes([0,1,index]))
        items.append({'index':index,'type':kind,'difficulty':2,'active':False,'hidden':True,'resolvedType':index})
    collected=(1<<len(items))-1
    put(0x6473e0,len(items));put(0x64522c,collected);put(0x647364,0)
    for address,value in [(0x647404,3),(0x647400,562),(0x6473fc,1),(0x647408,0)]:put(address,value)
    call(0x4b06b0,0,base,len(items),apply)
    result=[]
    for item in items:
        raw=bytes(u.mem_read(base+item['index']*48+0x29,3))
        result.append({**item,'active':bool(raw[0]),'hidden':bool(raw[1]),'resolvedType':raw[2]})
    return {'apply':bool(apply),'items':items,'collectedWords':[collected],
            'native':{'items':result,'coins':word(0x566080),'gloves':word(0x4daad8),'lives':word(0x56600c),'checkpoints':word(0x566b74)}}

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
    result={'scope':__doc__,'binarySha256':hashlib.sha256(binary).hexdigest(),'cases':[capture(binary,x) for x in [0,1]]}
    path=Path('evidence/native/bonus-return-pickups-emulated.json');path.write_text(json.dumps(result,indent=2)+'\n');print(path)
