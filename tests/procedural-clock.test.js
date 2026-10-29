import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import * as THREE from 'three';
import {NativeProceduralClock} from '../src/game/procedural-clock.js';
import {prepareProceduralTextures,distortWaterRGBA} from '../src/procedural-texture.js';
import {createNativeSeaVisuals} from '../src/sea-visuals.js';
import {createShieldParticleVisuals} from '../src/shield-particle-visuals.js';
import {nativeSeaWave} from '../src/game/sea.js';

const native=JSON.parse(fs.readFileSync(new URL('../evidence/native/procedural-clock-lifetime-20261026.json',import.meta.url)));
const water=JSON.parse(fs.readFileSync(new URL('../evidence/native/procedural-water-exact-phase-20261026.json',import.meta.url)));
function advance(clock,n){for(let i=0;i<n;i++)clock.advance();}
test('session clock matches original dispatch/init/cleanup/rewind trace',()=>{
  const clock=new NativeProceduralClock(),states=[];
  const save=()=>states.push({phase:clock.phase,cadence:clock.cadence});
  save();advance(clock,13);save();clock.resetResources();save();
  assert.equal(clock.samplePhase,13);advance(clock,7);assert.equal(clock.samplePhase,13);
  clock.advance();save();assert.equal(clock.samplePhase,21);clock.resetResources();save();
  // The native trace writes the level tick to400 then10; neither is an input
  // to the procedural dispatcher. Film cuts likewise change only scene time.
  clock.advance();save();clock.advance();save();
  assert.deepEqual(states,native.states.slice(0,7).map(({phase,cadence})=>({phase,cadence})));
  const paused=clock.capture();for(let i=0;i<10;i++)clock.capture();assert.deepEqual(clock.capture(),paused);
  advance(clock,65535-clock.phase);clock.advance();assert.equal(clock.phase,0);
  // A resource reset at the wrapped phase starts a new eight-call cadence.
  clock.resetResources();assert.deepEqual(clock.capture(),{phase:0,cadence:0,samplePhase:0});
});

function rgba(fixture){const indexed=Buffer.from(fixture.sourceBase64,'base64'),pixels=new Uint8Array(indexed.length*4);for(let i=0;i<indexed.length;i++)pixels.set([indexed[i],indexed[i]^255,73,255],i*4);return pixels;}
function assertNative(pixels,fixture){const expected=Buffer.from(fixture.nativeBase64,'base64');assert.equal(pixels.length,expected.length*4);for(let i=0;i<expected.length;i++)assert.deepEqual(Array.from(pixels.subarray(i*4,i*4+4)),[expected[i],expected[i]^255,73,255],`pixel ${i}`);}
for(const fixture of water.cases)test(`original exact procedural phase: ${fixture.name} at ${fixture.tick}`,()=>{
  const source=rgba(fixture);assertNative(distortWaterRGBA(source,new Uint8Array(source.length),fixture.descriptor,fixture.tick,{exactPhase:true}),fixture);
});

test('world, sea and shield consume one exact session phase independently of level tick',async()=>{
  const old=globalThis.document;
  globalThis.document={createElement(){let image;return{getContext(){return{drawImage(source){image=source;},getImageData(){return{data:image.pixels};}};}};}};
  const byName=name=>water.cases.find(c=>c.name===name&&c.tick===13);
  const descriptors=new Map(['362','722','1176'].map(name=>[name,{...byName(name).descriptor,supported:true,baseUrl:name}]));
  const sources=new Map([...descriptors].map(([name,p])=>[name,new THREE.Texture({width:p.width,height:p.height,pixels:rgba(byName(name))})]));
  const load=async name=>sources.get(name),worldMaterial=new THREE.MeshBasicMaterial();
  let world,sea,shield;
  try{
    world=await prepareProceduralTextures([{procedural:descriptors.get('1176')}],load,[[worldMaterial]]);
    sea=await createNativeSeaVisuals({props:{'sea.enable':'1','sea.point1':'10,20,30','sea.point2':'4106,20,30','sea.texname':'722'},scene:new THREE.Scene(),texture:load,manifest:{seaTextures:{722:{procedural:descriptors.get('722')}}}});
    const shieldMesh=new THREE.Mesh(new THREE.BoxGeometry(),new THREE.MeshBasicMaterial());
    shield=await createShieldParticleVisuals({scene:new THREE.Scene(),texture:load,model:async()=>({mesh:shieldMesh,data:{procedural:descriptors.get('362')}})});
    const textures={'1176':worldMaterial.map,'722':sea.mesh.material.uniforms.uMap.value,'362':shieldMesh.material.map};
    const clock=new NativeProceduralClock();advance(clock,13);clock.resetResources();
    for(const tick of [800,10]){
      const phase=clock.samplePhase;
      world.updateNativePhase(phase);sea.updateNativeTicks(tick,{proceduralPhase:phase});shield.updateNativePhase(phase);
      assert.equal(sea.object.position.y,nativeSeaWave(tick));
      for(const [name,texture] of Object.entries(textures))assertNative(texture.image.data,water.cases.find(c=>c.name===name&&c.tick===phase));
      const versions=Object.values(textures).map(t=>t.version);
      world.updateNativePhase(phase);sea.updateNativeTicks(tick+1,{proceduralPhase:phase});shield.updateNativePhase(phase);
      assert.deepEqual(Object.values(textures).map(t=>t.version),versions);
      advance(clock,8);
    }
  }finally{world?.dispose();sea?.dispose();shield?.dispose();worldMaterial.dispose();for(const t of sources.values())t.dispose();if(old===undefined)delete globalThis.document;else globalThis.document=old;}
});
