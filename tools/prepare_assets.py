#!/usr/bin/env python3
"""Prepare original-owned Kao assets; never writes into the source installation."""
from __future__ import annotations
import argparse, hashlib, json, re, shutil, struct, subprocess, sys
from pathlib import Path
from PIL import Image
from kao_formats import pak_members,read_level,read_model,decode_text,read_camera,read_savegame,read_procedural,read_sound_events,read_wave_metadata,xyz,FormatError

def sha(d):return hashlib.sha256(d).hexdigest()
def dump(path,obj):
    path.parent.mkdir(parents=True,exist_ok=True);tmp=path.with_name(path.name+'.tmp')
    tmp.write_text(json.dumps(obj,separators=(',',':'),allow_nan=False),encoding='utf8');tmp.replace(path)
def config(text):
    out={}
    for line in text.splitlines():
        if '=' in line:
            k,v=line.split('=',1);out[k.strip().lower()]=v.strip()
    return out

def prepare_animated_world_texture(raw,out,index,texture,records):
    """4549c0 ->454590(...,1,1) ->453440(format0): indexed BMP only.
    Static textures have a different, intentional TGA-preference branch.
    """
    schedule=f'world/textures/8bit/{texture["name"]}.at'
    text=decode_text((raw/index[schedule.lower()]).read_bytes()).decode('cp1252');frames=[]
    for line in text.splitlines():
        if ':' not in line:continue
        suffix,delay=(v.strip() for v in line.split(':',1))
        framebase=f'world/textures/8bit/{texture["name"]}-{suffix}'.lower()
        frame=index.get(framebase+'.bmp')
        if frame is None:raise FormatError(f'Missing native animated BMP frame {framebase}.bmp')
        if int(delay)<1:raise FormatError(f'Invalid animated frame delay {framebase}: {delay}')
        image=Image.open(raw/frame)
        if image.mode!='P':raise FormatError(f'Native animated frame is not indexed BMP: {frame}')
        image=image.convert('RGBA')
        relative='images/'+frame+('.keyed.png' if texture['transparent'] else '.png')
        if texture['transparent']:
            pixels=image.get_flattened_data() if hasattr(image,'get_flattened_data') else image.getdata()
            image.putdata([(r,g,b,0 if r==g==b==0 else a) for r,g,b,a in pixels])
        dest=out/relative;dest.parent.mkdir(parents=True,exist_ok=True);image.save(dest)
        if relative not in records[frame]['outputs']:records[frame]['outputs'].append(relative)
        frames.append({'url':'/assets/'+relative,'delay':int(delay)})
    if not frames:raise FormatError(f'Empty animation {texture["name"]}')
    texture['animation']={'frames':frames,'tickDivisor':4,'source':schedule,'evidence':'0x454590 parser, 0x454550 selector, 0x46dda0 world render'}
    texture['url']=frames[0]['url'];texture.pop('unresolved',None)
    return frames

# Native loaders may assign a texture owned by another model. An absent local
# texture file is not evidence that the mesh should render without a texture.
SHARED_MODEL_TEXTURES={
    'bonus/3-active/output.bin':{
        'owner':'bonus/3-avail/output.bin',
        'evidence':'00419260 loads bonus/3-avail/texture once;00415af0 assigns the same handle to available and active checkpoint models',
    },
    'charact/denis.win/cosmos/output.bin':{
        'owner':'charact/denis.win/output.bin',
        'evidence':'00461220 Windows branch loads child without a texture, then00415b30(hero)/00415af0(child,heroTexture) shares the hero texture',
    },
    'charact/denis.win/bottle/output.bin':{
        'owner':'charact/denis.win/output.bin',
        'evidence':'00461220 Windows branch loads child without a texture, then00415b30(hero)/00415af0(child,heroTexture) shares the hero texture',
    },
}

