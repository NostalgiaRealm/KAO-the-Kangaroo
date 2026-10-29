import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativePlayer} from '../src/game/player.js';
import {NativePickups,canPlaceCheckpoint} from '../src/game/pickups.js';
import {NativeLifecycle} from '../src/game/lifecycle.js';
import {queueNativeSceneTransition} from '../src/game/scene-transition.js';
const read=p=>fs.readFileSync(new URL(`../${p}`,import.meta.url),'utf8'),json=p=>JSON.parse(read(p));
const evidence=json('evidence/native/level-entry-dispatch-emulated.json');
const model=json('public/assets/models/charact/denis.win/output.bin.json'),definition=read('decoded/charact/denis.win/anim3.def');
const order=c=>c.native.calls.map(r=>r.call),find=(c,name)=>c.native.calls.find(r=>r.call===name);

test('original main and bonus entry archive after prog_ini, set125 cooldown, open, then dispatch0 before render',()=>{
 assert.equal(evidence.cases.length,14);
 for(const c of evidence.cases.filter(c=>!c.outerOnly)){
  const n=c.native,names=order(c),sequence=['prog_ini','initial-archive','carry-inventory','set-entry-cooldown',...(c.mask===0?[]:['mask-open']),'refresh-input','dispatch','render'];
  for(let i=1;i<sequence.length;i++)assert.ok(names.indexOf(sequence[i-1])<names.indexOf(sequence[i]),`${c.name}: ${sequence[i-1]} before ${sequence[i]}`);
  assert.equal(find(c,'initial-archive').argument,0);assert.equal(find(c,'initial-archive').marker,77);
  assert.ok(n.calls.filter(r=>r.call.startsWith('archive-')).every(r=>r.marker===77));
  assert.deepEqual([n.archiveTick,n.archiveBytes,n.checkpointAvailable,n.graphicVisible,n.checkpoints],[0,63,1,false,2]);
  assert.equal(n.cooldown,125);assert.equal(find(c,'dispatch').tick,0);assert.equal(find(c,'dispatch').pending,0);
  assert.equal(find(c,'render').tick,0);assert.equal(n.tick,1);
  assert.equal(n.phase,c.playerEnabled===0?0:1);assert.equal(n.drawPhase,c.playerEnabled===0?3:0);
  if(c.state===12){assert.equal(find(c,'initial-archive').health,100);assert.equal(find(c,'dispatch').health,73);assert.equal(n.health,73);}
 }
});

test('initial dispatch executes the world tail and uses refreshed input even in original paused bootstrap',()=>{
 for(const c of evidence.cases){
  const names=order(c);
  assert.equal(names.filter(n=>n==='dispatch').length,1,c.name);
  for(const name of['00477610','004aac30','00443080','00429330','0040c800','0043cb50','00419840'])assert.ok(names.includes(name),`${c.name}: ${name}`);
  assert.equal(names.includes('0046a7b0'),c.playerEnabled!==0,c.name);
  assert.equal(names.includes('00426eb0'),c.cameraEnabled!==0,c.name);
  if(c.playerEnabled!==0)assert.equal(find(c,'render').queriedForward,c.forward??0,c.name);
  if(c.outerOnly){assert.equal(c.native.checkpointAvailable,0);assert.equal(c.native.cooldown,0);assert.equal(names.includes('initial-archive'),false);}
 }
 assert.equal(evidence.cases.find(c=>c.name==='initially-paused').native.paused,0);
 for(const name of['pause-during-input-refresh','outer-t0-paused'])assert.equal(evidence.cases.find(c=>c.name===name).native.paused,1);
});

test('a script portal on the initial dispatch uses normal guards and closes the already-opened mask',()=>{
 for(const c of evidence.cases.filter(c=>c.request)){
  const accepted=c.request!=='bonus'||c.state!==12;
  const queued=queueNativeSceneTransition({kind:c.request,target:c.request==='bonus'?'bonus.01':'level.02'},0,{bonusArchive:c.state===12?{}:null});
  assert.equal(!!queued,accepted,c.name);
  assert.equal(c.native.pending,accepted?(c.request==='bonus'?12:c.state===12?13:14):0,c.name);
  if(accepted){
   assert.equal(queued.due,125);const names=order(c);
   assert.ok(names.indexOf('mask-open')<names.indexOf('dispatch'));assert.ok(names.indexOf('dispatch')<names.indexOf('mask-close'));
   assert.equal(find(c,'mask-close').duration,125);assert.equal(c.native[c.request==='bonus'||c.state===12?'bonusDelay':'transitionDelay'],125);
  }else assert.equal(order(c).includes('mask-close'),false);
 }
});

