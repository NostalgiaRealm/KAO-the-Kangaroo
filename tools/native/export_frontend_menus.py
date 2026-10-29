#!/usr/bin/env python3
"""Export original options and save/load tables from the verified read-only disc PE."""
from pathlib import Path
import argparse, configparser, hashlib, json, struct
root=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('exe',type=Path)
p.add_argument('--output',type=Path,default=root/'public/assets/frontend-menus.json')
a=p.parse_args(); data=a.exe.read_bytes(); digest=hashlib.sha256(data).hexdigest()
if digest!='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754':p.error('Unsupported executable; original-disc SHA256 required')
pe=struct.unpack_from('<I',data,60)[0]; start=pe+24+struct.unpack_from('<H',data,pe+20)[0]
sections=[struct.unpack_from('<IIII',data,start+i*40+8) for i in range(struct.unpack_from('<H',data,pe+6)[0])]
def offset(va):
    for _,rva,size,raw in sections:
        relative=va-0x400000-rva
        if 0<=relative<size:return raw+relative
    raise ValueError(hex(va))
def string(va):
    i=offset(va);return data[i:data.index(b'\0',i)].decode('cp1252')
def number(va):return struct.unpack_from('<f',data,offset(va))[0]
localization_path=root/'public/assets/text/text/localize.win/denis.eng'
localization=configparser.ConfigParser(interpolation=None); localization.read(localization_path)
def localize(raw):return localization['Menu'][raw[1:-1]].strip('"') if raw.startswith('#') else raw
def page(address):
    rows=[];cursor=address
    while True:
        v=struct.unpack_from('<13I',data,offset(cursor))
        if v[3]==10:break
        rows.append(dict(address=hex(cursor),text=localize(string(v[0])),scale=number(cursor+4),gapAfter=struct.unpack_from('<i',data,offset(cursor)+8)[0],type=v[3],command=v[4],argument=v[5],selectable=bool(v[6]),target=hex(v[7]) if v[7] else None))
        cursor+=52
    return dict(address=hex(address),rows=rows,escapeTarget=hex(v[7]),defaultIndex=struct.unpack_from('<I',data,offset(address)+48)[0])
result=dict(format='kao-frontend-menus-v1',sourceSha256=digest,localizationSha256=hashlib.sha256(localization_path.read_bytes()).hexdigest(),
    options=page(0x4d8a18),load=page(0x4d8180),save=page(0x4d8660),controls=page(0x4d7508),
    pause=page(0x4d8078),mapPause=page(0x4d88d0),main=page(0x4d5ff8),difficulty=page(0x4d6168),
    optionsPause=page(0x4d8bb8),optionsMap=page(0x4d8d58),controlsPause=page(0x4d7880),controlsMap=page(0x4d7bf8),loadMap=page(0x4d83f0),
    pagePresentation=dict(pause=dict(centerY=330,logo=True),mapPause=dict(centerY=240,logo=False)),
    navigation=dict(vertical='rising-edge only, no held-key repeat',horizontal='held slider adjustment on each original menu render poll',initialSelection='first enabled selectable non-key row at or after cached index',sources=['0x44e140','0x458a90','0x459e40','0x45a1c0']),
    emptySlot=localize('#EmptySlot#'),slider=dict(min=0,max=1,step=number(0x4c765c),labelX=40,x=450,width=number(0x4c70e0),thumbWidth=number(0x4c71dc),travel=number(0x4c7774),
    volumeImage='images/misc/menu/b_volume.bmp.png',brightnessImage='images/misc/menu/b_gamma.bmp.png',thumbImage='images/misc/menu/s_volume.bmp.png',colorKey=[0,0,0],textureMode=1),
    controlsLayout=dict(labelX=40,keyX=380,selectedScale=number(0x4c7788),captureColor=[255,0,0]),
    keyNames={str(i):string(struct.unpack_from('<I',data,offset(0x4d3d20)+i*4)[0]) for i in range(256)},
    brightness=dict(gammaScale=number(0x4c7268),gammaOffset=number(0x4c714c),source='0x45a410; gamma callback 0x5ccd80, support check 0x4a6f20'),
    sounds=dict(move='waves.win/engine/mnu_move.wav',enter='waves.win/engine/mnu_entr.wav',effectsPreview='waves.win/engine/sfx_test.wav'),
    evidence=dict(tables='52-byte records consumed by 0x4594f0',navigation='0x458a90: bounded navigation, .01 slider steps',slider='0x459a0f-0x459b69: 100px track, 20px thumb, 80px travel',save='0x449b50 / 0x45990f',transition='0x459e40; shared credits.json constants'),
    limitations=['Static tables and original drawing rules; root workflow owns native32 comparison.','Portrait hit-target reflow and browser display settings are intentional platform adaptations.'])
a.output.parent.mkdir(parents=True,exist_ok=True);a.output.write_text(json.dumps(result,indent=2)+'\n');print(a.output)
