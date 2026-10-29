#!/usr/bin/env python3
"""Probe every valid shade bin through original415580, not a copied formula."""
import argparse,json,math
from pathlib import Path
from review_model_lighting import Original,SHA,digest,f

def main():
    p=argparse.ArgumentParser();p.add_argument('--output',required=True,type=Path);a=p.parse_args()
    exe=Path('recovered-source/inputs/installed-kao.exe/kao.exe');assert digest(exe)==SHA
    k=Original(exe.read_bytes());k.table(0x007f);normals=[]
    for index in range(-252,253):
        x=f(index/252 if abs(index)==252 else(index+.25)/252)
        normals.append([x,f(math.sqrt(1-x*x)),0])
    actual=k.run([0.]*(len(normals)*3),[],[252,191,128],normals)
    assert actual['nondegenerateTableIndices']==list(range(-252,253))
    report={'scope':'Every valid original shade-table bin selected via actual415580 normal arithmetic; controlled accumulated-normal buffer, PC24; no camera/scene claim.','inputSha256':SHA,'toolSha256':digest(Path(__file__)),'emulatorToolSha256':digest(Path('tools/native/review_model_lighting.py')),'base':[252,191,128],'inputs':normals,'native':actual}
    with a.output.open('x')as out:json.dump(report,out,indent=2);out.write('\n')
    print(json.dumps({'output':str(a.output),'bins':len(normals)}))
if __name__=='__main__':main()
