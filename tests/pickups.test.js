import test from 'node:test';
import assert from 'node:assert/strict';
import { NativePickups, NativeRandom, canPlaceCheckpoint, damagePlayer } from '../src/game/pickups.js';
import { NativePickupPopups } from '../src/game/pickup-popups.js';
const actor = () => ({ position: { x: 0, y: 0, z: 0 }, yawUnits: 0, tick: 1, grounded: true, health: 100, gloves: 1,
  config: { Energy: 100, NoHurtTime: 62, SpeedUp1Timeout: 7, SpeedUp2Timeout: 12 } });
const item = (type, position = [0, 50, 0], difficulty = 7) => ({ type, position, difficulty });

test('native pickup box is inclusive and difficulty-filtered on an explicit hero wrap', () => {
  const p = actor(), pickups = new NativePickups(p, [item(0, [30, 100, -30]), item(0, [31, 50, 0]), item(0, [0, 50, 0], 1)]);
  assert.equal(pickups.update({ tick: 4, quarterStep: false }).length, 0);
  assert.equal(pickups.update({ tick: 5, quarterStep: true }).length, 1); assert.equal(p.coins, 1);
  assert.equal(pickups.items[0].active, false); assert.equal(pickups.items[1].active, true);
  pickups.update({ tick: 9, quarterStep: true, inVehicle: true }); assert.equal(p.coins, 2);
});
test('native coin life rule uses exact multiples, and health items are consumed at full health', () => {
  const p = actor(), pickups = new NativePickups(p, [item(6), item(0), item(1)]);
  p.coins = 45; pickups.collect(pickups.items[0]); assert.equal(p.coins, 55); assert.equal(p.lives, 3);
  p.coins = 49; pickups.collect(pickups.items[1]); assert.equal(p.lives, 4);
  assert.equal(pickups.collect(pickups.items[2]), true); assert.equal(p.health, 100);
});
test('random pickup uses resolved effect and source duration counters', () => {
  const p = actor(), pickups = new NativePickups(p, [item(8), item(7), item(9), item(10)], { random: { range: n => { assert.equal(n, 11); return 8; } } });
  pickups.collect(pickups.items[0], 0); assert.equal(p.health, 80); assert.equal(pickups.items[0].resolvedType, 8);
  pickups.collect(pickups.items[1], 0); assert.equal(pickups.freezeTicks, 1000);
  pickups.collect(pickups.items[2], 0); pickups.collect(pickups.items[3], 0); assert.equal(p.speedupFrames, 218 + 375);
});
test('ordinary collection emits life and random-result displays at the source item without extra inventory, RNG or audio',()=>{
  const p=actor(),popups=new NativePickupPopups(),sounds=[],effects=[];let rolls=0;
  const pickups=new NativePickups(p,[item(6,[10,50,30]),item(8,[40,60,80]),item(8,[90,70,100])],{
    popups,random:{range:n=>{assert.equal(n,11);return ++rolls===1?0:8;}},sounds:{play:(...args)=>sounds.push(args)},spawnEffect:e=>effects.push(e)});
  p.coins=45;pickups.collect(pickups.items[0],4);assert.equal(popups.stateAt(4).life,null);assert.equal(p.lives,3);
  p.coins=49;pickups.collect(pickups.items[1],8);
  assert.equal(p.coins,50);assert.equal(p.lives,4);assert.equal(rolls,1);assert.deepEqual(sounds,[['engine/zycie',8]]);
  assert.deepEqual(popups.stateAt(8).life.position,[40,60,80]);assert.equal(popups.stateAt(8).random.type,0);
  pickups.collect(pickups.items[2],12);assert.equal(p.health,80);assert.equal(popups.stateAt(12).random.type,12);
  assert.equal(rolls,2);assert.equal(effects.length,3);assert.equal(sounds.length,1);
  assert.equal(pickups.collect(pickups.items[2],16),false);assert.equal(rolls,2);
});
test('native damage interval admits equal boundary, short hazard interval and lethal bypass', () => {
  const p = actor();
  assert.equal(damagePlayer(p, 20, { tick: 0 }), true);
  assert.equal(damagePlayer(p, 20, { tick: 247 }), false);
  assert.equal(damagePlayer(p, 20, { tick: 248 }), true);
  assert.equal(damagePlayer(p, 10, { tick: 287, shortInterval: true }), false);
  assert.equal(damagePlayer(p, 10, { tick: 288, shortInterval: true }), true);
  assert.equal(damagePlayer(p, 100, { tick: 289, invincible: true }), true); assert.equal(p.health, 0);
});
test('checkpoint placement uses carried item, grounded slope, zone, scene and cooldown checks', () => {
  const p = actor(), pickups = new NativePickups(p, []);
  const context = { tick: 0, held: new Set(['checkpoint']), sceneId: 'level.01', groundNormalY: .8 };
  assert.equal(canPlaceCheckpoint(p, { ...context, groundNormalY: .799 }), false);
  assert.equal(canPlaceCheckpoint(p, { ...context, sceneId: 'boss.01' }), false);
  assert.equal(canPlaceCheckpoint(p, { ...context, zones: [{ type: 0x80, min: [-1, -1, -1], max: [1, 1, 1] }] }), false);
  let capturedCount;
  assert.equal(pickups.placeCheckpoint(context, () => { capturedCount = p.checkpoints; return { scriptState: 5 }; }), true);
  assert.equal(capturedCount, 1); assert.equal(p.checkpoints, 0); assert.equal(p.nextCheckpointTick, 125);
  p.checkpoints = 2; assert.equal(canPlaceCheckpoint(p, { ...context, tick: 124 }), false);
  assert.equal(canPlaceCheckpoint(p, { ...context, tick: 125 }), true);
});
test('native reentry/respawn preserves coin pickup state while health and powers return', () => {
  const p = actor(), pickups = new NativePickups(p, [item(0), item(1), item(3), item(5), item(7), item(8), item(9)]);
  pickups.applyCollectedState([127]);
  assert.deepEqual(pickups.items.map(i => i.active), [false, true, false, false, true, false, true]);
  pickups.applyCollectedState([127], { levelEntry: true }); assert.equal(pickups.items[2].active, true);
});
test('native RNG keeps unsigned full 32-bit state and floating range conversion', () => {
  const random = new NativeRandom(0); assert.equal(random.next(), 0x269ec3);
  const expected = (Math.imul(0x269ec3, 0x343fd) + 0x269ec3) >>> 0;
  assert.equal(random.range(11), Math.trunc(expected / 4294967296 * 11));
});

test('zone hide/show retains collected state unless native revive argument is set',()=>{
  const p=actor(),pickups=new NativePickups(p,[item(0,[0,0,0]),item(0,[10,10,10]),item(0,[11,10,10])]);
  const zone={min:[0,0,0],max:[10,10,10]};pickups.collect(pickups.items[0]);pickups.setZoneVisibility(zone,false);
  assert.deepEqual(pickups.items.map(i=>i.hidden),[true,true,false]);assert.equal(p.coins,1);
  pickups.setZoneVisibility(zone,true);assert.equal(pickups.items[0].active,false);assert.equal(pickups.items[0].hidden,true);assert.equal(pickups.items[1].hidden,false);
  pickups.setZoneVisibility(zone,true,{revive:true});assert.equal(pickups.items[0].active,true);assert.equal(pickups.items[0].collected,false);assert.equal(p.coins,1);
});
