import test from 'node:test';
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {checkpointRetryFixture,CHECKPOINT_RETRY_COMMAND,CHECKPOINT_RETRY_DAMAGE_TICK} from './fixtures/checkpoint-retry.js';
import {NativeEvents} from '../src/game/events.js';
import {NativePlayer} from '../src/game/player.js';
import {NativePlayerEffects} from '../src/game/player-effects.js';
const read=path=>readFileSync(new URL(`../${path}`,import.meta.url),'utf8');

test('retry browser response preserves the complete original scene except one appended initialization command',()=>{
  const source=JSON.parse(read('public/assets/scenes/level.01.json')),before=structuredClone(source),fixture=checkpointRetryFixture(source);
  assert.deepEqual(source,before);assert.equal(fixture.scripts.prog_ini,source.scripts.prog_ini+CHECKPOINT_RETRY_COMMAND);
  fixture.scripts.prog_ini=source.scripts.prog_ini;assert.deepEqual(fixture,source);
  assert.throws(()=>checkpointRetryFixture({...source,id:'bonus.01'}),/Level1/);
});

test('queued original retry fixture action reaches the real damage handler only at320, past release protection',()=>{
  const model=JSON.parse(read('public/assets/models/charact/denis.win/output.bin.json'));
  const player=new NativePlayer(model,read('decoded/charact/denis.win/anim3.def'));
  const effects=new NativePlayerEffects(player),events=new NativeEvents(CHECKPOINT_RETRY_COMMAND,'',{difficulty:2,resolve:c=>effects.resolve(c)});
  assert.equal(player.releaseVersion,1);events.start();assert.equal(events.queue.length,1);
  assert.equal(events.queue[0].due,CHECKPOINT_RETRY_DAMAGE_TICK);
  for(let tick=0;tick<CHECKPOINT_RETRY_DAMAGE_TICK;tick+=4){player.tick=tick;events.update(tick);assert.equal(player.health,100);}
  assert.deepEqual(effects.events,[]);player.tick=CHECKPOINT_RETRY_DAMAGE_TICK;events.update(player.tick);
  assert.equal(player.health,0);assert.deepEqual(effects.events,[{type:'environment-damage',amount:200,tick:320}]);
  assert.equal(events.queue.length,0);player.tick=324;events.update(player.tick);assert.equal(effects.events.length,1);
});
