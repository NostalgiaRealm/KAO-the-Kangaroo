import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';
import{NativePlayer,parseAnimationDefinition}from'../src/game/player.js';import{NativeRandom}from'../src/game/pickups.js';
const model=JSON.parse(fs.readFileSync(new URL('../public/assets/models/charact/denis.win/output.bin.json',import.meta.url))),definition=parseAnimationDefinition(fs.readFileSync(new URL('../decoded/charact/denis.win/anim3.def',import.meta.url),'utf8')),fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/player-idle-emulated.json',import.meta.url)));
for(const c of fixture.cases)test(`native464b90 idle frame sequence: ${c.name}`,()=>{
 const random=new NativeRandom(c.seed),p=new NativePlayer(model,{...definition,rules:[]},{initialAnimation:c.source||'stop',random,isIdleBlocked:()=>c.verticalBlocked||c.lookTicks});
 Object.assign(p,{sourceAnimation:c.source||'stop',animation:c.target||c.source||'stop',sourceFrame:c.frame??38,targetFrame:c.targetFrame??0,blendFrames:c.blend??0,blendProgress:c.progress??0,idleCount:c.idleCount??3,idleDelay:c.idleDelay??4});random.state=c.seed;
 for(let i=0;i<c.native.length;i++){p.tick=(i+1)*4;p.advanceAnimation({held:new Set()});assert.deepEqual({source:p.sourceAnimation,target:p.animation,sourceFrame:p.sourceFrame,targetFrame:p.targetFrame,blend:p.blendFrames,progress:p.blendProgress,idleCount:p.idleCount,idleDelay:p.idleDelay,randomState:random.state},c.native[i],`frame ${i}`);}
});
test('construction/reset each draw once, stop rules reseed, and optional props retain source definition',()=>{
 const random=new NativeRandom(123),reference=new NativeRandom(123),p=new NativePlayer(model,definition,{random});assert.equal(p.idleDelay,4+reference.next()%4);assert.equal(random.state,reference.state);
 p.reset(p.position,0,'stop');assert.equal(p.idleDelay,4+reference.next()%4);assert.equal(p.idleCount,0);assert.equal(random.state,reference.state);
 //This isolated graph call represents the end of grounded Enter.460600
 //clears GNDXX; the ordinary floor pass must produce it before sampling.
 p.recordFloorInput({floorHeight:p.position.y,normal:{x:0,y:1,z:0}},{preGravityPosition:p.position,velocity:0});
 p.sourceAnimation=p.animation='enter';p.sourceFrame=29;p.targetFrame=30;p.tick=4;p.advanceAnimation({held:new Set()});assert.equal(p.animation,'stop');assert.equal(p.idleDelay,4+reference.next()%4);assert.equal(random.state,reference.state);
 p.animation='random4';assert.deepEqual(p.idleProp,{name:'random4',prop:'clock',frame:0});
});
