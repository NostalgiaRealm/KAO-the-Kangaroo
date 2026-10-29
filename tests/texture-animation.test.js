import test from 'node:test';
import assert from 'node:assert/strict';
import { textureFrameAtNativeTick, prepareTextureAnimations } from '../src/texture-animation.js';
const animation = { tickDivisor: 4, frames: [{ url:'a', delay:2 },{ url:'b', delay:3 },{ url:'c', delay:1 }] };
test('native texture delays, boundaries and loop are exact',()=>{
  for (let t=0;t<8;t++) assert.equal(textureFrameAtNativeTick(animation,t),0);
  assert.equal(textureFrameAtNativeTick(animation,8),1);
  assert.equal(textureFrameAtNativeTick(animation,19),1);
  assert.equal(textureFrameAtNativeTick(animation,20),2);
  assert.equal(textureFrameAtNativeTick(animation,24),0);
  assert.equal(textureFrameAtNativeTick(animation,240000008),1);
});
test('invalid delays and suspended/negative time are rejected',()=>{
  assert.throws(()=>textureFrameAtNativeTick({frames:[{delay:0}]},0));
  assert.throws(()=>textureFrameAtNativeTick(animation,-1));
});
test('all material variants share the clock, repeat renders do not advance',async()=>{
  const a={},b={};const handles={a:{id:'a'},b:{id:'b'},c:{id:'c'}};
  const controller=await prepareTextureAnimations([{animation},{}],async url=>handles[url],[[a,b],[]]);
  assert.equal(controller.count,1);controller.updateNativeTicks(8);
  assert.equal(a.map,handles.b);assert.equal(b.map,handles.b);
  controller.updateNativeTicks(8);assert.equal(a.map,handles.b);
  controller.updateNativeTicks(24);assert.equal(a.map,handles.a);
});
