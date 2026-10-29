import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {Scene,Color,Object3D} from 'three';
import {NativePlayer,parseAnimationDefinition} from '../src/game/player.js';
import {applyPlayerCollisionState} from '../src/game/player-collision-state.js';
import {TriangleWorld} from '../src/game/collision.js';
import {SceneEvents} from '../src/scene-events.js';
import {EnemyRandom} from '../src/game/enemies.js';
const read=p=>fs.readFileSync(new URL(`../${p}`,import.meta.url),'utf8'),json=p=>JSON.parse(read(p));
const model=json('public/assets/models/charact/denis.win/output.bin.json'),definition=read('decoded/charact/denis.win/anim3.def');
const evidence=json('evidence/native/player-animation-break-emulated.json');
const make=(options={})=>new NativePlayer(model,definition,{initialAnimation:'stop',...options});
const heldJump={held:new Set(['jump'])};

test('85 original collision latch/gate/reset/sample steps match the production helper',()=>{
 let compared=0;
 for(const c of evidence.cases){
  const p=make();p.animationBreak=!!c.initial;p.inputState.forcedGround=c.initial??0;p.phase=c.phase??4;
  for(const row of c.native){
   const expected=row.native;
   if(row.reset){p.reset(p.position);assert.equal(p.animationBreak,expected.latch,c.name);assert.equal(p.inputState.forcedGround,expected.forcedGround,c.name);assert.equal(p.inputState.gravityTicks,expected.gravityTicks,c.name);compared++;continue;}
   p.tick=expected.tick;p.beginPhase();p.verticalVelocity=-3.5;p.noGndFrames=7;p.inputState.gravityTicks=7;
   const ran=!row.vehicle&&!row.noCollision&&(row.health??100)>0;
   applyPlayerCollisionState(p,{contacts:(row.modes||[]).map(mode=>({mode})),collisionSucceeded:row.success!==false},{bodyCollisionRan:ran});
   assert.equal(ran,expected.bodyCollisionRan,c.name);assert.equal(p.animationBreak,expected.latch,c.name);
   assert.equal(p.verticalVelocity,expected.verticalVelocity,c.name);assert.equal(p.noGndFrames,expected.noGndFrames,c.name);
   assert.equal(p.inputState.forcedGround,expected.forcedGround,c.name);assert.equal(p.inputState.gravityTicks,expected.gravityTicks,c.name);
   assert.equal(p.quarterStep,expected.quarterStep,c.name);
   if(p.quarterStep){p.sampleInputs(heldJump);assert.equal(p.sampledFlags.has('ANIMBREAK'),expected.sampledBreak,c.name);}
   assert.equal(p.animationBreak,expected.retainedAfterSample,c.name);p.finishPhase();compared++;
  }
 }
 assert.equal(compared,85);
});

test('12 original graph calls preserve ANIMBREAK condition and interpolation gate',()=>{
 const parsed=parseAnimationDefinition(definition),rule=parsed.rules.find(r=>r.source==='jmp2'&&r.conditions.includes('ANIMBREAK'));
 assert.ok(rule);
 for(const c of evidence.graphs){
  const p=new NativePlayer(model,{...parsed,rules:[rule]},{initialAnimation:'jmp2'});
  Object.assign(p,{sourceFrame:c.frame,targetFrame:c.frame+1,blendFrames:c.blend,blendProgress:0,animationBreak:c.animbreak});
  p.advanceAnimation(heldJump);
  assert.deepEqual({source:p.sourceAnimation,target:p.animation,sourceFrame:p.sourceFrame,targetFrame:p.targetFrame,blend:p.blendFrames},c.native,JSON.stringify(c));
 }
});

