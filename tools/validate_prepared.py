#!/usr/bin/env python3
"""Audit prepared assets, all scene links, source payload identity, and parser coverage."""
import argparse,hashlib,json,struct,sys
from collections import Counter
from pathlib import Path
from kao_formats import pak_members,read_level,read_model,read_camera,read_procedural

def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--assets',type=Path,default=Path('public/assets'));ap.add_argument('--extract',type=Path,default=Path('extracted'));ap.add_argument('--source',type=Path);ap.add_argument('--report',type=Path,default=Path('evidence/assets-validation.json'));args=ap.parse_args()
    m=json.loads((args.assets/'manifest.json').read_text());errors=[];warnings=[];checked_urls=set();models={k.lower():v for k,v in m['models'].items()};counts=Counter()
    def issue(kind,**fields):errors.append({'kind':kind,**fields})
    def checkurl(url,context):
        if not url.startswith('/assets/'):issue('nonportableUrl',url=url,context=context);return
        checked_urls.add(url)
        if not (args.assets/url[len('/assets/'):]).is_file():issue('missingUrl',url=url,context=context)
    def links(obj,ctx):
        if isinstance(obj,str) and obj.startswith('/assets/'):checkurl(obj,ctx)
        elif isinstance(obj,list):
            for x in obj:links(x,ctx)
        elif isinstance(obj,dict):
            for k,v in obj.items():links(v,ctx+'/'+k)
    for rec in m['records']:
        p=args.extract/rec['source'];counts['members']+=1
        if not p.exists() or digest(p)!=rec['sha256']:issue('extractedHash',source=rec['source'])
        for out,h in rec.get('outputHashes',{}).items():
            p=args.assets/out;counts['outputHashes']+=1
            if not p.is_file() or digest(p)!=h:issue('preparedHash',source=rec['source'],output=out)
    if args.source:
        pak=args.source/'kao.pak'
        if digest(pak)!=m['sourcePak']['sha256']:issue('sourcePakChanged')
        d=pak.read_bytes();native=pak_members(d);expected={v['source']:v for v in m['records']}
        if set(n for n,_,_ in native)!=set(expected):issue('archiveCoverage')
        for name,pos,n in native:
            if hashlib.sha256(d[pos:pos+n]).hexdigest()!=expected[name]['sha256']:issue('archivePayloadChanged',source=name)
        for v in m['videos']:
            if digest(args.source/v['source'])!=v['sha256']:issue('sourceVideoChanged',source=v['source'])
    referenced_models=set()
    for entry in m['scenes']:
        p=args.assets/entry['url'].removeprefix('/assets/');s=json.loads(p.read_text());sid=s['id'];counts['scenes']+=1;links(s,sid)
        original=read_level((args.extract/s['source']).read_bytes(),s['source'])
        for field in ('textures','meshes','collisions','zones','bonuses','proxies','billboards','worldObjects','ambientSamples','motionObjects','soundObjects','objectStates'):
            counts[field]+=len(s[field])
            if len(s[field])!=len(original[field]):issue('sceneSectionCount',scene=sid,section=field)
        source_parts={p['displaySourceOffset']:p for p in original['meshes']}
        for part in s['meshes']:
            if part['flags']&16:
                counts['environmentMappedParts']+=1
                if part.get('sourceIndices')!=source_parts[part['displaySourceOffset']]['sourceIndices']:issue('environmentUVSourceIndices',scene=sid,object=part['name'])
        for t in s['textures']:
            if not t.get('url'):issue('missingTextureMapping',scene=sid,name=t['name'])
            if t.get('type')==1:
                counts['animatedTextures']+=1
                frames=t.get('animation',{}).get('frames',[])
                if not frames or any(not isinstance(f.get('delay'),int) or f['delay']<1 for f in frames):issue('invalidTextureAnimation',scene=sid,name=t['name'])
            if t.get('type')==2:
                counts['proceduralTextures']+=1
                p=t.get('procedural')
                if not p:issue('missingProceduralParameters',scene=sid,name=t['name'])
                else:
                    read_procedural((args.extract/p['source']).read_bytes(),p['source'])
                    counts['waterTextures' if p['supported'] else 'unsupportedProceduralTextures']+=1
        for obj in s['proxies']:
            key='objects/'+obj['model'].lower()+'/output.bin'
            if key not in models:issue('missingProxyModel',scene=sid,model=key)
            else:
                referenced_models.add(key)
                if not models[key].get('texture'):issue('missingProxyTexture',scene=sid,model=key)
        for e in s.get('enemies',[]):
            if e.get('enabledWin') is False:
                counts['excludedEnemyRecords']+=1
                continue
            counts['enabledEnemyRecords']+=1
            key='charact/'+e['id']+'/output.bin'
            if key not in models:issue('missingEnemyModel',scene=sid,model=key)
            else:referenced_models.add(key)
        for obj in s.get('cutsceneObjects',[]):
            key=obj['model'].lower()
            if key not in models:issue('missingCutsceneModel',scene=sid,model=key)
            else:referenced_models.add(key)
            if not obj.get('texture'):issue('missingCutsceneTexture',scene=sid,object=obj['name'],textureName=obj['textureName'])
        sky=s.get('config',{}).get('sky.tex1name')
        if sky:
            candidates=['/assets/images/misc/sky/'+sky.lower()+x+'.png' for x in ('.bmp','.tga')]
            existing=[x for x in candidates if (args.assets/x.removeprefix('/assets/')).is_file()]
            if not existing:issue('missingSkyTexture',scene=sid,name=sky)
        for track in s.get('camera',{}).get('tracks',[]):
            for mat in track['worldMatrices']:
                a,b,c=mat[:3],mat[4:7],mat[8:11];det=a[0]*(b[1]*c[2]-b[2]*c[1])-a[1]*(b[0]*c[2]-b[2]*c[0])+a[2]*(b[0]*c[1]-b[1]*c[0])
                if abs(det-1)>0.00001:issue('cameraHandedness',scene=sid,determinant=det);break
    for key,entry in models.items():
        counts['models']+=1;links(entry,key)
        read_model((args.extract/key).read_bytes(),key)
        model=json.loads((args.assets/entry['url'].removeprefix('/assets/')).read_text())
        vertex_count=sum(o['vertexCount'] for o in model['objects'])
        counts['normalFaces']+=len(model.get('normalFaces',[]))
        if len(model['mesh'].get('sourcePositions',[]))!=vertex_count*3:issue('modelSourcePositions',source=key)
        if any(i<0 or i>=vertex_count for face in model.get('normalFaces',[]) for i in face):issue('modelNormalFaceIndex',source=key)
        for cue in model.get('soundEvents',[]):
            counts['modelSoundCues']+=1
            if not (args.extract/('waves.win/'+cue['sample']+'.wav')).is_file():issue('missingModelSound',model=key,sample=cue['sample'])
        for warning in model.get('soundWarnings',[]):warnings.append({'kind':'nativeModelSoundWarning','source':key,**warning})
        if not entry.get('texture') and key not in referenced_models:warnings.append({'kind':'unreferencedModelNoLocalTexture','source':key})
    for v in m['videos']:
        p=args.assets/v['url'].removeprefix('/assets/')
        if not p.is_file() or digest(p)!=v.get('outputSha256'):issue('preparedVideoHash',source=v['source'])
    links(m,'manifest');counts['uniqueUrls']=len(checked_urls)
    report={'schema':1,'counts':dict(counts),'sourcePak':m['sourcePak'],'errors':errors,'warnings':warnings,'limits':['Valid links and preserved source bytes do not establish gameplay or presentation parity.','Unreferenced model texture warnings may identify unused prototypes, accessories, or cutscene leftovers; they are not silently discarded.']};args.report.parent.mkdir(parents=True,exist_ok=True);args.report.write_text(json.dumps(report,indent=2));print(json.dumps({'counts':dict(counts),'errorCount':len(errors),'errors':errors[:20],'warnings':len(warnings)},indent=2));return bool(errors)
if __name__=='__main__':sys.exit(main())
