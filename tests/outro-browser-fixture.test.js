import test from 'node:test';
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {bossOutroEntryFixture,outroCampaignFixture,OUTRO_FIXTURE_COMMAND} from './fixtures/outro-transition.js';
import {parseEventProgram} from '../src/game/events.js';
import {NativeCampaign} from '../src/game/campaign.js';
import {parseNativeSave} from '../src/game/native-save.js';
import {BrowserStore} from '../src/platform/storage.js';

const load=path=>JSON.parse(readFileSync(new URL(`../public/assets/${path}`,import.meta.url)));
test('outro response fixture appends only the shipped victory action, preserving original boss and film data',()=>{
  const original=load('scenes/boss.05.json'),before=structuredClone(original),fixture=bossOutroEntryFixture(original);
  assert.equal(fixture.scripts.prog_ini,original.scripts.prog_ini+OUTRO_FIXTURE_COMMAND);
  const authored=parseEventProgram(original.scripts.prog_run),setup=parseEventProgram(fixture.scripts.prog_ini);
  assert.deepEqual(setup.diagnostics,[]);assert.deepEqual(setup.rules.at(-1).actions,authored.rules[0].actions);
  assert.deepEqual(setup.rules.at(-1).conditions,[]);assert.deepEqual(authored.rules[0].conditions.map(c=>[c.object,c.method]),[['b_angle','bvalue']]);
  fixture.scripts.prog_ini=original.scripts.prog_ini;assert.deepEqual(fixture,original);assert.deepEqual(original,before);
  for(const item of load('manifest.json').outro)assert.throws(()=>bossOutroEntryFixture(load(`scenes/${item.scene}.json`)),/shipped boss/);
});

test('real final-boss campaign stages completion without a write and commits EXTRA only after finishOutro',()=>{
  const metadata=load('progression.json'),record=outroCampaignFixture(metadata),values=new Map(),writes=[];
  const storage={getItem:key=>values.get(key)??null,setItem:(key,value)=>{writes.push(key);values.set(key,value);}},store=new BrowserStore(storage);
  store.write('campaign:0',record);writes.length=0;
  const before=values.get('kao-port-v1:campaign:0'),campaign=new NativeCampaign(store,metadata);
  assert.equal(campaign.loadSlot(0).selected,29);assert.equal(campaign.mapState().unlocked[30],false);
  const entry=campaign.enterLevel();assert.equal(entry.sceneId,'boss.05');
  const transition=campaign.finishScene({player:entry.inventory,pickups:{items:[]}});
  assert.deepEqual(transition,{kind:'outro',sceneId:'movies/outro'});assert.equal(campaign.active.awaitingOutro,true);
  assert.deepEqual(writes,[]);assert.equal(values.get('kao-port-v1:campaign:0'),before);assert.equal(campaign.mapState().unlocked[30],false);
  const end=campaign.finishOutro(),saved=parseNativeSave(Uint8Array.from(store.read('campaign:0').bytes));
  assert.equal(end.kind,'map');assert.equal(end.extraUnlocked,true);assert.equal(end.selected,30);
  assert.equal(saved.currentLevel,30);assert.equal(saved.levels[30].unlocked,1);assert.equal(campaign.active,null);
  assert.deepEqual(writes,['kao-port-v1:campaign:0']);assert.notEqual(values.get('kao-port-v1:campaign:0'),before);
});

test('the unmodified four-shot outro takes81.92logical seconds before scene-loading time',()=>{
  const manifest=load('manifest.json');assert.equal(manifest.outro.length,4);
  const ticks=manifest.outro.map(item=>(load(`scenes/${item.scene}.json`).camera.tracks[0].frameCount-1)*8);
  assert.deepEqual(ticks,[2400,3200,800,3840]);assert.equal(ticks.reduce((a,b)=>a+b,0)/125,81.92);
});
