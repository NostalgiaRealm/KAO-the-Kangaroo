#!/usr/bin/env python3
"""Original smoke3/bubbles5/surface ripple6 under measured gameplay x87 PC24."""
import argparse,hashlib,json
from pathlib import Path
from emulate_ballistic_hazards import run
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);p.add_argument('--output',type=Path,default=Path('evidence/native/ambient-particles-emulated.json'));a=p.parse_args();binary=a.exe.read_bytes()
 smoke={'classId':3,'name':'smoke','min':[10,20,-30],'max':[20,100,60],'param1':7,'param2':100,'color':0xfed012}
 bubbles={'classId':5,'name':'bubbles','min':[-120,-20,-130],'max':[180,25,140],'param1':8,'param2':0,'flags':1}
 cases=[{'name':'smoke-default','record':smoke},{'name':'smoke-short-column','record':{**smoke,'max':[30,35,-20],'param1':2,'param2':40}},{'name':'bubbles-line-full','record':bubbles},{'name':'bubbles-box-stagger','record':{**bubbles,'flags':2,'param2':3}},{'name':'bubbles-single','record':{**bubbles,'param4':1}},{'name':'bubbles-surface-ripples','record':{**bubbles,'flags':0,'param1':2}},{'name':'surface-ripple','record':{'classId':6,'min':[10,20,-30],'max':[0,0,0],'param1':2,'param2':24,'param3':10}}]
 for c in cases:c['native']=run(binary,c)
 a.output.write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'0x007f','method':'Original constructors/initializers/updates and shared RNG. Render allocation captured; bubble surface ripple dispatch captured and tested separately through original class6 dispatch.','cases':cases},indent=2,allow_nan=False)+'\n');print('Captured',len(cases),'ambient particle cases')
