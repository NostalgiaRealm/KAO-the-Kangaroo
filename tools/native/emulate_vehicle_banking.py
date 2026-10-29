#!/usr/bin/env python3
"""Execute the original 00469c50 attached-vehicle banking routine in Unicorn.

No game process or saves are opened. The original x87 instructions, atan,
integer conversion and measured-precision trig initializer execute unchanged.
"""
import argparse, hashlib, json, math
from pathlib import Path
from emulate_vehicle_motion import Kernel, ROOT, definitions, f

NORMALS = [
    [0,1,0], [.6,.8,0], [-.6,.8,0], [0,.8,.6], [0,.8,-.6],
    [.3,math.sqrt(.82),-.3], [-.6,.5,math.sqrt(.39)],
    [.01,.9999,-.01], [.9,.1,.4], [-.2,-.8,.56],
    [.00001,1,-.00002], [.123456,.812345,-.571234],
]
YAWS = [0,1,7,8,8191,8192,16384,20752,32768,49152,65528,65535]

def state(kernel):
    return {'pitch':kernel.read(0x578d1c,'H'),
            'objectPitch':kernel.read(kernel.heap+0x14a,'H'),
            'yaw':kernel.read(0x578d1e,'H')}

def configure(kernel, case):
    kernel.configure(case)
    kernel.write(kernel.heap+0x1000+0x40c,'f',case['definition'].get('banking',0))
    kernel.write(kernel.heap+0x14a,'H',case.get('initialObjectPitch',0x3456))
    kernel.write(0x566088,'3f',*case['normal'])
    if case.get('nullObject'):kernel.write(0x578de0,'I',0)

def case(row, index, normal, yaw, pitch, label='shipped'):
    return {**row,'id':f"{row['name']}-{row['difficulty']}-{label}-{index}",
            'normal':list(map(f,normal)),
            'initial':{'velocity':[0,0,-1],'strafe':0,'bank':0,
                       'pitch':pitch&65535,'yaw':yaw&65535,'roll':0}}

def fixtures():
    result=[]
    for row in definitions():
        for n,normal in enumerate(NORMALS):
            for k,yaw in enumerate(YAWS):
                # Include near-target starts, where capped banking exposes
                # the atan/conversion result instead of hiding it in the cap.
                side=((16384-yaw)&65535)&~7
                slope=-(math.sin(side*math.tau/65536)*normal[2]+
                        math.cos(side*math.tau/65536)*normal[0])/normal[1]
                desired=-math.trunc(math.atan2(slope,1)*65536*.15915493866300567)
                pitch=[0,12345,desired-1,desired+1][(n+k)%4]
                result.append(case(row,n*len(YAWS)+k,normal,yaw,pitch))
    # Shipped files use negative banking. Keep positive/zero and missing-object
    # branches explicitly synthetic, rather than imply a shipped game scenario.
    row=definitions()[0]
    for bank in [0,.01,.1,.25,1]:
        for n,normal in enumerate(NORMALS):
            r={**row,'definition':{**row['definition'],'banking':f(bank)}}
            result.append(case(r,n,normal,YAWS[n],65530 if n&1 else 12345,f'synthetic-{bank}'))
    missing=case(row,0,[.6,.8,0],8192,12345,'synthetic-null-object')
    missing['nullObject']=True;result.append(missing)
    return result

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('exe',type=Path)
    ap.add_argument('--output',type=Path,default=ROOT/'evidence/native/vehicle-banking-emulated.json')
    a=ap.parse_args();binary=a.exe.read_bytes();kernel=Kernel(binary,0x7f)
    cases=fixtures()
    for c in cases:
        configure(kernel,c);kernel.call(0x469c50);c['native']=state(kernel)
    sensitivity=Kernel(binary,0x27f);differences=[]
    for c in cases:
        configure(sensitivity,c);sensitivity.call(0x469c50);s=state(sensitivity)
        if s!=c['native']:differences.append({'id':c['id'],'native027f':s})
    sequences=[]
    for row in definitions():
        s=case(row,0,NORMALS[0],20752,12345,'sequence');configure(kernel,s)
        s['samples']=[]
        for tick in range(256):
            normal=list(map(f,NORMALS[(tick//16)%len(NORMALS)]))
            yaw=(20752+tick*73)&65535
            kernel.write(0x566088,'3f',*normal);kernel.write(0x578d1e,'H',yaw)
            kernel.call(0x469c50)
            s['samples'].append({'tick':tick,'yaw':yaw,'normal':normal,'native':state(kernel)})
        sequences.append(s)
    report={'binarySha256':hashlib.sha256(binary).hexdigest(),
        'kernel':'00469c50','fpuControlWord':'0x007f',
        'trigInitializationControlWord':'0x027f',
        'precisionEvidence':['evidence/reference/fpu-player-update.txt','evidence/reference/native-sine-table.bin'],
        'method':'Original EXE instructions under Unicorn, including x87 atan and __ftol. No hooks are reached by the banking routine.',
        'scope':'Isolated banking with six shipped definitions and three difficulty profiles, explicit float32 normals/yaws/pitches. Positive/zero banking and missing object are labeled synthetic. No runtime route, floor query, collision, control polling or vehicle victory is validated.',
        'fpuSensitivityControlWord':'0x027f','fpuSensitivityDifferences':differences,
        'cases':cases,'sequences':sequences}
    a.output.write_text(json.dumps(report,indent=2,allow_nan=False)+'\n')
    print(json.dumps({'cases':len(cases),'sequenceSamples':sum(len(s['samples']) for s in sequences),
                      'fpuSensitivityDifferences':len(differences),'output':str(a.output)}))

if __name__=='__main__':main()
