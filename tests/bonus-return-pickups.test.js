import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeCampaign} from '../src/game/campaign.js';
import {NativePickups} from '../src/game/pickups.js';
import {NativeLifecycle} from '../src/game/lifecycle.js';
import {NativePlayer} from '../src/game/player.js';
import {BrowserStore} from '../src/platform/storage.js';

const read=path=>JSON.parse(fs.readFileSync(new URL(path,import.meta.url)));
const native=read('../evidence/native/bonus-return-pickups-emulated.json');
const metadata=read('../public/assets/progression.json');
const model=read('../public/assets/models/charact/denis.win/output.bin.json');
const definition=fs.readFileSync(new URL('../decoded/charact/denis.win/anim3.def',import.meta.url),'utf8');
function setup(lives=2){
 const values=new Map(),store=new BrowserStore({getItem:k=>values.get(k)??null,setItem:(k,v)=>values.set(k,v)});
 const campaign=new NativeCampaign(store,metadata);campaign.newGame();
 const player=new NativePlayer(model,definition,{initialAnimation:'stop'});
 Object.assign(player,{coins:562,gloves:0,lives,checkpoints:0,health:70});
 const parent=new NativePickups(player,[0,1,4,7,9,10,3].map(type=>({type,difficulty:2,position:[1000,0,0]})));
 for(const item of parent.items){item.active=false;item.collected=true;}
 const checkpoint={tick:2472,position:{x:1,y:2,z:3}};
 const archive={items:structuredClone(parent.items),freezeTicks:27,checkpoint};
 campaign.beginBonus('bonus.01',{player,pickups:parent},{tick:9300,pickups:archive});
 const pickups=new NativePickups(player,[{type:0,difficulty:2,position:[1000,0,0]}]);
 const calls=[];
 const lifecycle=new NativeLifecycle(player,pickups,{sceneId:'bonus.01',captureWorld:()=>({}),
  onRetryCommit:()=>{calls.push({lives:player.lives,health:player.health});campaign.consumeRetry();},
  resetWorld:()=>calls.push({reset:true})});
 lifecycle.captureInitial();lifecycle.captureInitialArchive();
 return {campaign,player,parent,pickups,lifecycle,calls,archive};
}

test('parent pickup restore matches original4b06b0 optional application for all11item types',()=>{
 for(const c of native.cases){
  const pickups=new NativePickups({config:{}},c.items),archive={items:structuredClone(c.items),freezeTicks:23,checkpoint:{tick:2472}};
  const before=structuredClone(archive);
  pickups.restoreParentArchive(archive,{collectedWords:c.collectedWords,applyCollected:c.apply});
  assert.deepEqual(pickups.items.map(({active,hidden,resolvedType})=>({active,hidden,resolvedType})),c.native.items.map(({active,hidden,resolvedType})=>({active,hidden,resolvedType})),`apply=${c.apply}`);
  assert.equal(pickups.freezeTicks,23);assert.deepEqual(pickups.checkpoint,{tick:2472});
  pickups.items[0].hidden=false;pickups.checkpoint.tick=99;assert.deepEqual(archive,before,'restore owns detached pickup/checkpoint objects');
 }
});

test('death-free return keeps consumed parent healing/effects and carries bonus inventory without saving',()=>{
 const {campaign,player,parent,pickups,archive}=setup(),durable=campaign.exportSlot(0);
 player.health=35;player.coins=575;player.lives=3;
 const entry=campaign.finishScene({player,pickups});
 parent.restoreParentArchive(entry.restore.pickups,{collectedWords:entry.collectedWords,applyCollected:entry.restoreCollectedState});
 assert.equal(entry.restoreCollectedState,false);assert.equal(entry.restore.tick,9300);
 assert.deepEqual(parent.items,archive.items);assert.deepEqual(parent.checkpoint,archive.checkpoint);
 assert.equal(entry.returnHealth,35);assert.equal(entry.inventory.coins,575);assert.equal(entry.inventory.lives,3);
 assert.deepEqual(campaign.exportSlot(0),durable);assert.equal(campaign.active.archive,null);
});

test('actual bonus retry sets restoration flag before reset and carries spent life; next bonus starts clean',()=>{
 const {campaign,player,parent,pickups,lifecycle,calls}=setup();
 player.health=0;player.deathTicks=501;
 lifecycle.update({deferRetry:true});assert.equal(campaign.active.bonusHadRetry,false);
 const result=lifecycle.commitRetry();assert.equal(result[0].type,'respawn');
 assert.deepEqual(calls[0],{lives:2,health:0});assert.deepEqual(calls[1],{reset:true});
 assert.equal(player.lives,1);assert.equal(player.health,100);assert.equal(campaign.active.bonusHadRetry,true);
 const entry=campaign.finishScene({player,pickups});assert.equal(entry.restoreCollectedState,true);
 parent.restoreParentArchive(entry.restore.pickups,{collectedWords:entry.collectedWords,applyCollected:entry.restoreCollectedState});
 assert.deepEqual(parent.items.map(i=>i.active),[false,true,true,true,true,true,false]);
 campaign.beginBonus('bonus.01',{player,pickups:parent},{tick:9500});
 assert.equal(campaign.active.bonusHadRetry,false);
});

test('canceled pending retry does not mark bonus parent for reapplication',()=>{
 const {campaign,player,lifecycle,calls}=setup();player.health=0;player.deathTicks=501;
 lifecycle.update({deferRetry:true});lifecycle.cancelRetry();assert.deepEqual(lifecycle.commitRetry(),[]);
 assert.deepEqual(calls,[]);assert.equal(campaign.active.bonusHadRetry,false);
});

test('zero remaining lives consumes bonus retry before game over, with no parent return or world reset',()=>{
 const {campaign,player,lifecycle,calls}=setup(0);player.health=0;player.deathTicks=501;
 lifecycle.update({deferRetry:true});const result=lifecycle.commitRetry();
 assert.equal(result[0].type,'game-over');assert.equal(campaign.active.bonusHadRetry,true);
 assert.deepEqual(calls,[{lives:0,health:0}]);
 const end=campaign.gameOver();assert.equal(end.kind,'main-menu');assert.equal(campaign.active,null);
 assert.equal(campaign.slots()[0].exists,false);
});
