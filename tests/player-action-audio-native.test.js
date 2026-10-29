import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {comparePlayerActionAudio,replayActionAudioCase} from '../tools/compare_player_action_audio.mjs';

const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/player-action-audio-emulated.json',import.meta.url)));

test('64 original action-audio cases match all66 updates, ordered sound calls and emitter metadata in both Z conventions',()=>{
  const report=comparePlayerActionAudio(evidence);
  assert.equal(report.nativeCases,64);assert.equal(report.nativeUpdates,66);assert.equal(report.comparedUpdates,132);
  assert.deepEqual(report.errors,[]);
  assert.ok(report.rows.every(r=>r.exact));
});

test('all12 original reset/archive endpoints remain accounted for, with unloaded construction explicitly source-only',()=>{
  const report=comparePlayerActionAudio(evidence);
  assert.equal(report.nativeBoundaryCases,12);assert.equal(report.comparedBoundaries,16);assert.equal(report.nativeOnlyBoundaries,8);
  for(const row of report.boundaries){
    if(row.nativeOnly){
      const clearing=row.name.startsWith('clear-then-reset');
      assert.equal(row.native.state.pushLive,clearing?0:1,row.name);
      assert.equal(row.native.state.pushHandle,1,row.name);
      assert.equal(row.native.trace.filter(e=>e.call==='sound-stop').length,0,row.name);
    }else{
      assert.ok(row.exact,row.name);assert.ok(row.actual.handleRetained,row.name);assert.ok(row.actual.archiveOmitsAudio,row.name);
      assert.equal(row.actual.activeLogicalCount,row.expected.state.emitters.length,row.name);
    }
  }
});

test('source call boundaries retain precommit center, next-update acquisition/release, and float32 impact coefficient',()=>{
  const caseByName=name=>evidence.cases.find(c=>c.name===name);
  const run=name=>replayActionAudioCase(caseByName(name));
  const acquisition=run('push-body-acquisition-next-tick');
  assert.deepEqual(acquisition[0].calls,[]);
  assert.deepEqual(acquisition[1].calls[0].position,[700,810,900]);
  const release=run('push-input-release-next-tick');
  assert.deepEqual(release.map(s=>s.calls.map(c=>c.call)),[['sound-create'],['sound-stop']]);
  assert.equal(release[0].state.pushLive,1);assert.equal(release[1].state.pushLive,0);
  assert.deepEqual(run('push-1-blocked0-blend0-live0')[0].calls[0].position,[100,210,300]);
  assert.deepEqual(run('push-1-blocked0-blend3-live1')[0].calls,[]);
  assert.deepEqual(run('push-1-blocked0-blend3-live1')[0].state.emitters[0].position,[-100,-200,-300]);
  const volume=run('impact-natural-8-to-fly')[0].calls.find(c=>c.call==='sound-volume');
  assert.equal(volume.volume,.9000000357627869);assert.equal(volume.volumeBits,'3f666667');
  assert.equal(run('impact-zero-after-controls')[0].state.emitters.length,1,'zero volume still allocates');
  for(const suffix of ['entry-bit-cleared-in-controls','source-only-bit','vehicle-control-clears','between-wrap'])assert.deepEqual(run(`impact-${suffix}`)[0].calls,[],suffix);
});

test('replay consumes independent fixture inputs, not native recorded impact decisions or output states',()=>{
  const original=evidence.cases.find(c=>c.name==='impact-target-only-bit');
  const inputOnly=structuredClone(original);delete inputOnly.native;
  const poisoned={...inputOnly,native:{steps:[{trace:[{call:'impact-predicate',oldTargetAttribute4:0,newTargetAttribute4:4}],state:{noGndFrames:999}}]}};
  assert.deepEqual(replayActionAudioCase(inputOnly),replayActionAudioCase(poisoned));
  assert.deepEqual(replayActionAudioCase(inputOnly)[0].calls.map(e=>e.call),['sound-create','sound-volume']);
});
