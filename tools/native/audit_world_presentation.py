#!/usr/bin/env python3
"""Read all distinct shipped maps for moving alpha/scale keys, reflective
polygons and pickup populations. No prepared or original asset is changed.
"""
import sys,json,struct,hashlib
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT/'tools'))
from kao_formats import read_level
out={'scope':__doc__,'sourceFunctions':['004541e0','00451420','004506c0','004a9390','0041a250','0041a410','00444650'],'maps':[]}
for p in sorted((ROOT/'extracted/world').glob('*/map-win.bin')):
 data=p.read_bytes();scene=read_level(data,str(p.relative_to(ROOT)));tracks=[]
 for obj in scene['motionObjects']:
  for index,track in enumerate(obj['tracks']):
   groups={}
   for i,name in[(4,'alpha'),(5,'scale')]:
    group=track['groups'][i];raw=bytes.fromhex(group['data']);keys=[struct.unpack_from('<i3f',raw,k*16)for k in range(group['count'])]
    if keys:groups[name]=keys
   if groups:tracks.append({'name':obj['name'],'sourceOffset':obj['id'],'track':index,**groups})
 reflective=[{'name':obj['name'],'sourceOffset':obj['sourceOffset'],'kind':obj['kind'],'polygons':len(set(obj['faceIndices'][i]for i,value in enumerate(obj['typesRaw'])if value&0x2000))}for obj in scene['collisions']if any(value&0x2000 for value in obj['typesRaw'])]
 counts={str(i):sum(b['type']==i for b in scene['bonuses'])for i in range(11)}
 out['maps'].append({'scene':p.parent.name,'sha256':hashlib.sha256(data).hexdigest(),'scalarTracks':tracks,'reflectiveObjects':reflective,'pickupCounts':counts})
(ROOT/'evidence/native/world-presentation-usage.json').write_text(json.dumps(out,indent=2)+'\n')
print(json.dumps({'maps':len(out['maps']),'scalarTracks':sum(len(r['scalarTracks'])for r in out['maps']),'reflectionMaps':[r['scene']for r in out['maps']if r['reflectiveObjects']],'randomPickups':sum(r['pickupCounts']['8']for r in out['maps'])},indent=2))
