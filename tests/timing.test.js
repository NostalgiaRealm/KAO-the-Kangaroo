import test from 'node:test';
import assert from 'node:assert/strict';
import { validateTiming } from '../tools/validate_timing.mjs';
test('native125Hz systems are bit-identical across30/60/120/144/240FPS and irregular bounded stalls', () => {
  const report=validateTiming();
  assert.equal(report.results.length,7);
  assert.ok(report.results[0].delayedReleaseTicks>0);
  const events=report.results[0].events;
  assert.ok(events.some(e=>e.type==='checkpoint-placed'));
  //Held Enter280..283 admits on local wrap280; outer state4 commits at284.
  assert.equal(events.find(e=>e.type==='checkpoint-placed').tick,284);
  assert.ok(events.some(e=>e.type==='respawn'&&e.checkpoint));
  assert.ok(events.some(e=>e.type==='damage'&&e.accepted===false));
  assert.ok(events.some(e=>e.type==='script'));
  assert.deepEqual(report.results[0].angelStates,['alive','body','active']);
  assert.equal(report.results[0].angelSounds.length,2);
  assert.ok(report.results.every(r=>r.audioSHA256===report.results[0].audioSHA256));
  //The dying tick still completes AI before reset; only elapsed4..186 after
  //restore skips183 updates. Freeze decrements only at actual AI dispatches.
  assert.equal(report.results[0].skippedEnemyDispatches,183);
  assert.equal(report.results[0].enemyDispatches,1817);
  assert.equal(report.results[0].frozenEnemyDispatches,1315);
  const systems=report.results[0].systems;
  assert.equal(systems.samples,2000);
  assert.deepEqual(systems.patrolStates,[1,2,4]);
  assert.ok(systems.events.some(e=>e.type==='enemy-hit'&&e.actor==='melee'));
  assert.ok(systems.events.some(e=>e.type==='glove-end'&&e.reason==='hit'));
  assert.ok(systems.events.some(e=>e.type==='enemy-respawn'&&e.actor==='melee'));
  assert.ok(systems.events.some(e=>e.type==='anvil-trigger'));
  assert.ok(systems.events.some(e=>e.type==='anvil-impact'));
  assert.equal(systems.bossHits,3);assert.equal(systems.bossExited,true);
  assert.ok(systems.events.some(e=>e.type==='boss-celebrate'));
  assert.ok(systems.events.some(e=>e.type==='boss-exit'));
  assert.ok(systems.shadowProbes>10&&systems.shadowProbes<500);
  assert.deepEqual(systems.pending,[]);
  const hazards=report.results[0].hazards;
  assert.equal(hazards.samples,2000);
  assert.equal(hazards.events.filter(e=>e.type==='electricity-contact').length,2);
  assert.equal(hazards.events.filter(e=>e.type==='electricity-drain').length,60);
  assert.ok(hazards.events.some(e=>e.type==='electricity-drain'&&e.health===0));
  assert.equal(hazards.events.filter(e=>e.type==='cork-fired').length,3);
  assert.equal(hazards.events.filter(e=>e.type==='cork-player-impact').length,1);
  assert.equal(hazards.events.filter(e=>e.type==='cork-wall-impact').length,1);
  assert.equal(hazards.finalHealth,80);assert.equal(hazards.remainingProjectiles,0);
  assert.equal(hazards.remainingBeams,1);assert.deepEqual(hazards.pending,[]);
  const movement=report.results[0].movement;
  assert.equal(movement.samples,2000);assert.ok(movement.poweredTicks>0);assert.ok(movement.expiredRunTicks>0);assert.equal(movement.postExpiryPoweredTicks,0);
  assert.ok(movement.speedAnimations.includes('speedup'));assert.ok(movement.speedAnimations.includes('run'));assert.ok(movement.iceAnimations.includes('ice'));assert.ok(movement.maximumInertia>1);
  //The native timer decrements before collection. First pickup retains all218
  //frames; the next local wrap presents217 to the pickup consumer.
  assert.deepEqual(movement.timerOrdering,[{elapsed:4,tick:4,before:0,after:218},{elapsed:8,tick:8,before:217,after:217}]);
  assert.equal(movement.events.filter(e=>e.type==='pickup'&&e.sourceType===9).length,1);
  assert.deepEqual(movement.floorEdges.map(e=>e.after.active),[false,true,true,true,false,false]);
  assert.deepEqual(movement.floorEdges[1].after.vector,[0,0,0]);assert.ok(movement.floorEdges[2].after.vector.some(v=>v!==0));assert.deepEqual(movement.floorEdges[4].after.vector,[0,0,0]);
  for(const r of report.results){assert.equal(r.movement.interruptions.length,2);for(const pause of r.movement.interruptions){assert.equal(pause.beforeSHA256,pause.afterSHA256);assert.ok(pause.counter>0);assert.ok(pause.vector.some(v=>v!==0));assert.equal(pause.interrupted,pause.reason==='oversized-gap');}}
});
