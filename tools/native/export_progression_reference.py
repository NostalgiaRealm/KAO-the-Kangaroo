#!/usr/bin/env python3
"""Extract read-only navigation and cinematic reference data from the shipped PE/assets."""
from pathlib import Path
import argparse, configparser, hashlib, json, re, struct
from PIL import Image

root=Path(__file__).resolve().parents[2]
ap=argparse.ArgumentParser(description=__doc__)
ap.add_argument('exe',type=Path)
ap.add_argument('--output',type=Path,default=root/'public/assets',help='Prepared assets directory')
ap.add_argument('--skip-cinematics',action='store_true',help='Generate campaign/map data without cinematic scene dependencies')
a=ap.parse_args()
assets=a.output.resolve()
data=a.exe.read_bytes();digest=hashlib.sha256(data).hexdigest()
if digest!='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754':
    ap.error('Reference addresses require the verified original-disc executable')
pe=struct.unpack_from('<I',data,0x3c)[0]
count=struct.unpack_from('<H',data,pe+6)[0]
optional=struct.unpack_from('<H',data,pe+20)[0]
sections=[struct.unpack_from('<IIII',data,pe+24+optional+i*40+8) for i in range(count)]
def offset(va):
    for _,rva,size,raw in sections:
        relative=va-0x400000-rva
        if 0<=relative<size:return raw+relative
    raise ValueError(f'Unmapped address {va:#x}')
def out(name,value):
    path=root/'evidence/native'/name
    path.parent.mkdir(parents=True,exist_ok=True)  # absent in the release source archive
    path.write_text(json.dumps(value,indent=2)+'\n')
    print(path)

manifest=json.loads((assets/'manifest.json').read_text())
levels=manifest['progression']
assert len(levels)==31
table=data[offset(0x4dfe44):offset(0x4dfe44)+len(levels)*4]
navigation=[]
for i,scene in enumerate(levels):
    neighbors=dict(zip(('left','right','up','down'),table[i*4:i*4+4]))
    assert all(j<len(levels) for j in neighbors.values())
    navigation.append(dict(index=i,scene=scene,neighbors=neighbors))
out('progression-reference.json',{
    'sourceExe':str(a.exe),'binarySha256':digest,
    'scope':'Static shipped-binary evidence; full campaign completion not runtime tested.',
    'navigationTableVA':'0x4dfe44','navigationHandlerVA':'0x4aea00',
    'navigationOrder':['left','right','up','down'],
    'navigationRule':'Only follow a directional neighbor if its unlocked field is nonzero. Actual movement marks the save dirty. Enter copies selected index to active level and requests state1.',
    'levels':navigation,
    'globals':{'activeLevel':'0x55819c','selectedMapLevel':'0x6473c4','mapRecordCount':'0x6473c0','mapRecordStride':'0x110','unlockedBase':'0x645264','saveDirty':'0x6473d0','transitionState':'0x557d38','transitionCountdown':'0x5581ac','mapMode':'0x6473cc','difficultyMask':'0x4d2d48','cheated':'0x647340'},
    'normalExit':{'scriptExample':'public/assets/text/world/level.01/prog_run.def:92','scriptAction':'vNext("lunapark.11b")','handler':'0x43f1f0','request':'0x44cd20','state':14,'fadeTicks':125,'dispatcher':'0x44aad0','sequence':['0x4b0880 snapshot collected bonuses/inventory','0x4b0cf0 commit active-level progress','0x4b18e0 select/unlock next or extra','0x4af0e0(0) write current.sav','mapMode2, pause world and open map'],'note':'The legacy string is copied into a buffer but ordinary state14 does not directly load it.'},
    'extraUnlock':{'handler':'0x4b18e0','index':30,'ordinaryNextCondition':'activeIndex+2<31','requirements':['difficultyMask!=1 (Easy)','cheated==0','all regular indices0..29 unlocked','mainCoins+bonusCoins >= required coins for the current difficulty on every regular index'],'normalRequiredCoinBase':'0x64529c','hardRequiredCoinBase':'0x6452a0','stride':'0x110'},
    'saveTriggers':[{'address':'0x449b50 case1','trigger':'New Game: clear progress, set difficulty and lives, write current.sav immediately.'},{'address':'0x44aad0 state14','trigger':'Completed stage: commit bonuses and unlock selection, write current.sav before map.'},{'address':'0x449b50 cases10/11','trigger':'Continue/load actions write slot0 after handling the selected slot.'},{'address':'0x449b50 case12 and29','trigger':'Windows Manual Save Game writes/overwrites selected named slot immediately; command29 handles a separate pending-slot path.'},{'address':'0x4ae670','trigger':'World-map teardown writes current.sav if dirty before freeing its records.'}],
    'saveWriter':'0x4aeca0','saveWrapper':'0x4af0e0','resetProgress':'0x4af730','saveSlots':{'slot0':'current.sav','slots1to9':'kao%i.sav'},
    'gameOver':{'dispatcher':'0x44aad0 state7','action':'When no retry remains, calls0x4af7f0(0) to remove current.sav and requests state6 main menu.'}
})

