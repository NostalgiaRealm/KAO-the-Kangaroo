#!/usr/bin/env python3
"""Read shipped map display streams without changing the production parser.
Record original block flags and per-strip alpha discarded/misread by the old
prepared representation. The low3 bits are interpreted from470a50/46dda0.
"""
import sys,json,collections,hashlib
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT/'tools'))
import kao_formats as formats
original=formats.Reader.unpack;blocks=[]
def unpack(self,fmt):
 result=original(self,fmt)
 if self.label.endswith(' display'):
  if fmt=='2H':
   self.audit_block={'offset':self.pos-4,'texture':result[0],'info':result[1],'flags':result[1]&7,'blend':(result[1]>>1)&3,'doubleSided':bool(result[1]&1),'alphas':[]};blocks.append(self.audit_block)
  elif fmt=='2B':self.audit_block['alphas'].append(result[1])
 return result
formats.Reader.unpack=unpack
rows=[];hist=collections.Counter();alpha_hist=collections.Counter();examples={};affected=[]
for file in sorted((ROOT/'extracted/world').glob('*/map-win.bin')):
 blocks.clear();data=file.read_bytes();scene=formats.read_level(data,str(file.relative_to(ROOT)));assert len(scene['meshes'])==len(blocks)
 scene_counts=collections.Counter()
 for mesh,block in zip(scene['meshes'],blocks):
  block['sourcePass']=mesh.get('displayPass',int(mesh['doubleSided']));key=f"pass{block['sourcePass']}:blend{block['blend']}:double{int(block['doubleSided'])}"
  hist[key]+=1;alpha_hist.update(block['alphas']);scene_counts[key]+=1
  if len(examples.setdefault(key,[]))<4:examples[key].append({'scene':file.parent.name,'name':mesh['name'],'sourceOffset':mesh['sourceOffset'],'blockOffset':block['offset'],'alphaValues':sorted(set(block['alphas']))})
  if block['alphas'] and any(a!=255 for a in block['alphas']):affected.append({'scene':file.parent.name,'name':mesh['name'],'sourceOffset':mesh['sourceOffset'],'sourcePass':block['sourcePass'],'flags':block['flags'],'stripCount':len(block['alphas']),'alphaValues':sorted(set(block['alphas']))})
 rows.append({'scene':file.parent.name,'sha256':hashlib.sha256(data).hexdigest(),'blocks':len(blocks),'counts':dict(scene_counts)})
report={'scope':__doc__,'sourceFunctions':['0046d8f0','0046dda0','00470a50'],'maps':rows,'blockCounts':dict(hist),'stripAlphaCounts':dict(sorted(alpha_hist.items())),'examples':examples,'nonOpaqueStripBlocks':affected}
(ROOT/'evidence/native/world-draw-metadata-audit.json').write_text(json.dumps(report,indent=2)+'\n');print(json.dumps({'maps':len(rows),'blockCounts':report['blockCounts'],'stripAlphaCounts':report['stripAlphaCounts'],'blocksWithNon255StripAlpha':len(affected)},indent=2))
