import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativePlayerLeave,nativeLeaveTarget} from '../src/game/player-leave.js';
import {NativePlayer} from '../src/game/player.js';
import {Scene,Color,Object3D} from 'three';
import {SceneEvents} from '../src/scene-events.js';
import {EnemyRandom} from '../src/game/enemies.js';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/player-leave-emulated.json',import.meta.url)));
const xyz=(a,z=1)=>({x:a[0],y:a[1],z:a[2]*z});
const names={2:'source',3:'target',5:'leave'},ids={source:2,target:3,leave:5};
function player(){return{position:{x:0,y:0,z:0},coordinateZ:1,config:{LeaveAni:'leave',LeaveNumIFrames:0},motions:new Map(['source','target','leave'].map(name=>[name,{frameCount:20}])),animation:'target',sourceAnimation:'source',sourceFrame:3,targetFrame:4,rootScale:.625,blendFrames:0,blendProgress:2,multipliers:[3.5,2.5,4.5,1.5],edgeCatchAllowed:true,events:[],tick:100};}
function advanceFrames(p){
 // Native464b90 frame prefix, independent of the departure override.
 if(p.blendFrames){
  if(++p.blendProgress===p.blendFrames){p.blendFrames=0;p.rootScale=1;p.blendProgress=0;p.sourceAnimation=p.animation;p.sourceFrame=p.targetFrame;}
  else p.sourceFrame=(p.sourceFrame+1)%20;
 }else p.sourceFrame=(p.sourceFrame+1)%20;
 p.targetFrame=(p.targetFrame+1)%20;
}
test('all16 original portal selection cases agree in native and reflected map coordinates',()=>{
 assert.equal(fixture.selection.length,16);
 for(const c of fixture.selection)for(const coordinateZ of [1,-1]){
  const p=player();p.position=xyz(c.position,coordinateZ);p.coordinateZ=coordinateZ;
  const leave=new NativePlayerLeave(p);leave.restore({state:c.state||0,elapsed:7,duration:88,origin:xyz([1,2,3],coordinateZ),target:xyz([4,5,6],coordinateZ)});
  assert.equal(leave.begin(c.frames??31,c.records),!c.state,c.name);
  assert.deepEqual(leave.capture(),{state:c.native.state,elapsed:c.native.elapsed,duration:c.native.duration,origin:xyz(c.native.origin,coordinateZ),target:xyz(c.native.target,coordinateZ)},c.name);
 }
});
test('all18 original graph cases preserve root scale and blend progress at LeaveAni selection',()=>{
 assert.equal(fixture.animation.length,18);
 for(const c of fixture.animation){
  const p=player();p.config.LeaveNumIFrames=c.leaveBlend;p.blendFrames=c.initialBlend;p.blendProgress=c.initialProgress;
  const leave=new NativePlayerLeave(p);leave.state=c.state;advanceFrames(p);
  assert.equal(leave.advanceAnimation(),c.state!==0);
  assert.deepEqual({state:leave.state,source:ids[p.sourceAnimation],target:ids[p.animation],sourceFrame:p.sourceFrame,targetFrame:p.targetFrame,blendFrames:p.blendFrames,blendProgress:p.blendProgress,rootScale:p.rootScale,multipliers:p.multipliers,edgeCatchAllowed:p.edgeCatchAllowed},c.native,JSON.stringify(c));
 }
});
test('all156 original position/scale slices agree bit for bit, including terminal and inactive states',()=>{
 assert.equal(fixture.movement.length,156);
 for(const c of fixture.movement){
  const p=player();p.position=xyz(c.position);const leave=new NativePlayerLeave(p);
  leave.restore({state:c.state,elapsed:c.elapsed,duration:c.duration,origin:xyz(c.origin),target:xyz(c.target)});leave.afterMovement();
  assert.deepEqual({elapsed:leave.elapsed,position:Object.values(p.position),scale:leave.renderScale},c.native,JSON.stringify(c));
 }
});
test('record order and native inactive descriptors are retained; target is captured at request time',()=>{
 const p=player();p.position={x:0,y:0,z:0};const records=new Map([['disabled',{classId:38,min:[1,2,3],active:false,skill:0}],['other',{classId:13,min:[-1,-2,-3]}]]);
 assert.deepEqual(nativeLeaveTarget(p.position,records),{x:1,y:2,z:3});
 const leave=new NativePlayerLeave(p);leave.begin(31,records);records.get('disabled').min=[20,30,40];p.position={x:99,y:99,z:99};
 assert.deepEqual(leave.target,{x:1,y:2,z:3});assert.deepEqual(leave.origin,{x:0,y:0,z:0});
 assert.equal(leave.afterMovement(),false);assert.equal(leave.renderScale,1);
});
test('departure replay is schedule independent and component restore resumes remaining motion',()=>{
 function run(batches){const p=player();p.position={x:123.25,y:-80.5,z:909.75};const leave=new NativePlayerLeave(p);leave.begin(31,[{classId:13,min:[333.3333435058594,4.125,777.7000122070312]}]);let tick=1;
  for(const batch of batches)for(let i=0;i<batch;i++,tick++){p.position={x:999,y:-999,z:999};if(!(tick&3)){advanceFrames(p);leave.advanceAnimation();}leave.afterMovement();}
  return{leave:leave.capture(),position:p.position,scale:leave.renderScale};}
 const expected=run(Array(124).fill(1));for(const groups of [Array(31).fill(4),[10,50,1,63],[124]])assert.deepEqual(run(groups),expected);
 const p=player(),leave=new NativePlayerLeave(p);leave.restore(expected.leave);leave.afterMovement();assert.equal(leave.elapsed,122);
 const saved=leave.capture();leave.reset();assert.equal(leave.state,0);assert.equal(leave.renderScale,1);leave.restore(saved);assert.deepEqual(leave.capture(),saved);
});
const modelPath=new URL('../public/assets/models/charact/denis.win/output.bin.json',import.meta.url);
const definitionPath=new URL('../decoded/charact/denis.win/anim3.def',import.meta.url);
const available=fs.existsSync(modelPath)&&fs.existsSync(definitionPath);
// Existing leave kernel comparisons start at an established graph wrap, not reset phase0.
const originalPlayer=()=>{const p=new NativePlayer(JSON.parse(fs.readFileSync(modelPath)),fs.readFileSync(definitionPath,'utf8'),{position:{x:123.25,y:-80.5,z:909.75},initialAnimation:'stop'});p.restorePhase({phase:4,drawPhase:3,quarterStep:false});return p;};
test('production player begins LeaveAni before graph input and overrides every processed movement tick', {skip:!available},()=>{
 const p=originalPlayer(),target=[333.3333435058594,4.125,777.7000122070312];p.rootScale=.625;p.blendProgress=2;
 p.leave.begin(31,[{classId:13,min:target}]);let collisions=0;
 const cases=new Map(fixture.movement.filter(c=>c.state===2&&c.duration===124).map(c=>[c.elapsed,c.native]));
 for(let i=0;i<124;i++){
  p.update({held:new Set(['forward','turnRight','jump','punch'])},{move(from,to){collisions++;return{position:to,floorHeight:-1000};}});
  assert.equal(p.animation,'leave');assert.equal(p.rootScale,.625);assert.equal(p.blendProgress,2);
  assert.deepEqual(p.multipliers,[0,0,0,0]);assert.equal(p.yawUnits,0);
  assert.deepEqual(Object.values(p.position),cases.get(i).position,`position tick${i}`);
  assert.equal(p.leave.renderScale,cases.get(i).scale,`scale tick${i}`);
 }
 assert.equal(collisions,124,'leave must not bypass native floor/collision side effects');
 const elapsed=p.leave.elapsed;p.reset({x:0,y:0,z:0});assert.equal(p.leave.state,0);assert.equal(p.leave.elapsed,elapsed);assert.equal(p.leave.renderScale,1);
});
test('production death graph has priority, while an already-active leave still reaches the tail', {skip:!available},()=>{
 const p=originalPlayer();p.leave.begin(31,[{classId:38,min:[223.25,-80.5,909.75]}]);p.health=0;p.deathMode=2;
 p.update();assert.equal(p.leave.state,1);assert.equal(p.leave.elapsed,0);assert.equal(p.animation,p.config.DeathAni);
 p.leave.state=2;p.update();assert.equal(p.leave.elapsed,1);assert.equal(p.position.x,Math.fround(123.25+Math.fround(100*Math.fround(1/124))));
});
test('production vehicle return applies the existing leave tail without forcing its graph', {skip:!available},()=>{
 const p=originalPlayer();p.leave.begin(31,[{classId:13,min:[223.25,-80.5,909.75]}]);
 p.vehicles={active:{profile:{forw:1,back:1,strx:1,trnx:1},definition:{}},update(){}}; //production rides carry vehicleProfile (465740 cache)p.update();assert.equal(p.leave.state,1);assert.equal(p.leave.elapsed,0);
 p.leave.state=2;p.update();assert.equal(p.leave.elapsed,1);
});
test('real SceneEvents replay restores departure, native-world retains it until actual player reset', {skip:!available},()=>{
 const p=originalPlayer(),scene={difficulty:2,data:{zones:[],scripts:{particle:'',prog_ini:'',prog_run:''}},scene:new Scene(),proxyActors:new Map(),enemies:{random:new EnemyRandom()},sky:{object:new Object3D()},playerLeave:p.leave};
 scene.scene.background=new Color(0);const events=new SceneEvents(scene);
 p.leave.begin(31,[{classId:13,min:[223.25,-80.5,909.75]}]);p.leave.advanceAnimation();
 for(let i=0;i<3;i++)p.leave.afterMovement();
 const replay=structuredClone(events.capture()),native=structuredClone(events.capture({mode:'native-world'})),saved=p.leave.capture();
 assert.deepEqual(replay.playerLeave,saved);assert.equal(Object.hasOwn(native,'playerLeave'),false);
 for(let i=0;i<8;i++)p.leave.afterMovement();assert.equal(p.leave.elapsed,11);
 events.restore(replay);assert.deepEqual(p.leave.capture(),saved);
 p.leave.afterMovement();const current=p.leave.capture();assert.equal(current.elapsed,4);
 // A stray replay field must never override the native archive boundary.
 native.playerLeave=saved;
 for(const reset of [false,true]){events.restore(native,20,{reset});assert.deepEqual(p.leave.capture(),current);}
 p.reset({x:0,y:0,z:0});assert.equal(p.leave.state,0);assert.equal(p.leave.elapsed,4);assert.equal(p.leave.renderScale,1);
 delete replay.playerLeave;events.restore(replay);assert.equal(p.leave.state,0,'older component snapshots remain valid');
});
