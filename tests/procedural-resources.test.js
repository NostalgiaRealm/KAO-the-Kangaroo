import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {createHash} from 'node:crypto';
import * as THREE from 'three';
import {NativeProceduralClock} from '../src/game/procedural-clock.js';
import {NativeProceduralTextureCollection,prepareProceduralTextures,nativeProceduralResourceName} from '../src/procedural-texture.js';
import {activateNativeProceduralWorld,nativeProceduralShieldActive,nativeProceduralBillboardAdmitted} from '../src/procedural-activation.js';
import {PreparedFilmCollection} from '../src/film-collection.js';
import {OriginalScene} from '../src/scene.js';
import {createNativeSeaVisuals} from '../src/sea-visuals.js';
import {createShieldParticleVisuals} from '../src/shield-particle-visuals.js';
import {nativeSeaWave} from '../src/game/sea.js';
const json=p=>JSON.parse(fs.readFileSync(new URL(p,import.meta.url))),digest=p=>createHash('sha256').update(p).digest('hex');
const native=json('../evidence/native/PD012-procedural-resource-native-20261026.json').native;
const admission=json('../evidence/native/PD012-procedural-activation-native-20261026.json').native;
const descriptors={'pw-6':json('../public/assets/scenes/movies/intro/intro-1a.json').textures.find(t=>t.procedural?.source.endsWith('/pw-6.pt')).procedural,'362':json('../public/assets/models/particle/shield/shield.msh.json').procedural};
const loadSource=async p=>({original:new THREE.Texture(),source:Uint8Array.from(Buffer.from(native.sources.find(s=>s.name===nativeProceduralResourceName(p)).rgbaBase64,'base64'))});

test('shared resource states and all uploaded pixels match19 original loader/clock/upload observations',async()=>{
 const clock=new NativeProceduralClock();clock.phase=13;let collection=new NativeProceduralTextureCollection({getPhase:()=>clock.phase,loadSource});
 const sample=label=>{
  const expected=native.rows.find(r=>r.label===label);assert.equal(clock.phase,expected.phase,label);assert.equal(clock.cadence,expected.cadence,label);
  assert.deepEqual(collection.capture(),expected.resources.map(r=>({name:r.name,active:!!r.active,dirty:!r.clean,generatedPhase:r.generatedPhase,uploadedPhase:r.uploadedPhase})),label);
  for(const r of expected.resources)assert.equal(digest(collection.resources.get(r.name).texture.image.data),r.imageSha256,`${label}/${r.name}`);
 };
 const acquire=async name=>collection.acquire({...descriptors[name.toLowerCase()],source:`world/textures/8bit/${name}.pt`});
 const advance=n=>{for(let i=0;i<n;i++){clock.advance();collection.advance(clock);}};
 sample('initial-phase13');await acquire('pw-6');sample('new-resource-warm13');await acquire('PW-6');sample('duplicate-case-insensitive');
 collection.beforeRender();sample('initial-upload-clears-active');collection.activate('pw-6');sample('first-draw-activation');
 advance(8);sample('visible-eight-calls-generates21');collection.beforeRender();sample('hidden-after-upload21');
 advance(16);collection.beforeRender();sample('hidden16-retains21');collection.activate('pw-6');sample('return-draw-still21');
 advance(1);collection.beforeRender();sample('clean-active-render-retained');advance(7);collection.beforeRender();sample('return-next-cadence45');
 advance(4);await acquire('362');sample('on-demand-new-warm49');await acquire('Pw-6');sample('shared-owner-duplicate-does-not-reactivate');collection.beforeRender();sample('new-resource-only-upload49');
 collection.activate('pw-6');collection.activate('362');advance(20);sample('multiple-cadences-before-upload69');collection.beforeRender();sample('one-upload-publishes-last69');sample('pause-no-native-calls');
 collection.dispose();clock.resetResources();sample('active-resource-cleanup-retains69');
 collection=new NativeProceduralTextureCollection({getPhase:()=>clock.phase,loadSource});await acquire('362');sample('new-collection-warms69');collection.dispose();
});

test('concurrent duplicate loading shares one resource and disposed late loads cannot publish',async()=>{
 let resolve,loads=0;const wait=new Promise(r=>resolve=r),collection=new NativeProceduralTextureCollection({getPhase:()=>49,loadSource:async p=>{loads++;await wait;return loadSource(p);}});
 const a=collection.acquire(descriptors['pw-6']),b=collection.acquire({...descriptors['pw-6'],source:'WORLD/TEXTURES/8BIT/PW-6.PT'});
 assert.equal(a,b);assert.equal(loads,1);collection.dispose();resolve();await assert.rejects(a,/disposed during loading/);assert.deepEqual(collection.capture(),[]);assert.equal(collection.resources.size,0);
});

test('conflicting duplicate descriptor is rejected without changing existing resource',async()=>{
 const collection=new NativeProceduralTextureCollection({loadSource});const first=await collection.acquire(descriptors['362']);
 assert.throws(()=>collection.acquire({...descriptors['362'],speed:1}),/Conflicting original/);assert.equal(collection.resources.get('362'),first);collection.dispose();
});

test('failed source decoding leaves no partial resource and a later acquire can succeed',async()=>{
 let bad=true;const collection=new NativeProceduralTextureCollection({getPhase:()=>13,loadSource:async p=>bad?{original:new THREE.Texture(),source:new Uint8Array(4)}:loadSource(p)});
 await assert.rejects(collection.acquire(descriptors['362']),/complete RGBA/);assert.deepEqual(collection.capture(),[]);collection.beforeRender();bad=false;
 const resource=await collection.acquire(descriptors['362']);assert.equal(resource.state.uploadedPhase,13);collection.dispose();
});

