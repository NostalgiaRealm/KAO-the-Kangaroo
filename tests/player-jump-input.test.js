import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {createPlayerInputState,resetPlayerInputState,advancePlayerFloorInput,samplePlayerInputState} from '../src/game/player-input-state.js';
import {NativePlayer,parseAnimationDefinition} from '../src/game/player.js';
import {NativeVehicles} from '../src/game/vehicles.js';
import {TriangleWorld} from '../src/game/collision.js';
import {SceneEvents} from '../src/scene-events.js';
import {EnemyRandom} from '../src/game/enemies.js';
import {Scene,Color,Object3D} from 'three';
import {delayedForwardDisplacement} from '../src/game/player-direction-delay.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/player-jump-input-emulated.json',import.meta.url)));
const read=p=>fs.readFileSync(new URL(`../${p}`,import.meta.url),'utf8'),json=p=>JSON.parse(read(p));
const model=json('public/assets/models/charact/denis.win/output.bin.json'),definition=read('decoded/charact/denis.win/anim3.def');
const make=(options={},graph=true)=>new NativePlayer(model,graph?definition:{...parseAnimationDefinition(definition),rules:[]},{initialAnimation:'stop',...options});
const held=(...keys)=>({held:new Set(keys)}),subset=p=>[...p.sampledFlags].filter(s=>['JUMP','GNDLO','GNDHI','GNDXX','NOGND','ONGND'].includes(s)).sort();
test('243 original jump/timeout/contact samples and reset retain exact input state',()=>{
 let count=0;
 for(const c of evidence.cases){
  const state=Object.assign(createPlayerInputState(),c.initial);let index=0;
  for(const row of c.native){
   const label=`${c.name}:${index}`;
   if(row.reset)resetPlayerInputState(state);
   else{const flags=samplePlayerInputState(state,{...row,tick:row.tick??(c.tick??100)+index*4});assert.deepEqual([...flags].sort(),row.native.flags.slice().sort(),label);}
   assert.deepEqual(state,row.native.state,label);index++;count++;
  }
 }
 assert.equal(count,243);
});
test('all243 native sampler/reset rows pass through actual NativePlayer and retain native reset counters',()=>{
 let count=0;
 for(const c of evidence.cases){const p=make();Object.assign(p.inputState,c.initial);let index=0;
  for(const row of c.native){
   if(row.reset)p.reset(p.position);
   else{p.tick=row.tick??(c.tick??100)+index*4;p.grounded=!!row.grounded;p.groundNormal={x:0,y:Math.fround(row.normalY??1),z:0};p.surfaceFlags=row.surfaceFlags??0;p.stationary=!!row.stationary;
    p.sampleInputs(row.held?held('jump'):held());assert.deepEqual(subset(p),row.native.flags.slice().sort(),`${c.name}:${index}`);
   }
   assert.deepEqual(p.inputState,row.native.state,`${c.name}:${index}`);index++;count++;
  }
 }
 assert.equal(count,243);
});
test('actual player floor boundary matches88 native latch outcomes without resampling or changing velocity',()=>{
 for(const c of evidence.floors){const p=make();Object.assign(p.inputState,c.initial);p.grounded=false;
  for(const row of c.native){p.position.y=Math.fround(row.height);p.verticalVelocity=Math.fround(row.velocity);p.descending=row.descending??true;
   const result=p.recordFloorInput({floorHeight:row.found===false?-Infinity:row.floorHeight??0,normal:{x:0,y:row.normalY??1,z:0}},{preGravityPosition:p.position,velocity:p.verticalVelocity,noGravity:row.noGravity});
   assert.deepEqual(p.inputState,row.native.state,c.name);assert.equal(p.grounded,row.native.grounded,c.name);assert.equal(result.positionY,row.native.positionY,c.name);assert.equal(p.verticalVelocity,Math.fround(row.velocity),c.name);
  }
 }
});
test('actual controller admits seven airborne samples and rejects an eighth-sample press without bypassing authored fall rules',()=>{
 for(const coordinateZ of [1,-1])for(const delay of [0,7,8]){
  const p=make({coordinateZ});p.phase=4;p.update(held());
  p.floorHeight=-Infinity;
  for(let i=0;i<delay;i++)for(let k=0;k<4;k++)p.update(held());
  for(let k=0;k<4;k++)p.update(held('jump'));
  assert.equal(p.sampledFlags.has('JUMP'),delay<8,`delay${delay}`);
  if(delay===0)assert.equal(p.animation,'jmp1');else assert.equal(p.animation,'jmp4','the existing fall motion has no new-jump rule');
 }
});
test('low/high floor events accumulate until actual local wrap; noGravity retains contact latches',()=>{
 const part={sourceOffset:1,positions:[-1000,0,-1000,-1000,0,1000,1000,0,1000,1000,0,-1000],indices:[0,1,2,0,2,3],polygons:[[0,1,2,3]],faceIndices:[0,0],types:[64,64]};
 for(const coordinateZ of [1,-1])for(const gravityTicks of [4,19]){
  const world=new TriangleWorld([part]),p=make({coordinateZ,position:{x:0,y:20,z:0}},false);p.phase=1;p.rootScale=0;p.verticalVelocity=-30;p.inputState.gravityTicks=gravityTicks;
  p.update(held(),world);assert.equal(Math.abs(p.position.y),0);assert.equal(p.grounded,false,'566198 tests pregravity height, not the snapped result');
  assert.equal(p.inputState.groundHigh,gravityTicks>=19?1:0);assert.equal(p.inputState.groundLow,gravityTicks<19?1:0);
  p.noGravity.add('stop');for(let i=0;i<3;i++)p.update(held(),world);
  assert.equal(p.quarterStep,true);assert.equal(p.sampledFlags.has(gravityTicks>=19?'GNDHI':'GNDLO'),true);assert.equal(p.sampledFlags.has('GNDXX'),true);
  assert.equal(p.inputState.groundHigh,0);assert.equal(p.inputState.groundLow,0);
 }
});
test('body failure forces both ground flags on the following floor pass, while skipped queries retain the latch',()=>{
 const p=make({position:{x:0,y:100,z:0}},false);p.floorHeight=-Infinity;p.phase=1;p.rootScale=0;
 p.update(held(),{move:from=>({position:from,floorHeight:-Infinity,collisionSucceeded:false,bodyCollisionRan:true})});
 assert.equal(p.inputState.forcedGround,1);assert.equal(p.inputState.gravityTicks,0);
 p.noCollision.add('stop');p.update(held(),{move:(_from,to)=>({position:to,floorHeight:-Infinity,bodyCollisionRan:false})});
 assert.equal(p.inputState.forcedGround,1);assert.equal(p.inputState.groundLow,1);assert.equal(p.inputState.groundHigh,1);
});
test('delayed displacement selects source motion and preserves unflagged motion in both coordinate conventions',()=>{
 for(const coordinateZ of [1,-1])for(const source of ['stop','run','jmp1','jmp2','jmp3','jmp4'])for(const target of ['stop','jmp2']){
  const p=make({coordinateZ},false);Object.assign(p,{sourceAnimation:source,animation:target,phase:1,sourceFrame:0,targetFrame:1,blendFrames:100,rootScale:0,multipliers:[1,.5,0,0]});p.directionDelay={forward:15,backward:3};
  p.sampledFlags=new Set();
  //This is a seeded between-wrap sample: run the preceding465740 store
  //explicitly, rather than assuming physics recomputes it every tick.
  p.refreshControlCache();let position;
  p.update(held(),{move:(_from,to)=>{position={...to};return{position:to,floorHeight:-Infinity};}});
  const expected=p.delayedAnimations.has(source)?delayedForwardDisplacement({forward:15,backward:3},Math.fround(2.3),Math.fround(Math.fround(2.3)*.5)):0;
  assert.ok(position.z===Math.fround(-expected*coordinateZ),`${source}/${target}/z${coordinateZ}`);
 }
});
test('filtered direction counters advance before checkpoint hooks on ordinary, dead and attached local wraps',()=>{
 const data=json('public/assets/scenes/level.10.json'),board=json('public/assets/models/objects/decha/output.bin.json'),control=read('decoded/objects/decha/control.def');
 for(const branch of ['ordinary','dead','vehicle'])for(const keys of [['forward'],['forward','backward'],['look','forward']]){
  const p=make();p.phase=4;p.directionDelay={forward:15,backward:0};
  if(branch==='dead')p.health=0;
  if(branch==='vehicle'){const v=new NativeVehicles(p,data.proxies,{models:{decha:board},definitions:{decha:control},floorAt:q=>({height:q.y,surfaceFlags:12}),sphereContacts:()=>[]});v.attach(v.records[0].sourceOffset);}
  const filtered=keys.includes('backward')||(keys.includes('look')&&p.lookEligible);
  let observed;p.update(held(...keys),{afterInput:()=>{observed={...p.directionDelay};}});
  assert.deepEqual(observed,{forward:filtered?14:17,backward:0},`${branch}/${keys}`);
 }
});
test('SceneEvents replays complete input/delay state while native archives omit it and reset applies native retention',()=>{
 const p=make(),scene={difficulty:2,data:{zones:[],scripts:{particle:'',prog_ini:'',prog_run:''}},scene:new Scene(),proxyActors:new Map(),enemies:{random:new EnemyRandom()},sky:{object:new Object3D()}};
 scene.scene.background=new Color(0);const events=new SceneEvents(scene);events.player=p;
 Object.assign(p.inputState,{jumpPrevious:1,jumpStart:0xffffffff,airFrames:11,groundFrames:12,groundHigh:1,gravityTicks:40});p.inputPreviousPosition={x:1,y:2,z:3};p.stationary=true;p.directionDelay={forward:17,backward:4};
 const replay=structuredClone(events.capture()),native=structuredClone(events.capture({mode:'native-world'}));assert.equal(Object.hasOwn(native,'playerInput'),false);
 p.inputState.jumpStart=0;p.directionDelay.forward=0;events.restore(replay);assert.deepEqual(events.capture().playerInput,replay.playerInput);
 p.inputState.jumpStart=123;p.directionDelay.forward=15;events.restore(native);assert.equal(p.inputState.jumpStart,123);assert.equal(p.directionDelay.forward,15);
 p.reset({x:4,y:5,z:6});assert.equal(p.inputState.airFrames,11);assert.equal(p.inputState.groundFrames,12);assert.equal(p.inputState.jumpStart,0);assert.equal(p.inputState.forcedGround,1);assert.deepEqual(p.directionDelay,{forward:0,backward:0});assert.deepEqual(p.inputPreviousPosition,{x:4,y:5,z:6});assert.equal(p.grounded,false);
});
test('88 original floor steps retain low/high/away latches and reset jump only at crossing',()=>{
 let count=0;
 for(const c of evidence.floors){const state=Object.assign(createPlayerInputState(),c.initial);
  for(const row of c.native){const result=advancePlayerFloorInput(state,{...row,floorHeight:row.found===false?-Infinity:row.floorHeight??0});
   assert.deepEqual(state,row.native.state,c.name);assert.equal(result.grounded,row.native.grounded,c.name);assert.equal(result.positionY,row.native.positionY,c.name);count++;
  }
 }
 assert.equal(count,88);
});
