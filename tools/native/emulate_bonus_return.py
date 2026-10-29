#!/usr/bin/env python3
"""Bounded original state13 restore/dispatch/render boundary.

Executes44aad0,41b7e0 and4485b0 control flow. Asset loading, archive payloads
other than the clock, and subsystem bodies are explicit captured hooks. The
script hook executes original vBonus/vNext guards while state13 is pending.
The player hook executes original4a5600 against the cached keyboard table.
No Wine, renderer, real save mutation, or full-player simulation is used.
"""
import argparse, hashlib, json, struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP, UC_X86_REG_EIP, UC_X86_REG_EBX
from emulate_particle_scheduler import machine
from emulate_checkpoint_suspension import THUNKS


def capture(binary, settings):
    u, put, word, ret, call = machine(binary)
    tick = settings['restoredTick']
    calls = []
    # Separate archive headers, target string, and small instrumented callback
    # stubs live outside the immutable PE mapping.
    parent, current, saved, text = 0x30002000, 0x30002100, 0x30002200, 0x30002300
    u.mem_write(text, b'level.01\0')
    u.mem_write(0x55a888, b'bonus.01\0')
    for address, value in {
        0x557d38:13,0x557d3c:999,0x52365c:800,0x5581b0:settings.get('remaining',0),
        0x5581ac:3,0x557d44:settings.get('releaseVersion',1),0x563d18:settings.get('movieLoaded',0),
        0x563d28:0,0x55ace8:settings.get('menuEnabled',0),0x4daacc:settings.get('playerEnabled',1),
        0x55b07c:1,0x4cf680:settings.get('cameraEnabled',1),0x632cb4:settings.get('paused',0),
        0x5581a8:0,0x5581a4:0,0x5581d8:99,0x5581dc:0,0x55a0c8:settings.get('mask',1),
        0x523664:parent,0x52366c:current,0x523668:saved,0x4daad0:settings.get('bonusHealth',40),0x5581ec:1,
        0x63552c:0,0x628bd0:1,0x565c64:settings.get('deathTicks',0),0x56600c:3,0x578d84:settings.get('fallTicks',0),
        0x628be0:17,0x55a7cc:0,0x55a7c8:0,
    }.items(): put(address,value)
    u.mem_write(0x55a6b4+17, bytes([settings.get('cachedForward',0)]))

    def jump_call(start, target):
        return b'\xe8'+struct.pack('<i',target-(start+5))

    # Query the real action0 helper during the captured player dispatch.
    player_stub=0x30003000
    code=b'\x6a\x00'+jump_call(player_stub+2,0x4a5600)+b'\x83\xc4\x04\xa3'+struct.pack('<I',0x30005000)+b'\xc3'
    u.mem_write(player_stub,code)
    # Both original request guards must see state13, including an already
    # consumed parent archive pointer. Their side-effect hooks are not replaced.
    script_stub=0x30003100
    code=b''
    for target in [0x44cf00,0x44cd20]:
        code+=b'\x68'+struct.pack('<I',text)
        code+=jump_call(script_stub+len(code),target)+b'\x83\xc4\x04'
    code+=b'\xc3';u.mem_write(script_stub,code)

    def record(name, **extra):
        calls.append({'call':name,'tick':word(0x557d3c),'pending':word(0x557d38),
                      'suspended':word(0x5581d8),'health':word(0x4daad0),**extra})

    archive_hooks={0x4922e0,0x4ac1d0,0x46d2f0,0x40ef50,0x443620,0x429bf0,0x41b0f0,0x43d260,0x4a0a80,0x45c340}
    outer_hooks={0x4b0880:'save-bonus-result',0x4b06b0:'carry-inventory',0x453db0:'fade-color',
                 0x453f40:'fade-reset',0x457ad0:'mask-open',0x494d70:'begin-frame',
                 0x406540:'poll-window',0x449690:'present'}

    def hook(uc,address,size,data):
        sp=u.reg_read(UC_X86_REG_ESP)
        if address==0x44b28a:
            record('after-render-clock-increment');u.reg_write(UC_X86_REG_EIP,0x30000000)
        elif address==0x44b1e9 and settings.get('remaining',0):
            record('waiting-return');u.reg_write(UC_X86_REG_EIP,0x30000000)
        elif address==0x41b7c0:record('parent-name');ret(text)
        elif address==0x44a7f0:
            record('load-parent');put(0x557d3c,0);put(0x4daad0,settings.get('resetHealth',100));ret()
        elif address==0x41b7e0:record('restore-archive')
        elif address==0x418140:
            output,count=word(sp+4),word(sp+8)
            if output==0x557d3c:
                assert count==4;put(output,tick);record('restore-clock')
            ret();u.reg_write(UC_X86_REG_ESP,u.reg_read(UC_X86_REG_ESP)+8)
        elif address in archive_hooks:record(f'archive-{address:08x}');ret()
        elif address in [0x4182d0,0x49a740,0x42ebd0]:ret()
        elif address==0x4485b0:record('dispatch')
        elif address==0x44890f:
            # Skip only profiling arithmetic. Restore its saved EBX (native
            # POP at4489b5), then execute the genuine remaining epilogue.
            u.reg_write(UC_X86_REG_EBX,word(sp));u.reg_write(UC_X86_REG_ESP,sp+4)
            u.reg_write(UC_X86_REG_EIP,0x448a34)
        elif address in THUNKS:
            name=THUNKS[address];record(name)
            if name=='0046a7b0':
                if 'dispatchHealth' in settings:put(0x4daad0,settings['dispatchHealth'])
                u.reg_write(UC_X86_REG_EIP,player_stub)
            elif name=='00443080' and word(0x557d38)==13:u.reg_write(UC_X86_REG_EIP,script_stub)
            else:ret()
        elif address in [0x44cf00,0x44cd20]:record('script-vBonus' if address==0x44cf00 else 'script-vNext')
        elif address==0x44e140:
            record('refresh-input',cachedForward=bytes(u.mem_read(0x55a6b4+17,1))[0]);
            u.mem_write(0x55a6b4+17,bytes([settings.get('refreshedForward',0)]));ret()
        elif address==0x448d60:record('render',queriedForward=word(0x30005000));ret()
        elif address in outer_hooks:record(outer_hooks[address]);ret()

    u.hook_add(UC_HOOK_CODE,hook)
    try: call(0x44aad0)
    except Exception:
        print(settings,hex(u.reg_read(UC_X86_REG_EIP)),calls[-12:]);raise
    return {**settings,'native':{'calls':calls,'tick':word(0x557d3c),'lastLoadTick':word(0x52365c),
        'pending':word(0x557d38),'remaining':word(0x5581b0),'parentArchive':word(0x523664),
        'currentArchive':word(0x52366c),'checkpointAvailable':word(0x523660),'timerTick':word(0x628bc8),
        'health':word(0x4daad0),'queriedForward':word(0x30005000),'currentForward':bytes(u.mem_read(0x55a6b4+17,1))[0]}}


