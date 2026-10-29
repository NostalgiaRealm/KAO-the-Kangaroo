import test from 'node:test';
import assert from 'node:assert/strict';
import {Color,Vector4,Scene} from 'three';
import {nativeBackgroundSplitFraction,renderNativeScenePasses} from '../src/render-passes.js';
//004a31c3-004a3218: t=(pitch+0x2000)&0xffff; >0x8000 ->0; >0x4000 ->0x4000; row=trunc(H*t/16384).
test('4a3190 split row follows the composed camera pitch only for sky.type 3/4',()=>{
  assert.equal(nativeBackgroundSplitFraction(3,0),.5);
  assert.equal(nativeBackgroundSplitFraction(4,0x1000),.75);
  assert.equal(nativeBackgroundSplitFraction(3,0x2000),1);
  assert.equal(nativeBackgroundSplitFraction(3,0x5000),1);
  assert.equal(nativeBackgroundSplitFraction(3,0x6001),0);
  assert.equal(nativeBackgroundSplitFraction(3,0xe000),0);
  assert.equal(nativeBackgroundSplitFraction(3,0xf000),.25);
  for(const type of [0,1,2])assert.equal(nativeBackgroundSplitFraction(type,0),null);
  assert.equal(nativeBackgroundSplitFraction(3,null),null);
});
//rdx6f 10001e70: Blt colour fill (0,0,W,row) with color1, then (0,row,W,H) with color2.
test('the split clears the full view to color1 and the rows below to color2 before drawing',()=>{
  const calls=[];let clearColor=new Color(0x123456);
  const renderer={autoClear:true,info:null,getViewport:v=>v.set(10,20,640,480),getClearColor:c=>c.copy(clearColor),getClearAlpha:()=>.5,
    setClearColor:(c,a)=>{clearColor=new Color().copy(c);calls.push(['color',c.getHex(),a]);},clear:(...a)=>calls.push(['clear',...a]),
    setScissorTest:v=>calls.push(['scissorTest',v]),setScissor:(...a)=>calls.push(['scissor',...a]),
    render:()=>calls.push(['render',renderer.autoClear])};
  const scene=new Scene();scene.background=new Color(0xe9fdfd);const camera={layers:{mask:1,set(){}}};
  renderNativeScenePasses(renderer,scene,camera,{backgroundSplit:{fraction:.25,lower:new Color(0x1c7de4)}});
  assert.deepEqual(calls.slice(0,7),[['color',0xe9fdfd,1],['clear',true,true,true],['scissorTest',true],['scissor',10,20,640,360],['color',0x1c7de4,1],['clear',true,false,false],['scissorTest',false]]);
  assert.deepEqual(calls[7],['render',false]);
  assert.equal(scene.background.getHex(),0xe9fdfd);assert.equal(renderer.autoClear,true);assert.equal(clearColor.getHex(),0x123456);
});
