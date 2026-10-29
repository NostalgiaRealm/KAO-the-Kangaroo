import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeEnemies} from '../src/game/enemies.js';

const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/enemy-patrol-admission-emulated.json',import.meta.url)));
const vector=([x,y,z])=>({x,y,z});
const config={'slow down turning':1};
function actor(before,input={}) {
  return {...before,position:vector(before.position),path:fixture.actorInput.pathNative,
    speed:input.speed??fixture.actorInput.speed,state:input.state??1,useGravity:!!(input.gravity??1),
    useCollisions:!!(input.collisions??1),config:{...config,'slow down turning':input.slowTurning??1}};
}
function checkStep(a,subtick,result,expected,label) {
  const queries=[];
  NativeEnemies.prototype.patrol.call({coordinateZ:1,pending:new Set(),patrolBlocked:(point,owner)=>{
    assert.equal(owner,a);queries.push({position:[point.x,point.y,point.z],extent:[8,8,8],gravity:Number(a.useGravity),return:result});return result;
  }},a,subtick);
  const actual={position:[a.position.x,a.position.y,a.position.z]};
  for(const name of ['yawDegrees','yawIndex','pathIndex','pathFraction','pathDirection','pathBlockedTicks'])actual[name]=a[name];
  const {subtick:ignored,...native}=expected.native;
  assert.deepEqual(actual,native,label);assert.deepEqual(queries,expected.queries,label+' query');
}
test('44 original patrol cases preserve query phase, cooldown, reversal, pose and float query arguments',()=>{
  assert.equal(fixture.cases.length,44);
  for(const c of fixture.cases)checkStep(actor(c.before,c.input),c.input.subtick,c.input.queryResult,c,c.id);
});
test('12 consecutive original patrol calls preserve the two-call reset grace and blocked early return',()=>{
  assert.equal(fixture.sequences.reduce((sum,s)=>sum+s.steps.length,0),12);
  for(const [i,sequence] of fixture.sequences.entries()){
    const a=actor(sequence.steps[0].before);
    for(const step of sequence.steps)checkStep(a,step.before.subtick,sequence.queryResult,step,`${i}:${step.label}`);
  }
});
const model={motions:[{name:'walk',frameCount:60}]};
const placement=i=>({id:'test',enemyname:`test${i}`,enabledWin:true,flags:0,difficultyMask:15,
  position:[i*10,0,0],path:[[i*10,0,0]],angle:0,range:0});
const player={position:{x:99999,y:99999,z:99999},health:0};
const create=count=>new NativeEnemies(Array.from({length:count},(_,i)=>placement(i)),{
  models:{test:model},definitions:{test:{'anim walk':'walk','anim walk speed':0,'use collisions':1}},patrolBlocked:()=>2});
test('all eight original reset boundaries begin with direction1 and blocked timer2',()=>{
  let boundaries=0;
  for(const c of fixture.reset){
    const enemies=create(c.count);
    for(const a of enemies.actors){Object.assign(a,{pathDirection:-1,pathBlockedTicks:77});enemies.resetActor(a);}
    enemies.stepActor=(a,p,tick,subtick)=>{
      const expected=c.initialDispatchBoundaries[a.index];boundaries++;
      assert.equal(subtick,expected.argumentSubtick);assert.equal(a.pathDirection,expected.pathDirection);assert.equal(a.pathBlockedTicks,expected.pathBlockedTicks);
    };
    enemies.initialize(player);
  }
  assert.equal(boundaries,8);
});
test('normal and flying actor kernels pass all four original caller phases to patrol',()=>{
  for(const state of [1,3,7])for(const c of fixture.callerPrefix){
    const enemies=create(1),a=enemies.actors[0],calls=[];a.state=state;a.cooldown=100;
    enemies.patrol=(actor,subtick)=>calls.push({actor,subtick});
    enemies.stepActor(a,player,100+c.argumentSubtick,c.argumentSubtick);
    assert.equal(calls.length,1);assert.equal(calls[0].actor,a);assert.equal(calls[0].subtick,c.storedSubtick);
  }
});
