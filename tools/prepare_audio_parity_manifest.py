#!/usr/bin/env python3
"""Adapt retained native/browser reports to explicit offline analysis windows."""
import argparse,json,os
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
def relative(path,base):return os.path.relpath(path.resolve(),base.resolve())
def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('--native',type=Path);p.add_argument('--browser',type=Path);p.add_argument('--output',required=True,type=Path);p.add_argument('--ambient');p.add_argument('--jump-cue');p.add_argument('--punch-cue');a=p.parse_args()
 if not a.native and not a.browser:p.error('At least one retained report is required')
 observations=[];matches={};base=a.output.parent;seen_scene=None
 for side,path in [('native',a.native),('browser',a.browser)]:
  if not path:continue
  report=json.loads(path.read_text());native=side=='native';scene=report.get('scene') if native else report['target'];scene=scene.lower();config=json.loads((ROOT/'public/assets/scenes'/f'{scene}.json').read_text())['config'];track=config['sound_track']
  if seen_scene is not None and scene!=seen_scene:raise ValueError('Native/browser scene mismatch')
  seen_scene=scene
  origin=report['audio']['startWall'] if native else report['audio']['startWallMs']/1000
  phases=report['audioPhases'] if native else report['phases'];stamp=lambda row:row['wall'] if native else row['wallMs']/1000
  capture=path.parent/('submenu-audio.wav' if native else 'audio.wav')
  for phase in phases:
   name=phase['name'];start=stamp(phase['start'])-origin;end=stamp(phase['end'])-origin;kind=None;source=None;key=None;loop=False
   if name in ['stationary-baseline','baseline-music1-effects1','menu-baseline-1-1']:key='baseline';source=f'stracks/{track}.adp';kind='mixed-music';loop=True;start+=.8;end-=.5
   elif name.startswith('music-only-') or name=='stationary-music-only':key='music-only-stationary' if name in ['stationary-music-only','music-only-stationary'] else name;source=f'stracks/{track}.adp';kind='isolated-music';loop=True;start+=.8;end-=.5
   elif name in ['sfx-preview-full','sound-preview-1','sfx-preview-half','sound-preview-half']:key='preview-half' if name.endswith('half') else 'preview-1';source='engine/sfx_test';kind='isolated-effect';loop=True;start+=.8;end-=.5
   elif name.startswith(('sfx-navigation-','navigation-')):
    key=name.removeprefix('sfx-').replace('full','1');source='engine/mnu_move';kind='isolated-effect'
    actions=report['keys'] if native else [x for x in report['actions'] if 'key'in x]
    candidates=[x for x in actions if (x['after']['wall'] if native else x['wallMs']/1000)<=stamp(phase['start'])]
    action=max(candidates,key=lambda x:x['before']['wall'] if native else x['wallMs']);t=(action['before']['wall'] if native else action['wallMs']/1000)-origin;start=max(0,t-.4);end=t+1.15
   elif name in ['stationary-effects-only','effects-only-stationary'] and a.ambient:key='ambient';source=a.ambient;kind='mixed-effect';loop=True;start+=1;end-=.5
   elif name in ['after-jump','effects-only-after-jump','after-punch','effects-only-after-punch']:
    jump=name.endswith('jump');source=a.jump_cue if jump else a.punch_cue
    if source:
     key='jump' if jump else 'punch';kind='mixed-effect';actions=report['keys'] if native else [x for x in report['actions'] if 'key'in x]
     candidates=[x for x in actions if ('space' in x['key'].lower() if jump else 'control' in x['key'].lower()) and (x['before']['wall'] if native else x['wallMs']/1000)<=stamp(phase['start'])]
     action=max(candidates,key=lambda x:x['before']['wall'] if native else x['wallMs']);t=(action['before']['wall'] if native else action['wallMs']/1000)-origin;start=max(0,t-.4);end=t+2.5
   if not kind:continue
   if 'music' in kind and not native:
    observed=phase['start']['music']['track'].lower()
    if not observed.endswith(f'/stracks/{track}.adp.wav'):raise ValueError(f'Observed music differs from scene config: {observed}')
   source=source.lower().removesuffix('.wav');asset=ROOT/'public/assets/audio/waves.win'/f'{source}.wav'
   if not asset.exists():raise FileNotFoundError(asset)
   identity={'report':relative(path,base),'phase':name,'scene':scene,'basis':f'prepared scene sound_track={track}' if 'music' in kind else 'original menu handler/sample identity' if scene=='menu' else 'caller-selected source; must also be present in retained mixer sample identities'}
   if kind=='mixed-effect':
    if native:seen={s['name'].lower() for row in report['samples'] for s in row.get('mixer',{}).get('samples',[])}
    else:seen={v['url'].split('/waves.win/')[-1].removesuffix('.wav').lower() for row in report['samples'] for v in row.get('voices',[]) if v.get('url')}
    if source not in seen:raise ValueError(f'{side}: selected effect {source} absent from observed identities')
    identity['observedSampleIdentity']=source
   # A named menu SFX phase is not isolated if observed output includes
   # other samples. Preserve such measurements as mixed diagnostics.
   contaminants=set()
   if kind=='isolated-effect':
    for row in report['samples']:
     t=stamp(row)-origin
     if not start<=t<=end:continue
     if native:
      m=row.get('mixer',{});names={s['id']:s['name'].lower() for s in m.get('samples',[])}
      for v in m.get('physical',[]):
       name=names.get(v['sampleId'])
       if name and name!=source and v.get('rawVolume',0)>0 and not v.get('paused'):contaminants.add(name)
     else:
      for v in row.get('voices',[]):
       name=v.get('url','').split('/waves.win/')[-1].removesuffix('.wav').lower()
       if name and name!=source and v.get('output') and (v.get('rawVolume') or 0)>0:contaminants.add(name)
    if contaminants:kind='mixed-effect'
    identity['otherObservedOutputSamplesInWindow']=sorted(contaminants)
   settings={k:phase['start'][k] for k in ['musicVolume','effectsVolume']} if native else phase['start']['settings']
   ident=f'{side}-{scene}-{key}';matches.setdefault(key,{})[side]=ident
   observations.append({'id':ident,'capture':relative(capture,base),'source':relative(asset,base),'kind':kind,'loop':loop,'startSeconds':start,'endSeconds':end,'sourceIdentityEvidence':identity,'settings':settings})
 comparisons=[{'id':key,'native':s['native'],'browser':s['browser']} for key,s in matches.items() if len(s)==2]
 with a.output.open('x') as f:json.dump({'scope':'Retained recording comparison windows. Native/browser fixture scenes are not earned campaign progress. Isolated menu gain can be judged; mixed scene music/effects remain diagnostics.','observations':observations,'comparisons':comparisons},f,indent=2);f.write('\n')
 print(a.output)
if __name__=='__main__':main()
