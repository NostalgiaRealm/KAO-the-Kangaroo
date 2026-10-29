#!/usr/bin/env python3
"""Summarize bounded boss4 memory observations; never turns samples into exact event timestamps."""
from pathlib import Path
import hashlib,json

ROOT=Path(__file__).resolve().parents[2]
def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()
def summarize(name):
    path=ROOT/'evidence/reference'/f'{name}.json';samples=json.loads(path.read_text())['samples']
    transitions=[];last=None;epoch=0;previous_tick=None;beam=[];previous_age=None
    for r in samples:
        if previous_tick is not None and r['tick']<previous_tick:epoch+=1
        previous_tick=r['tick'];actor=r['enemies'][0];state=r['boss4']
        key=(epoch,r['health'],state['draining'],state['buttonLatch'],state['zoneLatch'],actor['state'],actor['electricityRayGroup'],state['charge']==0)
        if key!=last:
            transitions.append({'epoch':epoch,'firstObservedTick':r['tick'],'health':r['health'],**state,
                'actorState':actor['state'],'rayGroup':actor['electricityRayGroup'],
                'vulnerableTicks':actor['vulnerableTicks'],'recoveries':actor['recoveries']})
            last=key
        ray=next((g for g in r['electricity']['actorGroups'] if g['index']==actor['electricityRayGroup'] and g['mode']==1),None)
        if ray and (epoch,ray['index'],ray['age'])!=previous_age:
            previous_age=(epoch,ray['index'],ray['age'])
            beam.append({'epoch':epoch,'firstObservedTick':r['tick'],'health':r['health'],'charge':state['charge'],
                'rayAge':ray['age'],'rayGroup':ray['index'],'accumulator':r['electricity']['accumulator']})
    return {'path':str(path.relative_to(ROOT)),'sha256':sha(path),'observations':len(samples),
        'firstTick':samples[0]['tick'],'lastTick':samples[-1]['tick'],'tickResetCount':epoch,
        'transitions':transitions,'homingBeamAgeObservations':beam}

if __name__=='__main__':
    report={'scope':'Original disc EXE in owned clone with synthetic Normal campaign save selecting boss.04 index23. No native memory writes. Idle capture then natural death/retry; keyboard-steered button capture. Complete fight/victory and campaign reachability were not tested.',
        'timestampSemantics':'First observed tick, not necessarily exact event tick. Wrapper capped30FPS; native render batches span several125Hz logic ticks. Actor array is one pread, shared fields are separate non-atomic reads. Tick resets divide retry epochs.',
        'fixture':'evidence/reference/boss4-fixture.json','containment':'evidence/reference/boss4-window-containment.json',
        'cleanup':'evidence/reference/boss4-runtime-cleanup.json',
        'captures':[summarize('boss4-idle'),summarize('boss4-button')],
        'sourceInterpretation':[
            '0041d470 initializes charge160; retry tick0 observation162 reflects two setup/entry updates, not a zero charge start.',
            '0041cb10 charges1 per actor tick until maximum2700. Normal discharge subtracts maximum*(float)(0.008888889), observed24 per tick.',
            '0041c4e0 starts mode1 class10 ray when charge exceeds maximum, removes ray when charge<=maximum-1800, and resumes charge from160 below161.',
            '00477270 caps elapsed100, accumulates it, updates groups once if accumulator>=4, then accumulator&=3. It does not loop over every accumulated4-tick batch. Native30FPS observations therefore show occasional5-tick ray-age intervals.',
            '0047dcc0 mode1 increments group age and applies1 health damage per group update. Observed ages1..7 correspond health19..13; subsequent contact death prevents measuring a complete drain.',
            'Button script disables four boss_elect power lines. 0041cb10 enters0x22, computes charge drainStep, clears button/zone latches. Observed first987 state0x22 drainStep1.74782598; first1445 charge0 vulnerableTicks239; first1687 charge164/state2 after the239-tick vulnerable window. No successful punch was attempted.'],
        'limits':['Initial screenshot requested at tick251 and completed293; image is suitable for scene composition, not exact pose/pixel equality.','Input steering is an external keyboard test harness; player/camera native code remained unmodified.','Port scheduling all4-tick electrical batches is an intentional frame-independent normalization of the original render-batched manager.']}
    path=ROOT/'evidence/reference/boss4-observations.json';path.write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps({'path':str(path),'observations':[r['observations'] for r in report['captures']]}))
