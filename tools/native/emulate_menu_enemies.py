#!/usr/bin/env python3
"""Execute disabled-Denis initialization and original enemy dispatch gates.

Enemy AI, floor, model, sound and attachment callbacks are captured boundaries;
the40c800 gate/alpha/order and disabled461220 branch execute unchanged.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from emulate_particle_scheduler import machine

def run(binary,case):
 u,put,word,ret,call=machine(binary);events=[];actor=0x513c40
 def floats(a,*values):u.mem_write(a,struct.pack('<'+'f'*len(values),*values))
 callbacks={0x43ca00:'attachment-pose',0x4a3ca0:'path-select',0x40b420:'simulate',0x408430:'ground',0x4a3cd0:'path-save',0x43bdf0:'color',0x43c5d0:'visible',0x43cac0:'attachment-on',0x43ca30:'attachment-off',0x421560:'sound',0x40c6a0:'frozen-contact'}
 def hook(uc,address,size,data):
  if address in callbacks:events.append(callbacks[address]);ret()
 u.hook_add(UC_HOOK_CODE,hook)
 put(0x55b07c,int(case['playerEnabled']));put(0x55acf8,int(case['culling']));put(0x55b1c8,case['farClip']);put(0x513c30,1);put(0x51f444,case.get('freezeTicks',0))
 floats(0x578d24,*case['player']);floats(actor+8,*case['position']);floats(actor+0x24,0)
 u.mem_write(actor+0x60,bytes([case.get('state',1)]));put(actor+0x140,case.get('flags',3));put(actor+0x144,case.get('alpha',64))
 put(actor+0x174,7);put(actor+0x1e0,0);put(actor+0x1e8,case.get('destroyable',1));put(actor+0x30,0)
 call(0x40c800,case.get('subtick',0))
 return {'events':events,'alpha':word(actor+0x144),'clock':word(actor+0x128),'simulationCount':word(0x51f450)}

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('exe',type=Path);args=p.parse_args();binary=args.exe.read_bytes()
 u,put,word,ret,call=machine(binary);put(0x55b07c,0);u.mem_write(0x578d24,struct.pack('<3f',123,456,-789));call(0x461220)
 disabled=list(struct.unpack('<3f',u.mem_read(0x578d24,12)))
 cases=[]
 for enabled in [False,True]:
  for culling in [False,True]:
   for position in [[0,0,0],[130,0,0],[130.00001525878906,0,0],[78,0,104],[78.00000762939453,0,104],[100000,4000,-100000]]:
    for sub in [0,1]:
     c={'playerEnabled':enabled,'culling':culling,'farClip':100,'player':[0,0,0],'position':position,'subtick':sub};c['native']=run(binary,c);cases.append(c)
 for flags in [0,1,2,3,35]:
  c={'playerEnabled':False,'culling':True,'farClip':30000,'player':disabled,'position':[-1973.3427734375,4687,1671.49658203125],'flags':flags};c['native']=run(binary,c);cases.append(c)
 for state in [1,5,6,255]:
  c={'playerEnabled':False,'culling':True,'farClip':30000,'player':disabled,'position':[0,0,0],'freezeTicks':3,'state':state};c['native']=run(binary,c);cases.append(c)
 out={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':'Original461220 disabled branch;40c800 culling,freeze,zone,alpha,attachment and callback order. AI/model/audio callbacks captured rather than executed.','disabledPosition':disabled,'cases':cases}
 Path('evidence/native/menu-enemies-emulated.json').write_text(json.dumps(out,indent=2)+'\n');print('Captured disabled position and',len(cases),'original enemy dispatch cases')
if __name__=='__main__':main()
