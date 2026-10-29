#!/usr/bin/env python3
"""Bounded original audio listener, attenuation, admission and volume calls.

No Wine/audio device. PC24 runtime and the dumped original sine table. Only
DirectSound output, timer and physical playback-completion polling are stubs.
"""
import argparse, hashlib, json, struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP, UC_X86_REG_EIP
from emulate_particle_scheduler import machine

EXE = '/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe'
EMITTER = 0x5e7d38
bits = lambda x: struct.unpack('<I', struct.pack('<f', x))[0]

def setup(binary):
    u, put, word, ret, call = machine(binary)
    u.mem_write(0x628c7c, Path('evidence/reference/native-sine-table.bin').read_bytes())
    def floats(address, values): u.mem_write(address, struct.pack('<'+'f'*len(values), *values))
    def read(address, count=1): return list(struct.unpack('<'+'f'*count, u.mem_read(address, count*4)))
    put(0x5e3564, 0)
    return u, put, word, ret, call, floats, read

def listener(binary, c):
    u, put, word, ret, call, floats, read = setup(binary)
    put(0x55b07c, c['playerEnabled']); floats(0x578d24, c['playerPosition']); put(0x578d1e, c['playerYaw'])
    floats(0x57d768, c['cameraPosition']); put(0x57d776, c['cameraYaw']); result=[]
    def hook(uc, address, size, data):
        if address == 0x49f880:
            sp=u.reg_read(UC_X86_REG_ESP)
            result.append({'position':read(word(sp+4),3),'yawUnits':word(sp+8)&65535})
            # Stop exactly at the shared audio call, before unrelated UI work
            # in44bdd0. 44bd30 uses the same preceding source selection.
            u.reg_write(UC_X86_REG_EIP,0x30000000)
    u.hook_add(UC_HOOK_CODE,hook);call(c['entry'])
    assert len(result)==1
    return result[0]

def spatial(binary,c):
    u,put,word,ret,call,floats,read=setup(binary)
    put(EMITTER,1);floats(EMITTER+4,c.get('position',[0,0,200]));floats(EMITTER+0x10,c.get('min',[-1,-1,-1]));floats(EMITTER+0x1c,c.get('max',[1,1,1]))
    floats(EMITTER+0x28,[c.get('near',100),c.get('far',300)]);put(EMITTER+0x30,c['flags']);put(EMITTER+0x38,c.get('physical',0));put(EMITTER+0x3c,3)
    floats(EMITTER+0x44,[c.get('fade',1),1,c.get('volume',1),c.get('pan',0)])
    floats(0x5e7d20,c.get('listener',[0,0,0]));put(0x5e7d18,c.get('yaw',0))
    for i,v in enumerate(c.get('voices',[])):
        base=0x5ccf98+i*0x24;put(base+4,int(v.get('playing',True)));put(base+8,int(v.get('allocated',True)));put(base+0x18,v.get('sample',3));put(base+0xc,bits(v['volume']))
    # Store original x87 return as float32; no arithmetic is replaced.
    stub,out=0x30005000,0x30006000
    code=b'\x68'+struct.pack('<I',EMITTER)+b'\xe8'+struct.pack('<i',0x49f060-(stub+10))+b'\x83\xc4\x04\xd9\x1d'+struct.pack('<I',out)+b'\xc3'
    u.mem_write(stub,code);call(stub);volume=read(out)[0];audible=call(0x49f540,EMITTER)
    return {'spatialVolume':volume,'admitted':bool(audible)}

def update_volume(binary,c):
    u,put,word,ret,call,floats,read=setup(binary)
    put(EMITTER,1);floats(EMITTER+4,c.get('position',[0,0,200]));floats(EMITTER+0x10,[-1,-1,-1]);floats(EMITTER+0x1c,[1,1,1])
    floats(EMITTER+0x28,[100,300]);put(EMITTER+0x30,c['flags']);put(EMITTER+0x38,0);put(EMITTER+0x3c,0)
    floats(EMITTER+0x44,[c.get('fade',1),1,1,0]);put(0x5ccf9c,1);put(0x5ccfa0,1);put(0x5ccfb0,0);put(0x5ccfa4,bits(c.get('previousVolume',0)))
    put(0x5cd41c,int(c.get('loop',False)))
    put(0x64a808,0x30002000);u.mem_write(0x30002000,b'\xc3');put(0x5e7d2c,1000);put(0x5edfa8,0)
    floats(0x30003000,c.get('listener',[0,0,0]));trace=[]
    def hook(uc,address,size,data):
        sp=u.reg_read(UC_X86_REG_ESP)
        if address==0x30002000:ret(1000+c.get('elapsedMs',0))
        elif address==0x49dd90:ret() # DirectSound completed-buffer polling
        elif address==0x49df90:
            value=read(sp+8)[0];trace.append({'volume':value});put(0x5ccfa4,bits(value));ret()
        elif address in [0x49e060,0x49de80]:ret()
        elif address==0x49dcd0:trace.append({'stop':word(sp+4)});ret()
        elif address==0x49db40:raise RuntimeError('Fixture must use an already allocated physical voice')
    u.hook_add(UC_HOOK_CODE,hook)
    call(0x49f750,0,bits(c['volume']),0);call(0x49f880,0x30003000,0)
    return {'calls':trace,'fade':read(EMITTER+0x44)[0],'storedVolume':read(EMITTER+0x4c)[0],'active':word(EMITTER)!=0}