# Map alpha is an integer region label, not opacity. The native renderer
# rescales the whole image before extracting inclusive bounding rectangles.
mapdir=assets/'images/misc/worldmap.win'
images={key:Image.open(mapdir/(name+'.tga.png')).convert('RGBA')
        for key,name in [('locked','01'),('unlocked','02'),('selected','03')]}
assert all(im.size==(768,576) for im in images.values())
alpha=images['unlocked'].getchannel('A')
assert all(im.getchannel('A').tobytes()==alpha.tobytes() for im in images.values())
assert sorted(set(alpha.tobytes()))==[0,*range(100,131)]
paths={}
for key,name in [('locked','01'),('unlocked','02'),('selected','03')]:
    imagepath=mapdir/(name+'.opaque.png')
    images[key].convert('RGB').save(imagepath)
    paths[key]='/assets/'+imagepath.relative_to(assets).as_posix()
for row in navigation:
    i=row['index']; scene=row['scene']; source=assets/'text/world'/scene
    conf=configparser.ConfigParser()
    conf.read_string('[root]\n'+(source/'bonus.def').read_text())
    required={}
    for mask,name in [(1,'Easy'),(2,'Normal'),(4,'Hard')]:
        section=conf['BonusItems/'+name]
        required[str(mask)]={
            'coins':section.getint('Bonus0',0)+10*section.getint('Bonus6',0),
            'lives':section.getint('Bonus2',0),'gloves':section.getint('Bonus5',0)}
    row['required']=required
    row['maxItems']=conf['root'].getint('MaxBonuses')
    row['bonusScenes']=sorted(set(re.findall(r'\bvBonus\s*\(\s*"([^"]+)"',
        '\n'.join(p.read_text() for p in source.glob('prog_*.def')), re.I)))
    label=i+100
    bounds=alpha.point(lambda value:255 if value==label else 0).getbbox()
    x,y,right,bottom=bounds
    lx=x*640//768; ly=y*480//576
    lr=(right*640-1)//768; lb=(bottom*480-1)//576
    row['map']={'alphaRegion':label,'sourceRect':[x,y,right-x,bottom-y],
                'logicalRect':[lx,ly,lr-lx+1,lb-ly+1]}
browser={
    'format':'kao-campaign-reference-v1',
    'sourceSha256':digest,
    'sources':{'navigation':'0x4dfe44 / 0x4aea00','rectangles':'0x4ad790',
        'mapDraw':'0x4addf0 / 0x4ae130','requirements':'0x4af8c0 / 0x4af9d0',
        'save':'0x4aeca0 / 0x4af120 / 0x4b0cf0','progression':'0x4b18e0'},
    'levels':navigation,
    'map':{'sourceSize':[768,576],'logicalSize':[640,480],'images':paths,
        'base':'unlocked','alphaMeaning':'region ID, not opacity',
        'regionDraw':'Scale each entire opaque RGB image to the logical canvas, then copy logicalRect from locked/unlocked/selected according to state; rectangles have inclusive native endpoints.',
        'selectionPulse':{'periodTimerUnits':2048,'formula':'t=timer&2047; if(t>1023)t=2048-t; alpha=(t*255)>>10',
            'blend':'RGB=(unlocked*alpha+selected*(255-alpha))/255; integer division',
            'timerUnits':'milliseconds inferred; protected CallDLL import alias unresolved'},
        'fontScale':0.6,
        'inventoryText':{'lives':[80,420],'gloves':[220,420],'coins':[380,420]},
        'selectedText':{'lives':[565,90],'gloves':[565,200],'coins':[565,310]},
        'inventoryAlign':'left','inventoryFormat':'*%i','selectedAlign':'center when required>=0; otherwise left',
        'requiredText':'%i/%i when required>=0; otherwise *%i'},
    'saveSlots':{'current':0,'manual':[1,2,3,4,5,6,7,8,9]},
    'limitations':['Full campaign and bonus transitions are source derived, not end-to-end runtime validated.',
        'World/checkpoint archive contents are caller owned; campaign saves do not serialize a running level.',
        'Map pointer selection is a browser adaptation; native directional graph and Enter are verified.']}
