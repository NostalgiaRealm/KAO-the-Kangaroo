import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {queueNativeSceneTransition} from '../src/game/scene-transition.js';
import {SceneEvents} from '../src/scene-events.js';
import {NativeEvents,parseEventProgram} from '../src/game/events.js';
import {NativeCampaign} from '../src/game/campaign.js';
import {BrowserStore} from '../src/platform/storage.js';

const json = file => JSON.parse(fs.readFileSync(new URL(file, import.meta.url)));
const metadata = json('../public/assets/progression.json');
const native = json('../evidence/native/bonus-transition-emulated.json');

test('bonus transition agrees with original guards and125-tick delay for all authored targets', () => {
  assert.equal(native.cases.length, 168);
  for (const c of native.cases) {
    const result = queueNativeSceneTransition({kind:'bonus',target:c.target}, 400,
      {pending:c.pending ? {kind:'next'} : null,bonusArchive:c.bonusArchive ? {} : null});
    const accepted = c.native.state === 12;
    assert.equal(!!result, accepted, JSON.stringify(c));
    if (accepted) {
      assert.equal(result.target, c.native.target);
      assert.equal(result.due - result.start, c.native.remainingTicks);
      assert.deepEqual(c.native.events, [{call:'402810',args:[31]}, ...(c.maskEnabled ? [{call:'403099',args:[125,0]}] : [])]);
    } else {
      assert.equal(c.native.target, 'previous');
      assert.equal(c.native.remainingTicks, 999);
      assert.deepEqual(c.native.events, []);
    }
  }
});

test('all21 shipped vBonus handlers reach campaign entry on all3 difficulties without misc metadata gating', () => {
  let count = 0, formerlyRejected = 0;
  const targets = new Set();
  for (const level of metadata.levels) {
    const data = json(`../public/assets/scenes/${level.scene}.json`);
    for (const script of [data.scripts.prog_ini, data.scripts.prog_run]) {
      for (const rule of parseEventProgram(script).rules) for (const action of [...rule.actions,...rule.otherwise]) {
        if (action.method !== 'vbonus') continue;
        targets.add(action.args[0]);
        for (const difficulty of [1,2,4]) {
          assert.ok(rule.mask & difficulty);
          const values = new Map();
          const store = new BrowserStore({getItem:key=>values.get(key)??null,setItem:(key,value)=>values.set(key,value)});
          const campaign = new NativeCampaign(store, metadata);
          campaign.newGame(difficulty);campaign.backToMap();campaign.state.levels[level.index].unlocked=1;
          campaign.enterLevel(level.index);
          // Use the production resolver, not a successful fallback for a
          // missing handler. Unrelated systems decline this global command.
          const adapter = Object.create(SceneEvents.prototype);
          Object.assign(adapter,{scene:{difficulty,props:data.config},particles:{resolve:()=>undefined},actors:new Map(),moving:new Map(),requests:[]});
          const handler = adapter.resolve(action);
          assert.equal(typeof handler, 'function');handler();
          assert.deepEqual(adapter.requests,[{kind:'bonus',target:action.args[0]}]);
          const pending=queueNativeSceneTransition(adapter.requests[0], 100, {bonusArchive:campaign.active.archive});
          assert.equal(pending.target, action.args[0]);assert.equal(pending.due,225);
          const parentArchive={sceneId:level.scene,tick:225,checkpoint:{tick:80},objects:[true,false]};
          const snapshot={player:{coins:0,gloves:1,lives:3,checkpoints:1,health:100},pickups:{items:[]}};
          const bonus=campaign.beginBonus(pending.target,snapshot,parentArchive);
          assert.equal(bonus.kind,'bonus');assert.equal(bonus.sceneId,pending.target);
          assert.equal(queueNativeSceneTransition(adapter.requests[0],225,{bonusArchive:campaign.active.archive}),null);
          assert.throws(()=>campaign.beginBonus(pending.target,snapshot,parentArchive),{code:'bonus-state'});
          const back=campaign.returnFromBonus(snapshot);
          assert.deepEqual(back.restore,parentArchive);assert.equal(back.sceneId,level.scene);
          if(String(data.config?.[`bonus.${{1:'easy',2:'normal',4:'hard'}[difficulty]}`]).toLowerCase()!=='true')formerlyRejected++;
          count++;
        }
      }
    }
  }
  assert.equal(targets.size,21);assert.equal(count,63);assert.equal(formerlyRejected,61);
});

test('vNext replaces bonus entry while an accepted next or return retains the original guard', () => {
  const pending={kind:'bonus',target:'bonus.02',start:20,due:145};
  assert.deepEqual(queueNativeSceneTransition({kind:'next',target:'anything'},24,{pending}),{kind:'next',target:'anything',start:24,due:149});
  for(const kind of ['next','return'])assert.equal(queueNativeSceneTransition({kind:'next',target:'anything'},24,{pending:{kind}}),null);
  assert.deepEqual(queueNativeSceneTransition({kind:'next',target:'anything'},24,{bonusArchive:{tick:10}}),
    {kind:'next',target:'anything',start:24,due:149});
});

test('Level2 retains its authored Easy zone disable and delayed Normal/Hard entrance', () => {
  const data=json('../public/assets/scenes/level.02.json');
  const sourceZone=data.zones.find(z=>z.name.toLowerCase()==='zone_bonus');
  const initial=parseEventProgram(data.scripts.prog_ini).rules.filter(r=>r.actions.some(a=>a.object==='z_zone_bonus'));
  const running=parseEventProgram(data.scripts.prog_run).rules.filter(r=>r.actions.some(a=>a.method==='vbonus'));
  assert.equal(initial.length,1);assert.equal(running.length,1);
  for(const difficulty of [1,2,4]){
    const adapter=Object.create(SceneEvents.prototype);
    const position=Object.fromEntries(['x','y','z'].map((key,i)=>[key,(sourceZone.min[i]+sourceZone.max[i])/2-(i===1?64:0)]));
    Object.assign(adapter,{scene:{difficulty},player:{position},particles:{resolve:()=>undefined},actors:new Map(),moving:new Map(),requests:[],zones:new Map([['zone_bonus',{...sourceZone,enabled:true}]])});
    adapter.events=new NativeEvents('','',{difficulty,resolve:c=>adapter.resolve(c)});
    // Execute the actual entrance-related source rules; unrelated scene
    // initialization/rendering and player traversal are outside this fixture.
    adapter.events.initial.rules=initial;adapter.events.running.rules=running;
    adapter.events.start();adapter.events.update(0);
    assert.equal(adapter.zones.get('zone_bonus').enabled,difficulty!==1);
    assert.equal(adapter.requests.length,0);
    adapter.events.update(16);assert.equal(adapter.requests.length,0);
    adapter.events.update(20);
    assert.deepEqual(adapter.requests,difficulty===1?[]:[{kind:'bonus',target:'bonus.02'}]);
    assert.equal(adapter.events.variables.get('b_bonus')??false,difficulty!==1);
    assert.equal(adapter.events.unsupported.size,0);
  }
});