def mix_sequence(binary,c):
    u,put,word,ret,call,floats,read=setup(binary)
    for i,volume in enumerate(c['volumes']):
        emitter=EMITTER+i*0x54;physical=0x5ccf98+i*0x24
        put(emitter,1);floats(emitter+4,[0,0,0]);floats(emitter+0x28,[100,300]);put(emitter+0x30,4);put(emitter+0x38,i);put(emitter+0x3c,0)
        floats(emitter+0x44,[1,1,volume,0]);put(physical+4,1);put(physical+8,1);put(physical+0x18,0);put(physical+0xc,bits(c['previous'][i]))
    put(0x5cd41c,1);put(0x64a808,0x30002000);u.mem_write(0x30002000,b'\xc3');put(0x5e7d2c,1000);floats(0x30003000,[0,0,0]);calls=[]
    def hook(uc,address,size,data):
        sp=u.reg_read(UC_X86_REG_ESP)
        if address==0x30002000:ret(1000)
        elif address==0x49dd90:ret()
        elif address==0x49df90:
            slot=word(sp+4);value=read(sp+8)[0];calls.append({'slot':slot,'volume':value});put(0x5ccfa4+slot*0x24,bits(value));ret()
        elif address in [0x49e060,0x49de80]:ret()
        elif address in [0x49dcd0,0x49db40]:raise RuntimeError('Unexpected voice allocation in bounded mix')
    u.hook_add(UC_HOOK_CODE,hook);steps=[]
    for _ in range(4):
        start=len(calls);call(0x49f880,0x30003000,0);steps.append(calls[start:])
    return steps

def gain(binary,c):
    u,put,word,ret,call,floats,read=setup(binary)
    call(0x49fe20,bits(c['slider']))
    put(0x5ccf98,0x30002000);put(0x30002000,0x30003000);put(0x3000303c,0x30004000)
    u.mem_write(0x30004000,b'\x31\xc0\xc2\x08\x00');db=[]
    def hook(uc,address,size,data):
        if address==0x30004000:db.append(struct.unpack('<i',u.mem_read(u.reg_read(UC_X86_REG_ESP)+8,4))[0])
    u.hook_add(UC_HOOK_CODE,hook);call(0x49df90,0,bits(c['volume']),1)
    return {'globalVolume':read(0x4df0d4)[0],'hundredthDb':db[0],'storedVolume':read(0x5ccfa4)[0]}

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('exe',nargs='?',default=EXE,type=Path);a=p.parse_args();binary=a.exe.read_bytes()
    listeners=[{'entry':entry,'playerEnabled':enabled,'playerPosition':player,'playerYaw':yaw,'cameraPosition':[9500.125,-723.5,1959.25],'cameraYaw':46263} for entry in [0x44bd30,0x44bdd0] for enabled in [0,1,2] for player,yaw in [([0,0,0],0),([-3024.366699,77.513313,-6370.230957],33051),([123.25,-100.125,-987.75],65535)]]
    spatial_cases=[]
    for flags in [1,2,4]:
      for count in [0,1,6,7,8]:
       for physical in [-1,0]:
        spatial_cases.append({'flags':flags,'physical':physical,'voices':[{'volume':1}]*count})
    # strict>.1, different sample, inactive, and complete-table inclusion
    for voices in [[{'volume':.1}],[{'volume':.10000001}],[{'volume':1,'allocated':False}],[{'volume':1,'playing':False}],[{'volume':1,'sample':4}],[{'volume':0}]*31+[{'volume':1}],[{'volume':0}]*32+[{'volume':1}]]:
        spatial_cases.append({'flags':4,'voices':voices})
    for flags in [1,2,4]:
      for distance in [0,63,100,200,300,301,1000,1001]:
       for fade in [1,.25]:
        spatial_cases.append({'flags':flags,'fade':fade,'position':[0,0,distance] if flags==4 else [0,0,0],'listener':[distance,0,0] if flags==1 else [0,0,0]})
    updates=[{'flags':flags,'volume':volume,'fade':fade,'listener':point,'loop':loop} for flags,point in [(1,[0,0,0]),(1,[501,0,0]),(2,[0,0,0]),(4,[0,0,0])] for volume in [0,.25,1] for fade in [1,.25] for loop in [False,True]]
    updates += [{'flags':4|stop,'volume':.5,'fade':.25,'elapsedMs':ms,'loop':True} for stop in [0,8] for ms in [8,100,1000]]
    sequences=[{'volumes':[1,1],'previous':[0,0]},{'volumes':[1,1],'previous':[.8,.8]},{'volumes':[.101,.101],'previous':[.101,.101]},{'volumes':[.5,0,.75],'previous':[.1,.8,0]}]
    gains=[{'slider':slider,'volume':volume} for slider in [0,.099,.1,.25,.5,.75,1] for volume in [0,.1,.25,.5,.75,.98,1] if not (slider==1 and volume==1)]
    for c in listeners:c['native']=listener(binary,c)
    for c in spatial_cases:c['native']=spatial(binary,c)
    for c in updates:c['native']=update_volume(binary,c)
    for c in gains:c['native']=gain(binary,c)
    for c in sequences:c['native']=mix_sequence(binary,c)
    result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','sineTable':'live dump initialized at027f','method':'Original44bd30/44bdd0 through49f880 entry,49f060/49f540,49f750+49f880,49fe20+49df90. DirectSound/timer/poll boundaries captured; source attenuation/count/admission/fade/volume arithmetic is unmodified.','listeners':listeners,'spatial':spatial_cases,'updates':updates,'gains':gains,'sequences':sequences,'gainBoundaryNote':'Unicorn handles log(0) exceptional sequence differently from host x87. Unity gain is excluded from this captured arithmetic set; verify_sound_gain_x87.c preserves that instruction sequence and confirms low32 result0.'}
    Path('evidence/native/sound-spatial-emulated.json').write_text(json.dumps(result,indent=2)+'\n')
    print('Captured',len(listeners),'listeners,',len(spatial_cases),'attenuation/admission,',len(updates),'update-volume,',len(gains),'gain cases')
