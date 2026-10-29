import {test} from 'node:test';
import assert from 'node:assert/strict';
import {PreparedFilmCollection} from '../src/film-collection.js';
import {OriginalScene} from '../src/scene.js';
import {NativeSoundEvents} from '../src/game/sound-events.js';
import {NativeSoundRuntime} from '../src/game/sound-runtime.js';

test('film loads all shots without activation and inherits first-shot settings',async()=>{
  const calls=[],created=[];
  const collection=new PreparedFilmCollection({createScene:()=>{
    const scene={async load(id,signal,options){calls.push({id,...options});this.props=options.filmConfig||{sound_track:'80','fog.max':'10000'};},dispose(){this.disposed=true;}};
    created.push(scene);return scene;
  },prepareScene:async scene=>{scene.decoded=true;}});
  await collection.load([{scene:'one'},{scene:'two'},{scene:'three'}]);
  assert.equal(calls.length,3);assert.ok(calls.every(c=>c.deferActivation));
  assert.equal(calls[0].filmConfig,undefined);
  assert.deepEqual(calls[1].filmConfig,{'sound_track':'80','fog.max':'10000'});
  assert.ok(created.every(s=>s.decoded));
  const selected=collection.take(0);assert.equal(selected,created[0]);
  assert.throws(()=>collection.take(0),/unavailable/);
  collection.dispose();assert.ok(!selected.disposed);assert.ok(created.slice(1).every(s=>s.disposed));
});

test('a failed future shot disposes every staged scene without exposing a partial film',async()=>{
  const created=[];
  const collection=new PreparedFilmCollection({createScene:()=>{
    const scene={async load(id){if(id==='bad')throw new Error('Missing film asset');this.props={};},dispose(){this.disposed=true;}};created.push(scene);return scene;
  }});
  await assert.rejects(collection.load([{scene:'one'},{scene:'bad'},{scene:'three'}]),/Missing film asset/);
  assert.equal(created.length,2);assert.ok(created.every(s=>s.disposed));
  assert.throws(()=>collection.take(0),/not ready/);
});

test('cancelled film preparation releases staged resources and cannot become ready',async()=>{
  const controller=new AbortController();let release;
  const wait=new Promise(resolve=>{release=resolve;});let disposed=false;
  const collection=new PreparedFilmCollection({createScene:()=>({
    async load(){await wait;this.props={};},dispose(){disposed=true;},
  })});
  const loaded=collection.load([{scene:'one'}],{signal:controller.signal});
  controller.abort();release();await assert.rejects(loaded,{name:'AbortError'});
  assert.ok(disposed);assert.equal(collection.ready,false);
});

test('future constructor sounds stay local until activation and do not advance shared audio',()=>{
  const runtime=new NativeSoundRuntime(),sounds=new NativeSoundEvents([
    {source:'waves.win/engine/prad.wav',url:'prad.wav',duration:2,loop:true},
  ]);
  sounds.play('engine/prad',0,{id:'particle:electrical-ambience'});
  assert.equal(runtime.owners.size,0);assert.equal(runtime.pool.emitters.filter(e=>e.active).length,0);
  const scene=Object.assign(Object.create(OriginalScene.prototype),{
    prepared:true,deferInitialEvents:true,sounds,attachSounds:owner=>owner.attachRuntime(runtime),
  });
  assert.equal(scene.activate(),scene);assert.equal(runtime.owners.size,1);
  assert.equal(runtime.pool.emitters.filter(e=>e.active).length,1);
  const after=runtime.capture();scene.activate();assert.deepEqual(runtime.capture(),after);
  assert.equal(runtime.timeMilliseconds,0);
  scene.disposed=true;assert.throws(()=>scene.activate(),/unloaded/);
});

test('disposing an in-flight collection also frees resources allocated after cancellation',async()=>{
  let release;
  const decoding=new Promise(resolve=>{release=resolve;});
  const resources=new Set(['initial']);let disposalCount=0;
  const collection=new PreparedFilmCollection({createScene:()=>({
    async load(){await decoding;resources.add('late geometry');this.props={};},
    dispose(){resources.clear();disposalCount++;},
  })});
  const loaded=collection.load([{scene:'one'}]);collection.dispose();
  assert.equal(resources.size,0);release();
  await assert.rejects(loaded,{name:'AbortError'});
  assert.equal(resources.size,0);assert.equal(disposalCount,2);
});

test('post-cancel OriginalScene.own resources are released by final settled cleanup',async()=>{
  let release,scene,initialReleased=0,lateReleased=0;
  const decoding=new Promise(resolve=>{release=resolve;});
  const collection=new PreparedFilmCollection({createScene:()=>{
    scene=new OriginalScene(null,{});
    scene.own({dispose(){initialReleased++;}});
    scene.load=async()=>{await decoding;scene.own({dispose(){lateReleased++;}});scene.props={};};
    return scene;
  }});
  const loaded=collection.load([{scene:'one'}]);collection.dispose();
  assert.equal(initialReleased,1);assert.equal(lateReleased,0);
  release();await assert.rejects(loaded,{name:'AbortError'});
  assert.equal(initialReleased,1);assert.equal(lateReleased,1);assert.equal(scene.resources.size,0);
});
