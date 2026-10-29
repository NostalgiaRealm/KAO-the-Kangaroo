import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';
import {NativeTeleportParticles} from '../src/game/teleport-particles.js';
import {NativeRandom} from '../src/game/pickups.js';import {EnemyRandom} from '../src/game/enemies.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/teleport-emulated.json',import.meta.url)));
for(const c of evidence.cases)test(`original x86 teleport: ${c.name}`,()=>{
 const random=new NativeRandom(c.seed??1),colorRandom=new EnemyRandom(c.colorSeed??0x8c016377),sounds=[],volumes=[];
 const manager=new NativeTeleportParticles({random,colorRandom,coordinateZ:1,sounds:{play:(...a)=>sounds.push(a),volume:(id,value)=>volumes.push(value),stop(){}}});manager.spawnEmitter(c.record);let step=0;
 for(const sample of c.native){while(step<sample.step){manager.stepGroup(0,step*4);step++;}const group=manager.groups.get(0);
  assert.equal(random.state,sample.randomState,`RNG at ${step}`);assert.equal(colorRandom.state,sample.colorState);assert.equal(!group,sample.dead);if(!group)continue;
  for(const key of ['age','counter','elapsed'])assert.equal(group[key],sample[key]);
  for(let i=0;i<8;i++)for(const[key,value]of Object.entries(sample.particles[i]))assert.deepEqual(group.particles[i][key],value,`${step}/${i}/${key}`);
  if(sample.light.radius!==undefined){assert.deepEqual(group.light.color,sample.light.color,`light color ${step}`);assert.equal(group.light.radius,sample.light.radius,`radius ${step}`);assert.equal(volumes.at(-1),sample.volume);}
 }
 assert.equal(sounds[0][0],'engine/teleport');assert.equal(sounds[0][2].near,c.native[0].sounds[0].near);assert.equal(sounds[0][2].far,c.native[0].sounds[0].far);
});

test('teleport checkpoint replay retains both RNG streams and ring materials are released',async()=>{
 const THREE=await import('three'),{createTeleportVisuals}=await import('../src/teleport-visuals.js'),random=new NativeRandom(1),colorRandom=new EnemyRandom(),manager=new NativeTeleportParticles({random,colorRandom});manager.spawnEmitter(evidence.cases[0].record);
 for(let tick=0;tick<100;tick++)manager.update(tick);const snapshot=manager.capture(),seed=random.state,colorSeed=colorRandom.state;
 for(let tick=100;tick<500;tick++)manager.update(tick);const expected=manager.capture(),end=random.state;manager.restore(snapshot);random.state=seed;colorRandom.state=colorSeed;
 for(let tick=100;tick<500;tick++){manager.update(tick);manager.update(tick);}assert.deepEqual(manager.capture(),expected);assert.equal(random.state,end);
 const calls=[],base=new THREE.Mesh(new THREE.BoxGeometry(1,1,1),new THREE.MeshBasicMaterial()),scene={scene:new THREE.Scene(),model:async path=>{calls.push(path);return {mesh:base};}};
 const visuals=await createTeleportVisuals(scene);visuals.update(manager);assert.deepEqual(calls,['particle/ring/ring.msh']);assert.equal(visuals.entries.size,8);
 const mesh=visuals.entries.get('0:0'),p=manager.groups.get(0).particles[0];assert.equal(mesh.geometry,base.geometry);assert.deepEqual(mesh.position.toArray(),[p.drawPosition[0],p.drawPosition[1],-p.drawPosition[2]]);assert.equal(mesh.material.blendSrc,THREE.OneFactor);assert.equal(mesh.material.opacity,(p.rgba>>>24)/255);
 const group=manager.groups.get(0);group.renderVisible=false;visuals.update(manager);assert.equal(mesh.visible,false);assert.equal(p.drawn,true);
 p.drawPosition[0]+=12;group.renderVisible=true;visuals.update(manager);assert.equal(mesh.visible,true);assert.equal(mesh.position.x,p.drawPosition[0]);p.drawn=false;visuals.update(manager);assert.equal(mesh.visible,false);
 let disposed=0;for(const m of visuals.entries.values())m.material.addEventListener('dispose',()=>disposed++);manager.remove(0);visuals.update(manager);assert.equal(disposed,8);assert.equal(scene.scene.children.length,0);visuals.dispose();base.geometry.dispose();base.material.dispose();
});