def prepare_shared_model_textures(out,manifest):
    changed=[]
    for source,alias in SHARED_MODEL_TEXTURES.items():
        info=manifest['models'].get(source)
        if info is None:continue
        owner=manifest['models'].get(alias['owner'])
        if not owner or not owner.get('texture'):
            raise FormatError(f'Shared texture owner is unresolved: {source} -> {alias["owner"]}')
        texture=owner['texture']
        if not (out/texture.removeprefix('/assets/')).is_file():
            raise FormatError(f'Shared model image is missing: {texture}')
        path=out/info['url'].removeprefix('/assets/')
        model=json.loads(path.read_text())
        model['texture']=texture;model['textureAlias']={**alias}
        dump(path,model);info['texture']=texture;info['textureAlias']={**alias}
        changed.append(path.relative_to(out).as_posix())
    return changed

def prepare_character_alpha_textures(raw,decoded,out,manifest):
    """40d160 ->43b950 ->40fb60 selects renderer color-key mode1 for AlphaTexture.
    Keep the raw PNG alongside the explicitly keyed model texture.
    Runs after models are present, including partial image-only preparation.
    """
    records={r['source']:r for r in manifest['records']}
    for source,info in manifest['models'].items():
        if not source.startswith('charact/'):continue
        directory=Path(source).parent;definition=decoded/directory/'enemy.def'
        if not definition.exists():continue
        value=config(definition.read_bytes().decode('cp1252',errors='replace')).get('alphatexture','0').split(';',1)[0].split('//',1)[0].strip()
        if not int(value):continue
        texture=(directory/'texture.bmp').as_posix()
        if texture not in records:raise ValueError(f'AlphaTexture character lacks native BMP: {texture}')
        im=Image.open(raw/texture).convert('RGBA');pixels=im.get_flattened_data() if hasattr(im,'get_flattened_data') else im.getdata()
        im.putdata([(r,g,b,0 if r==g==b==0 else a) for r,g,b,a in pixels])
        relative='images/'+texture+'.keyed.png';dest=out/relative;dest.parent.mkdir(parents=True,exist_ok=True);im.save(dest)
        records[texture]['outputs'].append(relative)
        model_path=out/('models/'+source+'.json');model=json.loads(model_path.read_text())
        model['texture']='/assets/'+relative;model['nativeTextureMode']=1;model['textureColorKey']=[0,0,0]
        model['textureModeEvidence']='native 0040d160 AlphaTexture ->0043b950 ->0040fb60 ->00453440 color-key mode1'
        dump(model_path,model);info['texture']=model['texture'];info['nativeTextureMode']=1

def prepare_sea_textures(raw,decoded,out,manifest):
    """49ffc0 loads sea.texname through494050, independently of level textures."""
    names=set();records={r['source']:r for r in manifest['records']}
    for misc in (decoded/'world').rglob('misc.def'):
        props=config(misc.read_bytes().decode('cp1252',errors='replace'))
        if props.get('sea.enable','0').lower() not in ('0','false','f'):
            names.add(props.get('sea.texname','722').lower())
    manifest['seaTextures']={}
    for name in sorted(names):
        source=f'world/textures/8bit/{name}.pt'
        proc=read_procedural((raw/source).read_bytes(),source);palette=proc.pop('paletteRGB')
        base=Image.open(raw/f'world/textures/8bit/{name}.bmp');base.putpalette(palette)
        relative='images/'+source+'.base.png';dest=out/relative;dest.parent.mkdir(parents=True,exist_ok=True);base.convert('RGBA').save(dest)
        records[source]['outputs'].append(relative);proc['baseUrl']='/assets/'+relative
        manifest['seaTextures'][name]={'source':source,'procedural':proc,'evidence':'native0049ffc0 ->00494050 procedural sea texture'}

def enemies(text):
    items=[];current=None
    for line in text.splitlines():
        if '=' in line:
            k,v=(x.strip() for x in line.split('=',1));k=k.lower()
            if k=='enemyid':current={'id':v.lower(),'path':[]};items.append(current)
            elif current is not None:
                if k=='center':current['position']=xyz([float(x) for x in v.split(',')])
                elif k in ('range','angle'):current[k]=float(v)
                elif k in ('num','flags'):current[k]=int(v)
                else:current[k]=v
        elif current is not None and ',' in line:
            try:current['path'].append(xyz([float(x) for x in line.split(',')]))
            except ValueError:pass
    for item in items:
        reason=None
        if item.get('flags',0)&255:reason='native flags low byte disables record'
        elif item['id']=='none':reason='native NONE placeholder'
        elif '$' in item.get('enemyname','') and item['enemyname'][item['enemyname'].index('$'):].lower()!='$win':reason='native platform suffix excludes Windows'
        item['enabledWin']=reason is None
        item['difficultyMask']=(item.get('flags',0) or 0x1e00)>>9
        if reason:item['disabledReason']=reason
    return items

