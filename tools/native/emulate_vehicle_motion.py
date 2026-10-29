#!/usr/bin/env python3
"""Execute original attached-vehicle math in Unicorn, without Wine or source writes.

The two animation helpers are no-op hooks. Trig initialization, control math,
movement, x87 atan/sqrt and __ftol execute original EXE instructions. This
isolates arithmetic; it does not validate animation, input, floors or collision.
"""
import argparse,hashlib,json,math,re,struct
from pathlib import Path
from unicorn import Uc,UC_ARCH_X86,UC_MODE_32,UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_EAX,UC_X86_REG_FPCW,UC_X86_REG_FPSW,UC_X86_REG_FPTAG

ROOT=Path(__file__).resolve().parents[2]
KEYS={'right':0x566b4c,'left':0x566b54,'strafeRight':0x566a74,'strafeLeft':0x566a3c,'forward':0x566bb4,'backward':0x565c70}
PROFILE={'minspeed':0x4daae8,'maxspeed':0x4daaec,'maxstrafe':0x4daaf0,'vspeed':0x4daaf4,'hspeed':0x4daaf8,'acceleration':0x4daafc}
f=lambda n:struct.unpack('<f',struct.pack('<f',n))[0]

class Kernel:
    def __init__(self,binary,control_word):
        self.u=u=Uc(UC_ARCH_X86,UC_MODE_32);self.control_word=control_word
        pe=struct.unpack_from('<I',binary,60)[0];count=struct.unpack_from('<H',binary,pe+6)[0];opt=struct.unpack_from('<H',binary,pe+20)[0]
        base=struct.unpack_from('<I',binary,pe+24+28)[0];size=struct.unpack_from('<I',binary,pe+24+56)[0]
        u.mem_map(base,(size+4095)&~4095);u.mem_write(base,binary[:4096])
        for i in range(count):
            vs,rva,raw_size,raw=struct.unpack_from('<4I',binary,pe+24+opt+i*40+8)
            if raw_size:u.mem_write(base+rva,binary[raw:raw+raw_size])
        self.stack=0x10000000;self.heap=0x20000000;self.finish=0x30000000
        u.mem_map(self.stack,0x20000);u.mem_map(self.heap,0x20000);u.mem_map(self.finish,4096)
        def hook(uc,address,size,data):
            if address in (0x467ce0,0x42c3f0):
                sp=uc.reg_read(UC_X86_REG_ESP);ret=self.read(sp,'I');uc.reg_write(UC_X86_REG_ESP,sp+4);uc.reg_write(UC_X86_REG_EAX,0);uc.reg_write(UC_X86_REG_EIP,ret)
            elif address==self.finish:uc.emu_stop()
        u.hook_add(UC_HOOK_CODE,hook)
        # The live table is byte-identical to 53/64-bit initialization, while
        # gameplay hardware breakpoints observe 0x007f. D3D changes precision
        # after the startup table was computed; do not conflate these phases.
        u.reg_write(UC_X86_REG_FPCW,0x27f);u.reg_write(UC_X86_REG_FPSW,0);u.reg_write(UC_X86_REG_FPTAG,0xffff)
        self.call(0x4a56a0)
        u.reg_write(UC_X86_REG_FPCW,control_word)
    def write(self,address,fmt,*values):self.u.mem_write(address,struct.pack('<'+fmt,*values))
    def read(self,address,fmt):
        v=struct.unpack('<'+fmt,self.u.mem_read(address,struct.calcsize('<'+fmt)));return v[0] if len(v)==1 else list(v)
    def call(self,address):
        sp=self.stack+0x1f000;self.write(sp,'I',self.finish);self.u.reg_write(UC_X86_REG_ESP,sp)
        self.u.emu_start(address,self.finish,timeout=3000000,count=500000)
        if self.u.reg_read(UC_X86_REG_EIP)!=self.finish:raise RuntimeError(f'Kernel{address:x} did not return')
    def configure(self,case):
        for key,address in PROFILE.items():self.write(address,'f',case['profile'][key])
        self.write(0x5661c0,'I',2);self.write(0x4daad0,'i',100);self.write(0x5669ec,'I',0)
        self.write(0x578de0,'I',self.heap);self.write(self.heap+0x19c,'I',self.heap+0x1000)
        self.write(0x635758,'I',0)
        for address in [0x565a80,0x566bc8,0x566bc0]:self.write(address,'I',0)
        definition=case['definition']
        self.write(self.heap+0x1000+0x31c,'I',math.trunc(definition.get('object.rotate.z',10)*65536/360))
        self.write(self.heap+0x1000+0x314,'I',math.trunc(definition.get('object.strafe.z',5)*65536/360))
        self.write(self.heap+0x1000+0x30c,'f',definition.get('jump.height',5))
        initial=case['initial'];self.write(0x578dc4,'3f',*initial['velocity']);self.write(0x578dd0,'2f',initial['strafe'],initial['bank'])
        self.write(0x578d1c,'3H',initial['pitch']&65535,initial['yaw']&65535,initial['roll']&65535)
        self.write(0x578d24,'3f',*initial.get('position',[0,0,0]))
    def input(self,control):
        for key,address in KEYS.items():self.write(address,'I',bool(control.get(key,False)))
    def movement(self,options):
        self.write(0x566c74,'I',options.get('airTicks',0));self.write(0x566bc4,'f',options.get('slopeRise',0));self.call(0x468e00)
    def state(self):return {'velocity':self.read(0x578dc4,'3f'),'strafe':self.read(0x578dd0,'f'),'bank':self.read(0x578dd4,'f'),
        'yaw':self.read(0x578d1e,'H'),'pitch':self.read(0x578d1c,'H'),'roll':self.read(0x578d20,'h'),'position':self.read(0x578d24,'3f')}

