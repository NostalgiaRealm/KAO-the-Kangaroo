#!/usr/bin/env python3
"""Validate the bounded proxy-pose receipt against unchanged original model data."""
import argparse,hashlib,json,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from kao_formats import read_model,decode_text
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def main():
 ap=argparse.ArgumentParser();ap.add_argument('input',type=Path);ap.add_argument('output',type=Path);a=ap.parse_args();r=json.loads(a.input.read_text())
 for p,h in r['inputs'].items():assert sha(p)==h,p
 rows=[];files={a.input,Path(__file__),Path('tools/kao_formats.py')}
 for model in sorted({c['modelPath']for c in r['cases']}):
  data=json.loads(Path(model).read_text());raw=Path('extracted')/data['source'];parsed=read_model(raw.read_bytes(),str(raw))
  fields=['name','vertexCount','groupCount','groups']
  assert[{k:o[k]for k in fields}for o in data['objects']]==[{k:o[k]for k in fields}for o in parsed['objects']]
  assert data['motions']==parsed['motions'];files.update([Path(model),raw]);rows.append({'model':model,'raw':str(raw),'groupsAndMotionsMatch':True})
 scripts=[]
 for scene in sorted({c['scene']for c in r['cases']}):
  p=Path(f'public/assets/scenes/{scene}.json');data=json.loads(p.read_text());raw=Path(f'extracted/world/{scene}/prog_ini.def')
  original=decode_text(raw.read_bytes()).decode('cp1252');assert original.strip()==data['scripts']['prog_ini'].strip(),scene
  files.update([p,raw]);scripts.append({'scene':scene,'raw':str(raw),'originalInitializationScriptMatches':True})
 result={'schema':1,'scope':'Read-only equality of the model groups/motion keys and initialization scripts used by the original proxy-pose fixture against extracted original bytes. No model or script source changed.','models':rows,'scripts':scripts,'files':{str(p):sha(p)for p in sorted(files)}}
 with a.output.open('x')as stream:json.dump(result,stream,indent=2);stream.write('\n')
 print(json.dumps({'output':str(a.output),'models':len(rows),'scripts':len(scripts)}))
if __name__=='__main__':main()
