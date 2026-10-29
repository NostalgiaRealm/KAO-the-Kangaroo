import test from 'node:test';
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {WorldMapView} from '../src/world-map.js';
import {NativeCampaign} from '../src/game/campaign.js';
import {BrowserStore} from '../src/platform/storage.js';

const metadata=JSON.parse(readFileSync(new URL('../public/assets/progression.json',import.meta.url)));
function fixture(t,{difficulty=2,start,admit=()=>true}={}){
  const previousDocument=globalThis.document;
  const document={activeElement:null,createElement(tag){return{tagName:tag.toUpperCase(),style:{},attributes:{},disabled:false,
    setAttribute(key,value){this.attributes[key]=value;},focus(){document.activeElement=this;},click(){if(!this.disabled)return this.onclick?.();}};}};
  globalThis.document=document;t.after(()=>{globalThis.document=previousDocument;});
  const regions={children:[],append(button){this.children.push(button);}},menu=document.createElement('button'),description={textContent:''};
  const root={querySelector(selector){
    if(selector==='canvas')return{getContext:()=>({})};
    if(selector==='.map-regions')return regions;
    if(selector==='[data-map=menu]')return menu;
    if(selector==='.map-description')return description;
    throw new Error(`Unexpected map control: ${selector}`);
  }};
  const values=new Map(),store=new BrowserStore({getItem:key=>values.get(key)??null,setItem:(key,value)=>values.set(key,value)});
  const campaign=new NativeCampaign(store,metadata);campaign.newGame(difficulty);campaign.backToMap();
  const selections=[],entries=[];let menus=0;
  const view=new WorldMapView(root,metadata,{select:index=>{
    if(!admit())return false;
    const accepted=campaign.selectLevel(index);selections.push(index);view.show(campaign.mapState());return accepted;
  },start:()=>{if(start)return start();campaign.flushCurrent();const entry=campaign.enterLevel();entries.push(entry);return entry;},menu:()=>menus++});
  view.show(campaign.mapState());
  return{document,view,campaign,values,entries,selections,menu,description,get menus(){return menus;}};
}

test('clicking the currently selected unlocked region starts it without a separate Start control',async t=>{
  const f=fixture(t,{difficulty:4}),before=f.campaign.mapState();
  assert.equal(await f.view.buttons[before.selected].click(),true);
  assert.equal(f.entries.length,1);assert.deepEqual(f.selections,[before.selected]);
  assert.equal(f.entries[0].sceneId,before.sceneId);assert.equal(f.entries[0].difficulty,4);
  assert.deepEqual(f.entries[0].inventory,{...before.inventory,checkpoints:1,health:100});
});

test('clicking another unlocked region selects it first and preserves campaign difficulty and committed inventory',async t=>{
  const f=fixture(t,{difficulty:1});f.campaign.state.levels[1].unlocked=1;
  Object.assign(f.campaign.state,{coins:123,lives:4,gloves:2});f.view.show(f.campaign.mapState());
  assert.equal(await f.view.buttons[1].click(),true);
  assert.equal(f.entries[0].index,1);assert.equal(f.entries[0].sceneId,metadata.levels[1].scene);
  assert.equal(f.entries[0].difficulty,1);
  assert.deepEqual(f.entries[0].inventory,{coins:123,lives:4,gloves:2,checkpoints:1,health:100});
  assert.equal(f.campaign.state.currentLevel,1);
});

test('locked and preview-rejected activation cannot select, start or change the current campaign',async t=>{
  let admitted=true;const f=fixture(t,{admit:()=>admitted}),before=JSON.stringify(f.campaign.state);
  assert.equal(f.view.buttons[1].disabled,true);assert.equal(f.view.buttons[1].click(),undefined);
  assert.equal(await f.view.activate(1),false);assert.equal(await f.view.activate(-1),false);
  const preview=f.campaign.mapState();preview.unlocked[1]=true;preview.selected=1;f.view.show(preview);admitted=false;
  assert.equal(await f.view.buttons[1].click(),false);
  assert.deepEqual(f.selections,[]);assert.deepEqual(f.entries,[]);assert.equal(JSON.stringify(f.campaign.state),before);
  f.menu.click();assert.equal(f.menus,1);
});

test('pending launch blocks duplicate pointer or controller confirmation and releases after failure',async t=>{
  let resolve,calls=0;
  const pending=new Promise(ok=>{resolve=ok;});
  const f=fixture(t,{start:()=>{calls++;return pending;}});
  const launch=f.view.buttons[0].click();
  assert.equal(await f.view.activate(),false);assert.equal(await f.view.buttons[0].click(),false);
  assert.equal(calls,1);assert.deepEqual(f.selections,[0]);resolve();assert.equal(await launch,true);
  const failed=new Error('Controlled load failure');
  f.view.start=()=>Promise.reject(failed);
  await assert.rejects(f.view.activate(),error=>error===failed);assert.equal(f.view.activating,false);
  f.view.start=()=>{calls++;};assert.equal(await f.view.activate(),true);assert.equal(calls,2);
});

test('directional selection and focus remain separate from activation; passive previews never steal focus',async t=>{
  const f=fixture(t);for(let i=0;i<8;i++)f.campaign.state.levels[i].unlocked=1;
  f.view.show(f.campaign.mapState());assert.equal(f.view.focusSelected(),true);
  assert.strictEqual(f.document.activeElement,f.view.buttons[0]);assert.equal(f.entries.length,0);
  assert.equal(f.campaign.select('right'),true);const selected=f.campaign.state.currentLevel;
  f.view.show(f.campaign.mapState());f.view.focusSelected();
  assert.strictEqual(f.document.activeElement,f.view.buttons[selected]);assert.equal(f.entries.length,0);
  f.menu.focus();f.view.show({...f.campaign.mapState(),selected:0});assert.strictEqual(f.document.activeElement,f.menu);
  f.view.show(f.campaign.mapState());f.view.focusSelected();
  // Native button Enter/Space generates click; the existing input adapter
  // excludes that key from action input to avoid a second activation.
  assert.equal(await f.document.activeElement.click(),true);assert.equal(f.entries[0].index,selected);
});