def definitions():
    rows=[]
    for name in ['aligator','decha','decha_ex','lotnia','skuter','slizgacz']:
        d={};path=ROOT/'decoded/objects'/name/'control.def'
        for line in path.read_text().splitlines():
            line=re.split(r'//|;',line)[0];m=re.match(r'\s*([^=]+)=\s*(-?(?:\d+\.?\d*|\.\d+))\s*$',line)
            if m:d[m[1].strip().lower()]=f(float(m[2]))
        for difficulty,prefix in [(1,'em'),(2,'nm'),(4,'hm')]:
            rows.append({'name':name,'difficulty':difficulty,'definition':d,'profile':{key:d.get(prefix+'_'+key,0) for key in PROFILE}})
    return rows

def fixtures():
    cases=[]
    controls=[{}, {'right':True,'forward':True},{'left':True,'backward':True},{'strafeRight':True},
              {'strafeLeft':True},{'right':True,'strafeLeft':True},{'left':True,'right':True,'forward':True,'backward':True}]
    for n,row in enumerate(definitions()):
        for k,control in enumerate(controls):
            yaw=[0,8192,16384,20752,32768,49152,65520][k]
            velocity=[f(-math.sin((yaw&~7)*math.tau/65536)),0,f(-math.cos((yaw&~7)*math.tau/65536))]
            if k==3:velocity=list(map(f,[2.345,-.125,-1.234]))
            if k==4:velocity=list(map(f,[.001,.002,.001]))
            initial={'velocity':velocity,'strafe':f((k-3)*.3),'bank':f((k-3)*.2),'pitch':1234,'yaw':yaw,'roll':-123}
            cases.append({**row,'id':f"{row['name']}-{row['difficulty']}-{k}",'initial':initial,'control':control,'movement':{'airTicks':4 if k==3 else 0,'slopeRise':7.25}})
    return cases

def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('exe',type=Path)
    ap.add_argument('--output',type=Path,default=ROOT/'evidence/native/vehicle-motion-emulated.json')
    ap.add_argument('--fpcw',type=lambda x:int(x,0),default=0x7f,help='Gameplay control word; live reference is0x007f. Trig initialization always uses0x027f.')
    a=ap.parse_args();binary=a.exe.read_bytes()
    cases=fixtures();kernel=Kernel(binary,a.fpcw)
    for case in cases:
        kernel.configure(case);kernel.input(case['control']);kernel.call(0x4681e0);case['nativeAfterControl']=kernel.state()
        kernel.movement(case['movement']);case['nativeAfterMovement']=kernel.state()
    sensitivity=Kernel(binary,0x27f);differences=[]
    for case in cases:
        sensitivity.configure(case);sensitivity.input(case['control']);sensitivity.call(0x4681e0);control=sensitivity.state();sensitivity.movement(case['movement']);movement=sensitivity.state()
        if control!=case['nativeAfterControl'] or movement!=case['nativeAfterMovement']:differences.append({'id':case['id'],'control':control,'movement':movement})
    sequences=[]
    actions=[{}, {'forward':True,'right':True},{'forward':True,'strafeLeft':True},{'backward':True,'left':True},
             {'strafeRight':True},{'right':True,'strafeLeft':True},{'backward':True},{}]
    for row in definitions():
        initial={'velocity':list(map(f,[-.75,.02,.9])),'strafe':0,'bank':0,'pitch':0,'yaw':20752,'roll':0,'position':list(map(f,[123.45,184,-85.25]))}
        sequence={**row,'id':f"{row['name']}-{row['difficulty']}",'initial':initial,'samples':[]};kernel.configure(sequence)
        for tick in range(512):
            control=actions[(tick//64)%len(actions)];turn=(73 if control.get('right') else 0)-(73 if control.get('left') else 0)
            kernel.write(0x578d1e,'H',(kernel.read(0x578d1e,'H')+turn)&65535)
            movement={'airTicks':4 if tick%128>=96 else 0,'slopeRise':2.75}
            kernel.movement(movement)
            if tick%4==0:kernel.input(control);kernel.call(0x4681e0)
            sequence['samples'].append({'tick':tick,'externalYawDelta':turn,'control':control,'movement':movement,'native':kernel.state()})
        sequences.append(sequence)
    report={'binarySha256':hashlib.sha256(binary).hexdigest(),'method':'Unicorn original004a56a0 trig initialization,004681e0 control,00468e00 motion; only00467ce0 and0042c3f0 animation calls replaced with no-op returns. Original x87 atan/sqrt/__ftol execute unchanged.',
        'fpuControlWord':f'0x{a.fpcw:04x}','fpuEvidence':'evidence/reference/fpu-player-update.txt; collision and particle-manager also0x007f',
        'trigInitializationControlWord':'0x027f; 10240 generated floats byte-identical to live native-sine-table.bin',
        'fpuSensitivityControlWord':'0x027f','fpuSensitivityDifferences':differences,
        'scope':'Isolated attached-mode2 kernel fixtures with shipped profiles and explicit state. No native runtime, animation, floor/collision, input polling or full vehicle level validation.',
        'sequenceScope':'512 movements per profile; controls advance every4 movements after displacement, deterministic explicit yaw steps substitute the external steering kernel; air-rise input is synthetic. No collision or animation.',
        'cases':cases,'sequences':sequences}
    a.output.write_text(json.dumps(report,indent=2,allow_nan=False)+'\n');print(json.dumps({'cases':len(cases),'sequenceSamples':sum(len(s['samples']) for s in sequences),'fpuSensitivityDifferences':len(differences),'output':str(a.output)}))
if __name__=='__main__':main()
