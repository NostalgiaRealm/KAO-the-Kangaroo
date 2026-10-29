import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';
import{NativePlayerEffectEmitters}from'../src/game/player-effect-emitters.js';import{NativePlayerEffects}from'../src/game/player-effects.js';
const source=JSON.parse(fs.readFileSync(new URL('../evidence/native/player-effect-emitters-emulated.json',import.meta.url)));
function setup(c={}){const events=[],p={position:{x:10,y:20,z:30},health:c.health??100,tick:0,config:{NoHurtTime:62}},manager=new NativePlayerEffectEmitters(p,{difficulty:c.difficulty??2,spawn:r=>{events.push({type:'spawn',classId:r.classId,...Object.fromEntries(['param1','param2','param3','param4','color','flags','position'].map(k=>[k,r[k]])),journal:1});return 17;},remove:(id,classId,immediate)=>events.push({type:'remove',id,immediate:Number(immediate)})});return{p,manager,events};}
test('dynamic player emitters match82 original mode/manual/lava/death decisions',()=>{
 for(const c of source.cases){const {p,manager:m,events}=setup(c),field=c.kind==='surface'?'lavaHandle':'movementHandle';m[field]=c.handle<0?null:{classId:18,id:c.handle};
  if(c.kind==='movement')m.movement(c.previous,c.next);else if(c.kind==='manual')m.manual(c.enable,c.smoke);else if(c.kind==='death')m.death();else{
   const nearFloor=Math.fround(c.height)<=Math.fround(c.floorHeight+10);if(nearFloor&&c.material===9)events.push({type:'damage',amount:c.difficulty===1?15:c.difficulty===2?20:25,shortInterval:1});m.surface({nearFloor,material:c.material,healthBeforeDamage:p.health});
  }
  assert.deepEqual(events,c.native.events,JSON.stringify(c));assert.equal(m[field]?.id??-1,c.native.handle,JSON.stringify(c));
 }
});
test('lava creation uses pre-damage health and follows damage even when immunity rejects it',()=>{
 const {p,manager:m,events}=setup({health:20}),effects=new NativePlayerEffects(p);effects.applySurface({floorHeight:20,surfaceFlags:9<<2});assert.equal(p.health,0);assert.equal(m.lavaHandle.id,17);assert.equal(events[0].param1,2);
 effects.applySurface({floorHeight:20,surfaceFlags:9<<2});assert.equal(m.lavaHandle,null);assert.equal(events.at(-1).immediate,0);
 p.health=100;p.lastDamageTick=0;p.tick=1;effects.applySurface({floorHeight:20,surfaceFlags:9<<2});assert.equal(p.health,100);assert.equal(m.lavaHandle.id,17);
 effects.applySurface({floorHeight:null,surfaceFlags:0});assert.equal(m.lavaHandle.id,17);effects.applySurface({floorHeight:20,surfaceFlags:0});assert.equal(m.lavaHandle,null);
});
test('movement and lava handles stay independent across mode switches, component replay and reset',()=>{
 const {manager:m,events}=setup();m.movement(0,1);assert.equal(m.movementHandle.classId,42);m.movement(1,3);assert.equal(m.movementHandle.classId,42);assert.equal(events.length,1);
 m.surface({nearFloor:true,material:9,healthBeforeDamage:100});const s=m.capture();m.death();assert.equal(m.movementHandle,null);assert.ok(m.lavaHandle);m.restore(s);assert.deepEqual(m.capture(),s);const count=events.length;m.reset();assert.equal(m.movementHandle,null);assert.equal(m.lavaHandle,null);assert.equal(events.length,count,'60600 forgets handles without removing freshly restored groups');
});
test('source player/sliding hooks create smoke before frame advance and remove it on death',async()=>{
 const {NativePlayer}=await import('../src/game/player.js'),{NativePlayerSliding}=await import('../src/game/sliding.js'),model=JSON.parse(fs.readFileSync(new URL('../public/assets/models/charact/denis.win/output.bin.json',import.meta.url))),definition=fs.readFileSync(new URL('../decoded/charact/denis.win/anim3.def',import.meta.url),'utf8');
 const p=new NativePlayer(model,definition,{initialAnimation:'stop'}),calls=[],manager=new NativePlayerEffectEmitters(p,{spawn:r=>{calls.push([r.classId,p.animation,p.sourceFrame]);return 2;},remove:(id,kind,immediate)=>calls.push(['remove',id,kind,immediate])}),sliding=new NativePlayerSliding(p);sliding.normal={x:.8,y:.6,z:0};sliding.floorPresent=true;sliding.steepFrames=15;p.position.x+=2;sliding.advance();assert.deepEqual(calls[0],[18,'stop',0]);assert.equal(p.animation,'snowbord');p.health=0;p.tick=4;p.phase=4;p.update({held:new Set()});assert.deepEqual(calls[1],['remove',2,18,true]);
});
