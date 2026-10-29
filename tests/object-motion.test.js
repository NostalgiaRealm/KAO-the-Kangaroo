import test from 'node:test';
import assert from 'node:assert/strict';
import {nativeEase,sampleTrackPosition,sampleTrackRotation,OriginalMotion} from '../src/object-motion.js';
const key=(frame,x)=>({frame,position:[x,2,3],incoming:[10,0,0],outgoing:[10,0,0],easeIn:0,easeOut:0});
const track={positionMode:0,rotationMode:0,frameCount:8,loop:true,positionKeys:[key(0,0),key(4,10)],rotationKeys:[]};
test('linear translation preserves quarter frame precision and looping',()=>{
  assert.deepEqual(sampleTrackPosition(track,2,0),[5,2,3]);assert.deepEqual(sampleTrackPosition(track,2,2),[6.25,2,3]);assert.deepEqual(sampleTrackPosition(track,6,0),[5,2,3]);
});
test('TCB Hermite uses prepared tangents and reaches exact keys',()=>{
  const t={...track,positionMode:1,loop:false};
  assert.deepEqual(sampleTrackPosition(t,0),[0,2,3]);assert.deepEqual(sampleTrackPosition(t,2),[5,2,3]);assert.deepEqual(sampleTrackPosition(t,4),[10,2,3]);
  assert.equal(nativeEase(0.25,0.5,0.5),0.125);assert.equal(nativeEase(0.5,0.5,0.5),0.5);
});
test('native360 degree rotation remains a full turn rather than shortest-path identity',()=>{
  const t={...track,frameCount:128,rotationKeys:[{frame:0,axisRaw:[0,0,1],angleDegrees:0},{frame:124,axisRaw:[0,0,1],angleDegrees:360}]};
  const q=sampleTrackRotation(t,62);assert.ok(Math.abs(q[2]+1)<1e-7);assert.ok(Math.abs(q[3])<1e-7);
});
test('state clock stops nonlooping tracks and never advances twice for a redraw',()=>{
  const m=new OriginalMotion([{...track,loop:false}],{frame:6});
  m.step(4);assert.equal(m.frame,7);m.step(4);assert.equal(m.frame,7);m.step(8);assert.equal(m.playing,false);assert.equal(m.complete,true);assert.equal(m.frame,7);
  m.seek(0);m.reverse=true;m.playing=true;m.step(12);assert.equal(m.frame,0);assert.equal(m.complete,true);
});
