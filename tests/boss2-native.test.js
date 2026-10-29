import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';
import {NativeEnemies} from '../src/game/enemies.js';import {NativeBosses} from '../src/game/bosses.js';
const read=path=>JSON.parse(fs.readFileSync(new URL(path,import.meta.url))),fixture=read('../evidence/native/boss2-emulated.json');
const model=read('../public/assets/models/charact/boss2/output.bin.json'),definition=fs.readFileSync(new URL('../decoded/charact/boss2/enemy.def',import.meta.url),'utf8');
function create(c){
 const difficulty=c.difficulty??2,placement={id:'boss2',enemyname:'boss2',enabledWin:true,flags:0,difficultyMask:15,position:[0,0,0],path:[[0,0,0]],range:1000,angle:0};
 const enemies=new NativeEnemies([placement],{models:{boss2:model},definitions:{boss2:definition},difficulty});
 const pos=c.playerPosition??[1000,0,1000],player={position:{x:pos[0],y:pos[1],z:pos[2]},health:100,yawUnits:c.playerYaw??0,enemyContactUntil:c.contactTicks??0};
 const exits=[],bosses=new NativeBosses(enemies,player,{previousRequiredHits:c.requiredHits??3,onExit:x=>exits.push(x)}),a=enemies.actors[0],slot=c.slot??6,motion=a.motions[slot];
 const position=c.position??[0,0,0];Object.assign(a,{position:{x:position[0],y:position[1],z:position[2]},motion,sourceMotion:motion,animationSlot:slot,sourceSlot:slot,frame:c.frame??0,sourceFrame:c.frame??0,
  state:c.state??4,cooldown:c.cooldown??0,contactCooldown:0,secondaryCooldown:c.secondaryCooldown??0,attackPower:c.attackPower??20,collisionRadius:c.collisionHeight??80,blendFrames:0,blendProgress:0,speed:a.speeds[slot],speedDelta:0,randomReady:true,pendingMotion:null,yawDegrees:c.yawDegrees??0,useGravity:false,useCollisions:false});
 if(c.noDeath)a.motions=[...a.motions.slice(0,7),-1];
 Object.assign(bosses,{requiredHits:c.requiredHits??3,hits:c.hits??0,winLock:!!c.winLock,celebrated:!!c.celebrated});
 return{a,player,enemies,bosses,exits};
}
const readState=({a,bosses})=>({state:a.state,slot:a.animationSlot,motion:a.motion,frame:a.frame,sourceSlot:a.sourceSlot,sourceMotion:a.sourceMotion,sourceFrame:a.sourceFrame,
 blendFrames:a.blendFrames,blendProgress:a.blendProgress,speed:a.speed,speedDelta:a.speedDelta,cooldown:a.cooldown,attackPower:a.attackPower,collisionHeight:a.collisionRadius,pendingMotion:a.pendingMotion??null,
 hits:bosses.hits,requiredHits:bosses.requiredHits,winLock:bosses.winLock,celebrated:bosses.celebrated});
