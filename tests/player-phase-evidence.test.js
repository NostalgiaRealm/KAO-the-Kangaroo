import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/player-phase-emulated.json',import.meta.url)));

test('original reset, archive and initial-load tails restart the hero phase independently of world time',()=>{
  const normal=fixture.cases.filter(c=>['direct','archive','world','initial-tail'].includes(c.reset));
  assert.equal(normal.length,16);
  for(const c of normal){
    const {reset,steps}=c.native;
    assert.equal(reset.phase,0,c.name);assert.equal(reset.sourceFrame,0,c.name);assert.equal(reset.targetFrame,1,c.name);
    assert.equal(reset.cachedFlags,0x42,c.name);assert.equal(reset.renderPhase,9,c.name);
    assert.equal(reset.trace.filter(t=>t.call==='reset').length,c.reset==='initial-tail'?2:1,c.name);
    assert.deepEqual(steps.map(s=>s.sampleInputAndGraph),[false,false,false,false,true,false,false,false,true,false,false,false],c.name);
    assert.deepEqual(steps.map(s=>s.renderPhase),[0,1,2,3,0,1,2,3,0,1,2,3],c.name);
    assert.deepEqual(steps.map(s=>s.counterAfter),[1,2,3,4,1,2,3,4,1,2,3,4],c.name);
  }
});

test('ordinary source phase wrap is unsigned and snapshot precedes counter increment',()=>{
  for(const c of fixture.cases.filter(c=>c.reset==='none')){
    let phase=c.phase;
    for(const s of c.native.steps){
      assert.equal(s.counterBefore,phase,c.name);
      const sample=(phase>>>0)>=4;
      assert.equal(s.sampleInputAndGraph,sample,c.name);if(sample)phase=0;
      assert.equal(s.movementPhase,phase,c.name);assert.equal(s.renderPhase,phase,c.name);
      assert.equal(s.counterAfter,++phase,c.name);
    }
  }
});

test('real reset branch guards preserve phase when player or model is disabled',()=>{
  const get=name=>fixture.cases.find(c=>c.name===name).native.reset;
  assert.equal(get('player-disabled').phase,3);assert.equal(get('player-disabled').fallTicks,0);
  assert.equal(get('model-unloaded').phase,3);assert.equal(get('model-unloaded').fallTicks,77);
  assert.equal(get('release-disabled').phase,0);assert.equal(get('release-disabled').source,2);
});
