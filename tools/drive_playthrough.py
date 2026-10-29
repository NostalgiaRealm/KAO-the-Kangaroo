#!/usr/bin/env python3
"""Send bounded trusted-input commands to the owned interactive playthrough."""
import argparse,json,time,math
from pathlib import Path
ap=argparse.ArgumentParser(description=__doc__)
ap.add_argument('label');ap.add_argument('route',type=Path);ap.add_argument('sections',nargs='+')
a=ap.parse_args();assert all(c.isalnum()or c in '-_'for c in a.label)
root=Path(__file__).resolve().parents[1];d=root/'.local/reference'/a.label;out=root/'evidence/browser'/(a.label+'.json')
route=json.loads(a.route.read_text())
for section in a.sections:
 for command in route['sections'][section]:
  old=json.loads((d/'command.json').read_text())if(d/'command.json').exists()else{'seq':0}
  c=dict(command,seq=old['seq']+1);(d/'command.json').write_text(json.dumps(c));deadline=time.monotonic()+max(35,min(240,c.get('maxWallMs',0)/1000+10))
  while time.monotonic()<deadline:
   try:
    report=json.loads(out.read_text());last=report['commands'][-1]
    if last['seq']==c['seq']and'result'in last:break
   except(FileNotFoundError,json.JSONDecodeError,IndexError):pass
   time.sleep(.05)
  else:raise SystemExit('Bounded command did not finish: '+str(c))
  if last.get('error'):raise SystemExit('UI command failed; runtime retained: '+last['error'])
  result=last['result'];s=result.get('state');print(json.dumps({'section':section,'command':c,'result':result}),flush=True)
  if c.get('allowWorldMap')and result['mode']=='worldmap':
   print('Authored world-map transition observed; inspect campaign state for completion.',flush=True);raise SystemExit(0)
  if (last.get('clockRewound') and c['kind']!='wait') or last.get('interrupted'):
   if result['mode']=='playing':
    (d/'command.json').write_text(json.dumps({'kind':'ui','name':'Pause','seq':c['seq']+1}))
   raise SystemExit('Route interrupted by state transition or clock rewind; pause requested through UI. Inspect the retained trace before continuing.')
  if c.get('requireTarget')and s and c['kind']in('walk','fly')and math.hypot(s['x']-c['target'][0],s['z']-c['target'][1])>c.get('radius',35)+20:
   if result['mode']=='playing'and not c.get('pauseAfter'):
    (d/'command.json').write_text(json.dumps({'kind':'ui','name':'Pause','seq':c['seq']+1}))
   raise SystemExit('Required route target was not reached; pause requested through UI. Inspect retained trace before continuing.')
  if c['kind']not in('ui','screenshot','stop')and(not s or s['health']<=0 or s.get('fallTicks',0)>c.get('maxFallTicks',0)):
   # A human would pause to inspect a failed jump; use the same visible button
   # so analysis time cannot silently spend more lives at an unsafe checkpoint.
   if result['mode']=='playing'and s and not c.get('pauseAfter'):
    (d/'command.json').write_text(json.dumps({'kind':'ui','name':'Pause','seq':c['seq']+1}))
   raise SystemExit('Route interrupted by death or fall; pause requested through UI. Inspect retained trace before continuing.')