for(const row of admission.cases.filter(c=>c.kind==='world'))test(`original world activation: ${row.name}`,()=>{
 let touched=0;const bounds={min:[row.bounds.min[0],row.bounds.min[1],-row.bounds.max[2]],max:[row.bounds.max[0],row.bounds.max[1],-row.bounds.min[2]]};
 const state={flags:row.flags,visible:row.visible,zoneHidden:row.zoneHidden};
 const scene={proceduralWorldOwners:new Map([[12,new Set([0])]]),objectStates:{get:()=>state,isVisible:s=>!!(s.flags&2)&&s.visible&&!s.zoneHidden},objectBounds:()=>bounds,proceduralTextures:{activate:()=>touched++}};
 activateNativeProceduralWorld(scene,admission.nativeView,{planes:admission.nativePlanes,farClip:admission.farClip});assert.equal(touched>0,row.active);
});
for(const row of admission.cases.filter(c=>c.kind==='shield'))test(`original shield activation: ${row.name}`,()=>{
 const group={id:0,drawn:row.drawn,bounds:row.bounds,renderVisible:false,scale:0,rgba:[0,0,0,0]};
 assert.equal(nativeProceduralShieldActive({groups:new Map([[0,group]])},admission.nativeView,{planes:admission.nativePlanes,farClip:admission.farClip}),row.active);
});

test('sea activates only its enabled/active source state and keeps level-wave clock separate',async()=>{
 const collection=new NativeProceduralTextureCollection({getPhase:()=>13,loadSource});
 const scene={props:{'sea.enable':'1','sea.point1':'0,0,0','sea.point2':'4096,0,0','sea.texname':'362'},sea:{enabled:true,active:true},scene:new THREE.Scene(),proceduralCollection:collection,manifest:{seaTextures:{362:{procedural:descriptors['362']}}}};
 const sea=await createNativeSeaVisuals(scene);
 try{
  for(const row of admission.cases.filter(c=>c.kind==='sea')){
   collection.state.entries.get('362').active=false;scene.sea.enabled=row.enabled;scene.sea.active=row.seaActive;
   sea.updateNativeTicks(800);sea.activateProcedural();assert.equal(collection.capture()[0].active,row.active);assert.equal(sea.object.position.y,nativeSeaWave(800));assert.equal(collection.capture()[0].uploadedPhase,13);
  }
 }finally{sea.dispose();collection.dispose();}
});

test('shield material and world material share362 without phase mutation by bindings',async()=>{
 const collection=new NativeProceduralTextureCollection({getPhase:()=>49,loadSource}),worldMaterial=new THREE.MeshBasicMaterial();
 const world=await prepareProceduralTextures([{procedural:descriptors['362']}],null,[[worldMaterial]],{collection});
 const modelMesh=new THREE.Mesh(new THREE.BoxGeometry(),new THREE.MeshBasicMaterial());
 const scene={scene:new THREE.Scene(),proceduralCollection:collection,model:async()=>({mesh:modelMesh,data:{procedural:descriptors['362']}})};
 const shield=await createShieldParticleVisuals(scene);
 try{assert.equal(worldMaterial.map,modelMesh.material.map);collection.beforeRender();const retained=collection.capture();world.dispose();shield.updateNativePhase(100);assert.deepEqual(collection.capture(),retained);assert.equal(collection.resources.size,1);}finally{shield.dispose();worldMaterial.dispose();modelMesh.geometry.dispose();modelMesh.material.dispose();collection.dispose();}
});

test('all prepared film scenes share the original resource while taken/unused scenes dispose independently',async()=>{
 const collection=new NativeProceduralTextureCollection({getPhase:()=>13,loadSource});let resourceDisposals=0;
 class FilmScene extends OriginalScene{
  constructor(){super(null,{}, {proceduralCollection:collection});}
  async load(id){this.id=id;this.props={};const material=this.own(new THREE.MeshBasicMaterial());this.proceduralTextures=await prepareProceduralTextures([{procedural:descriptors['pw-6']}],null,[[material]],{collection});this.textureForTest=material.map;}
 }
 const film=new PreparedFilmCollection({createScene:()=>new FilmScene()});await film.load([{scene:'first'},{scene:'second'},{scene:'unused'}]);
 const first=film.take(0),second=film.take(1);first.textureForTest.addEventListener('dispose',()=>resourceDisposals++);assert.equal(first.textureForTest,second.textureForTest);
 collection.beforeRender();first.proceduralTextures.activate(0);const before=collection.capture();first.dispose();assert.equal(resourceDisposals,0);assert.deepEqual(collection.capture(),before);
 film.dispose();assert.equal(resourceDisposals,0);assert.deepEqual(collection.capture(),before);second.dispose();collection.dispose();assert.equal(resourceDisposals,1);
});

test('authored billboard resource hook rejects common clip/near/far boundaries',()=>{
 const options={farClip:1000,planes:admission.nativePlanes};
 assert.equal(nativeProceduralBillboardAdmitted([[-1,-1,100],[1,-1,100],[0,1,100]],options),true);
 assert.equal(nativeProceduralBillboardAdmitted([[200,-1,100],[201,-1,100],[200,1,100]],options),false);
 assert.equal(nativeProceduralBillboardAdmitted([[-1,-1,15],[1,-1,100],[0,1,100]],options),false);
 assert.equal(nativeProceduralBillboardAdmitted([[-1,-1,1000],[1,-1,1000],[0,1,1000]],options),false);
});