path=assets/'progression.json'
path.write_text(json.dumps(browser,indent=2)+'\n')
print(path)
# Credits are ordinary linked menu arrays, not an invented scrolling screen.
# Preserve native float32 scales, localized line breaks, spelling and page links.
localization_path=assets/'text/text/localize.win/denis.eng'
localization=configparser.ConfigParser(interpolation=None)
localization.read(localization_path)
def string_at(va):
    start=offset(va)
    return data[start:data.index(b'\0',start)].decode('cp1252')
def float_at(va):return struct.unpack_from('<f',data,offset(va))[0]
credits_pages=[]; address=0x4d6238; visited=set()
while address!=0x4d5ff8:
    assert address not in visited
    visited.add(address); rows=[]; cursor=address
    while True:
        values=struct.unpack_from('<13I',data,offset(cursor))
        if values[3]==10:
            assert values[7]==0x4d5ff8
            break
        raw=string_at(values[0])
        text=localization['Menu'][raw[1:-1]].strip('"') if raw.startswith('#') and raw.endswith('#') else raw
        assert values[4]==0 # No credits-specific command/music/scene callback.
        rows.append({'address':f'0x{cursor:08x}','textRaw':raw,'text':text,
            'scale':float_at(cursor+4),'gapAfter':values[2],
            'type':values[3],'selectable':bool(values[6]),
            'targetAddress':f'0x{values[7]:08x}' if values[7] else None})
        cursor+=0x34
    action=[r for r in rows if r['type']==6]
    assert len(action)==1 and rows[-1]==action[0]
    timeout=struct.unpack_from('<I',data,offset(address+0x20))[0]
    assert timeout==250
    credits_pages.append({'index':len(credits_pages),'address':f'0x{address:08x}',
        'rows':rows,'timeoutTicks':timeout,'escapeTarget':'mainMenu'})
    address=int(action[0]['targetAddress'],16)
assert len(credits_pages)==18
credits={
    'format':'kao-credits-reference-v1','sourceSha256':digest,
    'localizationSha256':hashlib.sha256(localization_path.read_bytes()).hexdigest(),
    'sources':{'firstPage':'0x4d6238','mainMenu':'0x4d5ff8','navigation':'0x458a90',
        'transition':'0x459e40','layout':'0x4594f0','font':'0x457bf0'},
    'tickRate':125,'pages':credits_pages,
    'transition':{'switchTick':32,'lastAnimatedTick':62,'completeTick':63,
        'sineStep':float_at(0x4c7790),'halfPi':float_at(0x4c778c)},
    'layout':{'logicalSize':[640,480],'center':[320,330],'logoRect':[175,-60,290,290],
        'fontHeight':float_at(0x4c776c),'spaceAdvance':14,'selectedScale':float_at(0x4c7784),
        'normalColor':[180,180,180],'selectedColor':[255,200,180],
        'measureMultilineSubtract':8,'cursorMultilineSubtract':5,
        'fontLineSubtract':float_at(0x4c74f4)},
    'scene':'menu','music':{'behavior':'retain','track':100},
    'controls':{'Enter':'Next; Menu on the last page','Escape':'Main menu from every page',
        'pointer':'Browser adaptation; native menu uses keyboard input.'},
    'limitations':['Source-derived credits timing/layout; no native credits capture yet.',
        'Port advances the original timer predicates on logical ticks; native menu navigation is sampled on rendered frames.']}
