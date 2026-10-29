#!/usr/bin/env python3
"""Execute original ice/steep selection and momentum branches in isolation."""
import argparse,hashlib,itertools,json,math
from pathlib import Path
from emulate_vehicle_motion import Kernel,f,ROOT
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP

PROFILE={'minspeed':f(.3),'maxspeed':3,'maxstrafe':1,'vspeed':1,'hspeed':1,'acceleration':f(.02)}
NORMALS=[[0,1,0],[.000001,1,-.000001],[.12,.98,-.04],[.2,.98,0],[.8,.6,0],[-.31,.75,.58],[.70710678,.4,-.70710678]]
CONTROLS=[{}, {'forward':True,'right':True},{'backward':True,'left':True},{'strafeLeft':True},{'strafeRight':True}]

def configure(kernel,case):
    kernel.configure(case);kernel.write(0x5661c0,'I',case['mode']);kernel.write(0x565914,'I',case['material'])
    kernel.write(0x578de0,'I',0);kernel.write(0x566088,'3f',*case['normal'])
    kernel.write(0x5661d0,'I',7);kernel.write(0x5660ac,'I',0 if case.get('enter') else 7)
    kernel.write(0x5660a4,'I',0 if case.get('enter') else 7)
    kernel.write(0x565aa4,'I',8);kernel.write(0x566b58,'I',9);kernel.write(0x565ffc,'I',10)
    kernel.write(0x578d0c,'I',1);kernel.write(0x578d08,'I',0)
    for i in range(16):kernel.write(0x565d5c+i*4,'I',20)

def fixtures():
    cases=[]
    for mode,material,n,control in itertools.product([1,3],[0,5],range(len(NORMALS)),range(len(CONTROLS))):
        cases.append({'id':f'mode{mode}-material{material}-normal{n}-control{control}',
            'mode':mode,'material':material,'normal':list(map(f,NORMALS[n])),'control':CONTROLS[control],
            'definition':{},'profile':PROFILE,'initial':{'velocity':list(map(f,[-.73,.02,.91])),
                'strafe':f(.37),'bank':f(-.23),'pitch':0,'yaw':20752,'roll':-123,'position':[123,184,-85]}})
    for mode,n,control in itertools.product([1,3],[0,4,5],[0,1,2]):
        if mode==3 and n==0:continue # selection exits steep mode on a flat normal before control.
        base=next(c for c in cases if c['mode']==mode and c['material']==(5 if mode==1 else 0) and c['normal']==list(map(f,NORMALS[n])) and c['control']==CONTROLS[control])
        cases.append({**base,'id':base['id']+'-entry','enter':True})
    return cases

def selection(kernel):
    cases=[]
    for old,material,grounded,stationary,counter,slope in itertools.product([0,1,3],[0,5],[False,True],[False,True],[0,15,16],[(.79,9),(.79,10),(.8,0)]):
        ny,air=slope;case={'oldMode':old,'material':material,'grounded':grounded,'stationary':stationary,'steepFrames':counter,'normalY':f(ny),'airFrames':air}
        for address,value in [(0x5661c0,old),(0x565914,material),(0x566198,int(grounded)),(0x5658e0,int(stationary)),(0x578dd8,counter),(0x566c74,air),(0x566c7c,1)]:kernel.write(address,'I',value)
        kernel.write(0x56608c,'f',ny);kernel.u.reg_write(UC_X86_REG_ESP,kernel.stack+0x1f000)
        kernel.u.emu_start(0x46b18f,0x46b2aa,timeout=1000000,count=10000)
        if kernel.u.reg_read(UC_X86_REG_EIP)!=0x46b2aa:raise RuntimeError('Mode selection did not reach boundary')
        case['native']={'mode':kernel.read(0x5661c0,'I'),'steepFrames':kernel.read(0x578dd8,'I')};cases.append(case)
    return cases

def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('exe',type=Path);ap.add_argument('--output',type=Path,default=ROOT/'evidence/native/sliding-emulated.json')
    ap.add_argument('--fpcw',type=lambda x:int(x,0),default=0x7f);a=ap.parse_args()
    binary=a.exe.read_bytes();kernel=Kernel(binary,a.fpcw);cases=fixtures()
    for case in cases:
        configure(kernel,case);kernel.input(case['control']);kernel.call(0x4681e0);case['nativeAfterControl']=kernel.state()
        kernel.movement({});case['nativeAfterMovement']=kernel.state()
    report={'binarySha256':hashlib.sha256(binary).hexdigest(),'method':'Unicorn original004681e0 control and00468e00 displacement in modes1/3; original0046b18f..0046b2aa mode-selection instruction slice. Unmodified x87 and __ftol; no called helper is replaced in these branches.',
        'scope':'Controlled floor normal/material/grounded/air/previous-motion conditions. Source floors, collision, prior stationary-flag calculation, complete animation and natural gameplay were not emulated.',
        'fpuControlWord':f'0x{a.fpcw:04x}','fpuEvidence':'evidence/reference/fpu-player-update.txt','trigInitializationControlWord':'0x027f; live table verified',
        'controlCases':cases,'selectionCases':selection(kernel)}
    a.output.write_text(json.dumps(report,indent=2,allow_nan=False)+'\n');print(json.dumps({'controls':len(cases),'selection':len(report['selectionCases']),'output':str(a.output)}))
if __name__=='__main__':main()
