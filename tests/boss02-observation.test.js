import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {boss02MeleeNow, boss02Phase, observeBoss02} from '../tools/observe_boss02.mjs';
const read = path => JSON.parse(fs.readFileSync(new URL(path, import.meta.url)));
const fixture = read('../evidence/native/boss2-emulated.json');
const model = read('../public/assets/models/charact/boss2/output.bin.json');
const point = a => ({x:a[0], y:a[1], z:a[2]});
function context(c = {}) {
  const slot = c.slot ?? 6;
  const actor = {specialType:1, state:c.state ?? 4, animationSlot:slot,
    motion:fixture.slots[slot], frame:c.frame ?? 0, model, cooldown:c.cooldown ?? 0,
    position:point(c.position ?? [0,0,0]), yawDegrees:c.yawDegrees ?? 0};
  return {tick:0, scene:'boss.02', mode:'playing', enemies:{actors:[actor]},
    player:{position:point(c.playerPosition ?? [1000,0,1000]), yawUnits:c.playerYaw ?? 0,
      coordinateZ:1, health:100, enemyContactUntil:c.contactTicks ?? 0},
    bosses:{hits:c.hits ?? 0, requiredHits:c.requiredHits ?? 3, winLock:!!c.winLock}};
}
test('detached eligibility matches every retained native Boss2 melee result', () => {
  const cases = fixture.cases.filter(c => c.kind === 'melee');
  assert.ok(cases.length > 50);
  for (const c of cases) {
    const x = context(c), before = JSON.stringify(x);
    const eligibility = boss02MeleeNow(x.enemies.actors[0], x.player, x.bosses);
    assert.equal(eligibility.eligible, c.native.hits > (c.hits ?? 0), JSON.stringify(c));
    assert.equal(JSON.stringify(x), before, 'observing must not mutate engine data');
  }
});
test('phase boundaries distinguish missed, successful, locked and dying states', () => {
  const pending=fixture.chase.find(c=>c.native.state===4&&c.native.slot===1&&c.native.pendingMotion?.slot===6).native;
  assert.equal(boss02Phase({...pending,animationSlot:pending.slot},pending),'attack1-pending');
  for (const [state, slot, frame, lock, phase] of [
    [4,6,20,false,'attack1'], [32,2,61,false,'missed-attack-vulnerable'],
    [32,2,62,false,'missed-attack-recovery'], [32,2,20,true,'missed-attack-recovery'],
    [32,3,5,false,'successful-attack-recovery'], [32,4,5,true,'hit-recovery'],
    [72,7,49,true,'dying'],
  ]) assert.equal(boss02Phase({state,animationSlot:slot,frame},{winLock:lock}), phase);
});
test('observation detaches mutable geometry and never promotes fight victory to saved completion', () => {
  const x = context({state:72,slot:7,frame:49,hits:3});
  const result = observeBoss02(x);
  assert.equal(result.fightWon,true);
  assert.equal(result.campaignCompletionVerified,false);
  result.boss.position.x = 999;
  result.boss.bounds[0] = 999;
  assert.notEqual(x.enemies.actors[0].position.x,999);
  assert.notEqual(model.motions[5].frameBoundsRaw[49][0],999);
  assert.throws(() => observeBoss02({...x,scene:'level.12'}), /owned boss.02/);
});
