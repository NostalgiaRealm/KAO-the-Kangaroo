#!/usr/bin/env python3
"""Original state4 admission, next-global-quarter dispatcher and checkpoint save.

Runs46b0a8..46b18f admission,44b345..44b3c1 predispatch and complete41b9a0.
Archive subsystem bodies, particle creation and reflection geometry are captured
leaves. Synthetic pose markers stand in for intervening physics; no full-world
simulation is claimed. vBonus44cf00/vNext44cd20 guards execute unmodified.
"""
import argparse, hashlib, json, struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP, UC_X86_REG_EIP, UC_X86_REG_ECX, UC_X86_REG_EBX
from emulate_particle_scheduler import machine


def capture(binary, admission):
    u, put, word, ret, call=machine(binary); events=[]
    archive=0x30010000
    def floats(a): return list(struct.unpack('<3f',u.mem_read(a,12)))
    def row(name, **extra):
        events.append({'call':name,'tick':word(0x557d3c),'pending':word(0x557d38),
                       'checkpoints':word(0x566b74),'cooldown':word(0x566bb0),**extra})
    archive_hooks={0x4922e0,0x4ac1d0,0x46d2f0,0x40ef50,0x443620,0x429bf0,0x41b0f0,0x43d260,0x4a0a80,0x45c340}
    def hook(uc,a,size,data):
        sp=u.reg_read(UC_X86_REG_ESP)
        if a==0x41b9a0: row('save',argument=word(sp+4),position=floats(0x578d24))
        elif a==0x418140:
            address,count=word(sp+4),word(sp+8)
            row('archive-field',address=f'{address:08x}',bytes=count,value=bytes(u.mem_read(address,count)).hex())
            ret();u.reg_write(UC_X86_REG_ESP,u.reg_read(UC_X86_REG_ESP)+8)
        elif a in archive_hooks: row(f'archive-{a:08x}',position=floats(0x578d24));ret()
        elif a==0x4764e0:
            descriptor=word(sp+8);row('pickup-effect',classId=word(sp+4),position=floats(descriptor),param1=word(descriptor+0x34));ret()
        elif a==0x444650: row('reflection-query',position=floats(word(sp+4)));ret(0)
        elif a in [0x42ebd0,0x4182d0]:ret()
        elif a==0x45c520:ret(0)
    u.hook_add(UC_HOOK_CODE,hook)
    for a,v in {0x557d3c:admission,0x557d38:0,0x566a18:1,0x578de0:0,0x566b74:2,
                0x4daad0:100,0x566198:1,0x566bb0:0,0x635758:0,0x52366c:archive,0x578d58:0}.items():put(a,v)
    u.mem_write(0x55a888,b'level.01\0');u.mem_write(0x56608c,struct.pack('<f',1));u.mem_write(0x578d24,struct.pack('<3f',10,20,30))
    u.reg_write(UC_X86_REG_ESP,0x100ff000);u.reg_write(UC_X86_REG_EBX,0)
    u.emu_start(0x46b0a8,0x46b18f,count=10000);assert u.reg_read(UC_X86_REG_EIP)==0x46b18f
    row('admitted',position=floats(0x578d24));steps=[]
    for tick in range(admission+1,admission+6):
        put(0x557d3c,tick);u.reg_write(UC_X86_REG_ECX,word(0x557d38));u.reg_write(UC_X86_REG_EBX,0);u.reg_write(UC_X86_REG_ESP,0x100ff000)
        before=len(events);u.emu_start(0x44b345,0x44b3c1,count=100000);assert u.reg_read(UC_X86_REG_EIP)==0x44b3c1
        steps.append({'tick':tick,'pending':word(0x557d38),'checkpoints':word(0x566b74),'cooldown':word(0x566bb0),'events':events[before:]})
        if word(0x557d38)==0:break
        # Explicit marker for each completed intervening physics dispatch.
        u.mem_write(0x578d24,struct.pack('<3f',10+(tick-admission),20,30))
    return {'admissionTick':admission,'events':events,'steps':steps,'graphic':floats(0x523618),
            'visible':bool(u.mem_read(0x523641,1)[0]),'available':word(0x523660)}


def guard(binary, function, pending, parent=False, boss=False):
    u,put,word,ret,call=machine(binary);events=[]
    put(0x557d38,pending);put(0x523664,int(parent));put(0x55a0c8,1)
    u.mem_write(0x55a888,b'boss.05\0' if boss else b'level.01\0');u.mem_write(0x30001000,b'level.02\0')
    def hook(uc,a,size,data):
        if a in [0x46d750,0x457b10,0x42ec60]:events.append(f'{a:08x}');ret()
    u.hook_add(UC_HOOK_CODE,hook);call(function,0x30001000)
    return {'function':f'{function:08x}','pending':pending,'parentArchive':parent,'boss':boss,
            'native':{'pending':word(0x557d38),'events':events}}


if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
    result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':__doc__,
            'cases':[capture(binary,tick) for tick in range(124,132)],
            'guards':[guard(binary,fn,state,parent,boss) for fn in [0x44cf00,0x44cd20]
                      for state in [0,4,12,13,14,16] for parent,boss in [(False,False),(True,False),(False,True)]]}
    Path('evidence/native/checkpoint-dispatch-emulated.json').write_text(json.dumps(result,indent=2)+'\n')
    print('Captured8 original checkpoint admission/commit sequences and36 request guards')
