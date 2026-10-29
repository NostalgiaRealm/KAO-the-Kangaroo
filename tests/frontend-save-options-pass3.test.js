import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {readFileSync} from 'node:fs';
import {NativeCampaign} from '../src/game/campaign.js';
import {BrowserStore} from '../src/platform/storage.js';
import {writeNativeSave,parseNativeSave} from '../src/game/native-save.js';
const metadata=JSON.parse(readFileSync(new URL('../public/assets/progression.json',import.meta.url)));
const fixture=()=>{const values=new Map(),store=new BrowserStore({getItem:k=>values.get(k)??null,setItem:(k,v)=>values.set(k,v)});return {store,campaign:new NativeCampaign(store,metadata)};};
const main=fs.readFileSync(new URL('../src/main.js',import.meta.url),'utf8');
//449c84: Continue keeps the live campaign (cheat-raised checkpoint stock survives).
test('main-menu Continue enters the map without reloading a live campaign',()=>{
  assert.match(main,/case 'continue': try \{ if \(!campaign\.state\) campaign\.loadSlot\(0\); else if \(campaign\.active\) campaign\.backToMap\(\); openWorldMap\(\);/);
});
//4aecfa: a written file has no data after its records.
test('loading drops trailing words so the next save has the original size',()=>{
  const {store,campaign}=fixture();campaign.newGame(2);campaign.backToMap();
  const state={...campaign.state,trailingWords:[1,2,3]};assert.equal(campaign.importSlot(writeNativeSave(state),1).valid,true);
  campaign.loadSlot(1);assert.equal(campaign.state.trailingWords,undefined);
  assert.equal(parseNativeSave(campaign.exportSlot(0)).trailingWords?.length??0,0);
});
//4b08ca does not set 6473d0.
test('merging ride ticks does not dirty the campaign',()=>{
  const {campaign}=fixture();campaign.newGame(2);campaign.backToMap();campaign.state.levels[2].unlocked=1;campaign.selectLevel(2);campaign.enterLevel();
  campaign.dirty=false;campaign.snapshot({player:{coins:0,gloves:1,lives:3,checkpoints:1,health:100},pickups:{items:[]},vehicleTicks:900});
  assert.equal(campaign.state.vehicleTicks[0],900);assert.equal(campaign.dirty,false);
});
//44a0b4 MENU row argument0: current.sav or a new-game state (402c7f).
test('the Load page MENU row previews current.sav or a new-game state',()=>{
  const {campaign}=fixture();assert.deepEqual(campaign.previewCurrentOrNew().unlocked.filter(Boolean).length,1);
  campaign.newGame(2);campaign.backToMap();campaign.state.levels[3].unlocked=1;campaign.flushCurrent(true);
  assert.equal(campaign.previewCurrentOrNew().unlocked.filter(Boolean).length,2);
});
test('Escape on Controls returns to Options; Restore Keys in a level resumes; Save rows do not preview; slider jump keys are blocked',()=>{
  assert.match(main,/function escapeNativeDialog\(\)\{\n  if\(menuChange\?\.view===optionsView&&optionsView\.kind==='controls'\)\{openNativeSubpage\('options'\);return;\}/);
  //PD077 extends the close to the map pause when the last scene's menu.enable is 0.
  assert.match(main,/action==='restore'\)\{restoreBindings\(\);savePreferences\(\);if\(mode==='paused'&&\(priorMode==='playing'\|\|priorMode==='worldmap'&&!sceneMenuEnabled\)\)\{endNativeDialog\(\);resume\(\);\}\}/);
  assert.match(main,/const load=slotsView\?\.kind!=='save'&&menuChange\?\.view===slotsView;/);
  assert.match(main,/\['Home','End','PageUp','PageDown'\]\.includes\(e\.code\)&&document\.activeElement\?\.matches\?\.\('\.frontend-menu-range'\)\)e\.preventDefault\(\);/);
});
