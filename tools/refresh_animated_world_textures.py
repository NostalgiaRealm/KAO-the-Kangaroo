#!/usr/bin/env python3
"""Refresh only prepared animated descriptors selecting the wrong native file.

All candidates are staged and checked against an independent indexed-BMP reader
before publishing. Existing source files and unaffected prepared files are hashed.
"""
import argparse,copy,hashlib,json,struct,tempfile
from pathlib import Path
from PIL import Image
from prepare_assets import prepare_animated_world_texture,dump

def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def tree(root):return{p.relative_to(root).as_posix():digest(p) for p in root.rglob('*') if p.is_file()}
def original_bmp_rgba(data,keyed):
    assert data[:2]==b'BM'
    offset=struct.unpack_from('<I',data,10)[0];header=struct.unpack_from('<I',data,14)[0]
    width,height,planes,bits,compression=struct.unpack_from('<iiHHI',data,18)
    assert width>0 and height and planes==1 and bits==8 and compression==0 and header>=40
    colors=struct.unpack_from('<I',data,46)[0] or 256
    palette=[]
    for i in range(colors):
        b,g,r,_=struct.unpack_from('<4B',data,14+header+i*4)
        palette.append(bytes((r,g,b,0 if keyed and (r|g|b)==0 else 255)))
    stride=(width+3)&~3;rows=range(abs(height)-1,-1,-1) if height>0 else range(-height)
    return(width,abs(height)),b''.join(palette[index] for y in rows for index in data[offset+y*stride:offset+y*stride+width])

def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--report',required=True,type=Path);a=ap.parse_args()
    if a.report.exists():raise SystemExit('Refusing existing report')
    out=Path('public/assets');raw=Path('extracted');manifest=json.loads((out/'manifest.json').read_text())
    records={r['source']:r for r in manifest['records']};index={n.lower():n for n in records}
    before=tree(out);originals={};candidates=[];inventory=[]
    for path in sorted((out/'scenes').rglob('*.json')):
        scene=json.loads(path.read_text());changed=[]
        for i,t in enumerate(scene['textures']):
            if t.get('type')!=1:continue
            frames=t['animation']['frames'];wrong=[f['url'] for f in frames if '.bmp.' not in f['url']]
            inventory.append({'scene':scene['id'],'index':i,'name':t['name'],'frames':len(frames),'wrongSourceFrames':len(wrong)})
            if wrong:changed.append(i)
        if changed:candidates.append((path,scene,changed))
    checks=[];writes={};scenes=[]
    with tempfile.TemporaryDirectory(prefix='kao-animated-frames-') as directory:
        staging=Path(directory)
        for path,scene,indices in candidates:
            for i in indices:
                texture=scene['textures'][i];prior=copy.deepcopy(texture['animation'])
                schedule=texture['animation']['source'];originals[schedule]=digest(raw/schedule)
                assert originals[schedule]==records[schedule]['sha256']
                frames=prepare_animated_world_texture(raw,staging,index,texture,records)
                assert [f['delay'] for f in frames]==[f['delay'] for f in prior['frames']]
                assert texture['animation']['tickDivisor']==prior['tickDivisor']
                for frame in frames:
                    relative=frame['url'].removeprefix('/assets/');source=relative.removeprefix('images/').removesuffix('.keyed.png').removesuffix('.png')
                    originals[source]=digest(raw/source);assert originals[source]==records[source]['sha256']
                    size,rgba=original_bmp_rgba((raw/source).read_bytes(),texture['transparent'])
                    image=Image.open(staging/relative).convert('RGBA');assert image.size==size and image.tobytes()==rgba
                    records[source].setdefault('outputHashes',{})[relative]=digest(staging/relative)
                    writes[relative]=(staging/relative).read_bytes()
                    checks.append({'scene':scene['id'],'index':i,'source':source,'keyed':texture['transparent'],'pixels':size[0]*size[1],'rgbaSha256':hashlib.sha256(rgba).hexdigest()})
            relative=path.relative_to(out).as_posix();writes[relative]=json.dumps(scene,separators=(',',':'),allow_nan=False).encode()
            source=next(s['source'] for s in manifest['scenes'] if s['id']==scene['id'])
            records[source].setdefault('outputHashes',{})[relative]=hashlib.sha256(writes[relative]).hexdigest()
            scenes.append({'id':scene['id'],'descriptorIndices':indices,'source':source,'rawMapSha256':digest(raw/source)})
        writes['manifest.json']=json.dumps(manifest,separators=(',',':'),allow_nan=False).encode()
        changes=[]
        for relative,data in writes.items():
            if relative in before and hashlib.sha256(data).hexdigest()==before[relative]:continue
            target=out/relative;target.parent.mkdir(parents=True,exist_ok=True);target.write_bytes(data);changes.append(relative)
    after=tree(out)
    assert set(changes)=={n for n,h in after.items() if before.get(n)!=h}
    assert all(after.get(n)==h for n,h in before.items() if n not in changes)
    assert all(digest(raw/n)==h for n,h in originals.items())
    report={'scope':'Incremental PD010 native animated-BMP selection; original source hashes, independently parsed BMP pixels, unchanged schedules and unaffected prepared payload hashes. No browser/campaign claim.',
        'toolSha256':digest(Path(__file__)),'preparerSha256':digest(Path('tools/prepare_assets.py')),'inventory':inventory,'scenes':scenes,'checks':checks,
        'originals':originals,'changed':[{ 'path':str(out/n),'beforeSha256':before.get(n),'afterSha256':after[n]} for n in changes],
        'unchangedPreparedFiles':sum(after.get(n)==h for n,h in before.items()),'deleted':list(set(before)-set(after)),'allChecksPassed':True}
    with a.report.open('x') as f:json.dump(report,f,indent=2);f.write('\n')
    print(json.dumps({'scenes':len(scenes),'framesChecked':len(checks),'uniqueFrames':len(set(c['source'] for c in checks)),'changedFiles':len(changes),'unchangedPreparedFiles':report['unchangedPreparedFiles'],'report':str(a.report)}))
if __name__=='__main__':main()
