import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeCharacterParticleAttachments} from '../src/game/character-particle-attachments.js';
import {NativeEnemies,parseEnemyDefinition} from '../src/game/enemies.js';
import {NativeBallisticHazards} from '../src/game/ballistic-hazards.js';
import {NativeRandom} from '../src/game/pickups.js';
import {nativeEmitterFaces} from '../src/game/actor-anchors.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/character-particles-emulated.json',import.meta.url)));
const config={'particle class':'CLASS_SWIETLIK','particle anim':0,'emiter min':'-1,-2,-3','emiter max':'4,5,6','emiter param1':99,'emiter param2':0,'emiter param3':1,'emiter param4':2,'emiter color':'255,128,64'};
const normalized=r=>({position:r.position,min:r.min,max:r.max,parameters:[r.param1,r.param2,r.param3,r.param4],color:r.color,flags:r.flags});
for(const c of evidence.cases)test(`original character attachment trace: ${c.name}`,()=>{
 const actor={index:0,config,model:{motions:[]},motion:8,sourceMotion:3,blendFrames:4,sourceFrame:0},events=[];
 const fx=new NativeCharacterParticleAttachments({actors:[actor]}, {initialActive:false,
  vertices:(pose)=>{events.push({kind:'pose',motion:pose.motion,frame:pose.frame,indices:[3,5,7]});return c.native.vertices.map(v=>v.map(n=>n+Math.trunc(actor.sourceFrame)));},
  spawn:r=>{events.push({kind:'spawn',classId:r.classId,descriptor:normalized(r)});return 12;},
  update:(handle,r)=>events.push({kind:'update',handle,descriptor:normalized(r)}),remove:(handle,immediate)=>events.push({kind:'remove',handle,immediate:+immediate,journal:0})});
 for(const row of c.native.rows){events.length=0;actor.sourceFrame=row.frame+.75;
  if(row.command==='on')fx.on(0);else if(row.command==='off')fx.off(0);else if(row.command==='reset')fx.resetNative({resetActors:false});
  else if(row.command==='restore')fx.restore(fx.capture(),{nativeWorld:true});else fx.update(row.command==='quarter'?1:0);
  const r=fx.records.get(0);assert.deepEqual(events,row.events);assert.equal(+r.active,row.active);assert.equal(+r.pending,row.pending);assert.equal(r.handle??0xffffffff,row.handle);
 }
});

test('native motion/flags/state attachment gates and all wildcard preserve pending cancellation',()=>{
 const a={index:0,config,model:{motions:[]},motion:0,state:1,flags:3},calls=[];
 const fx=new NativeCharacterParticleAttachments({actors:[a]},{remove:(...args)=>calls.push(args)});
 fx.afterActor(a);assert.equal(fx.records.get(0).pending,true);a.motion=1;fx.afterActor(a);assert.equal(fx.records.get(0).active,false);assert.equal(calls.length,0);
 for(const state of [5,6,255]){a.motion=0;a.state=state;fx.afterActor(a);assert.equal(fx.records.get(0).active,false);}
 a.state=1;for(const flags of [0,1,2]){a.flags=flags;fx.afterActor(a);assert.equal(fx.records.get(0).active,false);}
 a.flags=3;a.motion=4;fx.records.get(0).animation=-2;fx.afterActor(a);assert.equal(fx.records.get(0).active,true);
});

test('all three shipped attachment models retain emitter triangles and drive existing class17 world pose',()=>{
 assert.equal(evidence.placementCount,34);assert.equal(evidence.placements.length,10);
 for(const {id}of evidence.configurations){
  const model=JSON.parse(fs.readFileSync(new URL(`../public/assets/models/charact/${id}/output.bin.json`,import.meta.url)));
  const cfg=parseEnemyDefinition(fs.readFileSync(new URL(`../public/assets/text/charact/${id}/enemy.def`,import.meta.url),'utf8'));
  assert.ok(nativeEmitterFaces(model).length);
  const a={index:0,name:id,config:cfg,model,motion:cfg['particle anim'],sourceMotion:0,frame:0,sourceFrame:0,state:1,flags:3,blendFrames:0,scale:1,yawIndex:17,position:{x:100,y:200,z:-300}};
  const groups=new NativeBallisticHazards({random:new NativeRandom(1),coordinateZ:-1});
  const fx=new NativeCharacterParticleAttachments({actors:[a],coordinateZ:-1},{spawn:r=>groups.spawnEmitter(r),update:(handle,r)=>Object.assign(groups.groups.get(handle).record,r),remove:(...args)=>groups.remove(...args)});
  fx.afterActor(a);fx.update(0);const r=fx.records.get(0),g=groups.groups.get(r.handle);assert.equal(g.record.classId,17);assert.equal(g.particles.length,1);
  assert.ok(g.record.position.every(Number.isFinite));const frozenBounds=structuredClone(g.bounds),old=g.record.position.slice();a.position.x+=100;fx.update(4);
  assert.ok(Math.abs(g.record.position[0]-old[0]-100)<.001);assert.deepEqual(g.bounds,frozenBounds,'native initial trail bounds stay fixed');
  a.flags&=~1;fx.afterActor(a);assert.equal(g.dying,true);assert.equal(r.active,false);
 }
});

test('enemy hook follows dispatch for out-of-range actors, and skips source frozen/zone-suppressed paths',()=>{
 const model={motions:[{name:'walk',frameCount:8}]},cfg={'anim walk':0,'anim walk speed':0,destroyable:1};
 const placement={id:'test',enabledWin:true,flags:0,position:[0,0,0],path:[[0,0,0]],angle:0,range:1,difficultyMask:2};
 const enemies=new NativeEnemies([placement],{models:{test:model},definitions:{test:cfg}}),a=enemies.actors[0],calls=[];
 enemies.characterParticles={afterActor:actor=>calls.push(actor.index)};const p={position:{x:10000,y:0,z:10000},health:100};
 enemies.update(p,{tick:0,culling:true,farClip:10});assert.deepEqual(calls,[0]);calls.length=0;
 enemies.update(p,{tick:1,freezeTicks:2,culling:true,farClip:10});assert.deepEqual(calls,[]);a.flags|=32;
 enemies.update(p,{tick:2,culling:true,farClip:10});assert.deepEqual(calls,[]);
});

test('full reset reenables configured attachments before initial scripts can cancel them',()=>{
 const actor={index:0,name:'firefly',config,model:{motions:[]}},removed=[];
 const fx=new NativeCharacterParticleAttachments({actors:[actor]},{remove:(...v)=>removed.push(v)});
 assert.equal(fx.records.get(0).pending,true);fx.off(0);assert.deepEqual(removed,[]);
 fx.resetNative();assert.equal(fx.records.get(0).active,true);assert.equal(fx.records.get(0).pending,true);assert.equal(fx.records.get(0).handle,null);
});
