import test from 'node:test';
import assert from 'node:assert/strict';
import * as THREE from 'three';
import {SceneEvents} from '../src/scene-events.js';
import {NativeLifecycle} from '../src/game/lifecycle.js';
import fs from 'node:fs';
import {ModelAnimation} from '../src/animation.js';
import {NativePickups} from '../src/game/pickups.js';

test('Level4 retry restores its nine real static proxies without selecting an absent motion',()=>{
  const level=JSON.parse(fs.readFileSync(new URL('../public/assets/scenes/level.04.json',import.meta.url))),actors=new Map(),staticMeshes=[];
  for(const proxy of level.proxies){
    const data=JSON.parse(fs.readFileSync(new URL(`../public/assets/models/objects/${proxy.model.toLowerCase()}/output.bin.json`,import.meta.url)));
    const geometry=new THREE.BufferGeometry();geometry.setAttribute('position',new THREE.Float32BufferAttribute(data.mesh.positions,3));
    const mesh=new THREE.Mesh(geometry),animation=new ModelAnimation(data,mesh);animation.apply();
    actors.set(proxy.name.toLowerCase(),{data,mesh,animation,flags:proxy.flags,frame:0,playing:false,reverse:false,complete:false});
    if(!data.motions.length)staticMeshes.push({mesh,positions:geometry.getAttribute('position').array.slice()});
  }
  assert.equal(staticMeshes.length,9);
  const scene={scene:new THREE.Scene(),sky:{object:{visible:true}},difficulty:2,proxyActors:actors,enemies:{random:{next:()=>0}},data:{zones:[],scripts:{particle:'',prog_ini:'',prog_run:''}},objectStates:{capture:()=>({}),restore:()=>{},apply:()=>{},get:()=>null}};
  scene.scene.background=new THREE.Color(0);const events=new SceneEvents(scene);
  let tick=0;const player={position:{x:0,y:0,z:0},yawUnits:0,tick:0,config:{},lives:1,coins:138,gloves:0,checkpoints:1,
    reset(position,yaw){this.position={...position};this.yawUnits=yaw;this.health=100;this.deathTicks=0;}};
  const pickups={items:[],freezeTicks:0,checkpoint:null,getCollectedWords:()=>[],applyCollectedState:()=>{}};
  const lifecycle=new NativeLifecycle(player,pickups,{sceneId:'level.04',captureWorld:()=>({tick,events:events.capture({mode:'native-world'})}),restoreWorld:(s,options)=>{tick=s.tick;events.restore(s.events,tick,options);},startWorld:()=>events.restart()});
  lifecycle.captureInitial();tick=player.tick=3812;pickups.checkpoint={world:lifecycle.captureCheckpoint()};
  for(const {mesh}of staticMeshes)mesh.visible=false;
  player.health=0;player.deathTicks=501;
  assert.equal(lifecycle.update()[0].type,'respawn');assert.equal(tick,3812);assert.equal(player.tick,3812);assert.equal(player.lives,0);assert.equal(player.health,100);assert.equal(player.coins,138);
  for(const {mesh,positions}of staticMeshes){assert.equal(mesh.visible,true);assert.deepEqual(mesh.geometry.getAttribute('position').array,positions);}
  for(const actor of actors.values()){actor.mesh.geometry.dispose();actor.mesh.material.dispose();}
});

