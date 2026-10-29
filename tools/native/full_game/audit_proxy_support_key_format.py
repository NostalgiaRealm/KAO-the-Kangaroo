#!/usr/bin/env python3
"""Bound shipped proxy model key format; no game execution or asset writes."""
import hashlib,json,struct
from pathlib import Path

def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
output=Path('evidence/native/PD013-proxy-key-format-20261026.json')
if output.exists():raise ValueError('Fresh output required')
refs={};inputs={};placements=0
for scene in sorted(Path('public/assets/scenes').glob('*.json')):
 data=json.loads(scene.read_text());rows=data.get('proxies',[])
 if not rows:continue
 inputs[str(scene)]=sha(scene)
 for row in rows:
  placements+=1;refs.setdefault(row['model'].lower(),[]).append({'scene':data.get('id',scene.stem),'owner':row['sourceOffset'],'name':row['name']})
models=[]
for name,owners in sorted(refs.items()):
 prepared=Path(f'public/assets/models/objects/{name}/output.bin.json');data=json.loads(prepared.read_text());rawpath=Path('extracted')/data['source'];raw=rawpath.read_bytes()
 assert raw[:4]==b'T83d' and struct.unpack_from('<I',raw,4)[0]==12
 keys=[k for m in data['motions'] for frame in m['keys'] for k in frame]
 packed=b''.join(struct.pack('<BB3H3f',*k) for k in keys)
 offset=raw.find(packed) if keys else None
 assert not keys or offset>=76,(name,'20-byte keys not found')
 assert data['sourceBytesConsumed']==len(raw)
 inputs[str(prepared)]=sha(prepared);inputs[str(rawpath)]=sha(rawpath)
 models.append({'name':name,'owners':owners,'source':str(rawpath),'version':12,'motionCount':len(data['motions']),'keyCount':len(keys),'keyBytes':len(packed),'keyOffset':offset,'keySha256':hashlib.sha256(packed).hexdigest() if keys else None})
for address in ['0040fb60','0040fb40','00466f50']:
 for kind,suffix in [('functions','c'),('assembly','asm')]:
  p=Path(f'recovered-source/modules/installed-kao.exe/attempt-0003/export/{kind}/{address}.{suffix}');inputs[str(p)]=sha(p)
inputs[__file__]=sha(Path(__file__))
report={'scope':'All prepared scene proxy references, source T83d v12 header and exact complete packed 20-byte motion key byte ranges. Original 40fb60 allocates/read count*parts*20 into model+44; immediate40fb40 explicitly clears model+48. Translation-only410ae0/410b60 branch is retained native code but is not the supplied loader path. No claim for dynamically supplied replacement models. No runtime or original modifications.', 'placements':placements,'models':models,'counts':{'uniqueModels':len(models),'animatedModels':sum(m['motionCount']>0 for m in models),'keys':sum(m['keyCount'] for m in models)},'inputs':inputs}
with output.open('x') as f:json.dump(report,f,indent=2);f.write('\n')
print(json.dumps({'output':str(output),'sha256':sha(output),'placements':placements,**report['counts']}))
