"""Read retained records only; no game launches, inputs, media decode or tests."""
import hashlib,json
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
files={
 'nativeBoss':'evidence/reference/boss01-full32-20261024-a-analysis/analysis.json',
 'browserBoss':'evidence/browser/boss01-browser-full-CRP2wjzP-20261024-a/native-comparison/comparison.json',
 'nativeIntroAudio':'evidence/reference/intro-complete32-20261025-b/audio-analysis.json',
 'nativeMenus':'evidence/reference/frontend-submenus32-20261025-d/report.json',
 'nativeJumps':'evidence/reference/jump32-observations.json',
 'introComparison':'docs/intro-audiovisual-comparison.md',
 'sourceMain':'src/main.js',
 'platformObserver':'evidence/native/level12-platform-observer-preparation.json',
}
read={};hashes={}
for key,path in files.items():
 raw=(ROOT/path).read_bytes();hashes[path]=hashlib.sha256(raw).hexdigest()
 if path.endswith('.json'):read[key]=json.loads(raw)
rows=read['nativeMenus']['samples'];pause=[r for r in rows if r['scene']=='level.01' and r['menuVisible'] and r['menuPage']==0x4d8078 and r.get('mapMode')==0]
report={'scope':'Retained-evidence coverage audit after campaign stop. No new runtime or device coverage; historical bundle identities retained.','inputs':hashes,
 'nativeBoss':{key:read['nativeBoss'][key] for key in ('success','fight','exit','save')},
 'browserBoss':{key:read['browserBoss'][key] for key in ('success','bundle','resultSave','nativeHitObservedTicks','browserHitObservedTicks','limits')},
 'nativeIntroAudio':{key:read['nativeIntroAudio'][key] for key in ('wholeTrackCorrelation','wholeTrackOffsetSeconds','sampleRates')},
 'nativeGameplayPause':{'rows':len(pause),'worldTicks':sorted(set(r['worldTick'] for r in pause)), 'startWall':pause[0]['wall'],'endWall':pause[-1]['wall'],'observedSpanSeconds':pause[-1]['wall']-pause[0]['wall'],'scope':'Fixed sampled world tick during a short native menu pause; audio overlap/capture latency not measured. Does not establish pause/resume audio continuity.'},
 'preparedNotExecuted':['Level12 platform observer and --platform-route; no earned Level12 boundary requirement for current scope'],
 'remainingRepresentativeQuestions':['Native/browser pause-resume music phase and naturally active cue behavior','Time-aligned ordinary edge/ceiling and moving-support gameplay samples','Matched audible positional mix/cue latency beyond continuous intro music','Physical high-refresh and actual target OS/device coverage'],
 'noRoutineRerun':['Complete Boss1 fight','Full eight-shot intro recording','Settled original options/controls/save/load screens','Broad all-scene or campaign sweeps']}
out=ROOT/'evidence/native/representative-native-coverage-audit.json'
with out.open('x') as f:json.dump(report,f,indent=2);f.write('\n')
print(json.dumps({'output':str(out),'pause':report['nativeGameplayPause'],'bossSaveEqual':report['browserBoss']['resultSave']['equalsNativeFullFight']},indent=2))