if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('exe',type=Path);args=parser.parse_args()
    binary=args.exe.read_bytes()
    cases=[{'name':f'phase-{tick}','restoredTick':tick,'cachedForward':1} for tick in [0,1,2,3,4,124,125,126,127,128,9999]]
    cases += [{'name':name,'restoredTick':124,'cachedForward':1,**extra} for name,extra in [
        ('mask-disabled',{'mask':0}),('player-disabled',{'playerEnabled':0}),('camera-disabled',{'cameraEnabled':0}),
        ('menu-enabled',{'menuEnabled':1}),('movie-active',{'movieLoaded':1}),('release-disabled',{'releaseVersion':0}),
        ('application-paused',{'paused':1}),('pending-blocks-retry',{'deathTicks':600,'fallTicks':600}),('input-new-press',{'cachedForward':0,'refreshedForward':1}),
        ('health-restored-after-warmup',{'bonusHealth':37,'resetHealth':100,'dispatchHealth':3}),
        ('delay-one',{'remaining':1}),('delay125',{'remaining':125})]]
    result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f',
        'scope':__doc__,'cases':[capture(binary,c) for c in cases]}
    Path('evidence/native/bonus-return-dispatch-emulated.json').write_text(json.dumps(result,indent=2)+'\n')
    print(f'Captured {len(cases)} bounded original bonus-return dispatcher cases')