test('authored billboard visibility survives native checkpoint load but resets on full retry and restores in component replay',()=>{
  let visible=[false,true];
  const scene={scene:new THREE.Scene(),sky:{object:{visible:true}},difficulty:2,proxyActors:new Map(),enemies:{random:{next:()=>0}},
    data:{zones:[],scripts:{particle:'',prog_ini:'',prog_run:''}},
    objectStates:{capture:()=>({}),restore:()=>{},apply:()=>{},get:()=>null},
    authoredBillboards:{capture:()=>visible.slice(),restore:v=>{visible=v.slice();},reset:()=>{visible=[true,true];}}};
  scene.scene.background=new THREE.Color(0);
  const events=new SceneEvents(scene),native=events.capture({mode:'native-world'}),replay=events.capture();
  assert.equal('authoredBillboards' in native,false);assert.deepEqual(replay.authoredBillboards,[false,true]);
  visible=[true,false];events.restore(native);assert.deepEqual(visible,[true,false]);
  events.restore(replay);assert.deepEqual(visible,[false,true]);
  events.restore(native,0,{reset:true});assert.deepEqual(visible,[true,true]);
  visible=[false,false];events.restart();assert.deepEqual(visible,[true,true]);
});

test('pickup popup singleton state is excluded from native checkpoint archive and cleared by full world reset',()=>{
  const scene={scene:new THREE.Scene(),sky:{object:{visible:true}},difficulty:2,proxyActors:new Map(),enemies:{random:{next:()=>0}},
    data:{zones:[],scripts:{particle:'',prog_ini:'',prog_run:''}},objectStates:{capture:()=>({}),restore:()=>{},apply:()=>{},get:()=>null}};
  scene.scene.background=new THREE.Color(0);const events=new SceneEvents(scene);
  events.pickupPopups.awardLife(50,[1,2,3],8);events.pickupPopups.revealRandom(8,[4,5,6],8);
  const native=events.capture({mode:'native-world'}),replay=events.capture();
  assert.equal('pickupPopups' in native,false);
  events.pickupPopups.revealRandom(3,[7,8,9],16);events.restore(native);assert.equal(events.pickupPopups.random.type,3);
  events.restore(replay);assert.equal(events.pickupPopups.random.type,12);assert.deepEqual(events.pickupPopups.life.position,[1,2,3]);
  events.restore(native,0,{reset:true});assert.deepEqual(events.pickupPopups.stateAt(8),{life:null,random:null});
  events.pickupPopups.revealRandom(5,[1,2,3],24);events.restart();assert.equal(events.pickupPopups.stateAt(24).random,null);
});

test('checkpoint archive restores the previous checkpoint graphic while the latest respawn anchor stays current',()=>{
  const scene={scene:new THREE.Scene(),sky:{object:{visible:true}},difficulty:2,proxyActors:new Map(),enemies:{random:{next:()=>0}},
    data:{zones:[],scripts:{particle:'',prog_ini:'',prog_run:''}},objectStates:{capture:()=>({}),restore:()=>{},apply:()=>{},get:()=>null}};
  scene.scene.background=new THREE.Color(0);const events=new SceneEvents(scene);
  const p={position:{x:0,y:10,z:0},yawUnits:0,tick:0,config:{},lives:3,coins:10,gloves:1,checkpoints:2,health:100,grounded:true,
    reset(position,yaw){this.position={...position};this.yawUnits=yaw;this.health=100;this.deathTicks=0;}};
  const pickups=scene.pickups=new NativePickups(p,[]),life=new NativeLifecycle(p,pickups,{sceneId:'level.09',captureWorld:()=>({events:events.capture({mode:'native-world'})}),restoreWorld:(s,options)=>events.restore(s.events,p.tick,options),startWorld:()=>events.restart()});
  life.captureInitial();
  const place=tick=>{p.tick=tick;return pickups.placeCheckpoint({tick,held:new Set(['checkpoint']),groundNormalY:1,sceneId:'level.09'},()=>life.captureCheckpoint());};
  assert.equal(place(100),true);assert.deepEqual(pickups.checkpointGraphic.position,[0,130,0]);
  assert.equal(pickups.checkpoint.world.world.events.checkpointGraphic,null);
  p.position={x:200,y:30,z:40};assert.equal(place(300),true);
  assert.deepEqual(pickups.checkpointGraphic.position,[200,150,40]);
  assert.deepEqual(pickups.checkpoint.world.world.events.checkpointGraphic.position,[0,130,0]);
  p.health=0;p.deathTicks=501;assert.equal(life.update()[0].type,'respawn');
  assert.deepEqual(p.position,{x:200,y:30,z:40});assert.equal(p.tick,300);assert.equal(p.lives,2);
  assert.deepEqual(pickups.checkpoint.position,p.position);assert.deepEqual(pickups.checkpointGraphic.position,[0,130,0]);
});

