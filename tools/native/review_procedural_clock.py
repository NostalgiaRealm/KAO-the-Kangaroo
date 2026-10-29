#!/usr/bin/env python3
"""Probe original procedural clock lifetimes with no active texture resources."""
import argparse, csv, hashlib, json, struct
from pathlib import Path
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32
from unicorn.x86_const import UC_X86_REG_ESP, UC_X86_REG_EIP

def main():
    p=argparse.ArgumentParser();p.add_argument('--output',required=True,type=Path);a=p.parse_args()
    original=Path('recovered-source/inputs/installed-kao.exe/kao.exe');binary=original.read_bytes()
    sha=hashlib.sha256(binary).hexdigest();assert sha=='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
    u=Uc(UC_ARCH_X86,UC_MODE_32);pe=struct.unpack_from('<I',binary,60)[0]
    count=struct.unpack_from('<H',binary,pe+6)[0];opt=struct.unpack_from('<H',binary,pe+20)[0]
    base=struct.unpack_from('<I',binary,pe+52)[0];size=struct.unpack_from('<I',binary,pe+80)[0]
    u.mem_map(base,(size+4095)&~4095);u.mem_write(base,binary[:4096])
    for i in range(count):
        _,rva,n,raw=struct.unpack_from('<4I',binary,pe+24+opt+i*40+8)
        if n:u.mem_write(base+rva,binary[raw:raw+n])
    stack,finish=0x10000000,0x30000000;u.mem_map(stack,0x1000);u.mem_map(finish,0x1000)
    def call(address):
        u.mem_write(stack+0x800,struct.pack('<I',finish));u.reg_write(UC_X86_REG_ESP,stack+0x800)
        u.emu_start(address,finish,timeout=1000000,count=10000)
        assert u.reg_read(UC_X86_REG_EIP)==finish
    def state(label):
        cadence,resources,phase=struct.unpack('<3I',u.mem_read(0x5b457c,12))
        return {'label':label,'cadence':cadence,'resources':resources,'phase':phase,'levelTick':struct.unpack('<I',u.mem_read(0x557d3c,4))[0]}
    states=[state('initial')]
    for _ in range(13):call(0x494c00)
    states.append(state('after13Dispatches'));call(0x493ef0);states.append(state('resourceInitialize'))
    for _ in range(8):call(0x494c00)
    states.append(state('after8MoreDispatches'));call(0x493f10);states.append(state('emptyResourceCleanup'))
    u.mem_write(0x557d3c,struct.pack('<I',400));call(0x494c00);states.append(state('levelTick400'))
    u.mem_write(0x557d3c,struct.pack('<I',10));call(0x494c00);states.append(state('levelTickRewound10'))
    u.mem_write(0x5b4584,struct.pack('<I',65535));call(0x494c00);states.append(state('phaseWrap'))
    export=Path('recovered-source/modules/installed-kao.exe/attempt-0003/export')
    refs=[x for x in csv.DictReader((export/'references.tsv').open(),delimiter='\t') if x['to'] in ['005b4584','005b457c']]
    result={'schema':1,'inputSha256':sha,'toolSha256':hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
            'scope':'Unmodified clock/init/empty-cleanup instructions; active resource teardown and checkpoint dispatcher not executed by this bounded probe',
            'states':states,'canonicalClockReferences':refs,'phaseStores':[x for x in refs if x['to']=='005b4584' and 'WRITE' in x['type']]}
    assert [s['phase'] for s in states]==[0,13,13,21,21,22,23,0]
    assert [s['cadence'] for s in states]==[0,13,0,8,0,1,2,3]
    with a.output.open('x') as f:json.dump(result,f,indent=2);f.write('\n')
    print(json.dumps({'states':states,'phaseStoreCount':len(result['phaseStores'])}))

if __name__=='__main__':main()
