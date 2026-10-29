#!/usr/bin/env python3
"""Add original subobject parents to an existing prepared model, preserving all other metadata."""
import argparse,hashlib,json,struct
from pathlib import Path
from kao_formats import Reader
ROOT=Path(__file__).resolve().parents[1]
def main():
 p=argparse.ArgumentParser();p.add_argument('source',type=Path);p.add_argument('prepared',type=Path);p.add_argument('--manifest',type=Path,default=ROOT/'public/assets/manifest.json');a=p.parse_args();raw=a.source.read_bytes();r=Reader(raw,str(a.source));r.magic(b'T83d');version=r.u32();assert version==12;r.u32();n=r.u32();r.read(60)
 data=json.loads(a.prepared.read_text());assert len(data['objects'])==n;rows=[]
 for index,obj in enumerate(data['objects']):
  offset=r.pos;nv,ng=r.unpack('2I');name=r.text(32);parent=r.unpack('i')[0];assert (nv,ng,name)==(obj['vertexCount'],obj['groupCount'],obj['name']);obj['parentIndex']=parent;rows.append({'index':index,'name':name,'parentIndex':parent,'sourceOffset':offset+40})
 a.prepared.write_text(json.dumps(data,separators=(',',':'))+'\n')
 if a.manifest.exists() and a.prepared.resolve().is_relative_to(a.manifest.parent.resolve()):
  manifest=json.loads(a.manifest.read_text());relative=a.prepared.resolve().relative_to(a.manifest.parent.resolve()).as_posix();record=next(v for v in manifest['records']if relative in v.get('outputs',[]));assert record['sha256']==hashlib.sha256(raw).hexdigest();record['outputHashes'][relative]=hashlib.sha256(a.prepared.read_bytes()).hexdigest();a.manifest.write_text(json.dumps(manifest,separators=(',',':'))+'\n')
 report={'sourceSha256':hashlib.sha256(raw).hexdigest(),'source':str(a.source),'prepared':str(a.prepared),'native':'40fb60 copies file object DWORD+40 to runtime object+0x28;4116a0/415b70 traverse this parent index','objects':rows};Path('evidence/assets-model-parents.json').write_text(json.dumps(report,indent=2)+'\n');print(f'Preserved {n} original object parents')
if __name__=='__main__':main()