path=assets/'credits.json'
path.write_text(json.dumps(credits,indent=2)+'\n')
print(path)
out('credits-reference.json',credits)
if a.skip_cinematics:raise SystemExit(0)

menu=json.loads((assets/'scenes/menu.json').read_text())
track=menu['camera']['tracks'][0]
assert len({tuple(x) for x in track['keysRaw']})==1
assert len({tuple(x) for x in track['worldMatrices']})==1
out('menu-camera.json',{
    'source':'public/assets/scenes/menu.json','sourceConfig':'public/assets/text/world/menu/misc.def',
    'sourceCameraSHA256':hashlib.sha256(json.dumps(track,separators=(',',':')).encode()).hexdigest(),
    'frameCount':track['frameCount'],'uniqueRawKeys':1,'uniqueWorldMatrices':1,
    'exactPracticalPose':'All501 camera samples identical. Hold frame0 for the exact authored pose.',
    'positionConverted':track['positions'][0],'worldMatrixConverted':track['worldMatrices'][0],
    'rawKey':track['keysRaw'][0],'fovDegreesConfig':45,
    'cameraSampling':{'decoder':'0x42a370','selector':'0x429330','filmFlagFalse':'tick>>2, next sample and (tick&3)/4','menuOverride':'When menu.enable and0x5581dc!=0, samplecounter0x5581e0 replaces simulation tick.','counterInitial':0,'initialization':'0x44c1e0 sets counter0/state0;0x44aad0 sets state3 entering main menu.','state2':'0x4485b0 increments counter each tick while state2, then clamps360 and enters state3.','state3':'Counter retained; no further increments.','state2Trigger':'No write to2 identified in exported functions; do not invent a transition.'},
    'actors':{'framesPerSecond':31.25,'ticksPerFrame':4,'sourceChain':['0x4485b0 tick&3','0x4aac30 advances animation frame only when parameter0'],'scriptOffsets':'public/assets/text/world/menu/prog_ini.def','note':'Menu ordinary actors are separate from cinematic scene.cut actor playback.'}
})

fovScale=struct.unpack_from('<d',data,offset(0x4c7690))[0]
timelines={}
for kind in ('intro','outro'):
    elapsed=0;scenes=[]
    for row in manifest[kind]:
        scene=json.loads((assets/'scenes'/(row['scene']+'.json')).read_text())
        tr=scene['camera']['tracks'][0];frames=tr['frameCount'];ticks=(frames-1)*8
        scenes.append({'scene':row['scene'],'cameraFrames':frames,'fovDegrees':row['valueRaw'],'startTick':elapsed,'durationTicks':ticks,'startSeconds':elapsed/125,'durationSeconds':ticks/125,'endTick':elapsed+ticks})
        elapsed+=ticks
    timelines[kind]={'scenes':scenes,'durationTicks':elapsed,'durationSeconds':elapsed/125}
out('cinematic-timeline.json',{
    'scope':'Source-derived logical timeline; loading/decoder/display latency and audiovisual synchronization are not runtime calibrated.',
    'nativeTicksPerSecond':125,'cameraTicksPerFrame':8,'actorTicksPerFrame':8,'framesPerSecond':15.625,
    'evidence':{'filmLoader':'0x44a7f0 detects movie prefix;0x45c740 sets film active0x563d18=1 and stopped0x563d28=0','activeFilm':'0x45c520','camera':'0x429330→0x42a370 parameter5=0: frame=tick>>3, interpolation=(tick&7)/8','actors':'0x45d030: frame=tick>>3, interpolation=(tick&7)/8','end':'0x429e40 returns(frameCount−1)*8−tick;0x44aad0 requests state15 at zero','sceneSwitch':'0x45c630 selects next scene.0x43340→0x448490 resets tick;0x44aad0 adjusts timer by accumulated scene lengths.','durationHelper':'0x45d1e0 returns(frameCount−1)*8','fov':'0x45c740 parses order.def column2 as float, clamps10..175;0x45c630 multiplies it by0x4c7690 then calls renderer projection functions.'},
    'fovDegreesToAngleUnits':fovScale,
    **timelines
})
