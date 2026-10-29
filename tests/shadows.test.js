import test from 'node:test';
import assert from 'node:assert/strict';
import { heroShadowVertices, pickupShadowVertices, duplicatePickupShadow, NativePickupShadowCache, createNativeShadows } from '../src/shadows.js';
import { Texture } from 'three';
test('Hero and pickup shadows inherit world fog while retaining their distinct native render passes', async () => {
  const textures = [new Texture(), new Texture()]; let i = 0, released = 0;
  for (const texture of textures) texture.addEventListener('dispose', () => released++);
  const shadows = await createNativeShadows(async () => textures[i++]);
  const hero = shadows.hero(), pickup = shadows.pickup(0);
  assert.equal(hero.mesh.material.fog, true); assert.equal(pickup.mesh.material.fog, true);
  assert.equal(hero.mesh.material.depthWrite, false); assert.equal(pickup.mesh.material.depthWrite, false);
  assert.equal(hero.mesh.layers.mask, 8); assert.equal(pickup.mesh.layers.mask, 1);
  shadows.dispose(); assert.equal(released, 0);
});
test('hero shadow uses projected native square and rejects steep planes', () => {
  assert.deepEqual(heroShadowVertices([10,100,20], [0,1,0,-5], 2), [12,6,18,12,6,22,8,6,22,8,6,18]);
  assert.equal(heroShadowVertices([0,0,0], [1,.5,0,0]), null);
  const n = [0,.8,.6,0], positions = heroShadowVertices([10,50,20], n);
  for (let i=0;i<positions.length;i+=3) assert.ok(Math.abs(positions[i]*n[0]+positions[i+1]*n[1]+positions[i+2]*n[2]-1)<1e-6);
});
test('pickup cache probes quarter boundaries, retries changed floors immediately and defers stable floors', () => {
  let height=10, probes=0, randomCalls=0;
  const items=[{position:[0,100,0],type:0,difficulty:2}];
  const cache=new NativePickupShadowCache(items,{random:{range:n=>{assert.equal(n,24);randomCalls++;return 0;}},floorAt:(p,options)=>{
    assert.deepEqual(options,{above:0,objectMask:1});assert.equal(p.y,100);probes++;return {y:height};
  }});
  cache.step(0);assert.equal(cache.records[0].countdown,1);assert.equal(probes,1);
  cache.step(0);cache.step(1);assert.equal(probes,1);
  cache.step(4);assert.equal(cache.records[0].countdown,7);assert.equal(randomCalls,1);
  height=20;for(let t=8;t<=28;t+=4)cache.step(t);assert.equal(probes,2);
  cache.step(32);assert.equal(probes,3);assert.equal(cache.records[0].countdown,1);
  assert.deepEqual(cache.visibleEntries()[0].floorPosition,[0,20,0]);
  cache.step(36);assert.equal(probes,4);assert.equal(randomCalls,2);
});
test('missing or invisible highest floor invalidates the cache without inventing a lower visible floor', () => {
  let hit={y:4,visible:false};const items=[{position:[0,5,0],type:6,difficulty:2}];
  const cache=new NativePickupShadowCache(items,{random:{range:()=>23},floorAt:()=>hit});
  cache.step(0);assert.equal(cache.records[0].invalid,true);assert.equal(cache.records[0].countdown,30);assert.equal(cache.visibleEntries()[0].visible,false);
  cache.records[0].countdown=1;hit=null;cache.step(4);assert.equal(cache.records[0].invalid,true);
});
test('duplicate pickup shadow suppression includes earlier valid hidden records and restores cached retry state', () => {
  const items=[{position:[0,10,0],type:0,difficulty:1},{position:[3,10,3],type:0,difficulty:2}];
  const cache=new NativePickupShadowCache(items,{random:{range:()=>0},floorAt:()=>({y:0})});
  cache.step(0);const state=items.map(i=>({...i}));state[0].hidden=true;
  assert.equal(cache.visibleEntries(state)[1].visible,false);
  const saved=cache.capture();state[0].active=false;cache.step(4,state);
  assert.equal(cache.visibleEntries(state)[1].visible,true);cache.restore(saved);
  assert.equal(cache.lastTick,0);assert.equal(cache.records[1].countdown,1);
});
test('pickup shadow sizes and floor offset match native table', () => {
  assert.deepEqual(pickupShadowVertices([0,10,0],0),[-16,12.5,16,16,12.5,16,16,12.5,-16,-16,12.5,-16]);
  assert.equal(pickupShadowVertices([0,0,0],6)[0],-32);
  assert.equal(duplicatePickupShadow([5,5,-5],[[0,0,0]]),true);
  assert.equal(duplicatePickupShadow([5.01,5,-5],[[0,0,0]]),false);
});
