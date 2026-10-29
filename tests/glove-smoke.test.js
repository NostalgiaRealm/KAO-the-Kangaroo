import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeGloveSmokeParticles} from '../src/game/glove-smoke-particles.js';
import {NativeRandom} from '../src/game/pickups.js';
import {NativeParticleScheduler} from '../src/game/particle-scheduler.js';
import {NativeCombat} from '../src/game/combat.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/glove-smoke-emulated.json',import.meta.url)));
function setup(c){
 const random=new NativeRandom(c.seed??1),audio=[],effects=[],hero=c.hero||[20,30,-40],player={position:{x:hero[0],y:hero[1],z:hero[2]},coordinateZ:1};
 const fx=new NativeGloveSmokeParticles({random,coordinateZ:1,getPlayer:()=>player,spawn:r=>effects.push(r),sounds:{play:(sample,tick,o={})=>audio.push({sample,position:o.position||null,near:o.near||0,far:o.far||0})}});
 fx.moveGlove(c.glove||[100,200,-300]);fx.spawnEmitter({classId:c.classId,position:c.position});return{fx,random,audio,effects,player};
}
for(const c of evidence.cases)test(`original glove/run smoke sequence: ${c.name}`,()=>{
 const {fx,random,audio,effects}=setup(c);let step=0;
 for(const n of c.native.samples){
  while(step<n.step){if(step===c.finishAt)fx.groups.get(0).record.flags=c.finishFlag??1;
   step++;fx.moveGlove((c.glove||[100,200,-300]).map((v,k)=>v+(c.gloveVelocity||[3,2,-1])[k]*step));fx.stepGroup(0);}
  const g=fx.groups.get(0);assert.equal(!!g,n.alive,`step${step} alive`);assert.equal(random.state,n.randomState,`step${step} RNG`);
  if(g){
   assert.equal(g.age,n.age);assert.equal(g.counter,n.counter);assert.equal(g.record.flags,n.flags);assert.deepEqual(g.record.position,n.recordPosition);
   assert.equal(g.particles.length,n.particles.length);
   for(let i=0;i<g.particles.length;i++)for(const key of Object.keys(n.particles[i]))assert.deepEqual(g.particles[i][key],n.particles[i][key],`${step}/${i}/${key}`);
   assert.deepEqual(g.light||{},n.light);
  }
  if(n.sounds.length)assert.deepEqual(audio.splice(0),n.sounds);
  if(n.effects.length)assert.deepEqual(effects.splice(0).map(({position,...r})=>r),n.effects);
 }
});

test('477610 RunAni six-smoke limit, source animation, literal index2 reset and suspension independence',()=>{
 for(const c of evidence.producer){
  const player={enabled:!!c.enabled,position:{x:10,y:20,z:30},sourceAnimation:c.animation,animation:8,config:{RunAni:7},motions:new Map(Array.from({length:9},(_,i)=>[String(i),{}]))};
  const fx=new NativeGloveSmokeParticles({random:new NativeRandom(1),getPlayer:()=>player});fx.runSmokeCount=c.count;
  //477610's caller selects four-tick batches. Direct evidence also captures
  // internal producer conditions on non-batch ticks, which are unreachable.
  if(c.tick&3)continue;
  fx.afterSimulationBatch(c.tick,player);assert.equal(fx.runSmokeCount,c.afterCount,JSON.stringify(c));
  assert.equal(fx.groups.size,c.spawns.length);for(const event of c.spawns)assert.equal(event.classId,51);
 }
});

test('pool clears groups but preserves source run counter/glove position; explicit replay restores all',()=>{
 const {fx,random}=setup(evidence.cases[0]),pool=new NativeParticleScheduler();pool.register('glove',fx);pool.allocate('glove',0,49);
 fx.runSmokeCount=5;fx.moveGlove([20,30,40]);fx.stepGroup(0);const saved=fx.capture(),seed=random.state;
 fx.finishGlove(0,'blocked');fx.stepGroup(0);fx.restore(saved);random.state=seed;assert.deepEqual(fx.capture(),saved);
 pool.clearNative(120);assert.equal(fx.groups.size,0);assert.equal(fx.runSmokeCount,5);assert.deepEqual(fx.glovePosition,[20,30,40]);
 const id=fx.startGlove();assert.deepEqual(fx.groups.get(id).particles[0].position,[20,30,40]);
 assert.deepEqual(pool.slots[0],{name:'glove',id,classId:49,phase:'simulation',fast:false,always:false,whileSuspended:false,renderSlot:0,lightHandles:[0]});
});

