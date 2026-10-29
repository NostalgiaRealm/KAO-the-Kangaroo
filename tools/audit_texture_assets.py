#!/usr/bin/env python3
"""Focused prepared texture integrity audit. Reads assets; never runs/extracts game."""
import argparse,hashlib,json,math
from collections import Counter
from pathlib import Path
from PIL import Image
from kao_formats import decode_text
ROOT=Path(__file__).resolve().parents[1]

def digest(path):return hashlib.sha256(path.read_bytes()).hexdigest()
def audit(root,raw):
 manifest=json.loads((root/'manifest.json').read_text());errors=[];refs={};nullmodels=[];uvranges=[];counts={'models':0,'scenes':0,'sceneMeshGroups':0,'nativeUntexturedMapGroups':0,'imageReferences':0,'rawImageConversions':0,'keyedImageConversions':0,'sourceImageHashes':0,'sourceFilmLists':0};cutmodels=set();dimensionNotes=[]
 records={record['source']:record for record in manifest['records']}
 def image_ref(url,owner):
  if not url:return
  counts['imageReferences']+=1;refs.setdefault(url,set()).add(owner)
 def image_refs(value,owner):
  if isinstance(value,str)and value.startswith('/assets/images/'):image_ref(value,owner)
  elif isinstance(value,dict):
   for item in value.values():image_refs(item,owner)
  elif isinstance(value,list):
   for item in value:image_refs(item,owner)
 def uv_check(mesh,owner):
  uv=mesh.get('uvs',[]);vertices=len(mesh.get('positions',[]))//3
  if len(uv)!=vertices*2:errors.append({'kind':'uv-count','owner':owner,'vertices':vertices,'uvValues':len(uv)})
  if any(not isinstance(n,(int,float))or not math.isfinite(n)for n in uv):errors.append({'kind':'uv-nonfinite','owner':owner})
  elif uv and(min(uv)<0 or max(uv)>1):uvranges.append({'owner':owner,'min':min(uv),'max':max(uv)})
  if any(not isinstance(i,int)or i<0 or i>=vertices for i in mesh.get('indices',[])):errors.append({'kind':'vertex-index','owner':owner})
 for source,info in manifest['models'].items():
  path=root/info['url'].removeprefix('/assets/');model=json.loads(path.read_text());counts['models']+=1
  if model.get('texture')!=info.get('texture'):errors.append({'kind':'model-manifest-mismatch','owner':source})
  if not model.get('texture'):nullmodels.append(source)
  image_refs(model,source);uv_check(model['mesh'],source)
 for record in manifest['scenes']:
  data=json.loads((root/record['url'].removeprefix('/assets/')).read_text());scene=record['id'];counts['scenes']+=1
  image_refs(data,scene)
  for i,texture in enumerate(data['textures']):
   if not texture.get('url'):errors.append({'kind':'unresolved-scene-texture','scene':scene,'textureIndex':i,'texture':texture['name']})
   else:
    path=root/texture['url'].removeprefix('/assets/')
    if path.exists():
     with Image.open(path)as image:
      if image.size!=(texture['width'],texture['height']):dimensionNotes.append({'scene':scene,'texture':texture['name'],'declared':[texture['width'],texture['height']],'decoded':list(image.size)})
  for i,mesh in enumerate(data['meshes']):
   counts['sceneMeshGroups']+=1;index=mesh.get('texture')
   if not isinstance(index,int)or index<0 or index>65535:errors.append({'kind':'scene-texture-index','scene':scene,'mesh':i,'index':index})
   elif index&0x8000:counts['nativeUntexturedMapGroups']+=1 # Native46d8f0/470a50: no texture; not an array index.
   elif index>=len(data['textures']):errors.append({'kind':'scene-texture-index','scene':scene,'mesh':i,'index':index})
   uv_check(mesh,f'{scene}:mesh{i}')
  cutsource=str(Path(record['source']).parent/'scene.cut');cutpath=raw/cutsource
  if cutpath.exists():
   counts['sourceFilmLists']+=1
   if digest(cutpath)!=records[cutsource]['sha256']:errors.append({'kind':'source-copy-hash','source':cutsource})
   sourceActors=[]
   for line in decode_text(cutpath.read_bytes()).decode('cp1252').splitlines():
    if ':' in line:
     obj,texture=line.strip().split(':',1);sourceActors.append((str(Path(cutsource).parent/(obj+'.bin')),texture))
   if sourceActors!=[(actor['model'],actor['textureName'])for actor in data.get('cutsceneObjects',[])]:errors.append({'kind':'film-list-mismatch','source':cutsource})
  for actor in data.get('cutsceneObjects',[]):
   cutmodels.add(actor['model'])
   if not actor.get('texture'):errors.append({'kind':'unresolved-film-override','scene':scene,'model':actor['model']})
  for proxy in data.get('proxies',[]):
   model=f'objects/{proxy["model"]}/output.bin'.lower();info=manifest['models'].get(model)
   if not info or not info.get('texture'):errors.append({'kind':'unresolved-proxy-texture','scene':scene,'model':model})
 image_refs(manifest,'manifest metadata')
 imageStats=[]
 for url,owners in sorted(refs.items()):
  path=root/url.removeprefix('/assets/')
  if not path.is_file():errors.append({'kind':'missing-image','url':url,'owners':sorted(owners)});continue
  try:
   with Image.open(path)as opened:
    image=opened.convert('RGBA');extrema=image.getextrema();uniform=all(lo==hi for lo,hi in extrema[:3]);zeroAlpha=extrema[3][1]==0
    if uniform or zeroAlpha:imageStats.append({'url':url,'uniformRGB':uniform,'zeroAlpha':zeroAlpha,'extrema':extrema,'owners':sorted(owners)})
  except Exception as error:errors.append({'kind':'decode-image','url':url,'error':str(error)})
 # Verify source copies and lossless BMP/TGA conversion. Derived alpha/sky/PT
 # products use other intentional transforms and are not raw equivalence tests.
 for record in manifest['records']:
  source=record['source'];original=raw/source
  plain=f'images/{source}.png';keyed=f'images/{source}.keyed.png'
  outputs=record.get('outputs',[])
  if plain not in outputs and keyed not in outputs:continue
  if digest(original)!=record['sha256']:errors.append({'kind':'source-copy-hash','source':source})
  counts['sourceImageHashes']+=1
  with Image.open(original)as opened:expected=opened.convert('RGBA')
  for output in [plain,keyed]:
   if output not in outputs:continue
   comparison=expected.copy()
   if output==keyed:
    pixels=comparison.get_flattened_data()if hasattr(comparison,'get_flattened_data')else comparison.getdata()
    comparison.putdata([(r,g,b,0 if r==g==b==0 else a)for r,g,b,a in pixels]);counts['keyedImageConversions']+=1
   else:counts['rawImageConversions']+=1
   with Image.open(root/output)as opened:actual=opened.convert('RGBA')
   if actual.size!=comparison.size or actual.tobytes()!=comparison.tobytes():errors.append({'kind':'converted-pixel-mismatch','source':source,'output':output})
 nullReasons=[]
 for source in nullmodels:
  if source in cutmodels:reason='Each film scene supplies an explicit texture override from scene.cut.'
  elif source.startswith('debug/'):reason='Shipped debug geometry; not an ordinary model-rendering consumer.'
  elif source.startswith('misc/mask-'):reason='Transition silhouette geometry uses a dedicated untextured mask renderer.'
  elif source in ['world/movies/intro/output.bin','world/movies/intro/intro-1a/obj-25.bin','world/movies/intro/intro-1a/obj-26.bin']:reason='Unused authored film model; absent from the hashed original scene.cut actor lists.'
  else:reason='UNRESOLVED';errors.append({'kind':'unexplained-untextured-model','source':source})
  nullReasons.append({'source':source,'reason':reason})
 counts.update({'uniqueReferencedImages':len(refs),'nullModelDefaults':len(nullmodels),'filmModelOverrides':len(cutmodels),'repeatingOrOutsideUnitUVGroups':len(uvranges),'uniformOrTransparentReferencedImages':len(imageStats),'dimensionNotes':len(dimensionNotes)})
 return {'scope':'Prepared mapping/index/UV/image integrity only. Repeating UVs are valid and reported without failure. Pixel equality verifies conversion against the hashed supplied image copies; it does not prove native filtering, material assignment, visibility, render states or whole-game visual parity. Models without default images are classified by their actual rendering context.','manifestSHA256':digest(root/'manifest.json'),'counts':counts,'errors':errors,'nullModelDefaults':nullReasons,'uniformOrTransparentImages':imageStats,'dimensionNotes':dimensionNotes,'uvRangeExtrema':{'minimum':min((r['min']for r in uvranges),default=0),'maximum':max((r['max']for r in uvranges),default=1)}}

if __name__=='__main__':
 parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--assets',type=Path,default=ROOT/'public/assets');parser.add_argument('--raw',type=Path,default=ROOT/'extracted');parser.add_argument('--output',type=Path,default=ROOT/'evidence/assets-texture-integrity.json');args=parser.parse_args()
 result=audit(args.assets,args.raw);args.output.parent.mkdir(parents=True,exist_ok=True);args.output.write_text(json.dumps(result,indent=2)+'\n');print(json.dumps({'counts':result['counts'],'errorCounts':dict(Counter(error['kind']for error in result['errors'])),'firstErrors':result['errors'][:5]}));raise SystemExit(bool(result['errors']))
