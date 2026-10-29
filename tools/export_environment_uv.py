#!/usr/bin/env python3
"""Refresh only original flag0x10 display-vertex indices in prepared scenes.

The normal prepare_assets.py pipeline obtains the same field from read_level.
This incremental operation preserves unrelated prepared metadata and updates
the affected provenance hashes. Original extracted/installation inputs are read-only.
"""
import hashlib,json
from pathlib import Path
from kao_formats import read_level
from prepare_assets import dump
ROOT=Path(__file__).resolve().parents[1]
def main():
 out=ROOT/'public/assets';manifest=json.loads((out/'manifest.json').read_text());records={r['source']:r for r in manifest['records']};changed=[]
 for info in manifest['scenes']:
  raw=ROOT/'extracted'/info['source'];parsed=read_level(raw.read_bytes(),info['source']);parts={p['displaySourceOffset']:p for p in parsed['meshes']if 'sourceIndices'in p}
  if not parts:continue
  relative=info['url'].removeprefix('/assets/');path=out/relative;scene=json.loads(path.read_text())
  for part in scene['meshes']:
   source=parts.get(part['displaySourceOffset'])
   if source:part['sourceIndices']=source['sourceIndices']
  dump(path,scene);digest=hashlib.sha256(path.read_bytes()).hexdigest();records[info['source']]['outputHashes'][relative]=digest
  changed.append({'scene':info['id'],'parts':len(parts),'sourceSha256':hashlib.sha256(raw.read_bytes()).hexdigest(),'outputSha256':digest})
 dump(out/'manifest.json',manifest);dump(ROOT/'evidence/assets-environment-uv.json',{'source':'00494f00 ->004a8a60, flag0x10','scenes':changed});print(f'Updated{sum(c["parts"]for c in changed)} display parts in{len(changed)} scenes')
if __name__=='__main__':main()
