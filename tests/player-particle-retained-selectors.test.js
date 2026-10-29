import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativePlayerParticles} from '../src/game/player-particles.js';
import {NativeRandom} from '../src/game/pickups.js';

const read=p=>JSON.parse(fs.readFileSync(new URL(p,import.meta.url)));
const original=read('../evidence/native/footprint-retained-consumer-original-before-20261026.json');
const hero=read('../public/assets/models/charact/denis.win/output.bin.json');
const text=fs.readFileSync(new URL('../public/assets/text/charact/denis.win/anim3.def',import.meta.url),'utf8');
const config=Object.fromEntries([...text.matchAll(/^(\w+)\s*=\s*([^;\r\n]+)/gm)].map(m=>[m[1],m[2].trim()]));
const motions=new Map(hero.motions.map(m=>[m.name.toLowerCase(),m]));
const names=[...motions.keys()],id=name=>names.indexOf(name);
const playerFor=s=>({motions,config,sourceAnimation:s.sourceAnimation,sourceFrame:s.sourceFrame,
  animation:s.animation,targetFrame:s.targetFrame,completedDraw:structuredClone(s.completedDraw),
  position:{x:s.positionNative[0],y:s.positionNative[1],z:-s.positionNative[2]},coordinateZ:-1,yawUnits:s.yawUnits});

test('retained body selectors reproduce all192 original41/44 captured-child reads without child aging',()=>{
  assert.equal(original.status,'complete');assert.deepEqual(original.failures,[]);
  let samples=0,children=0;
  for(const c of original.cases){
    let player=null,spawns=[];
    const random=new NativeRandom(1),manager=new NativePlayerParticles({random,getPlayer:()=>player,coordinateZ:-1});
    const spawn=manager.spawnEmitter.bind(manager);
    // Match the original probe's explicit leaf boundary: active descriptors
    // permit renewal; child geometry, lifetime and scheduler are not executed.
    manager.spawnEmitter=record=>{
      if(record.classId===41||record.classId===44)return spawn(record);
      assert.ok([40,43].includes(record.classId));
      const childId=manager.nextId++,r={param1:0,param2:0,param3:0,param4:0,flags:0,...structuredClone(record)};
      assert.ok(childId<66);
      const defined={classId:r.classId,position:r.min.slice()};
      if(r.classId===40){defined.param1=r.param1;defined.liveYawInput=player.yawUnits;}
      else defined.velocity=r.velocity.slice();
      spawns.push(defined);manager.groups.set(childId,{id:childId,slot:childId,record:r,life:r.param1});return childId;
    };
    const controllers=c.controllers.map(g=>({classId:g.classId,id:manager.spawnEmitter(g.record)}));
    const foot=manager.groups.get(controllers[0].id),breath=manager.groups.get(controllers[1].id);
    const latch=()=>({previousAnimation:manager.previousAnimation,previousFootFrame:manager.previousFootFrame,
      previousFootPosition:manager.previousFootPosition.slice(),handles:foot.handles.slice(),breathAge:breath.age,randomState:random.state});
    for(const row of c.rows){
      const s=row.input,keys=s.completedDraw;player=playerFor(s);spawns=[];
      const label=`${c.scene}/${c.branch}/${row.tick}`;
      assert.deepEqual(manager.state(),{source:id(keys.sourceAnimation),sourceFrame:keys.sourceFrame,
        target:id(keys.animation),targetFrame:keys.targetFrame,position:s.positionNative,yaw:s.yawUnits,
        animations:['RunAni','RStrafeAni','LStrafeAni','BackAni'].map(k=>id(config[k].toLowerCase())),ready:id(config.ReadyAni.toLowerCase())},label);
      assert.deepEqual(latch(),row.latchesBefore,label+' before');
      for(const g of controllers)manager.stepGroup(g.id,row.tick,player);
      assert.deepEqual(spawns,row.spawns.map(s=>s.defined),label+' captured child fields');
      assert.deepEqual(latch(),row.latchesAfter,label+' after');assert.deepEqual(manager.errors,[]);
      samples++;children+=spawns.length;
    }
  }
  assert.equal(samples,192);assert.equal(children,24);
});

test('absent or null completedDraw keeps live fallback and ignores retryDraw',()=>{
  for(const withNull of[false,true]){
    const player={motions,config,sourceAnimation:'stop',sourceFrame:3,animation:'run',targetFrame:7,
      position:{x:2,y:3,z:4},yawUnits:1234,retryDraw:{sourceAnimation:'back',sourceFrame:9,animation:'strl',targetFrame:0}};
    if(withNull)player.completedDraw=null;
    const manager=new NativePlayerParticles({player,coordinateZ:-1});
    assert.deepEqual(manager.state(),{source:id('stop'),sourceFrame:3,target:id('run'),targetFrame:7,
      position:[2,3,-4],yaw:1234,animations:['run','strr','strl','back'].map(id),ready:id('stop')});
  }
  assert.equal(new NativePlayerParticles().state(),null);
});

test('retained animation keys leave live placement, yaw and configuration ownership unchanged',()=>{
  for(const coordinateZ of[-1,1]){
    const player={motions,config,sourceAnimation:'falldie',sourceFrame:4,animation:'falldie',targetFrame:5,
      position:{x:123,y:456,z:789},coordinateZ,yawUnits:50000,
      completedDraw:{sourceAnimation:'run',sourceFrame:7,animation:'back',targetFrame:0,
        position:{x:-1,y:-2,z:-3},coordinateZ:-coordinateZ,yawUnits:1},
      retryDraw:{sourceAnimation:'stop',sourceFrame:10,animation:'stop',targetFrame:11}};
    const manager=new NativePlayerParticles({player,coordinateZ:-coordinateZ}),s=manager.state();
    assert.deepEqual([s.source,s.sourceFrame,s.target,s.targetFrame],[id('run'),7,id('back'),0]);
    assert.deepEqual(s.position,[123,456,789*coordinateZ]);assert.equal(s.yaw,50000);
    assert.deepEqual(s.animations,['run','strr','strl','back'].map(id));assert.equal(s.ready,id('stop'));
  }
});
