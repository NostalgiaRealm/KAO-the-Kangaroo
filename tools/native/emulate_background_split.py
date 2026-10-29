#!/usr/bin/env python3
"""Original 004a3190 background clear: the row passed to renderer entry 24.

Runs the unchanged executable in Unicorn at FPCW 0x007f for every 16-bit camera
pitch (0057d774) and sky types 0-4, at the 640x480 reference size. The entry-24
call through 005ccd88 is captured (row, color1, color2) and returned without
drawing; 10001e70 then fills (0,0,W,row) with color1 and (0,row,W,H) with color2.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

ROOT=Path(__file__).resolve().parents[2]
EXE=ROOT/'recovered-source/inputs/installed-kao.exe/kao.exe'

def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--out',default=str(ROOT/'evidence/native/background-split-emulated.json'))
    a=ap.parse_args();binary=EXE.read_bytes();u,put,word,ret,call=machine(binary);stub=0x30001000;calls=[]
    u.mem_write(stub,b'\xc3');put(0x5ccd88,stub)
    def hook(uc,address,size,data):
        if address==stub:sp=u.reg_read(UC_X86_REG_ESP);calls.append([word(sp+4),word(sp+8),word(sp+12)])
    u.hook_add(UC_HOOK_CODE,hook,begin=stub,end=stub)
    put(0x628c74,480);put(0x632c88,640);put(0x55ad18,0x00e9fdfd);put(0x55ad1c,0x001c7de4)
    rows={}
    for sky in range(5):
        put(0x55b1c4,sky);out=[]
        for pitch in range(65536):
            put(0x57d774,pitch);calls.clear();call(0x4a3190);assert len(calls)==1
            row,c1,c2=calls[0];assert (c1,c2)==(0x00e9fdfd,0x001c7de4);out.append(row)
        rows[str(sky)]=out
    report={'format':'kao-background-split-emulation-v1','binarySha256':hashlib.sha256(binary).hexdigest(),'function':'0x4a3190','fpcw':'0x007f',
            'tool':'tools/native/emulate_background_split.py','screen':[640,480],'rowsBySkyType':rows}
    Path(a.out).write_text(json.dumps(report,separators=(',',':'))+'\n')
    print({k:(min(v),max(v),len(set(v))) for k,v in rows.items()})

if __name__=='__main__':main()
