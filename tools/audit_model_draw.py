#!/usr/bin/env python3
"""Read-only prepared-model draw-state inventory; never changes prepared assets."""
import argparse,collections,hashlib,json
from pathlib import Path
from PIL import Image

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('--assets',type=Path,default=Path('public/assets'));p.add_argument('--output',type=Path,default=Path('evidence/native/model-draw-inventory.json'));a=p.parse_args()
 manifest=json.loads((a.assets/'manifest.json').read_text());records={r['source']:r for r in manifest['records']};usage=collections.defaultdict(list);images={}
 def use(source,scene,kind):usage[source.lower()].append({'scene':scene,'kind':kind})
 for entry in manifest['scenes']:
  s=json.loads((a.assets/entry['url'].removeprefix('/assets/')).read_text());sid=entry['id']
  for obj in s.get('proxies',[]):use(f"objects/{obj['model']}/output.bin",sid,'proxy')
  for obj in s.get('enemies',[]):use(f"charact/{obj['id']}/output.bin",sid,'character')
  for obj in s.get('cutsceneObjects',[]):
   use(obj['model'],sid,'film')
   if obj.get('texture'):images[obj['texture']]=None
  for obj in s.get('bonuses',[]):
   if str(obj['type'])not in manifest['pickupTextures']:use(f"bonus/{obj['type']}-avail/output.bin",sid,'pickup')
 rows=[]
 for source,entry in manifest['models'].items():
  path=a.assets/entry['url'].removeprefix('/assets/');d=json.loads(path.read_text());flags=d['modelFlags'];retain=bool(flags&2)and any((face[7]&255)!=0 for face in d['facesRaw']);commands=[];start=0
  for i,c in enumerate(d['commands']):
   count=max(0,len(c['vertices'])-2)*3;commands.append({'index':i,'start':start,'count':count,'rawAlpha':c['alpha'],'alpha':c['alpha']if retain else 255,'doubleSided':bool(flags&1)or c['doubleSided']});start+=count
  assert start==len(d['mesh']['indices']),source
  texture=d.get('texture');images[texture]=None if texture else None
  rows.append({'source':source,'sourceSha256':records[source]['sha256'],'preparedSha256':hashlib.sha256(path.read_bytes()).hexdigest(),'modelFlags':flags,'retainCommandAlpha':retain,'rawAlphaCounts':dict(collections.Counter(c['rawAlpha']for c in commands)),'effectiveAlphaCounts':dict(collections.Counter(c['alpha']for c in commands)),'singleSidedCommands':sum(not c['doubleSided']for c in commands),'doubleSidedCommands':sum(c['doubleSided']for c in commands),'texture':texture,'nativeTextureMode':d.get('nativeTextureMode',0),'authoredUsage':usage[source.lower()],'commands':commands})
 for url in list(images):
  if not url:del images[url];continue
  path=a.assets/url.removeprefix('/assets/')
  if not path.exists():images[url]={'missing':True};continue
  im=Image.open(path).convert('RGBA');h=im.getchannel('A').histogram();images[url]={'width':im.width,'height':im.height,'zeroAlpha':h[0],'partialAlpha':sum(h[1:255]),'opaque':h[255],'sha256':hashlib.sha256(path.read_bytes()).hexdigest()}
 summary={'models':len(rows),'modelFlags':dict(collections.Counter(r['modelFlags']for r in rows)),'singleSidedModels':sum(r['singleSidedCommands']>0 for r in rows),'mixedCullingModels':sum(r['singleSidedCommands']>0 and r['doubleSidedCommands']>0 for r in rows),'alphaModels':[r['source']for r in rows if any(int(k)!=255 for k in r['effectiveAlphaCounts'])],'keyedModels':[r['source']for r in rows if r['nativeTextureMode']==1]}
 result={'scope':__doc__,'sourcePakSha256':manifest['sourcePak']['sha256'],'loaderAlphaRule':'0040fb60: retain iff headerbit1 and any face low alpha byte nonzero; else commands alpha255','summary':summary,'models':rows,'textures':images};a.output.parent.mkdir(parents=True,exist_ok=True);a.output.write_text(json.dumps(result,separators=(',',':'))+'\n');print(json.dumps(summary,indent=2))
if __name__=='__main__':main()