function compare(s,n,label){const actual=readState(s);for(const [key,value]of Object.entries(actual))assert.deepEqual(value,n[key],`${label}:${key}`);}
test('187 original boss2 kernels match result, recovery, melee window, difficulty, death and progression',()=>{
 assert.equal(fixture.cases.length,187);
 for(const [index,c]of fixture.cases.entries()){
  const s=create(c),{a,bosses,player,enemies}=s;let hit=false;
  if(c.kind==='initialize'){
   //Initialization owns shared state/damage, not animation/patrol reset.
   const b=new NativeBosses(enemies,player,{previousRequiredHits:c.requiredHits});assert.equal(b.requiredHits,c.native.requiredHits);assert.equal(a.attackPower,c.native.attackPower);assert.equal(b.hits,c.native.hits);assert.equal(b.winLock,c.native.winLock);continue;
  }
  if(c.kind==='result')bosses.secondaryFinished(a,0);
  else if(c.kind==='recover'||c.kind==='death')bosses.state(a,0);
  else hit=bosses.attack(a);
  compare(s,c.native,`${index}:${c.kind}`);
  assert.equal(enemies.events.some(e=>e.type==='boss-hit'),c.native.events.some(e=>e[0]==='sound-load'&&e[1]==='engine/punch'),`${index}: ${JSON.stringify(c.native.events)}`);
  assert.deepEqual(s.exits,c.native.events.filter(e=>e[0]==='exit').map(e=>e[1]));
  assert.equal(!!player.bossVictoryPending,c.native.events.some(e=>e[0]==='celebrate'));
  if(c.kind==='melee')assert.equal(hit,c.native.hits>(c.hits??0));
 }
});
test('840 original40b420 control steps preserve attack1 branch, frame interpolation and recovery cadence',()=>{
 for(const sequence of fixture.sequences){const s=create(sequence.initial);s.enemies.patrol=()=>{};s.enemies.chase=()=>{};
  for(const {tick,native}of sequence.samples){s.player.enemyContactUntil=tick+(sequence.initial.contactTicks??0);s.enemies.stepActor(s.a,s.player,tick,tick&3);compare(s,native,`${sequence.initial.contactTicks}/${tick}`);}
 }
});
test('66 original409dc0 approach and attack-entry cases preserve geometry, range and contact decisions',()=>{
 assert.equal(fixture.chase.length,66);
 for(const [index,c]of fixture.chase.entries()){
  const s=create(c);s.enemies.previousPlayerPosition={...s.player.position};s.enemies.canSeePlayer=()=>true;s.enemies.chase(s.a,s.player,0);
  compare(s,c.native,`chase${index}`);
  for(const [i,axis]of['x','y','z'].entries())assert.ok(Math.abs(s.a.position[axis]-c.native.position[i])<=1e-6,`chase${index}:position.${axis}`);
  assert.equal(s.a.yawDegrees,c.native.yawDegrees,`chase${index}:yawDegrees`);assert.equal(s.a.yawIndex,c.native.yawIndex,`chase${index}:yawIndex`);
  assert.equal(s.a.contactCooldown,c.native.contactCooldown,`chase${index}:contactCooldown`);assert.equal(s.player.enemyContactUntil,c.native.contactTicks,`chase${index}:contactTicks`);
  assert.equal(s.enemies.events.filter(e=>e.type==='enemy-contact').length,c.native.events.filter(e=>e[0]==='damage').length);
  const sounds=s.enemies.events.filter(e=>e.type==='boss-contact');assert.equal(sounds.length,c.native.events.filter(e=>e[0]==='sound-load'&&e[1]==='charact/capatack').length);
  for(const sound of sounds){assert.equal(sound.sound,'charact_capatack');assert.equal(sound.soundPosition,null);}
 }
});
test('boss contact sound preserves normal/chase particle order, declined damage, and frozen omission',()=>{
 for(const type of[1,6])for(const kind of['normal','primary','secondary','frozen']){
  const s=create({slot:1,state:kind==='secondary'?4:1,cooldown:kind==='secondary'?10:0,playerPosition:[0,0,0]});s.a.specialType=type;s.player.lastDamageTick=0;s.enemies.canSeePlayer=()=>true;
  s.enemies.previousPlayerPosition={...s.player.position};const calls=[];s.enemies.spawnParticle=p=>calls.push(`particle${p.classId}`);
  const emit=s.bosses.emit.bind(s.bosses);s.bosses.emit=(name,...args)=>{if(name==='boss-contact')calls.push('sound');emit(name,...args);};
  if(kind==='primary'||kind==='secondary')s.enemies.chase(s.a,s.player,0);else s.enemies.contact(s.player,s.a,0,kind==='frozen');
  assert.equal(s.player.health,100);assert.equal(s.enemies.events.find(e=>e.type==='enemy-contact').applied,false);
  assert.deepEqual(calls,kind==='frozen'?['particle8']:kind==='normal'?['particle8','sound']:['sound','particle8']);
  if(type===6&&kind==='primary')assert.equal(s.a.state,0x43);else if(kind==='normal')assert.equal(s.a.state,1);
 }
});
test('original common/frozen contact and421b70 dispatch retain sound membership and producer order',()=>{
 for(const c of fixture.contacts){
  const s=create(c),order=[];s.enemies.patrol=()=>{};s.enemies.chase=()=>{};s.enemies.spawnParticle=p=>order.push(`particle${p.classId}`);
  const emit=s.bosses.emit.bind(s.bosses);s.bosses.emit=(name,...args)=>{if(name==='boss-contact')order.push('sound');emit(name,...args);};
  if(c.frozen)s.enemies.contact(s.player,s.a,0,true);else s.enemies.stepActor(s.a,s.player,0,0);
  compare(s,c.native,`common/frozen:${JSON.stringify(c)}`);assert.equal(s.a.contactCooldown,c.native.contactCooldown);assert.equal(s.player.enemyContactUntil,c.native.contactTicks);
  assert.deepEqual(order,c.native.events.filter(e=>e[0]==='particle'||e[0]==='sound-load').map(e=>e[0]==='particle'?`particle${e[1]}`:'sound'));
 }
 for(const c of fixture.contactSounds){const s=create({});s.a.specialType=c.specialType;s.bosses.contactSound(s.a);
  assert.equal(s.enemies.events.length,c.native.filter(e=>e[0]==='sound-load').length);if(s.enemies.events.length)assert.equal(s.enemies.events[0].soundPosition,null);
 }
});