const ceilingPart={sourceOffset:5,positions:[-500,220,-500,-500,220,500,500,220,500,500,220,-500],indices:[0,2,1,0,3,2],polygons:[[0,3,2,1]],faceIndices:[0,0],types:[64,64]};
test('real held jump under recovered ceiling geometry changes to jmp3 only on the local wrap',()=>{
 for(const coordinateZ of [1,-1])for(const phase of [1,4]){
  const world=new TriangleWorld([ceilingPart]),p=make({initialAnimation:'jmp2',position:{x:0,y:118,z:0},coordinateZ});
  Object.assign(p,{phase,tick:125,floorHeight:-Infinity,grounded:false,descending:false,verticalVelocity:2});
  const steps=phase===4?1:4,rows=[];
  for(let i=0;i<steps;i++){
   let result;p.update(heldJump,{move:(...args)=>(result=world.move(...args))});
   assert.equal(result.bodyCollisionRan,true);assert.equal(result.ceiling,true);
   assert.equal(p.animationBreak,true);assert.equal(p.verticalVelocity,2,'ceiling callback does not invent gravity reset');
   assert.equal(p.animation,i===steps-1?'jmp3':'jmp2');
   rows.push(p.position.y);
  }
  assert.equal(p.sampledFlags.has('ANIMBREAK'),true);assert.ok(rows.every(y=>Math.abs(y-118)<.00002));
 }
});

test('a pre-wrap transient contact clears on a later clean collision rather than queuing a jump break',()=>{
 const p=make({initialAnimation:'jmp2'});p.phase=1;p.floorHeight=-Infinity;p.grounded=false;
 //This fixture begins inside an existing held jump, not a new airborne press.
 p.inputState.jumpPrevious=1;
 for(let i=0;i<4;i++)p.update(heldJump,{move:(_from,to)=>({position:to,floorHeight:-Infinity,bodyCollisionRan:true,ceiling:i===0,collisionSucceeded:true})});
 assert.equal(p.quarterStep,true);assert.equal(p.animationBreak,false);assert.equal(p.sampledFlags.has('ANIMBREAK'),false);assert.equal(p.animation,'jmp2');
});

test('solver failure reaches the same authored rule and clears its source fall counters',()=>{
 const p=make({initialAnimation:'jmp2',position:{x:5,y:80,z:10}});p.phase=4;p.grounded=false;p.floorHeight=-Infinity;p.noGndFrames=7;p.verticalVelocity=-3.5;
 p.update(heldJump,{move:(from)=>({position:from,floorHeight:-Infinity,bodyCollisionRan:true,collisionSucceeded:false,ceiling:false})});
 assert.deepEqual(p.position,{x:5,y:80,z:10});assert.equal(p.animationBreak,true);assert.equal(p.animation,'jmp3');assert.equal(p.verticalVelocity,0);assert.equal(p.noGndFrames,0);
});

test('floor damage skips the body query and retains the prior latch; ordinary query then replaces it',()=>{
 const p=make();p.animationBreak=true;
 const world=new TriangleWorld([]),result=world.move(p.position,p.position,p,{afterFloor(){p.health=0;}});
 assert.equal(result.bodyCollisionRan,false);applyPlayerCollisionState(p,result,{bodyCollisionRan:result.bodyCollisionRan});assert.equal(p.animationBreak,true);
 p.health=100;const clean=world.move(p.position,p.position,p);assert.equal(clean.bodyCollisionRan,true);
 applyPlayerCollisionState(p,clean,{bodyCollisionRan:clean.bodyCollisionRan});assert.equal(p.animationBreak,false);
});

test('reset/native archive retain the latch while component replay restores it',()=>{
 const p=make(),scene={difficulty:2,data:{zones:[],scripts:{particle:'',prog_ini:'',prog_run:''}},scene:new Scene(),proxyActors:new Map(),enemies:{random:new EnemyRandom()},sky:{object:new Object3D()}};
 scene.scene.background=new Color(0);const events=new SceneEvents(scene);events.player=p;
 p.animationBreak=true;const replay=structuredClone(events.capture()),native=structuredClone(events.capture({mode:'native-world'}));
 assert.deepEqual(replay.playerCollision,{animationBreak:true});assert.equal(Object.hasOwn(native,'playerCollision'),false);
 p.animationBreak=false;events.restore(replay);assert.equal(p.animationBreak,true);
 p.animationBreak=false;native.playerCollision=replay.playerCollision;events.restore(native);assert.equal(p.animationBreak,false);
 p.animationBreak=true;p.reset(p.position);assert.equal(p.animationBreak,true);
 p.update({}, {move:(_from,to)=>({position:to,bodyCollisionRan:true,collisionSucceeded:true})});assert.equal(p.animationBreak,false);
});
