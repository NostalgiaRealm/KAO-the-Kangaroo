#!/usr/bin/env python3
"""Execute original class18 spawn/update with moving hero and original trig."""
import argparse,hashlib,json
from pathlib import Path
from emulate_ballistic_hazards import run
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);p.add_argument('--output',type=Path,default=Path('evidence/native/denis-smoke-emulated.json'));a=p.parse_args();binary=a.exe.read_bytes()
 record={'classId':18,'name':'denis-smoke','min':[10,20,-30],'max':[0,0,0]}
 cases=[{'name':f'mode{mode}-{path}','record':{**record,'param1':mode},'player':[10,20,-30],'playerVelocity':[2,.5,-4] if path=='moving' else [0,0,0],'yaw':yaw,'batches':120} for mode in [0,1,2] for path,yaw in [('moving',0x1234),('stationary',0xc000)]]
 cases += [{'name':'mode2-stop-reset','record':{**record,'param1':2},'player':[10,20,-30],'playerVelocity':[3,0,7],'stopAfter':30,'yaw':0x7fff,'batches':120}]
 for c in cases:c['native']=run(binary,c)
 a.output.write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'0x007f','sineInitializerFpcw':'0x027f','sineTableEvidence':'evidence/reference/native-sine-table-comparison.json','method':'Original477a10 class18 allocation,4813d0 initializer,481850 update,466840 yaw transform, RNG and CRT; source sine initializer underPC53 then measured PC24 gameplay. Renderer allocation captured.','cases':cases},indent=2,allow_nan=False)+'\n');print('Captured',len(cases),'Denis smoke cases')