function setup(){
 const p=new NativePlayer(model,definition,{position:{x:12.5,y:20,z:-100}}),effects=[],restores=[];
 const pickups=new NativePickups(p,[{type:0,difficulty:2,position:[1000,0,0]}],{spawnEffect:d=>effects.push(d),onCheckpointPlaced:()=>effects.push('graphic')});
 let world={marker:0},starts=0;
 const life=new NativeLifecycle(p,pickups,{sceneId:'level.01',captureWorld:()=>world,
  resetWorld:()=>{world={marker:0};},restoreWorld:(s,o)=>{restores.push({marker:s.marker,reset:o.reset});world=s;},
  startWorld:()=>{world.marker=++starts===1?77:88;}});
 life.captureInitial();life.startWorld();
 return{p,pickups,life,effects,restores,world:()=>world};
}

test('automatic initial archive is silent and separate from the pre-script reset template',()=>{
 const{p,pickups,life,effects,world}=setup(),before={count:p.checkpoints,cooldown:p.nextCheckpointTick};
 const archive=life.captureInitialArchive();
 assert.equal(archive,pickups.checkpoint);assert.equal(archive.automatic,true);assert.equal(archive.tick,0);
 assert.equal(archive.world.world.marker,77);assert.equal(life.initial.world.marker,0);
 assert.deepEqual(archive.position,p.position);assert.equal(pickups.checkpointGraphic,null);assert.deepEqual(effects,[]);assert.deepEqual(pickups.events,[]);
 assert.deepEqual({count:p.checkpoints,cooldown:p.nextCheckpointTick},before);
 world().marker=99;assert.equal(archive.world.world.marker,77);
 //This existing shape is already included by the bonus parent archive.
 const copied=structuredClone({pickups:{checkpoint:archive},initial:life.initial});
 assert.equal(copied.pickups.checkpoint.world.world.marker,77);assert.equal(copied.initial.world.marker,0);
});

test('retry without a placed marker loads the post-script automatic archive and starts native suspension at0',()=>{
 const{p,pickups,life,effects,restores,world}=setup();life.captureInitialArchive();
 world().marker=99;p.position={x:80,y:90,z:100};p.tick=1000;p.health=0;p.deathTicks=501;
 p.coins=17;p.checkpoints=2;p.nextCheckpointTick=125;
 const result=life.update({tick:999});
 assert.deepEqual(restores,[{marker:0,reset:true},{marker:77,reset:false}]);assert.equal(world().marker,77);
 assert.deepEqual(p.position,{x:12.5,y:20,z:-100});assert.equal(p.tick,0);assert.equal(p.phase,0);
 assert.equal(result[0].checkpoint,true);assert.equal(result[0].bootstrap,true);assert.equal(result[0].nextTick,1);
 assert.equal(life.suspension.lastLoadTick,0);assert.equal(life.suspension.active(3),false);assert.equal(life.suspension.active(4),true);assert.equal(life.suspension.active(186),true);assert.equal(life.suspension.active(187),false);
 assert.equal(p.health,100);assert.equal(p.lives,2);assert.equal(p.coins,17);assert.equal(p.checkpoints,2);assert.equal(p.nextCheckpointTick,0);
 assert.equal(pickups.checkpointGraphic,null);assert.deepEqual(effects,[]);
});

test('entry cooldown blocks early placement, while retry reset does not reapply the entry cooldown',()=>{
 const{p,life}=setup();life.captureInitialArchive();p.grounded=true;p.nextCheckpointTick=p.tick+125;
 const context={held:new Set(['checkpoint']),groundNormalY:1,sceneId:'level.01'};
 for(let tick=0;tick<125;tick++)assert.equal(canPlaceCheckpoint(p,{...context,tick}),false);
 assert.equal(canPlaceCheckpoint(p,{...context,tick:125}),true);
 p.tick=1000;p.health=0;p.deathTicks=501;life.update({tick:999});p.grounded=true;
 assert.equal(canPlaceCheckpoint(p,{...context,tick:0}),true,'admission still additionally requires a local hero wrap');
});