test('teleport descriptor mask4 reaches actual ring command views and draws both faces once',async()=>{
 const THREE=await import('three'),{createTeleportVisuals}=await import('../src/teleport-visuals.js'),{createNativeModelDrawViews,cloneNativeModelDrawViews}=await import('../src/model-draw.js');
 const data=JSON.parse(fs.readFileSync(new URL('../public/assets/models/particle/ring/ring.msh.json',import.meta.url))),geometry=new THREE.BufferGeometry();
 geometry.setAttribute('position',new THREE.Float32BufferAttribute(data.mesh.positions,3));geometry.setAttribute('uv',new THREE.Float32BufferAttribute(data.mesh.uvs,2));geometry.setIndex(data.mesh.indices);
 const base=new THREE.Mesh(geometry,new THREE.MeshBasicMaterial({side:THREE.DoubleSide})),source=createNativeModelDrawViews(base,data).attach(),modelDraws=new Map([[base,source]]);
 const scene={scene:new THREE.Scene(),model:async()=>({mesh:base,data}),cloneModelDraw(a,b){const draw=cloneNativeModelDrawViews(a,b);modelDraws.set(b,draw);return draw;},removeModelDraw(mesh){modelDraws.get(mesh)?.dispose();modelDraws.delete(mesh);}};
 const sample=evidence.cases[0].native.find(row=>row.step===1),particles=sample.particles.map((p,id)=>({...structuredClone(p),id,drawn:true}));
 assert.ok(particles.every(p=>p.drawFlags===5));const manager={coordinateZ:-1,groups:new Map([[0,{id:0,renderSlot:0,particles}]])},visuals=await createTeleportVisuals(scene);
 const update=()=>{visuals.update(manager);for(const draw of modelDraws.values())draw.update();scene.scene.updateMatrixWorld(true);};update();
 for(const [key,mesh]of visuals.entries)for(const entry of modelDraws.get(mesh).views){assert.equal(entry.material.side,THREE.DoubleSide,key);assert.equal(entry.material.forceSinglePass,true);assert.equal(entry.material.depthWrite,false);assert.equal(entry.material.depthTest,true);assert.equal(entry.material.blendSrc,THREE.OneFactor);assert.equal(entry.material.blendDst,THREE.OneFactor);assert.equal(entry.material.alphaTest,0);}
 for(const entry of source.views)assert.equal(entry.material.side,THREE.FrontSide);
 const mesh=visuals.entries.get('0:0'),view=modelDraws.get(mesh).views[0].mesh,position=view.geometry.getAttribute('position'),indices=view.geometry.index;
 const vertices=[0,1,2].map(i=>new THREE.Vector3().fromBufferAttribute(position,indices.getX(i)).applyMatrix4(view.matrixWorld)),center=vertices.reduce((sum,v)=>sum.add(v),new THREE.Vector3()).multiplyScalar(1/3),normal=new THREE.Triangle(...vertices).getNormal(new THREE.Vector3());
 const faces=()=>[1,-1].map(sign=>{const ray=new THREE.Raycaster(center.clone().addScaledVector(normal,sign),normal.clone().multiplyScalar(-sign),0,2);ray.layers.mask=view.layers.mask;return ray.intersectObject(view,false).length>0;});
 assert.deepEqual(faces(),[true,true]);particles[0].drawFlags&=~4;update();assert.equal(view.material.side,THREE.FrontSide);assert.equal(faces().filter(Boolean).length,1);
 particles[0].drawFlags|=4;update();assert.deepEqual(faces(),[true,true]);assert.equal(view.material.forceSinglePass,true);
 visuals.dispose();assert.equal(modelDraws.size,1);source.dispose();geometry.dispose();base.material.dispose();
});
