#!/usr/bin/env python3
"""Compare retained Level28 conveyor metadata; never run a game or alter audio."""
import argparse,collections,hashlib,json
from pathlib import Path

p=argparse.ArgumentParser();p.add_argument('metadata',type=Path);p.add_argument('output',type=Path);args=p.parse_args()
assert not args.output.exists()
meta=json.loads(args.metadata.read_text())
reports={side:json.loads(Path(meta[side]['path']).read_text())for side in['native','browser']}
assert meta['captureStatus']['nativeCompleted'] and meta['captureStatus']['browserSucceeded']
sample='objects/tasmocia'
def normalized(name):return name.lower().replace('\\','/').removeprefix('waves.win/').removesuffix('.wav')
rows=[]
for native_name,browser_name in [('stationary-baseline','baseline-music1-effects1'),('stationary-effects-only','effects-only-stationary')]:
 result={'nativePhase':native_name,'browserPhase':browser_name};centers={}
 for side,name in [('native',native_name),('browser',browser_name)]:
  report=reports[side];phase=next(x for x in report['audioPhases'if side=='native'else'phases']if x['name']==name)
  wall='wall'if side=='native'else'wallMs';hist=collections.Counter();positions=set();observations=0
  for row in report['samples']:
   if not phase['start'][wall]<=row[wall]<=phase['end'][wall]:continue
   observations+=1
   if side=='native':
    ids={s['id']for s in row['mixer']['samples']if normalized(s['name'])==sample}
    hist[sum(v['sampleId']in ids for v in row['mixer']['physical'])]+=1
    positions.update(tuple(v if i!=2 else-v for i,v in enumerate(e['position']))for e in row['mixer']['emitters']if e['sampleId']in ids and e['physicalSlot']>=0)
   else:
    hist[sum(normalized(v['sample'])==sample for v in row['voices'])]+=1
    positions.update(tuple(e['position'])for e in row['logicalEmitters']if normalized(e['sample'])==sample and e['physicalSlot']>=0)
  assert set(hist)=={4,6},f'{side}/{name}: unexpected conveyor overlap count'
  centers[side]=positions
  phase_meta=next(x for x in meta['phases']if x['nativePhase']==native_name)
  stats=next(x for x in phase_meta[side]['samples']if x['name']==sample)
  result[side]={'observations':observations,'physicalCopyHistogram':dict(sorted(hist.items())),'distinctCenters':sorted(positions),'rawVolume':stats['rawVolume'],'pan':stats['pan']}
 assert centers['browser']==centers['native'],f'{native_name}: unmatched conveyor sound center'
 result['centerSetsExactlyEqual']=True
 result['rawVolumeSummaryDeltas']={stat:result['browser']['rawVolume'][stat]-result['native']['rawVolume'][stat]for stat in['min','median','max']}
 result['panSummaryDeltas']={stat:result['browser']['pan'][stat]-result['native']['pan'][stat]for stat in['min','median','max']}
 assert max(map(abs,result['rawVolumeSummaryDeltas'].values()))<=6e-8
 assert max(map(abs,result['panSummaryDeltas'].values()))<=4e-9
 rows.append(result)
paths=[args.metadata,*[Path(meta[s]['path'])for s in['native','browser']],Path('evidence/audio-parity-animation-overlap-fix-20261026.json'),Path(__file__)]
result={'scope':'Stationary Level28 conveyor overlap/center/mix metadata, not complete waveform equality or identical timing. Historical captures have different cadence and elapsed tick windows; histogram proportions are descriptive only. No fresh Wine recording was required.','sample':sample,'bundle':meta['browser']['bundle'],'bundleSha256':meta['browser']['bundleSha256'],'nativeBinarySha256':reports['native'].get('binarySha256'),'checksPassed':True,'phases':rows,'files':[{'path':str(path),'sha256':hashlib.sha256(path.read_bytes()).hexdigest()}for path in paths]}
args.output.write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps({'output':str(args.output),'bundle':result['bundle'],'checksPassed':True,'distinctCentersPerPhase':[len(r['native']['distinctCenters'])for r in rows]}))
