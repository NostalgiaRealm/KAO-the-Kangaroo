import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';
import{NativeDeathAngel,nativePlayerOpacity,advanceDeadBodyRoot}from'../src/game/death-angel.js';
import{NativeSoundEvents}from'../src/game/sound-events.js';
const read=path=>JSON.parse(fs.readFileSync(new URL(path,import.meta.url))),evidence=read('../evidence/native/death-angel-emulated.json'),model=read('../public/assets/models/charact/angel/output.bin.json'),hero=read('../public/assets/models/charact/denis.win/output.bin.json');
const vec=p=>[p.x,p.y,p.z],obj=p=>({x:p[0],y:p[1],z:p[2]});
function player(c={}){return {position:obj(c.position||[0,0,0]),yawUnits:c.yaw||0,pitchUnits:0,rollUnits:0,coordinateZ:1,health:0,deathTicks:0,tick:0,phase:0,quarterStep:true,lastDamageTick:-248,config:{AngelLoopStart:30,AngelCameraRotTime:180,NoHurtTime:62,DeathAni:'falldie'},motions:new Map(hero.motions.map(m=>[m.name,m])),sourceAnimation:'falldie',animation:'falldie',sourceFrame:0,targetFrame:0,blendFrames:0,blendProgress:0,rootScale:0,...c};}
//The harness labelled every 49f840 call 'stop' (emulate_death_angel.py:31). 49f840 only
//stores the emitter completion link (49f85d); playback continues (animation-sound-overlap).
for(const c of evidence.sequences)test(`original angel activation/root/alpha/draw/sound sequence: ${c.name}`,()=>{
 const p=player({position:obj(c.position),pitchUnits:c.angles[0],yawUnits:c.angles[1],rollUnits:c.angles[2],deathMode:c.mode}),sounds=new NativeSoundEvents([{source:'waves.win/charact/aniolek.wav',url:'/original/aniolek.wav',duration:10000}]),angel=new NativeDeathAngel(p,model,{sounds});
 for(const n of c.native){p.tick=n.tick;p.phase=n.tick&3;p.quarterStep=!(n.tick&3);angel.beforePlayerTick(p.tick);p.deathTicks++;p.tick++;const state=angel.afterPlayerTick(n.tick),calls=sounds.drain();
  assert.equal(angel.active,n.active,`${n.tick} active`);assert.equal(angel.frame,n.frame,`${n.tick} frame`);assert.deepEqual(vec(angel.position),n.position,`${n.tick} position`);assert.deepEqual(angel.angles,n.angles);assert.equal(angel.cameraAngleUnits,n.cameraAngle,`${n.tick} camera`);
  assert.equal(state.heroAlpha,n.presentation.heroAlpha,`${n.tick} hero alpha`);assert.equal(state.angelAlpha,n.presentation.angelAlpha,`${n.tick} angel alpha`);
  if(n.presentation.draws.length){const [pose,draw]=n.presentation.draws;assert.equal(state.frame,pose.sourceFrame);assert.equal(state.nextFrame,pose.targetFrame);assert.equal(state.weight,pose.weight);assert.equal(draw.typeWord,0x12);assert.deepEqual(draw.angles,[0,0,state.yawUnits]);assert.deepEqual(draw.position,vec(state.position));}
  assert.deepEqual(calls.map(s=>s.type==='play'?{type:'play',sample:s.sample,position:s.position,near:s.near,far:s.far}:s.type==='stop'?{type:'stop'}:{type:'move',position:s.position,near:0,far:100000}),n.presentation.sounds.filter(s=>s.type!=='stop').map(({cue,...s})=>s),`${n.tick} sound events`);
 }
});
test('original33 presentation cases preserve hurt ramps, hidden body modes, loop seams and render-pass gate',()=>{
 for(const c of evidence.presentationCases){const state=nativePlayerOpacity({...c,noHurtTime:62,deathFrames:41,deathMode:c.mode});assert.equal(state.heroAlpha,c.native.heroAlpha,JSON.stringify(c));assert.equal(state.angelAlpha,c.native.angelAlpha,JSON.stringify(c));
  const p=player({deathMode:c.mode}),a=new NativeDeathAngel(p,model);a.active=!!c.active;a.frame=c.frame;a.quarter=c.quarter;a.position={x:123.25,y:456.5,z:-789.75};a.angles=[512,40000,1024];a.presentation=state;
  const v=a.visualState,pose=c.native.draws.find(d=>d.type==='pose');if(pose){assert.equal(v.frame,pose.sourceFrame);assert.equal(v.nextFrame,pose.targetFrame);assert.equal(v.weight,pose.weight);}else assert.ok(!c.active||!state.angelAlpha||c.pass===1);
 }
});
test('ordinary dead body root matches32 original4644c0 calls before angel activation',()=>{
 for(const c of evidence.bodyRootCases){const p=player({position:obj(c.position),sourceAnimation:c.source,animation:c.target,sourceFrame:c.sourceFrame,targetFrame:c.targetFrame,blendFrames:c.blend,blendProgress:c.progress,rootScale:c.rootScale,yawUnits:c.yaw});advanceDeadBodyRoot(p,c.quarter);assert.deepEqual(vec(p.position),c.native,JSON.stringify(c));}
});
test('angel reset preserves sound observer history and saved inactive fields; replay has no extra sounds',()=>{
 const p=player(),calls=[],sounds={animation:(...a)=>calls.push(a)},a=new NativeDeathAngel(p,model,{sounds});
 p.deathTicks=165;a.afterPlayerTick(164);for(let t=165;t<250;t++){p.phase=t&3;p.quarterStep=!(t&3);a.beforePlayerTick(t);p.deathTicks++;a.afterPlayerTick(t);}const saved=a.capture();const expected=[];
 for(let t=250;t<280;t++){p.phase=t&3;p.quarterStep=!(t&3);a.beforePlayerTick(t);p.deathTicks++;a.afterPlayerTick(t);expected.push(a.capture());}
 a.restore(saved);p.deathTicks=250;for(let t=250;t<280;t++){p.phase=t&3;p.quarterStep=!(t&3);a.beforePlayerTick(t);p.deathTicks++;a.afterPlayerTick(t);assert.deepEqual(a.capture(),expected[t-250]);}
 const count=calls.length,previous=a.capture();a.reset();assert.equal(calls.length,count);assert.equal(a.active,false);assert.equal(p.deathMode,0);assert.equal(a.frame,previous.frame);assert.deepEqual(a.position,previous.position);assert.equal(a.visualState.heroAlpha,255);
});
test('angel renders original keys, native saved yaw and alpha, without reflected-pass duplicate or stale resources',async()=>{
 const THREE=await import('three'),{ModelAnimation}=await import('../src/animation.js'),{createDeathAngelVisuals}=await import('../src/death-angel-visuals.js'),scene={scene:new THREE.Scene(),animations:[],lighting:[],resources:new Set(),paths:[]};
 scene.model=async path=>{scene.paths.push(path);const geometry=new THREE.BufferGeometry();geometry.setAttribute('position',new THREE.Float32BufferAttribute(model.mesh.positions,3));const mesh=new THREE.Mesh(geometry,new THREE.MeshBasicMaterial({alphaTest:.5})),animation=new ModelAnimation(model,mesh);scene.animations.push(animation);scene.resources.add(geometry);scene.resources.add(mesh.material);return{mesh,animation,data:model};};
 scene.lightModel=o=>scene.lighting.push({mesh:o.mesh,light:{dispose(){this.disposed=true;}}});
 const p=player({position:{x:10,y:20,z:30},coordinateZ:-1,yawUnits:4660}),visuals=await createDeathAngelVisuals(scene,p),a=visuals.controller,body=new THREE.Mesh(new THREE.BufferGeometry(),new THREE.MeshBasicMaterial());
 assert.deepEqual(scene.paths,['charact/angel/output.bin']);visuals.update(body);assert.equal(visuals.object.mesh.visible,false);assert.equal(body.visible,true);
 p.deathTicks=165;a.afterPlayerTick(164);a.frame=88;a.quarter=3;a.presentation.angelAlpha=128;a.presentation.heroAlpha=167;const state=visuals.update(body),mesh=visuals.object.mesh;
 assert.equal(mesh.visible,true);assert.equal(mesh.material.opacity,128/255);assert.equal(mesh.material.alphaTest,0);assert.equal(mesh.rotation.y,-(4660&~7)*Math.PI/32768);assert.deepEqual(mesh.position.toArray(),[10,20,30]);assert.equal(body.material.opacity,167/255);assert.equal(body.material.transparent,true);assert.equal(state.nextFrame,30);assert.equal(state.weight,.75);
 const expected=new Float32Array(visuals.object.animation.vertices);visuals.object.animation.blend('#0',88,'#0',30,.75);assert.deepEqual(visuals.object.animation.vertices,expected);
 visuals.update(body,{pass:1});assert.equal(mesh.visible,false);visuals.update(body);assert.equal(mesh.visible,true);
 a.presentation.angelAlpha=0;visuals.update(body);assert.equal(mesh.visible,false);a.presentation.angelAlpha=128;a.presentation.heroAlpha=0;visuals.update(body);assert.equal(mesh.visible,true);assert.equal(body.visible,false);
 a.reset();visuals.update(body);assert.equal(body.visible,true);assert.equal(body.material.opacity,1);assert.equal(body.material.transparent,false);assert.equal(mesh.visible,false);
 visuals.dispose();visuals.dispose();assert.equal(scene.scene.children.length,0);assert.equal(scene.resources.size,0);assert.equal(scene.animations.length,0);assert.equal(scene.lighting.length,0);
});
test('angel construction cancellation releases the model and animation',async()=>{
 const THREE=await import('three'),{createDeathAngelVisuals}=await import('../src/death-angel-visuals.js'),controller=new AbortController(),scene={scene:new THREE.Scene(),animations:[],resources:new Set()};scene.model=async()=>{const mesh=new THREE.Mesh(new THREE.BufferGeometry(),new THREE.MeshBasicMaterial()),animation={};scene.resources.add(mesh.geometry);scene.resources.add(mesh.material);scene.animations.push(animation);controller.abort();return{mesh,animation,data:model};};
 await assert.rejects(createDeathAngelVisuals(scene,player(),{signal:controller.signal}),{name:'AbortError'});assert.equal(scene.resources.size,0);assert.equal(scene.animations.length,0);
});
