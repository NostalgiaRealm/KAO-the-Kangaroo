import test from 'node:test';import assert from 'node:assert/strict';
import {compareVehicleSnowboard} from '../tools/compare_vehicle_snowboard.mjs';
import {NativeVehicleSnowboardParticles} from '../src/game/vehicle-snowboard-particles.js';
import {NativeParticleScheduler} from '../src/game/particle-scheduler.js';
import {NativeRandom} from '../src/game/pickups.js';
test('vehicle snowboard35 matches303 original updates,3224 particles and30600 ribbon vertices exactly',()=>{const r=compareVehicleSnowboard();assert.deepEqual(r.errors,[]);assert.deepEqual(r.maxErrors,{});assert.equal(r.samples,303);});
test('vehicle snowboard35 uses fast scheduler and preserves emitter origin independently from player',()=>{
 const player={position:{x:100,y:34,z:-300},yawUnits:33051},pool=new NativeParticleScheduler(),m=pool.register('board',new NativeVehicleSnowboardParticles({random:new NativeRandom(12),getPlayer:()=>player,getVehicle:()=>({position:[100,4,-300]}),floorAt:()=>({y:4,surfaceFlags:0})})),id=m.spawnEmitter({classId:35,position:[50,2,-200],normal:[0,1,0]});
 assert.equal(pool.slots[0].fast,true);assert.deepEqual(m.history[0].position,[50,2,-200]);for(let t=0;t<8;t++)pool.updateSimulation(t,player);assert.equal(m.groups.get(id).age,8);const snap=m.capture();m.stepGroup(id,9,player);m.restore(snap);assert.deepEqual(m.capture(),snap);
});
test('postdetach undefined native local is diagnosed only while group exists',()=>{let vehicle={position:[0,4,0]};const p={position:[0,34,0],yawUnits:0},m=new NativeVehicleSnowboardParticles({coordinateZ:1,getPlayer:()=>p,getVehicle:()=>vehicle,random:new NativeRandom(1)}),id=m.spawnEmitter({classId:35,position:[0,0,0],normal:[0,1,0]});vehicle=null;m.stepGroup(id,1,p);assert.equal(m.groups.get(id).age,0);assert.equal(m.pending.size,1);m.remove(id);assert.equal(m.pending.size,0);assert.equal(m.diagnostics.length,1);});


test('vehicle35 ribbon and spray inherit fog, install native vertex hook and preserve source primitive order',async()=>{
 const THREE=await import('three'),{createSnowboardParticleVisuals}=await import('../src/snowboard-particle-visuals.js'),{prepareNativeFogMaterials}=await import('../src/native-fog.js');
 const p={position:{x:100,y:34,z:-300},yawUnits:33051},m=new NativeVehicleSnowboardParticles({random:new NativeRandom(12),getPlayer:()=>p,getVehicle:()=>({position:[100,4,-300]}),floorAt:()=>({y:4,surfaceFlags:0})});
 const id=m.spawnEmitter({classId:35,position:[50,2,-200],normal:[0,1,0]});for(let tick=0;tick<8;tick++)m.stepGroup(id,tick,p);m.groups.get(id).renderSlot=4;
 const scene={scene:new THREE.Scene(),camera:new THREE.PerspectiveCamera(),texture:async()=>new THREE.Texture()},v=await createSnowboardParticleVisuals(scene,{classId:35});v.update(m);
 const ribbon=v.entries.get(id),spray=v.spray.entries.get(id);assert.ok(spray.mesh.renderOrder<ribbon.mesh.renderOrder);
 for(const e of[ribbon,spray]){assert.equal(e.material.fog,true);assert.equal(e.material.blendSrc,THREE.SrcAlphaFactor);assert.equal(e.material.depthWrite,false);}
 scene.scene.traverse(o=>{o.visible=true;});prepareNativeFogMaterials(scene.scene);for(const e of[ribbon,spray]){const shader={vertexShader:THREE.ShaderLib.basic.vertexShader,fragmentShader:THREE.ShaderLib.basic.fragmentShader};e.material.onBeforeCompile(shader);assert.match(shader.vertexShader,/vKaoFogAmount=kaoFogAmount/);}
 const version=spray.material.version;v.update(m);assert.equal(spray.material.version,version);v.dispose();assert.equal(scene.scene.children.length,0);
});
