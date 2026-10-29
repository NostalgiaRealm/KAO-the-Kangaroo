import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import { NativePlayer } from '../src/game/player.js';
import { NativePickups } from '../src/game/pickups.js';
import { NativeLifecycle } from '../src/game/lifecycle.js';
import { SimulationClock } from '../src/platform/clock.js';
const modelPath = new URL('../public/assets/models/charact/denis.win/output.bin.json', import.meta.url);
const textPath = new URL('../decoded/charact/denis.win/anim3.def', import.meta.url);
const available = fs.existsSync(modelPath) && fs.existsSync(textPath);
const model = available ? JSON.parse(fs.readFileSync(modelPath, 'utf8')) : null;
const definition = available ? fs.readFileSync(textPath, 'utf8') : null;
const input = { held: new Set(['forward']), pressed: new Set(), released: new Set() };
function setup() {
  const player = new NativePlayer(model, definition, { initialAnimation: 'stop' });
  const pickups = new NativePickups(player, [0, 1, 3, 7].map(type => ({ type, difficulty: 2, position: [1000, 0, 0] })));
  let world = { switch: 0 };
  const order = [];
  const lifecycle = new NativeLifecycle(player, pickups, { sceneId: 'level.01',
    captureWorld: () => world, resetWorld: () => { order.push('reset'); world = { switch: 0 }; },
    restoreWorld: state => { order.push('restore'); world = state; } });
  lifecycle.captureInitial();
  return { player, pickups, lifecycle, order, world: () => world };
}
test('death freezes movement and waits for the500-tick white fade before retrying at counter852', { skip: !available }, () => {
  const { player: p, lifecycle: life } = setup();
  p.cachedControls={turn:196,forward:2.3,strafe:.8};
  p.health = 0;
  let fade = 0;
  for (let i = 1; i <= 851; i++) {
    p.update(input); const events = life.update();
    if (events.some(e => e.type === 'death-fade')) { assert.equal(i, 351);assert.equal(events[0].durationTicks,500);assert.equal(events[0].startTick,350);fade++; }
    assert.ok(!events.some(e => e.type === 'respawn'));
  }
  assert.equal(fade, 1); assert.deepEqual(p.position, { x: 0, y: 0, z: 0 });
  assert.equal(p.animation, 'falldie');
  assert.equal(p.targetFrame, p.motions.get('falldie').frameCount - 1);
  p.update(input); assert.equal(life.update()[0].type, 'respawn');
  assert.equal(p.health, 100); assert.equal(p.animation, 'enter'); assert.equal(p.tick, 0); assert.equal(p.lives, 2);
  assert.deepEqual(p.cachedControls,{turn:0,forward:0,strafe:0});
  assert.equal(life.suspension.active(p.tick+4),false);
  assert.equal(life.presentation.frame.fade.alpha,0);assert.equal(life.presentation.frame.mask.progress,0);assert.equal(life.presentation.mask.start,0);
});
test('checkpoint restores archived world/tick/freeze but keeps current inventory and persistent collections', { skip: !available }, () => {
  const { player: p, pickups, lifecycle: life, order, world } = setup();
  p.position = { x: 12, y: 30, z: 40 }; p.tick = 160; p.yawUnits = 3000; pickups.freezeTicks = 750;
  world().switch = 1;
  assert.ok(pickups.placeCheckpoint({ held: new Set(['checkpoint']), groundNormalY: 1, sceneId: 'level.01', tick: 160 }, () => life.captureCheckpoint()));
  world().switch = 2;
  for (const item of pickups.items) pickups.collect(item);
  const inventory = { coins: p.coins, gloves: p.gloves, checkpoints: p.checkpoints };
  p.position.x = 90; p.speedupFrames = 120; p.health = 0; p.deathTicks = 501;p.cachedControls={turn:317,forward:1.15,strafe:-.8};
  assert.equal(life.update()[0].type, 'respawn');
  assert.deepEqual(order, ['reset', 'restore', 'restore']); assert.deepEqual(world(), { switch: 1 });
  assert.deepEqual(p.position, { x: 12, y: 30, z: 40 }); assert.equal(p.tick, 160); assert.equal(p.yawUnits, 3000);
  assert.equal(pickups.freezeTicks, 750); assert.equal(p.speedupFrames, 0);
  assert.deepEqual(p.cachedControls,{turn:0,forward:0,strafe:0},'real checkpoint retry clears the pre-death cached controls after world restore');
  assert.equal(life.suspension.lastLoadTick,160);assert.equal(life.suspension.active(163),false);assert.equal(life.suspension.active(164),true);assert.equal(life.suspension.active(346),true);assert.equal(life.suspension.active(347),false);
  assert.deepEqual({ coins: p.coins, gloves: p.gloves, checkpoints: p.checkpoints }, inventory);
  assert.deepEqual(pickups.items.map(i => i.active), [false, true, false, true]);
});
test('one remaining retry respawns at zero; subsequent death emits game over without restoring world', { skip: !available }, () => {
  const { player: p, lifecycle: life, order } = setup();
  p.lives = 1; p.health = 0; p.deathTicks = 501;
  assert.equal(life.update()[0].type, 'respawn'); assert.equal(p.lives, 0);
  //The new level's opening mask is a real source gate, so allow it to finish
  //before independently probing the no-active-presentation death dispatch.
  for(let i=0;i<127;i++){p.update(input);life.update();}
  p.health = 0; p.deathTicks = 501;
  assert.equal(life.update()[0].type, 'game-over'); assert.equal(life.gameOver, true);
  assert.deepEqual(order, ['reset', 'restore']);
});

test('real lifecycle normalizes all four original retry/game-over sequences to one8ms presentation sample', {skip:!available},()=>{
  const native=JSON.parse(fs.readFileSync(new URL('../evidence/native/transition-mask-emulated.json',import.meta.url))).lifecycle.filter(c=>c.renderEveryTicks===1);
  function run(c,schedule){const{player:p,lifecycle:life}=setup(),clock=new SimulationClock(.008),rows=[];p.lives=c.lives;let now=0,index=0,tick=0,result;
    clock.frame(0,()=>{});
    while(!result&&tick<1000){now+=schedule[index++%schedule.length];clock.frame(now,()=>{
      if(result)return;p.tick=tick+1;p.health=0;p.deathTicks=c.fall?0:tick+1;p.fallTicks=c.fall?tick+1:0;
      const events=life.update({tick});for(const e of events)if(e.type==='death-fade')rows.push({tick:e.startTick,duration:e.durationTicks,color:e.color,mask:e.mask});
      const event=events.find(e=>e.type==='respawn'||e.type==='game-over');if(event)result={tick,counter:tick+1,type:event.type,rows};tick++;
    });for(let draw=0;draw<3;draw++)structuredClone(life.presentation.frame);}
    return result;
  }
  for(const c of native){const expected=run(c,[.008]);assert.equal(expected.tick,c.dispatchTick);assert.equal(expected.counter,c.counter);assert.equal(expected.type,c.lives?'respawn':'game-over');
    assert.deepEqual(expected.rows,[{tick:c.fall?125:350,duration:c.fall&&c.lives?125:500,color:c.fall&&c.lives?0xff000000:0xffffffff,mask:c.lives?null:1}]);
    for(const schedule of [[1/30],[1/60],[1/120],[1/144],[1/240],[.004,.01,.033,.011,.018]])assert.deepEqual(run(c,schedule),expected);
  }
});
