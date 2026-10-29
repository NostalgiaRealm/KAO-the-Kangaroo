#!/usr/bin/env python3
"""Read-only original packed-key/SLERP probe; no pose, rendering or game runtime."""
import argparse, hashlib, json, struct
from pathlib import Path
from unicorn.x86_const import UC_X86_REG_ESP, UC_X86_REG_EIP
from review_model_lighting import Original, SHA

def sha(path): return hashlib.sha256(path.read_bytes()).hexdigest()

def main():
    parser=argparse.ArgumentParser();parser.add_argument('--output',type=Path,required=True);args=parser.parse_args()
    binary=Path('recovered-source/inputs/installed-kao.exe/kao.exe')
    sine=Path('evidence/reference/native-sine-table.bin')
    assert sha(binary)==SHA
    assert sha(sine)=='9b7e3d537cafbc7e5e13d1484e337bcd9395f797c9069363d311e854f1ba3703'
    original=Original(binary.read_bytes());original.u.mem_write(0x628c7c,sine.read_bytes())
    def call(address,arguments):
        original.fpu(0x007f);sp=original.stack+0x1f000
        original.u.mem_write(sp,struct.pack('<I',original.end)+arguments)
        original.u.reg_write(UC_X86_REG_ESP,sp)
        original.u.emu_start(address,original.end,timeout=3000000,count=100000)
        assert original.u.reg_read(UC_X86_REG_EIP)==original.end
        return original.read(original.heap,'4f')
    keycases=[];inputs=[]
    for name in ('denis.win','boss2','boss3'):
        path=Path('public/assets/models/charact')/name/'output.bin.json';data=json.loads(path.read_text())
        inputs.append({'path':str(path),'sha256':sha(path)})
        seen=set();selected=0
        for motion in data['motions']:
            for frame,keys in enumerate(motion['keys']):
                for part,key in enumerate(keys):
                    angles=tuple(key[2:5])
                    if angles in seen or sum(bool(x) for x in angles)<2:continue
                    seen.add(angles)
                    original.u.mem_write(original.heap+0x100,struct.pack('<BBHHHfff',*key))
                    q=call(0x410590,struct.pack('<II',original.heap,original.heap+0x100))
                    keycases.append({'model':name,'motion':motion['name'],'frame':frame,'part':part,'key':key,'native':q})
                    selected+=1
                    if selected==24:break
                if selected==24:break
            if selected==24:break
    pairs=[]
    for index in range(0,len(keycases),2):
        a=keycases[index]['native'];b=keycases[index+1]['native']
        for t in (0,.25,.5,.75,1):pairs.append({'kind':'shipped-key-pair','keys':[index,index+1],'a':a,'b':b,'t':t})
    for a,b in (([0,0,0,1],[0,0,0,-1]),([0,0,0,1],[.001,0,0,1]),([.5,.5,.5,.5],[-.5,-.5,-.5,-.5])):
        for t in (0,.25,.5,.75,1):pairs.append({'kind':'controlled-normalization-or-shortest-path','a':a,'b':b,'t':t})
    for case in pairs:
        # Capture the exact float inputs crossing the original ABI, including the
        # intentionally nonunit controlled case, so the JS comparison is equal-input.
        case['a']=list(struct.unpack('<4f',struct.pack('<4f',*case['a'])))
        case['b']=list(struct.unpack('<4f',struct.pack('<4f',*case['b'])))
        original.write(original.heap+0x100,'4f',*case['a']);original.write(original.heap+0x200,'4f',*case['b'])
        case['native']=call(0x498400,struct.pack('<IIIf',original.heap,original.heap+0x100,original.heap+0x200,case['t']))
    paths=[binary,sine,Path(__file__),Path('tools/native/review_model_lighting.py'),Path('src/animation.js')]
    paths += [Path('recovered-source/modules/installed-kao.exe/attempt-0003/export/functions')/(name+'.c') for name in ('00410590','00498400','004b3070','004b308d')]
    report={'schema':1,'scope':'Original packed-key quaternion00410590 and SLERP00498400, including CRTacos, execute unchanged under gameplay PC24. Captured original sine table is supplied unchanged. No ABI hook replaces arithmetic. No model pose, camera, raster or campaign parity claim.','fpcw':'007f','inputs':inputs+[{'path':str(p),'sha256':sha(p)} for p in paths],'keyCases':keycases,'slerpCases':pairs,'limits':['Shipped key pairs are deliberately sampled to exercise combined-axis arithmetic; they are not a recorded animation trajectory.','Controlled nonunit normalization inputs exercise the API boundary and are not asserted to occur in shipped playback.','This probe does not measure whether a floating-point difference changes any displayed pixel.']}
    with args.output.open('x') as stream:json.dump(report,stream,indent=2,allow_nan=False);stream.write('\n')
    print(json.dumps({'output':str(args.output),'keyCases':len(keycases),'slerpCases':len(pairs)}))

if __name__=='__main__':main()