def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--source',type=Path,required=True,help='Original installation directory containing kao.pak');ap.add_argument('--output',type=Path,default=Path('public/assets'));ap.add_argument('--extract',type=Path,default=Path('extracted'));ap.add_argument('--decoded',type=Path,default=Path('decoded'));ap.add_argument('--skip-video',action='store_true');ap.add_argument('--skip-audio',action='store_true');ap.add_argument('--only',choices=['all','geometry','images','media'],default='all');args=ap.parse_args()
    source=args.source.resolve();out=args.output.resolve();raw=args.extract.resolve();decoded=args.decoded.resolve()
    if any(p==source or source in p.parents for p in (out,raw,decoded)):raise SystemExit('Output must be outside source installation')
    data=(source/'kao.pak').read_bytes();members=pak_members(data);index={n.lower():n for n,_,_ in members};manifest={'schema':1,'sourcePak':{'name':'kao.pak','sha256':sha(data),'bytes':len(data)},'coordinates':'RH Y-up (x,y,-z), original units','records':[],'scenes':[],'models':{},'videos':[],'audio':[],'errors':[]}
    prior={}
    if args.only!='all' and (out/'manifest.json').exists():
        prior=json.loads((out/'manifest.json').read_text())
        if prior.get('sourcePak',{}).get('sha256')!=manifest['sourcePak']['sha256']:prior={}
        if args.only not in ('all','geometry'):
            manifest['scenes']=prior.get('scenes',[]);manifest['models']=prior.get('models',{})
        if args.only not in ('all','media'):
            manifest['videos']=prior.get('videos',[]);manifest['audio']=prior.get('audio',[])
    prior_records={v['source']:v for v in prior.get('records',[])}
    text_ext={'.def','.cut','.at','.eng','.de','.es','.fr','.ita','.nee','.pl','.cz'}
    for name,offset,size in members:
        content=data[offset:offset+size];p=raw/name;p.parent.mkdir(parents=True,exist_ok=True)
        if not p.exists() or sha(p.read_bytes())!=sha(content):p.write_bytes(content)
        rec={'source':name,'offset':offset,'size':size,'sha256':sha(content),'outputs':[]};manifest['records'].append(rec)
        rec['outputs']=[v for v in prior_records.get(name,{}).get('outputs',[]) if (out/v).exists()]
        if Path(name).suffix in text_ext:
            txt=decode_text(content);dest=decoded/name;dest.parent.mkdir(parents=True,exist_ok=True);dest.write_bytes(txt)
            dest=out/'text'/name;dest.parent.mkdir(parents=True,exist_ok=True);dest.write_text(txt.decode('cp1250' if Path(name).suffix in ('.pl','.cz') else 'cp1252',errors='replace'),encoding='utf8');rec['outputs'].append('text/'+name)
    def txt(name):
        p=decoded/name
        return p.read_bytes().decode('cp1252',errors='replace') if p.exists() else ''
    def texture_for(directory):
        for nm in ('texture.tga','texture.bmp'):
            k=f'{directory}/{nm}'.lower()
            if k in index:return '/assets/images/'+index[k]+'.png'
        return None
    manifest['fontGlyphs']={}
    manifest['pickupTextures']={}
    manifest['skyTextures']={}
    manifest['shadowTextures']={}
    heart_names={'heart'}
    for misc in (decoded/'world').rglob('misc.def'):
        value=config(misc.read_bytes().decode('cp1252',errors='replace')).get('heart.texname')
        if value:heart_names.add(value.lower())
    for rec in manifest['records']:
        name=rec['source']
        if name in ('misc/shadow/denis8b.tga','particle/smoke.bmp','particle/snowmark.bmp'):
            im=Image.open(raw/name).convert('RGBA');pixels=im.get_flattened_data() if hasattr(im,'get_flattened_data') else im.getdata()
            # Native 0x453440 texture mode3 converts encoded luminance to alpha.
            im.putdata([(255,255,255,(299*r+587*g+114*b)//1000) for r,g,b,a in pixels]);rel='images/'+name+'.alpha.png';dest=out/rel;dest.parent.mkdir(parents=True,exist_ok=True);im.save(dest);rec['outputs'].append(rel)
            if name=='misc/shadow/denis8b.tga':manifest['shadowTextures']['hero']={'url':'/assets/'+rel,'source':name,'evidence':'native 0x410560 and 0x453440 texture mode3'}
        if name=='misc/shadow/bonus.tga':manifest['shadowTextures']['pickup']={'url':'/assets/images/'+name+'.png','source':name,'evidence':'native 0x419260 texture mode2'}
        if name.startswith('misc/fontstga/') and name.endswith('.tga'):
            im=Image.open(raw/name).convert('RGBA');box=im.getchannel('A').getbbox()
            if box:
                manifest['fontGlyphs'][Path(name).stem]={'url':'/assets/images/'+name+'.png','left':box[0],'advance':box[2]-1-box[0],'sourceWidth':im.width,'sourceHeight':im.height,'evidence':'native 0x458080 alpha crop; 0x457bf0 drawing'}
        if name.endswith('.bmp') and (re.match(r'bonus/[0146]-avail/',name) or name.startswith('bonus/pictgrms/') or name=='particle/bomb.bmp' or name in {f'misc/{v}.bmp' for v in heart_names}):
            im=Image.open(raw/name).convert('RGBA');pixels=im.get_flattened_data() if hasattr(im,'get_flattened_data') else im.getdata();im.putdata([(r,g,b,0 if r==g==b==0 else a) for r,g,b,a in pixels])
            dest=out/'images'/(name+'.keyed.png');dest.parent.mkdir(parents=True,exist_ok=True);im.save(dest);rec['outputs'].append('images/'+name+'.keyed.png')
        if name.startswith('misc/sky/') and name.endswith('.bmp'):
            im=Image.open(raw/name);width,height=im.size
            if (width,height) not in ((256,256),(256,128),(512,128),(500,128)):continue
            im=im.convert('RGBA')
            if width in (500,512):
                atlas=Image.new('RGBA',(256,256));half=width//2
                if width==500:
                    for yoff,start in ((0,0),(128,250)):
                        atlas.paste(im.crop((start,0,start+250,128)),(3,yoff))
                        edge=(start-3)%500;atlas.paste(im.crop((edge,0,edge+3,128)),(0,yoff))
                        edge=(start+250)%500;atlas.paste(im.crop((edge,0,edge+3,128)),(253,yoff))
                else:
                    atlas.paste(im.crop((0,0,256,128)),(0,0));atlas.paste(im.crop((256,0,512,128)),(0,128))
                im=atlas
            url='images/'+name+'.sky.png';dest=out/url;dest.parent.mkdir(parents=True,exist_ok=True);im.save(dest);rec['outputs'].append(url)
            pixels=im.get_flattened_data() if hasattr(im,'get_flattened_data') else im.getdata();im.putdata([(r,g,b,0 if r==g==b==0 else a) for r,g,b,a in pixels]);keyurl='images/'+name+'.sky-keyed.png';im.save(out/keyurl);rec['outputs'].append(keyurl)
            manifest['skyTextures'][Path(name).stem.lower()]={'source':name,'width':width,'height':height,'url':'/assets/'+url,'keyedUrl':'/assets/'+keyurl,'evidence':'native 0x45b2d0 panorama packing'}
    for kind in (0,1,4,6):
        schedule=f'bonus/{kind}-avail/{kind}.at';frames=[]
        for line in txt(schedule).splitlines():
            if ':' not in line:continue
            suffix,delay=(v.strip() for v in line.split(':',1));frames.append({'url':f'/assets/images/bonus/{kind}-avail/{kind}-{suffix}.bmp.keyed.png','delay':int(delay)})
        size=32 if kind in (0,4) else 64
        manifest['pickupTextures'][str(kind)]={'source':schedule,'frames':frames,'width':size,'height':size,'evidence':'native 0x419260 sprites; 0x454590 schedules'}
    if args.only in ('all','images'):
        for rec in manifest['records']:
            name=rec['source'];p=raw/name
            if p.suffix.lower() in ('.bmp','.tga','.tga-','.tga--'):
                try:
                    im=Image.open(p);im.load();dest=out/'images'/(name+'.png');dest.parent.mkdir(parents=True,exist_ok=True);im.save(dest);rec['outputs'].append('images/'+name+'.png')
                    rec['image']={'width':im.width,'height':im.height,'mode':im.mode}
                except Exception as e:manifest['errors'].append({'source':name,'conversion':'image','error':str(e)})
    if args.only in ('all','geometry'):
        for rec in manifest['records']:
            name=rec['source'];p=raw/name
            if name.endswith('/map-win.bin'):
                scene=read_level(p.read_bytes(),name);sid=str(Path(name).parent.relative_to('world'));scene['id']=sid
                save=p.parent/'savegame.bin'
                if save.exists():scene.update(read_savegame(save.read_bytes(),save.relative_to(raw).as_posix()))
                scene['config']=config(txt(str(Path(name).parent/'misc.def')));scene['enemies']=enemies(txt(str(Path(name).parent/'enemies.def')));scene['scripts']={n:txt(str(Path(name).parent/(n+'.def'))) for n in ('prog_ini','prog_run','bonus','particle','pictgrms','cmapaths')}
                for t in scene['textures']:
                    base=f'world/textures/8bit/{t["name"]}'.lower()
                    if sid.startswith('movies/'):
                        mb=f'world/movies/{sid.split("/")[1]}/textures/{t["name"]}'.lower()
                        if mb+'.bmp' in index or mb+'.tga' in index:base=mb
                    found=next((index[k] for k in (base+'.tga',base+'.bmp',base+'-0.tga',base+'-0.bmp') if k in index),None)
                    if found:
                        t['url']='/assets/images/'+found+'.png'
                        if t['transparent'] and found.lower().endswith('.bmp'):
                            dest=out/'images'/(found+'.keyed.png');dest.parent.mkdir(parents=True,exist_ok=True)
                            im=Image.open(raw/found).convert('RGBA');pixels=im.get_flattened_data() if hasattr(im,'get_flattened_data') else im.getdata();im.putdata([(r,g,b,0 if r==g==b==0 else a) for r,g,b,a in pixels]);im.save(dest);t['url']='/assets/images/'+found+'.keyed.png'
                            next(v for v in manifest['records'] if v['source']==found)['outputs'].append('images/'+found+'.keyed.png')
                    else:t['url']=None;t['unresolved']=True
                    if t['type']==1:
                        prepare_animated_world_texture(raw,out,index,t,{r['source']:r for r in manifest['records']})
                    elif t['type']==2:
                        pt=f'world/textures/8bit/{t["name"]}.pt'
                        proc=read_procedural((raw/pt).read_bytes(),pt);palette=proc.pop('paletteRGB')
                        if proc['mode']==1:
                            baseimage=Image.open(raw/f'world/textures/8bit/{t["name"]}.bmp')
                            if baseimage.mode!='P' or baseimage.size!=(proc['width'],proc['height']):raise FormatError(f'{pt}: procedural BMP dimensions or palette mode mismatch')
                            baseimage.putpalette(palette);dest=out/'images'/(pt+'.base.png');dest.parent.mkdir(parents=True,exist_ok=True);baseimage.convert('RGBA').save(dest)
                            next(v for v in manifest['records'] if v['source']==pt)['outputs'].append('images/'+pt+'.base.png')
                            proc['baseUrl']='/assets/images/'+pt+'.base.png';t['url']=proc['baseUrl']
                        t['procedural']=proc
                camera=p.parent/'camera.bin'
                if camera.exists():scene['camera']=read_camera(camera.read_bytes(),str(Path(name).parent/'camera.bin'))
                cut=txt(str(Path(name).parent/'scene.cut'))
                if cut:
                    scene['cutsceneObjects']=[]
                    for line in cut.splitlines():
                        if ':' not in line:continue
                        obj,tex=line.strip().split(':',1);model=str(Path(name).parent/(obj+'.bin'));texdir='objects/'+tex.lower();texture=texture_for(texdir)
                        cuttex=f'world/movies/{sid.split("/")[1]}/textures/{tex.lower()}.bmp'
                        if cuttex in index:texture='/assets/images/'+index[cuttex]+'.png'
                        if not texture:
                            for option in ('charact/'+tex.lower(),'charact/'+tex.lower()+'.win','world/movies/objects/'+tex.lower()):
                                texture=texture_for(option)
                                if texture:break
                        scene['cutsceneObjects'].append({'name':obj,'model':model,'textureName':tex,'texture':texture})
                url='scenes/'+sid+'.json';dump(out/url,scene);rec['outputs'].append(url);manifest['scenes'].append({'id':sid,'url':'/assets/'+url,'meshes':len(scene['meshes']),'bonuses':len(scene['bonuses']),'enemies':len(scene['enemies']),'proxies':len(scene['proxies']),'source':name})
            elif p.suffix in ('.bin','.msh') and p.read_bytes()[:4]==b'T83d':
                model=read_model(p.read_bytes(),name);model['texture']=texture_for(str(Path(name).parent))
                if name=='particle/ring/ring.msh':model['texture']='/assets/images/particle/ring/ring.bmp.png'
                elif name=='particle/cross/cross.msh':
                    model['textureVariants']=['/assets/images/particle/cross/ring1.bmp.png','/assets/images/particle/cross/ring2.bmp.png'];model['texture']=model['textureVariants'][0]
                elif name=='particle/shield/shield.msh':
                    pt='world/textures/8bit/362.pt';proc=read_procedural((raw/pt).read_bytes(),pt);palette=proc.pop('paletteRGB')
                    baseimage=Image.open(raw/'world/textures/8bit/362.bmp');baseimage.putpalette(palette);dest=out/'images'/(pt+'.base.png');dest.parent.mkdir(parents=True,exist_ok=True);baseimage.convert('RGBA').save(dest)
                    next(v for v in manifest['records'] if v['source']==pt)['outputs'].append('images/'+pt+'.base.png')
                    proc['baseUrl']='/assets/images/'+pt+'.base.png';model['texture']=proc['baseUrl'];model['procedural']=proc
                if p.suffix=='.msh':model['particleMaterialEvidence']='native 0x492d00 initialization: ring/ring, cross/ring1 or ring2; shield procedural362'
                model['soundEvents'],model['soundWarnings']=read_sound_events(txt(str(Path(name).parent/'sound.def')),model['motions'],name.split('/')[0]+'/')
                url='models/'+name+'.json';dump(out/url,model);rec['outputs'].append(url);manifest['models'][name]={'url':'/assets/'+url,'texture':model['texture'],'motions':[{'name':m['name'],'frames':m['frameCount']} for m in model['motions']]}
    for movie in ('intro','outro'):
        manifest[movie]=[{'scene':f'movies/{movie}/{p[0]}','valueRaw':int(p[1])} for ln in txt(f'world/movies/{movie}/order.def').splitlines() if len(p:=ln.split())==2]
    manifest['progression']=[s.lower() for s in txt('world/levels.def').split()];manifest['bonusOrder']=[s.lower() for s in txt('world/bonus.def').split()]
    if args.only in ('all','media') and not args.skip_video:
        for name in ('x-ray','tate'):
            src=source/(name+'.avi');dst=out/'video'/(name+'.mp4');dst.parent.mkdir(parents=True,exist_ok=True)
            subprocess.run(['ffmpeg','-v','error','-y','-i',str(src),'-c:v','libx264','-crf','18','-pix_fmt','yuv420p','-c:a','aac','-b:a','192k','-movflags','+faststart',str(dst)],check=True)
            probe=json.loads(subprocess.check_output(['ffprobe','-v','error','-show_streams','-show_format','-of','json',str(src)]));manifest['videos'].append({'source':name+'.avi','sha256':sha(src.read_bytes()),'url':'/assets/video/'+name+'.mp4','outputSha256':sha(dst.read_bytes()),'probe':probe})
    if args.only in ('all','media') and not args.skip_audio:
        decoder=Path('tools/.cache/adp_decode').resolve();decoder.parent.mkdir(parents=True,exist_ok=True)
        csource=Path(__file__).with_name('adp_decode.c')
        if not decoder.exists() or decoder.stat().st_mtime<csource.stat().st_mtime:subprocess.run(['cc','-O2','-std=c99',str(csource),'-o',str(decoder)],check=True)
        for rec in manifest['records']:
            if rec['source'].endswith('.wav'):
                src=raw/rec['source'];dst=out/'audio'/rec['source'];dst.parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(src,dst);rec['outputs'].append('audio/'+rec['source']);manifest['audio'].append({'source':rec['source'],'url':'/assets/audio/'+rec['source']})
            elif rec['source'].endswith('.adp'):
                src=raw/rec['source'];rel='audio/'+rec['source']+'.wav';dst=out/rel;dst.parent.mkdir(parents=True,exist_ok=True)
                subprocess.run([str(decoder),str(src),str(dst)],check=True)
                n=struct.unpack_from('<I',src.read_bytes(),4)[0];rec['outputs'].append(rel);manifest['audio'].append({'source':rec['source'],'url':'/assets/'+rel,'sampleRate':44100,'channels':2,'samples':n*2,'duration':n*2/44100,'decoderEvidence':'native 0x4068b0; header 0x4066f0; format 0x4065d0; channel pans 0x406b00'})
    for audio in manifest['audio']:
        if audio['source'].endswith('.wav'):audio.update(read_wave_metadata((raw/audio['source']).read_bytes()))
    prepare_character_alpha_textures(raw,decoded,out,manifest)
    prepare_shared_model_textures(out,manifest)
    prepare_sea_textures(raw,decoded,out,manifest)
    # Build audit includes hashes of every converted output, independent of deployment URLs.
    for rec in manifest['records']:
        rec['outputs']=sorted(set(rec['outputs']));rec['outputHashes']={v:sha((out/v).read_bytes()) for v in rec['outputs']}
    dump(out/'manifest.json',manifest);dump(Path('evidence/assets-preparation.json'),{'sourcePak':manifest['sourcePak'],'memberCount':len(members),'sceneCount':len(manifest['scenes']),'modelCount':len(manifest['models']),'errors':manifest['errors'],'conversionMode':args.only,'outputsBytes':sum(p.stat().st_size for p in out.rglob('*') if p.is_file())})
    progression=Path(__file__).parent/'native/export_progression_reference.py'
    if progression.exists() and (source/'kao.exe').exists():
        command=[sys.executable,str(progression),str(source/'kao.exe'),'--output',str(out)]
        if args.only not in ('all','geometry'):command.append('--skip-cinematics')
        subprocess.run(command,check=True)
        subprocess.run([sys.executable,str(Path(__file__).parent/'native/export_startup_ui.py'),
                        str(source/'kao.exe'),'--output',str(out/'startup-ui.json')],check=True)
        subprocess.run([sys.executable,str(Path(__file__).parent/'native/export_frontend_menus.py'),
                        str(source/'kao.exe'),'--output',str(out/'frontend-menus.json')],check=True)
        # PD157: the game's icon is kao.exe's icon group; the original has no separate .ico.
        subprocess.run([sys.executable,str(Path(__file__).parent/'native/export_icon.py'),
                        str(source/'kao.exe'),'--output',str(out/'kao.ico')],check=True)
    print(json.dumps({'members':len(members),'scenes':len(manifest['scenes']),'models':len(manifest['models']),'errors':manifest['errors']},indent=2))
if __name__=='__main__':main()
