#!/usr/bin/env python3
"""Original whole-model byte quantization at exact odd-integer products."""
import argparse,json
from pathlib import Path
from review_model_lighting import Original,SHA,digest
p=argparse.ArgumentParser();p.add_argument('--output',required=True,type=Path);a=p.parse_args()
exe=Path('recovered-source/inputs/installed-kao.exe/kao.exe');assert digest(exe)==SHA
k=Original(exe.read_bytes());k.table(0x007f);cases=[]
for name,positions in [('positive-X',[0,0,0,0,1,0,0,0,1]),('zero-X',[0,0,0,0,0,1,1,0,0])]:
    base=[252,191,128];faces=[[0,1,2]]
    cases.append({'name':name,'positions':positions,'faces':faces,'base':base,'native':k.run(positions,faces,base)})
report={'scope':__doc__,'inputSha256':SHA,'toolSha256':digest(Path(__file__)),'emulatorToolSha256':digest(Path('tools/native/review_model_lighting.py')),'models':cases}
with a.output.open('x')as out:json.dump(report,out,indent=2);out.write('\n')
print(json.dumps({'output':str(a.output),'rgba':[m['native']['rgba'][0]for m in cases]}))