test('retry reconstructs initial effects, runs initial scripts, then rebuilds only archived named effects',()=>{
  const calls=[];
  const emitter=(name,active)=>`Emiter Class=CLASS_SMOKE\nEmiter Name=${name}\nEmiter Active=${active}\nEmiter Min=0,0,0\nEmiter Max=0,64,0\nEmiter Param1=2\nEmiter Param2=100`;
  const scene={scene:new THREE.Scene(),sky:{object:{visible:true}},difficulty:2,deferInitialEvents:true,
    proxyActors:new Map(),enemies:{random:{next:()=>0}},
    data:{zones:[],scripts:{particle:emitter('first',1)+'\n'+emitter('second',0),prog_ini:'p_second.vOn()',prog_run:''}},
    sounds:{play:()=>calls.push('electrical-loop'),reset:()=>calls.push('audio-reset'),startAutoPlay:()=>calls.push('autoplay')},
    objectStates:{capture:()=>({}),restore:()=>calls.push('objects'),apply:()=>{},get:()=>null}};
  scene.scene.background=new THREE.Color(0);
  const events=new SceneEvents(scene),spawn=events.ambient.spawnEmitter.bind(events.ambient);
  events.ambient.spawnEmitter=r=>{calls.push(r.name);return spawn(r);};
  const player={position:{x:0,y:0,z:0},yawUnits:0,tick:0,config:{},lives:3,coins:0,gloves:1,checkpoints:1,
    reset(position,yaw){calls.push('hero-reset');this.position={...position};this.yawUnits=yaw;this.health=100;this.deathTicks=0;}};
  const pickups={items:[],freezeTicks:0,checkpoint:null,getCollectedWords:()=>[],applyCollectedState:()=>{}};
  let tick=0;
  const life=new NativeLifecycle(player,pickups,{sceneId:'fixture',
    captureWorld:()=>({tick,events:events.capture({mode:'native-world'})}),
    restoreWorld:(s,options)=>{tick=s.tick;events.restore(s.events,tick,options);},startWorld:()=>events.restart()});
  life.captureInitial();events.start();
  assert.equal('random' in life.initial.world.events,false);
  assert.equal('particleScheduler' in life.initial.world.events,false);
  tick=player.tick=80;events.particles.off('first');
  pickups.checkpoint={world:life.captureCheckpoint()};
  events.ambient.spawnEmitter({...events.particles.get('second'),name:'unnamed'});
  events.electricity.jitterY[7]=19;
  events.environment.wind={x:8,y:9,z:10};
  calls.length=0;player.health=0;player.deathTicks=501;
  assert.equal(life.update()[0].type,'respawn');
  assert.deepEqual(calls,['audio-reset','electrical-loop','objects','autoplay','first','hero-reset','second','second','objects','hero-reset']);
  assert.equal(tick,80);assert.equal(player.tick,80);assert.equal(player.health,100);
  assert.equal(events.ambient.groups.size,1);
  assert.equal([...events.ambient.groups.values()][0].record.name,'second');
  assert.equal([...events.ambient.groups.values()][0].age,0);
  assert.equal(events.electricity.jitterY[7],19,'full reset and checkpoint load preserve renderer jitter');
  assert.deepEqual(events.environment.wind,{x:0,y:0,z:0},'full reset clears wind before checkpoint reconstruction');
  assert.equal(events.particleScheduler.lastSimulation,79);
  assert.equal(life.suspension.lastLoadTick,80);
});
