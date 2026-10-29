/** Synthetic player placement on actual Level12 geometry; no live access. */
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {NativePlayer} from '../src/game/player.js';
import {NativePushables} from '../src/game/pushables.js';
import {NativeObjectStates} from '../src/object-state.js';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeRandom} from '../src/game/pickups.js';
import {captureCampaignPlayer,restoreCampaignPlayer} from './campaign_contract.mjs';
import {captureCampaignPushContext,restoreCampaignPushContext,campaignPushTransforms} from './campaign_push_context.mjs';
import {attachCampaignPushMechanics} from './campaign_push_mechanics.mjs';
const base='.local/reference/validated-D7-wt8RR-site/assets/';
const data=JSON.parse(fs.readFileSync(base+'scenes/level.12.json'));
const model=JSON.parse(fs.readFileSync(base+'models/charact/denis.win/output.bin.json'));
const definition=fs.readFileSync(base+'text/charact/denis.win/anim3.def','utf8');
function make(){
 const objects=new NativeObjectStates(data),world=new TriangleWorld(data.collisions,256,{objectStates:objects});
 const scene={data,objectStates:objects,collisionWorld:world};scene.pushables=new NativePushables(data,{isCollidable:r=>objects.collisionEnabled(r.id),isBlocked:r=>world.pushableBlocked(r)});
 const player=new NativePlayer(model,definition,{initialAnimation:'stop',position:{x:-15050,y:-236.01287841796875,z:128},yawUnits:16384,coordinateZ:-1,random:new NativeRandom(1)});player.world=world;player.tick=1000;
 const mechanics=attachCampaignPushMechanics(scene,player);return{scene,objects,world,player,...mechanics};
}
function snapshot(e){return{player:captureCampaignPlayer(e.player),push:captureCampaignPushContext(e.scene),objects:e.objects.capture()};}
function restore(s){const e=make();e.objects.restore(s.objects);restoreCampaignPushContext(e.scene,s.push);restoreCampaignPlayer(e.player,s.player);e.world.setMotionTransforms(campaignPushTransforms(new Map(),e.scene.pushables,{advancePrevious:false}),2);return e;}
function step(e,held){
 const {player:p,contacts,world,scene}=e,tick=p.tick;
 world.setMotionTransforms(campaignPushTransforms(new Map(),scene.pushables),2);
 p.update({held:new Set(held),pressed:new Set(),released:new Set()},{move:(from,to,player,c)=>{
  const r=world.move(from,to,player,{...c,afterFloor:(position,surface)=>{c.afterFloor?.(position,surface);if(!p.actionAudio.pushProcessed)contacts.beforeMove(position);}});
  contacts.process(r.contacts,{position:to,grounded:r.grounded,tick:p.tick});contacts.afterMove(r.position);return r;
 }});
 return{tick,position:{...p.position},animation:p.animation,active:structuredClone(scene.pushables.active),offset:[...[...scene.pushables.records.values()][0].offset],blocked:p.pushBlocked,events:structuredClone(contacts.events)};
}
const continuous=make(),rows=[];let split=null,splitAt=null,activeSnapshot=null;
for(let i=0;i<260;i++){
 const held=i<210?['forward']:[];
 rows.push(step(continuous,held));
 if(!split&&continuous.scene.pushables.active&&i>65){splitAt=i;activeSnapshot=snapshot(continuous);split=restore(activeSnapshot);}
 else if(split){step(split,held);assert.deepEqual(snapshot(split),snapshot(continuous),`split continuation at fixture update${i}`);}
}
assert(split,'Fixture must acquire actual Level12 box and reach a split point');
assert(rows.some(r=>r.events.some(e=>e.type==='push-acquired')),'Expected production face acquisition');
assert(rows.some(r=>r.offset[0]<-10),'Expected committed movement');
assert.equal(continuous.scene.pushables.active,null,'Release forward must drop the owner');
const pain=restore(activeSnapshot);pain.player.hurtDirection=1;
for(let i=0;i<4&&pain.scene.pushables.active;i++)step(pain,['forward']);
assert.equal(pain.scene.pushables.active,null,'Pain graph must release active push owner');
assert.equal(pain.player.animation,'fallfrnt');
const activated=restore(activeSnapshot),activatedId=activated.scene.pushables.active.id;
activated.objects.get(activatedId).runtimeFlags|=1;
step(activated,['forward']);
assert.equal(activated.scene.pushables.active,null,'Activated owner must release before body collision');
assert.equal(activated.objects.get(activatedId).runtimeFlags&8,0,'Temporary collision suppression must be cleared');
const backward=restore(activeSnapshot),beforeBackward=snapshot(backward),a=backward.scene.pushables.active;
assert.equal(backward.scene.pushables.advance(a.origin.map((v,i)=>v+a.direction[i]*(a.progress-8))),1,'Backward projected progress must refuse movement');
assert.deepEqual(snapshot(backward),beforeBackward,'Backward projection must leave all source state unchanged');
const obstructed=restore(activeSnapshot);let blockedRow=null,blockedAt=null;
for(let i=0;i<1200;i++){const row=step(obstructed,['forward']);if(row.blocked){blockedRow=row;blockedAt=i;break;}}
assert(blockedRow,'Actual Level12 neighboring geometry must eventually obstruct the translated box');
const blockedRecord=obstructed.scene.pushables.records.get(obstructed.scene.pushables.active.id),blockedOffset=[...blockedRecord.offset];
for(let i=0;i<12;i++)step(obstructed,['forward']);
assert.deepEqual(blockedRecord.offset,blockedOffset,'Repeated blocked source updates must roll back translation');
const suppressed=restore(activeSnapshot),suppressedOwner=suppressed.objects.get(suppressed.scene.pushables.active.id);
suppressedOwner.runtimeFlags|=8;suppressed.contacts.beforeMove(suppressed.player.position);suppressed.contacts.afterMove(suppressed.player.position);
assert.equal(suppressedOwner.runtimeFlags&8,8,'Probe cleanup must retain a pre-existing owner suppression bit');
const carry=make(),carryRecord=[...carry.scene.pushables.records.values()][0];
carry.player.position={x:(carryRecord.bounds.min[0]+carryRecord.bounds.max[0])/2,y:carryRecord.bounds.max[1],z:128};
carry.player.grounded=true;carry.player.groundObject=carryRecord.id;carry.player.groundMotion=carryRecord.id;
carryRecord.offset=[-12,0,0];carry.scene.pushables.apply(carryRecord);
const carryBefore=carry.player.position.x,carrySplit=restore(snapshot(carry));
step(carry,[]);step(carrySplit,[]);
assert.deepEqual(snapshot(carrySplit),snapshot(carry),'Restored previous transform must produce identical support carry');
assert.equal(carry.player.position.x,carryBefore-12,'First carried update must consume the -12 displacement');
const edgeCases={pain:{animation:pain.player.animation,active:pain.scene.pushables.active},activated:{active:activated.scene.pushables.active,runtimeFlags:activated.objects.get(activatedId).runtimeFlags},backwardUnchanged:true,priorSuppressionBitRetained:true,carry:{beforeX:carryBefore,afterX:carry.player.position.x,splitEqual:true},blocked:{afterUpdates:blockedAt+1,row:blockedRow,offsetAfter12More:[...blockedRecord.offset]}};
const inputs={},digest=file=>crypto.createHash('sha256').update(fs.readFileSync(file)).digest('hex');
function dependencies(file){file=path.normalize(file);if(inputs[file])return;inputs[file]=digest(file);for(const match of fs.readFileSync(file,'utf8').matchAll(/(?:from\s*|import\s*)['"]([^'"]+)['"]/g)){if(match[1].startsWith('.'))dependencies(path.join(path.dirname(file),match[1]));}}
dependencies('tools/campaign_push_split_check.mjs');
for(const file of ['scenes/level.12.json','models/charact/denis.win/output.bin.json','text/charact/denis.win/anim3.def'])inputs[base+file]=digest(base+file);
const report={scope:'Synthetic CPU placement beside actual Level12 box; current source-player/contact/push continuation with immutable D7 assets, not live/earned play, frozen-source equivalence or full generic adapter validation. Audio and unrelated scene/enemy systems absent.',inputs,splitAt,comparedUpdates:rows.length-1-splitAt,checks:['actual box acquisition','committed source-player push','rich active snapshot split equality each update','ordinary FORW release','pain release','activated owner release','backward projection refusal','actual mesh obstruction and repeated rollback','prior owner suppression bit retained','restored support carry equality'],edgeCases,rows};
fs.writeFileSync('evidence/native/campaign-level12/push-split-check.json',JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({splitAt,comparedUpdates:report.comparedUpdates,first:rows[0],last:rows.at(-1)}));
