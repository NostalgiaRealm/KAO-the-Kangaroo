/** Bounded original-instruction/runtime comparisons, not full level parity. */
import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {compareIce,runtimeIceStep} from '../tools/compare_player_ice.mjs';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/player-ice-emulated.json',import.meta.url)));
test('runtime ice callers match complete original4644c0/414910 cases and512 accumulated samples exactly',()=>{
 const comparison=compareIce(evidence);assert.equal(comparison.compared,624);assert.equal(comparison.maxError,0);assert.deepEqual(comparison.errors,[]);
});
test('original ice normalizes then applies0.1 per tick, independently of ground contact',()=>{
 assert.deepEqual(evidence.constants,{'0x4c7084':0,'0x4c707c':1,'0x4c756c':Math.fround(.1),'0x4c7140':.25});
 const c={active:true,inertia:[3,4,0],position:[0,0,0],rootScale:0};
 const first=runtimeIceStep(c,[0,0,0]),second=runtimeIceStep({...c,...first},[0,0,0]);
 assert.deepEqual(first.inertia,[0.06000000238418579,0.08000000566244125,0]);assert.deepEqual(second.inertia,first.inertia);
 assert.ok(evidence.cases.some(c=>c.active&&!c.grounded&&c.native.inertia.some(v=>v!==0)));
});
test('original floor/noGravity and realreset/archive branches have distinct vector/latch rules',()=>{
 for(const c of evidence.boundaries){
  const clear=c.mode==='floor'?c.noGravity||!c.found||!c.previousMaterial1:c.enabled&&c.modelLoaded;
  assert.deepEqual(c.native.inertia,clear?[0,0,0]:[3,4,-5],c.name);
  const active=c.mode==='floor'?(c.noGravity?true:c.found&&c.previousMaterial1):!clear;
  assert.equal(c.native.active,!!active,c.name);
 }
});
test('angel root branch does not replenish or independently clear the body inertia vector',()=>{
 const inactive=evidence.cases.filter(c=>c.angelActive&&!c.active),active=evidence.cases.filter(c=>c.angelActive&&c.active);
 for(const c of inactive)assert.deepEqual(c.native.inertia,[3,4,0]);
 for(const c of active)assert.deepEqual(c.native.inertia,[0.06000000238418579,0.08000000566244125,0]);
});
test('whole root/floor sequence retains prior material1 latch and clears vector after the next ordinary floor',()=>{
 const rows=evidence.surfaceSequence.samples;
 assert.deepEqual(rows.map(r=>r.before.active),[false,false,false,true,true,true,true,false]);
 assert.deepEqual(rows.map(r=>r.afterFloor.active),[false,false,true,true,true,true,false,false]);
 assert.deepEqual(rows[2].afterRoot.inertia,[0,0,0]);assert.ok(rows[3].afterRoot.inertia.some(v=>v!==0));
 assert.ok(rows[6].afterRoot.inertia.some(v=>v!==0));assert.deepEqual(rows[6].afterFloor.inertia,[0,0,0]);
});
