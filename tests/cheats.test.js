import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { parseNativeCheats, NativeCheatMatcher, NATIVE_CHEAT_TOKENS } from '../src/game/cheats.js';
import { NativeCampaign } from '../src/game/campaign.js';
import { parseNativeSave } from '../src/game/native-save.js';
import { BrowserStore } from '../src/platform/storage.js';
import { damagePlayer } from '../src/game/pickups.js';

const shipped=parseNativeCheats(readFileSync(new URL('../public/assets/text/text/cheatspc.def',import.meta.url),'utf8'));
const T=name=>NATIVE_CHEAT_TOKENS.indexOf(name);
test('shipped cheatspc.def parses to the original start key and nine sequences',()=>{
  assert.equal(shipped.start,T('JUMP'));
  assert.deepEqual(shipped.sequences[0],['FORW','FORW','TRNL','BACK','DROP'].map(T));
  assert.deepEqual(shipped.sequences[8],['BACK','FIRE3','FIRE2','FIRE1','FORW','TRNL','TRNR'].map(T));
  assert.equal(shipped.sequences.length,9);
  assert.equal(parseNativeCheats('KeyCheatStart = JUMP\nSeqNextLevel = NOPE').sequences[0][0],0);
});
const ACTION={FORW:'forward',BACK:'backward',TRNL:'turnLeft',TRNR:'turnRight',DROP:'checkpoint',LOOK:'look',FIRE1:'punch',FIRE2:'tail',FIRE3:'glove',TRNH:'turnAround'};
function enter(matcher,keys){let result;for(const key of keys){result=matcher.update(new Set(['jump',ACTION[key]]));if(result?.id!==null&&result)return result;matcher.update(new Set(['jump']));}return result;}
//4b1580: one key per frame while JUMP is held; repeats need a release.
test('a held-JUMP sequence matches exactly, repeated keys need a release',()=>{
  const m=new NativeCheatMatcher(shipped);
  assert.deepEqual(enter(m,['FORW','FORW','TRNL','BACK','DROP']),{id:0});
  const n=new NativeCheatMatcher(shipped);
  n.update(new Set(['jump','forward']));n.update(new Set(['jump','forward']));assert.equal(n.count,1);
  assert.equal(n.update(new Set(['forward'])),null);assert.equal(n.count,0);
});
test('wrong keys keep the buffer until ten keys, then reset',()=>{
  const m=new NativeCheatMatcher(shipped);
  for(let i=0;i<9;i++){m.update(new Set(['jump',i&1?'look':'turnAround']));}
  assert.equal(m.count,9);m.update(new Set(['jump','look']));assert.equal(m.count,0);assert.equal(m.last,-1);
});
const campaign=()=>{const values=new Map();const c=new NativeCampaign(new BrowserStore({getItem:k=>values.get(k)??null,setItem:(k,v)=>values.set(k,v)}),JSON.parse(readFileSync(new URL('../public/assets/progression.json',import.meta.url))));c.newGame(2);c.backToMap();return c;};
//4b1699-4b17a2 effects; 4b1686 cheated flag; 4aeca0(0) save.
test('cheat effects, caps, cheated flag and the immediate save',()=>{
  const c=campaign();
  c.applyCheat(0);assert.equal(c.state.levels[1].unlocked,1);assert.equal(parseNativeSave(c.exportSlot(0)).cheated,true);
  c.applyCheat(1);assert.equal(c.state.levels.slice(0,-1).every(l=>l.unlocked),true);assert.equal(c.state.levels.at(-1).unlocked,0);
  c.applyCheat(0);assert.equal(c.state.levels.at(-1).unlocked,1);
  for(let i=0;i<60;i++)c.applyCheat(2);assert.equal(c.checkpointStock,50);
  c.state.lives=98;c.applyCheat(4);c.applyCheat(4);assert.equal(c.state.lives,99);
  c.state.gloves=0;c.applyCheat(6);assert.deepEqual([c.unlimited.gloves,c.state.gloves],[true,1]);
  c.applyCheat(8);c.applyCheat(7);c.applyCheat(5);assert.deepEqual(c.unlimited,{energy:true,gloves:true,lives:true,checkpoints:true});
  assert.equal(c.enterLevel(0).inventory.checkpoints,50);
  c.backToMap();c.loadSlot(0);assert.equal(c.checkpointStock,1);assert.equal(c.unlimited.energy,true);
});
test('unlimited energy still admits damage of 100 or more',()=>{
  const p={health:100,yawUnits:0,config:{},cheats:{energy:true}};
  damagePlayer(p,20,{tick:1000});assert.equal(p.health,100);
  damagePlayer(p,100,{tick:5000});assert.equal(p.health,0);
});
