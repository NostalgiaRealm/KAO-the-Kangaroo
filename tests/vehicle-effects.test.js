import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {compareVehicleEffects} from '../tools/compare_vehicle_effects.mjs';
import {nativeVehicleEmitterVertices} from '../src/game/vehicle-emitter-vertices.js';
import {NativeVehicleEffectEmitters,vehicleParticleConfiguration} from '../src/game/vehicle-effect-emitters.js';
import {parseVehicleDefinition} from '../src/game/vehicles.js';
import {NativeGliderParticles} from '../src/game/glider-particles.js';
import {NativeSnowboardParticles} from '../src/game/snowboard-particles.js';
import {createVehicleParticleState} from '../src/game/vehicle-particle-state.js';
import {NativeRandom} from '../src/game/pickups.js';
const read=p=>JSON.parse(fs.readFileSync(new URL(p,import.meta.url)));
test('original vehicle selector and glider constructor/update/removal match all captured fields',()=>{
 const result=compareVehicleEffects(read('../evidence/native/vehicle-effects-emulated.json'));assert.deepEqual(result.errors,[]);assert.equal(result.selectors,5);assert.equal(result.glider,3);
});
test('441 original source-pose triangles across six vehicle models match every coordinate exactly',()=>{
 const fixture=read('../evidence/native/vehicle-emitters-emulated.json'),models=new Map();assert.equal(fixture.cases.length,441);
 for(const c of fixture.cases){let model=models.get(c.model);if(!model)models.set(c.model,model=read(`../public/assets/models/objects/${c.model}/output.bin.json`));
  const record={...c,model},a=nativeVehicleEmitterVertices(record,c.index,c.motion,c.frame,{coordinateZ:-1}).flat();
  assert.equal(JSON.stringify(a),JSON.stringify(c.vertices),`${c.model}/${c.motion}/${c.frame}/${c.index}`);
  const [roll,yaw,pitch]=c.rotationRaw,motion={roll,yaw,pitch};assert.deepEqual(nativeVehicleEmitterVertices(record,c.index,c.motion,c.frame,{coordinateZ:-1,motion}).flat(),a);
 }
});
test('all six shipped vehicle particle selectors resolve their authored class',()=>{
 for(const [name,classId]of Object.entries({slizgacz:33,skuter:34,decha:35,decha_ex:35,aligator:36,lotnia:48})){
  const definition=parseVehicleDefinition(fs.readFileSync(new URL(`../decoded/objects/${name}/control.def`,import.meta.url),'utf8'));
  const c=vehicleParticleConfiguration(definition);assert.equal(c.classId,classId,name);assert.ok(c.enabled.some(Boolean),name);
 }
});
test('glider snapshot preserves shared floor/audio state without creating a visible particle',()=>{
 const player={position:{x:2,y:3,z:4},yawUnits:123},manager=new NativeGliderParticles({coordinateZ:-1,getPlayer:()=>player});
 const id=manager.spawnEmitter({classId:48,min:[0,0,0],max:[0,0,0]});manager.update(4,player);const saved=manager.capture();
 assert.equal(manager.groups.get(id).capacity,1);assert.deepEqual(manager.groups.get(id).particles,[]);manager.remove(id);assert.equal(manager.shared.loopSound,'vehicle:loop0');
 manager.restore(saved);assert.deepEqual(manager.capture(),saved);assert.equal(manager.spawnEmitter({classId:33}),null);
});
test('ice and vehicle managers share one speed sample, ground state and both loop handles',()=>{
 const shared=createVehicleParticleState(),player={position:{x:3,y:100,z:4},yawUnits:0},options={shared,coordinateZ:1,getPlayer:()=>player};
 const ice=new NativeSnowboardParticles({...options,random:new NativeRandom(1)}),glider=new NativeGliderParticles(options);
 ice.beginTick(1);glider.beginTick(1);assert.equal(shared.speed,5);assert.equal(ice.speed,glider.speed);
 player.position={x:6,y:-500,z:8};glider.beginTick(2);ice.beginTick(2);assert.equal(shared.speed,5);
 const iceId=ice.spawnEmitter({classId:42,min:[0,0,0],max:[0,0,0]});const gliderId=glider.spawnEmitter({classId:48,min:[0,0,0],max:[0,0,0]});assert.deepEqual(glider.audio,[]);
 ice.globals.jumpCooldown=23;assert.equal(glider.shared.ground.jumpCooldown,23);const saved=ice.capture();glider.shared.ground.jumpCooldown=0;ice.restore(saved);assert.equal(glider.shared.ground.jumpCooldown,23);
 shared.secondLoopSound='other';glider.remove(gliderId);assert.equal(shared.secondLoopSound,'other');ice.remove(iceId);assert.equal(shared.loopSound,null);assert.equal(shared.secondLoopSound,null);
});

test('selector samples every unsuspended physics tick even when animation does not advance',()=>{
 const model=read('../public/assets/models/objects/decha/output.bin.json'),record={name:'board',sourceOffset:1,visible:true,activatedTick:-1,model,definition:{'particle.class':'SNOWBOARD','particle.anims':'normal.gnd'},animation:{state:3,sourceSlot:3,sourceFrame:4,table:Array.from({length:15},()=>({motion:0}))}},calls=[];
 const selector=new NativeVehicleEffectEmitters({records:[record]},{spawn:r=>{calls.push(['spawn',r.position]);return 1;},update:(id,r)=>calls.push(['update',id,r.position]),remove:id=>calls.push(['remove',id]),sampleEmitter:()=>[[0,0,0],[3,0,0],[0,0,3]]});
 //Use the shipped numeric class mapping independently of its script spelling.
 selector.records.get(1).configuration.classId=35;selector.update(1);selector.update(2);record.visible=false;selector.update(3);assert.deepEqual(calls.map(x=>x[0]),['spawn','update','remove']);selector.update(3);assert.equal(calls.length,3);
});
