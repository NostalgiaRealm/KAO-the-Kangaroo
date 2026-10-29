import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import vm from 'node:vm';

const main=fs.readFileSync(new URL('../src/main.js',import.meta.url),'utf8');
const section=main.slice(main.indexOf('function nativeEventSoundOptions('),main.indexOf('function message('));
const context=vm.createContext({});vm.runInContext(section,context);
const options=event=>JSON.parse(JSON.stringify(context.nativeEventSoundOptions(event)));
test('event sounds carry their original position and range',()=>{
  assert.deepEqual(options({actor:{position:{x:1,y:2,z:3}}}),{position:{x:1,y:2,z:3}});
  assert.deepEqual(options({actor:{position:{x:1,y:2,z:3}},soundNear:512,soundFar:1024}),{position:{x:1,y:2,z:3},near:512,far:1024});
  assert.deepEqual(options({actor:{position:{x:1,y:2,z:3}},soundPosition:null}),{position:null});
});
const source=name=>fs.readFileSync(new URL(`../src/game/${name}`,import.meta.url),'utf8');
//40b209-40b22b, 41da80, 41de70 (41df57/41e1ae), 4200c0 (42018c), 41c1b0/41e690/420500, 421900, 41cb10.
test('routed sound producers use the original call arguments',()=>{
  assert.match(source('enemies.js'),/sound:'engine_appear',soundNear:512,soundFar:1024/);
  const bosses=source('bosses.js');
  assert.match(bosses,/'engine_punch',soundPosition:null/);assert.match(bosses,/'engine_enter',soundPosition:null/);
  assert.match(bosses,/'boss-vulnerable',boss,\{sound:'charact_100ton',soundPosition:null/);
  assert.match(bosses,/'charact_100tonz',soundPosition:\{x:0,y:0,z:0\},soundNear:412,soundFar:700/); //PD072: actor+0x178 is zero for the anvil
  assert.match(bosses,/'charact_100ton',soundPosition:\{\.\.\.this\.player\.position\},soundNear:512,soundFar:1024/);
  assert.match(source('boss-flying.js'),/'charact_100tonz',soundPosition:\{\.\.\.a\.position\},soundNear:2048,soundFar:4000/);
  assert.match(source('boss-final.js'),/'engine_punch',soundPosition:null/);
  assert.match(source('boss-shield.js'),/charact_b4_r\$\{[^}]*\}\`,soundPosition:null/);
});
