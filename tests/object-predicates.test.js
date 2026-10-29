import test from 'node:test';
import assert from 'node:assert/strict';
import { resolveObjectAnimationPredicate } from '../src/object-predicates.js';
const actor = () => ({playing:false,complete:false,frame:3,data:{motions:[{}]},animation:{motion:{frameCount:5}}});
test('animation finish query reads while finish-once consumes the source latch', () => {
  const a=actor(), env={actors:new Map([['door',a]]),moving:new Map()};
  const call=method=>resolveObjectAnimationPredicate({object:'a_door',method},env)();
  assert.equal(call('bpause'),true); a.complete=true;
  assert.equal(call('bfinished'),true); assert.equal(call('bfinished'),true);
  assert.equal(call('bfinishedonce'),true); assert.equal(call('bfinished'),false); assert.equal(call('bfinishedonce'),false);
});
test('frame range adjusts signed negative endpoints then compares unsigned and inclusive', () => {
  const a=actor(), env={actors:new Map([['door',a]]),moving:new Map()};
  const call=(method,...args)=>resolveObjectAnimationPredicate({object:'a_door',method,args},env)();
  assert.equal(call('bframe',-2),true); assert.equal(call('bframeinrange',-2,-1),true);
  assert.equal(call('bframeinrange',-6,4),false); assert.equal(call('bframeinrange',4,3),false);
  a.data.motions=[]; assert.equal(call('bframe',3),false); assert.equal(call('bframeinrange',0,4),false);
});
test('moving predicates use the selected track and shared simulation state', () => {
  const motion={playing:true,complete:true,frame:4,track:1,tracks:[{frameCount:2},{frameCount:5}]};
  const env={actors:new Map(),moving:new Map([['lift',{motion}]])};
  const run=(method,...args)=>resolveObjectAnimationPredicate({object:'o_lift',method,args},env)();
  assert.equal(run('bframe',-1),true); assert.equal(run('bpause'),false); assert.equal(run('bfinishedonce'),true); assert.equal(motion.complete,false);
});
