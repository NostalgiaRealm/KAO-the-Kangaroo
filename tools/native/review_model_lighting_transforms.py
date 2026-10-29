#!/usr/bin/env python3
"""Additional controlled camera-space inputs for original415580 arithmetic."""
import argparse,hashlib,json,math
from pathlib import Path
from review_model_lighting import Original,SHA,digest,f

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--output',required=True,type=Path);a=ap.parse_args()
    exe=Path('recovered-source/inputs/installed-kao.exe/kao.exe');assert digest(exe)==SHA
    kernel=Original(exe.read_bytes());table=kernel.table(0x007f);models=[]
    # These are prescribed test inputs, not claimed native pose/matrix output.
    settings=[(0.1,0,[0,0,0]),(math.pi/4,.3,[73.25,21.125,-119.875]),(math.pi/2,-.2,[-171.5,99.125,73]),(2.2,.7,[1024.25,-512.125,3072.5])]
    for model in ('denis.win','boss2','boss3'):
        path=Path('public/assets/models/charact')/model/'output.bin.json';data=json.loads(path.read_text())
        for yaw,pitch,translation in settings:
            positions=[];cy,sy,cp,sp=math.cos(yaw),math.sin(yaw),math.cos(pitch),math.sin(pitch)
            for i in range(0,len(data['mesh']['sourcePositions']),3):
                x,y,z=data['mesh']['sourcePositions'][i:i+3];xx=cy*x+sy*z;zz=-sy*x+cy*z
                positions.extend(f(q+t)for q,t in zip([xx,cp*y-sp*zz,sp*y+cp*zz],translation))
            faces=data['normalFaces'];base=[255,191,73]
            models.append({'name':f'{model}-yaw-{yaw:g}-pitch-{pitch:g}','source':str(path),'sourceSha256':digest(path),'testTransform':{'yaw':yaw,'pitch':pitch,'translation':translation},'positions':positions,'faces':faces,'base':base,'sourceIndices':data['mesh']['sourceIndices'],'native':kernel.run(positions,faces,base)})
    report={'scope':'Twelve prescribed float32 camera-space inputs derived from three shipped model geometries. Both original415580 and port receive identical transformed positions; this isolates subsequent face/vertex normal arithmetic, not original transformation or actual camera parity.','inputSha256':SHA,'toolSha256':digest(Path(__file__)),'emulatorToolSha256':digest(Path('tools/native/review_model_lighting.py')),'normalFpcw':'007f','tableFpcw':'007f','table':table,'models':models}
    with a.output.open('x')as out:json.dump(report,out,indent=2);out.write('\n')
    print(json.dumps({'output':str(a.output),'cases':len(models),'vertices':sum(len(m['positions'])//3 for m in models)}))
if __name__=='__main__':main()