test('process-owned glove position/run count survives scene replacement without carrying live groups',()=>{
 const sharedState={},random=new NativeRandom(1),a=new NativeGloveSmokeParticles({sharedState,random});
 a.moveGlove([345,-67,890]);a.runSmokeCount=6;a.startGlove();
 const b=new NativeGloveSmokeParticles({sharedState,random});
 assert.equal(b.groups.size,0);assert.equal(b.runSmokeCount,6);assert.deepEqual(b.glovePosition,[345,-67,890]);
 const handle=b.startGlove();assert.deepEqual(b.groups.get(handle).record.position,[345,-67,890]);
 const saved=b.capture();b.moveGlove([1,2,3]);b.runSmokeCount=0;b.restore(saved);
 assert.equal(b.sharedState,sharedState);assert.equal(a.runSmokeCount,6);assert.deepEqual(a.glovePosition,[345,-67,890]);
 const fresh=new NativeGloveSmokeParticles();assert.deepEqual(fresh.glovePosition,[0,0,0]);assert.equal(fresh.runSmokeCount,0);
});

test('original clear/init/rebuild/reset/unload entries preserve globals while enemy reset reseeds its separate stream',()=>{
 const audit=JSON.parse(fs.readFileSync(new URL('../evidence/native/glove-global-lifetime-emulated.json',import.meta.url)));
 assert.equal(audit.lifecycle.length,6);
 for(const row of audit.lifecycle){assert.deepEqual(row.glovePosition,[345,-67,890],row.name);assert.equal(row.runSmokeCount,5,row.name);assert.deepEqual(row.writes,[],row.name);}
 assert.equal(audit.lifecycle.at(-1).enemyRandomState,0x8c016377);
 assert.ok(audit.references.some(r=>r.address==='00466669'));assert.ok(audit.references.some(r=>r.address==='00477927'));
});

test('original launch/flight/impact branches preserve delayed trail completion and native XYZ',()=>{
 for(const n of evidence.gloveProducers){
  const p={position:{x:10,y:20,z:-30},coordinateZ:-1,yawUnits:49152,config:{Attack3PosX:0,Attack3PosY:0,Attack3PosZ:0},gloveInFlight:true};
  const target={position:{x:300,y:0,z:-700},bounds:[-1,150,-1,1,150,1],state:1,flags:3,destroyable:true};
  const fx=new NativeGloveSmokeParticles({random:new NativeRandom(1),getPlayer:()=>p});fx.moveGlove([100,200,300]);
  const combat=new NativeCombat(p,[target],{gloveParticles:fx,projectileBlocked:()=>n.reason==='blocked'});combat.launch(target);
  const g=fx.groups.get(combat.projectile.trailHandle),spawn=n.events[0];assert.deepEqual(g.record.position,spawn.position);assert.equal(g.record.flags,spawn.flags);
  combat.projectile.duration=40;combat.projectile.tick=n.reason==='hit'?41:0;if(n.reason==='lost-target')target.flags=0;
  combat.updateProjectile();assert.deepEqual(fx.glovePosition,n.glovePosition);assert.equal(!!combat.projectile,!!n.active);
  const finish=n.events.find(e=>e.kind==='finish');if(finish){assert.equal(g.record.flags,finish.flags);assert.deepEqual(g.record.position,finish.position);}
  assert.equal(fx.groups.size,1,'trail drains in its next scheduled update, not at flight completion');
  if(n.reason==='hit')assert.equal(target.state,6);
  combat.reset();assert.equal(fx.groups.size,1,'60600 reset does not run the flight completion callback');
 }
});

test('glove and run-smoke renderer uses original textures, native centers, visibility and disposal',async()=>{
 const THREE=await import('three'),{createGloveSmokeVisuals}=await import('../src/glove-smoke-visuals.js'),urls=[];
 const scene={scene:new THREE.Scene(),camera:new THREE.PerspectiveCamera(),texture:async url=>{urls.push(url);return new THREE.Texture();}};
 const visuals=await createGloveSmokeVisuals(scene),{fx}=setup(evidence.cases[0]);fx.coordinateZ=-1;fx.stepGroup(0);visuals.update(fx);
 assert.deepEqual(urls,['/assets/images/particle/quake.bmp.png','/assets/images/particle/smoke1.bmp.png']);
 const e=visuals.entries.get(0),p=fx.groups.get(0).particles[0],a=e.geometry.getAttribute('position').array;
 assert.equal(e.geometry.drawRange.count,6);assert.equal(e.material.blendSrc,THREE.OneFactor);assert.equal(e.material.blendDst,THREE.OneFactor);assert.equal(e.material.depthWrite,false);
 for(let k=0;k<3;k++)assert.ok(Math.abs((a[k]+a[k+6])/2-p.drawPosition[k]*(k===2?-1:1))<1e-5);
 fx.groups.get(0).renderVisible=false;visuals.update(fx);assert.equal(e.mesh.visible,false);fx.groups.get(0).renderVisible=true;visuals.update(fx);assert.equal(e.mesh.visible,true);
 fx.remove(0);visuals.update(fx);assert.equal(visuals.entries.size,0);visuals.dispose();assert.equal(scene.scene.children.length,0);
});
