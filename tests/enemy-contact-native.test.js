import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {compareEnemyContactTiming} from '../tools/compare_enemy_contact_timing.mjs';

const native=JSON.parse(fs.readFileSync(new URL('../evidence/native/enemy-contact-timing-emulated.json',import.meta.url)));
const find=name=>native.cases.find(c=>c.name===name);
const contacts=row=>row.events.filter(e=>e.type==='damage');

test('actual ordinary contact prefix matches47 original updates in both coordinate conventions',()=>{
 const report=compareEnemyContactTiming(native);
 assert.equal(report.cases,43);assert.equal(report.nativeUpdates,47);assert.equal(report.comparisons,94);
 assert.equal(report.mismatches,0,JSON.stringify(report.rows.filter(r=>!r.exact).map(({name,coordinateZ,step,differences})=>({name,coordinateZ,step,differences})),null,2));
});

test('original glove-defeat state6 contacts before shrink, even when its damage call declines',()=>{
 for(const name of['ESKIMOS0','ESKIMOS2','ESKIMOS3'])for(const declined of[false,true]){
  const c=find(`${name}-state6-${declined?'declined':'accepted'}`),r=c.native[0];
  assert.deepEqual(r.events.map(e=>e.type),['particle','damage','contact-sound-check','model-visible']);
  const [particle,damage,sound,hide]=r.events;
  assert.equal(particle.classId,8);assert.equal(particle.at.health,100);assert.equal(particle.at.cooldown,0);assert.equal(particle.at.scale,1);
  assert.equal(damage.before.cooldown,100);assert.equal(damage.before.contactCooldown,50);assert.equal(damage.before.contactTicks,260);
  assert.equal(damage.result,declined?0:1);assert.equal(r.health,declined?100:80);assert.equal(r.lastDamageTick,declined?999:1000);
  assert.equal(sound.at.scale,1);assert.equal(hide.at.scale,Math.fround(.95));assert.equal(hide.value,0);
  assert.equal(r.state,6);assert.equal(r.flags,3);assert.equal(r.cooldown,98);assert.equal(r.contactCooldown,48);
  assert.equal(r.boundsQueries[0].frame,c.frame+1);assert.equal(r.boundsQueries[0].scale,1);
 }
 for(const name of['ESKIMOS0','ESKIMOS2','ESKIMOS3']){
  const small=find(`${name}-state6-small-scale`).native[0];
  assert.equal(small.boundsQueries[0].scale,.125);assert.equal(contacts(small).length,1);
  assert.deepEqual(small.boundsQueries[0].bounds,find(`${name}-state6-accepted`).native[0].boundsQueries[0].bounds);
  for(const state of[5,255])assert.equal(contacts(find(`${name}-state${state}-accepted`).native[0]).length,0);
 }
});

test('original contact cooldown is tested before two-unit decay and frame advance follows local substep',()=>{
 for(const state of[1,6])for(const cooldown of[1,2]){
  const c=find(`ESKIMOS0-state${state}-cooldown${cooldown}-then-contact`);
  assert.equal(contacts(c.native[0]).length,0);assert.equal(c.native[0].contactCooldown,0);
  assert.equal(contacts(c.native[1]).length,1);assert.equal(c.native[1].contactCooldown,48);assert.equal(c.native[1].lastDamageTick,1001);
 }
 for(const sub of[1,2,3]){
  const c=find(`ESKIMOS0-state6-subtick${sub}`);assert.equal(c.native[0].frame,0);assert.equal(c.native[0].boundsQueries[0].frame,0);
 }
 for(const state of[1,6])for(const gate of['shared-cooldown','zero-power','outside']){
  assert.equal(contacts(find(`ESKIMOS0-state${state}-${gate}`).native[0]).length,0);
 }
});
