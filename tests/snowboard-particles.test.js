import test from 'node:test';import assert from 'node:assert/strict';
import {NativeSnowboardParticles,snowboardRibbonTriangles}from'../src/game/snowboard-particles.js';import{NativeParticleScheduler}from'../src/game/particle-scheduler.js';import{NativeRandom}from'../src/game/pickups.js';import{compareSnowboardParticles}from'../tools/compare_snowboard_particles.mjs';
const record={classId:42,min:[0,0,0],max:[0,0,0]},player=()=>({position:{x:100,y:4,z:200},yawUnits:33051});
test('original42 constructor, spray, ground/audio helper, ribbon and UVs match627 captured snapshots',()=>{const result=compareSnowboardParticles();assert.deepEqual(result.errors,[]);assert.deepEqual(result.maxErrors,{});assert.equal(result.samples,627);assert.equal(result.vertices,63240);});
test('snowboard fast group runs every physics tick, freezes while suspended and restores complete shared state',()=>{
 const p=player(),random=new NativeRandom(41),pool=new NativeParticleScheduler(),manager=pool.register('snowboard',new NativeSnowboardParticles({random,getPlayer:()=>p,floorAt:()=>({y:4})})),id=manager.spawnEmitter(record);
 for(let tick=0;tick<24;tick++){p.position.x+=1.25;pool.updateSimulation(tick,p);}assert.equal(manager.groups.get(id).age,24);const state=manager.capture(),slots=pool.capture(),seed=random.state,start=p.position.x;
 for(let tick=24;tick<100;tick++){p.position.x+=1.25;pool.updateSimulation(tick,p);}const expected=manager.capture(),expectedSeed=random.state;
 manager.restore(state);pool.restore(slots);random.state=seed;p.position.x=start;for(let tick=24;tick<100;tick++){p.position.x+=1.25;pool.updateSimulation(tick,p);pool.updateSimulation(tick,p);}assert.deepEqual(manager.capture(),expected);assert.equal(random.state,expectedSeed);
 for(let tick=100;tick<108;tick++)pool.updateSimulation(tick,p,null,{suspended:true});assert.equal(manager.groups.get(id).age,100);assert.equal(pool.slots[0].fast,true);assert.equal(pool.slots[0].whileSuspended,false);
});
test('snowboard sounds use source global loop, spatial updates and immediate removal',()=>{
 const p=player(),calls=[],sounds={play:(...args)=>calls.push(['play',...args]),move:(...args)=>calls.push(['move',...args]),volume:(...args)=>calls.push(['volume',...args]),stop:(...args)=>calls.push(['stop',...args])},manager=new NativeSnowboardParticles({random:new NativeRandom(1),getPlayer:()=>p,floorAt:()=>({y:4}),sounds,getTick:()=>20}),id=manager.spawnEmitter(record);manager.beginTick();manager.stepGroup(id);manager.remove(id);
 assert.equal(calls[0][1],'engine/snowbord');assert.deepEqual(calls[1],['play','engine/snowbl',20,{}]);assert.equal(calls.at(-1)[0],'stop');assert.ok(calls.some(c=>c[0]==='move'&&c[1]==='snowboard:loop'));assert.equal(manager.loopSound,null);
});
test('ribbon and spray render original alpha textures and UVs, reflect nativeZ and dispose resources',async()=>{
 const THREE=await import('three'),{createSnowboardParticleVisuals}=await import('../src/snowboard-particle-visuals.js'),textures=[],scene={scene:new THREE.Scene(),camera:new THREE.PerspectiveCamera(),texture:async url=>{textures.push(url);return new THREE.Texture();}},p=player(),manager=new NativeSnowboardParticles({random:new NativeRandom(1),getPlayer:()=>p,floorAt:()=>({y:4})});manager.spawnEmitter(record);for(let tick=0;tick<30;tick++){p.position.x++;manager.update(tick);}
 const visuals=await createSnowboardParticleVisuals(scene);visuals.update(manager);assert.deepEqual(textures,['/assets/images/particle/snowmark.bmp.alpha.png','/assets/images/particle/snowbord.tga.png']);
 const e=visuals.entries.get(0),g=manager.groups.get(0),tri=snowboardRibbonTriangles()[0];assert.equal(e.mesh.visible,true);assert.deepEqual([...e.geometry.getAttribute('position').array].slice(0,9),tri.vertices.flatMap(i=>{const v=g.particles[0].vertices[i];return[v[0],v[1],-v[2]];}));assert.deepEqual([...e.geometry.getAttribute('uv').array].slice(0,6),tri.uv.flatMap(v=>[v[0]/256,1-v[1]/256]));
 for(const material of[e.material,visuals.spray.entries.get(0).material]){assert.equal(material.blendSrc,THREE.SrcAlphaFactor);assert.equal(material.blendDst,THREE.OneMinusSrcAlphaFactor);assert.equal(material.depthWrite,false);assert.equal(material.fog,true);}
 let disposed=0;for(const entry of[...visuals.entries.values(),...visuals.spray.entries.values()])for(const resource of[entry.geometry,entry.material])resource.addEventListener('dispose',()=>disposed++);
 manager.remove(0);visuals.update(manager);assert.equal(disposed,4);assert.equal(scene.scene.children.length,0);visuals.dispose();
});
