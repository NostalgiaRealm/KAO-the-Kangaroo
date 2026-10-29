#!/usr/bin/env python3
"""Execute original Boolean literal parsing and all seven Boolean handlers."""
import argparse, hashlib, json
from pathlib import Path
from emulate_particle_scheduler import machine

p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args()
binary=a.exe.read_bytes();literals=[];operations=[]
for text in ['T','F','TRUE','FALSE','true','false','True','False','t','f','trueish','falsehood']:
 u,put,word,ret,call=machine(binary);string=0x30002000;out=string+256
 u.mem_write(string,text.encode()+b'\0');put(out,0xcccccccc,0xcccccccc)
 result=call(0x441100,out,out+4,string,1)
 literals.append({'text':text,'result':result,'type':word(out),'value':word(out+4)})
handlers={'bvalue':0x43ea50,'vset':0x43ea70,'vcopy':0x43eaa0,'vxor':0x43ead0,'vand':0x43eb10,'vor':0x43eb50,'vnot':0x43eb90}
for method,address in handlers.items():
 for left in [0,1]:
  for right in [0,1]:
   for same in [False,True]:
    u,put,word,ret,call=machine(binary);put(0x5435b4,left);put(0x5435bc,right)
    argument=right if method=='vset' else 0 if same else 1
    result=call(address,0,argument)
    operations.append({'method':method,'left':left,'right':right,'same':same,'argument':argument,'result':result,'stored':word(0x5435b4),'source':word(0x5435bc)})
Path('evidence/native/event-booleans-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'method':'Original441100 literal parser with CRT and43ea50..43eb90 Boolean handlers; no instruction hooks or patches','literals':literals,'operations':operations},indent=2)+'\n')
print('Captured',len(literals),'literal parses and',len(operations),'Boolean operations')
