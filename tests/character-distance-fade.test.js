import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';
import{NativeCharacterDistanceFade,nativeCharacterFadeStep,nativeCharacterFadeAlpha}from'../src/game/character-distance-fade.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/character-fade-emulated.json',import.meta.url)));
test('182 original camera-depth fade steps match all4 logical phases and strict boundaries',()=>{
 for(const c of evidence.cases)for(const z of[1,-1]){const m=new NativeCharacterDistanceFade({min:100,max:200,coordinateZ:z});Object.assign(m.register(0),{state:c.state,factor:Math.fround(c.factor)});
  const p={x:c.position[0],y:c.position[1],z:c.position[2]*z};assert.deepEqual(m.step(0,p,c.view,{removed:c.removed}),c.native);
 }
});
test('original sequential fade ignores reversing depth until its current fade finishes',()=>{
 for(const c of evidence.sequences){const record={state:0,factor:0},actual=c.depths.map(depth=>({...nativeCharacterFadeStep(record,depth,100,200)}));assert.deepEqual(actual,c.native);}
 const record={state:2,factor:0};for(let i=0;i<100;i++)nativeCharacterFadeStep(record,9999,100,200);
 assert.equal(record.state,2);assert.ok(record.factor<1);nativeCharacterFadeStep(record,9999,100,200);assert.deepEqual(record,{state:1,factor:1});
});
test('35 original alpha products truncate byte-alpha timesPC24 fade, rather than continuous opacity',()=>{
 for(const c of evidence.alphas)assert.equal(nativeCharacterFadeAlpha(c.alpha,Math.fround(c.factor)),c.native.alpha);
});
test('new instances initialize separately; replay snapshots retain phase and normalized limits',()=>{
 const m=new NativeCharacterDistanceFade({min:200,max:100});assert.deepEqual([m.min,m.max],[100,200]);m.register('fish');Object.assign(m.records.get('fish'),{state:3,factor:.5});const saved=m.capture();m.records.get('fish').factor=0;m.restore(saved);assert.equal(m.alpha('fish',255),127);assert.equal(m.alpha('cloud',255),0);
});
