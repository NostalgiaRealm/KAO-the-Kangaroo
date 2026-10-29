import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { NativeCampaign } from '../src/game/campaign.js';
import { BrowserStore } from '../src/platform/storage.js';
import { NativeLifecycle } from '../src/game/lifecycle.js';

const metadata = JSON.parse(readFileSync(new URL('../public/assets/progression.json', import.meta.url)));
const campaign=()=>{const values=new Map();return new NativeCampaign(new BrowserStore({getItem:k=>values.get(k)??null,setItem:(k,v)=>values.set(k,v)}),metadata);};
const player={coins:0,gloves:1,lives:3,checkpoints:1,health:100};
//4b0880 only ORs bits: an item consumed at an earlier save stays consumed
//after a later revive (0043e6f0 vShowBonuses writes only item+0x29).
test('a revived item that was consumed at an earlier death stays consumed',()=>{
  const c=campaign();c.newGame(2);
  const items=[{type:5,active:false},{type:0,active:true}];
  const first=c.snapshot({player,pickups:{items}});
  assert.deepEqual(first.collectedWords,[1]);
  items[0].active=true; //revived and not recollected before the next death
  const second=c.snapshot({player,pickups:{items}});
  assert.deepEqual(second.collectedWords,[1]);assert.equal(c.active.record.mainGloves,1);
});
//4b08b7-4b08ca: main-scene saves max-merge the ride timer immediately.
test('ride ticks merge at every main snapshot, not only on completion',()=>{
  const c=campaign();c.newGame(2);c.backToMap();c.state.levels[2].unlocked=1;c.selectLevel(2);c.enterLevel();
  c.snapshot({player,pickups:{items:[]},vehicleTicks:700});assert.equal(c.state.vehicleTicks[0],700);assert.equal(c.dirty,true);
  c.snapshot({player,pickups:{items:[]},vehicleTicks:300});assert.equal(c.state.vehicleTicks[0],700);
});
test('retry uses the TempSaveBonuses bitmap when the campaign supplies one',()=>{
  let applied;const p={tick:0,lives:3,coins:0,gloves:0,checkpoints:1,position:{x:0,y:0,z:0},yawUnits:0,reset(){}};
  const pickups={items:[],checkpoint:null,freezeTicks:0,getCollectedWords:()=>[0],applyCollectedState:w=>{applied=w;}};
  const life=new NativeLifecycle(p,pickups,{sceneId:'level.01',saveCollected:()=>[5]});life.captureInitial();
  life.pendingRetry={infiniteLives:false};life.commitRetry();assert.deepEqual(applied,[5]);
});
