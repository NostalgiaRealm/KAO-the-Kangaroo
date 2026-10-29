import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';
import{NativePlayer,parseAnimationDefinition}from'../src/game/player.js';import{NativeRandom}from'../src/game/pickups.js';import{NativePlayerEffectEmitters}from'../src/game/player-effect-emitters.js';
import{captureNativePlayerArchive,restoreNativePlayerArchive}from'../src/game/player-archive.js';
const model=JSON.parse(fs.readFileSync(new URL('../public/assets/models/charact/denis.win/output.bin.json',import.meta.url))),definition=parseAnimationDefinition(fs.readFileSync(new URL('../decoded/charact/denis.win/anim3.def',import.meta.url),'utf8')),fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/player-archive-emulated.json',import.meta.url)));
for(const c of fixture.cases)test(`native player26-byte archive/reset/carry: restoreGloves=${c.restoreGloves}`,()=>{
 const random=new NativeRandom(1),p=new NativePlayer(model,{...definition,config:{...definition.config,IdleCountMin:20,IdleCountMax:100}},{random});p.position={x:12.5,y:-3.25,z:600};[p.pitchUnits,p.yawUnits,p.rollUnits]=c.saved.angles;p.gloves=c.saved.gloves;p.cameraInvertY=c.saved.cameraInvertY;
 p.attackExplodeRange=c.saved.attackExplodeRange;const snapshot=captureNativePlayerArchive(p);assert.deepEqual(snapshot,{position:p.position,angles:c.saved.angles,gloves:7,cameraInvertY:1});
 const removed=[],emitters=new NativePlayerEffectEmitters(p,{remove:id=>removed.push(id)});emitters.movementHandle={classId:42,id:13};emitters.lavaHandle={classId:18,id:19};
 Object.assign(p,{maxHealth:120,health:7,gloves:99,coins:27,lives:4,checkpoints:3,position:{x:999,y:888,z:777},animation:'run',verticalVelocity:15});random.state=12345;
 p.attackExplodeRange=128;p.cachedControls={turn:317,forward:1.15,strafe:-.8};restoreNativePlayerArchive(p,snapshot,{restoreGloves:!!c.restoreGloves});
 assert.deepEqual(p.cachedControls,{turn:0,forward:0,strafe:0},'real bonus/player archive restore clears the transient465740 cache');
 function state(){return {position:[p.position.x,p.position.y,p.position.z],angles:[p.pitchUnits,p.yawUnits,p.rollUnits],health:p.health,gloves:p.gloves,coins:p.coins,lives:p.lives,checkpoints:p.checkpoints,cameraInvertY:p.cameraInvertY,attackExplodeRange:p.attackExplodeRange,movementHandle:emitters.movementHandle?.id??0xffffffff,lavaHandle:emitters.lavaHandle?.id??0xffffffff,randomState:random.state,idleDelay:p.idleDelay};}
 assert.deepEqual(state(),c.afterReset);assert.equal(p.animation,'enter');assert.equal(p.verticalVelocity,0);assert.deepEqual(removed,[]);Object.assign(p,c.carry);assert.deepEqual(state(),c.afterCarry);
});
