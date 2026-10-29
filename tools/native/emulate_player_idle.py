#!/usr/bin/env python3
"""Execute original464b90 idle/alias frame advancement and original RNG."""
import argparse,hashlib,json,re,struct
from pathlib import Path
from emulate_particle_scheduler import machine

def run(binary,c,model,definition):
 u,put,word,ret,call=machine(binary);motions=model['motions'];indices={m['name']:i for i,m in enumerate(motions)}
 aliases=dict(re.findall(r'^alias\s+(\w+)\s+(\w+)',definition,re.M|re.I));names=['random5','random4','random3','random1','random2']
 for i,m in enumerate(motions):
  put(0x565d5c+i*4,m['frameCount']);u.mem_write(0x566bcc+i,bytes([indices[aliases.get(m['name'],m['name'])]]));u.mem_write(0x56624c+i*16,bytes([i])*16)
 for i,name in enumerate(names):put(0x5668c8+i*12,indices[name],0,0)
 source=indices[c.get('source','stop')];target=indices[c.get('target',c.get('source','stop'))]
 for a,v in [(0x5660a4,source),(0x5660ac,target),(0x578d08,c.get('frame',38)),(0x578d0c,c.get('targetFrame',0)),(0x566b70,c.get('blend',0)),(0x578d18,c.get('progress',0)),(0x56592c,c.get('idleCount',3)),(0x5668b4,c.get('idleDelay',4)),(0x566a20,5),(0x569c84,4),(0x578d04,7),(0x566bac,2),(0x566190,7),(0x565fe0,indices['stop']),(0x565ffc,indices['falldie']),(0x566244,indices['pusse']),(0x5ccd24,c['seed']),(0x565a98,c.get('verticalBlocked',0)),(0x524930,c.get('lookTicks',0)),(0x565a68,0)]:put(a,v)
 put(0x557d3c,c.get('tick',0))
 frames=[]
 for i in range(c.get('steps',300)):
  call(0x464b90,0)
  frames.append({'source':motions[word(0x5660a4)]['name'],'target':motions[word(0x5660ac)]['name'],'sourceFrame':word(0x578d08),'targetFrame':word(0x578d0c),'blend':word(0x566b70),'progress':word(0x578d18),'idleCount':struct.unpack('<i',u.mem_read(0x56592c,4))[0],'idleDelay':word(0x5668b4),'randomState':word(0x5ccd24)})
 return frames

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();model=json.loads(Path('public/assets/models/charact/denis.win/output.bin.json').read_text());definition=Path('decoded/charact/denis.win/anim3.def').read_text()
 cases=[{'name':f'idle-seed-{seed}','seed':seed,'steps':500}for seed in[1,12345,0xffffffff]]
 cases +=[{'name':'vertical-block','seed':7,'verticalBlocked':1,'steps':200},{'name':'look-block','seed':9,'lookTicks':1,'steps':200},{'name':'idle-disabled','seed':31,'idleCount':-1,'steps':200},{'name':'random-to-stop-alias','seed':400,'source':'random3','frame':149,'targetFrame':0,'idleCount':0,'idleDelay':7,'steps':200}]
 for c in cases:c['native']=run(binary,c,model,definition)
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','method':'Complete464b90 and4991b0, original motions/aliases/IdleAnims config. Rule count0 isolates wrap/idle phase; identity floor variant rows, no movement/special override.','cases':cases}
 Path('evidence/native/player-idle-emulated.json').write_text(json.dumps(result,indent=2)+'\n');print('Captured',sum(len(c['native'])for c in cases),'original idle/alias frames')
