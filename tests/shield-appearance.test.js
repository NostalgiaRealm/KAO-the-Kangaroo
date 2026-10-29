import test from 'node:test';
import assert from 'node:assert/strict';
import {nativeShieldAppearance as shield} from '../src/game/shield-appearance.js';
test('shield charge halves before the two source sine ramps and saturates at1440',()=>{
  assert.deepEqual(shield(160),shield(161));
  assert.deepEqual(shield(160).rgba,[0,0,255,87]);
  assert.deepEqual(shield(719).rgba,[0,0,255,254]);
  assert.deepEqual(shield(720).rgba,[0,0,255,255]);
  assert.deepEqual(shield(1080).rgba,[180,0,75,255]);
  assert.deepEqual(shield(1440),shield(2700));
  assert.deepEqual(shield(1440).rgba,[255,0,0,255]);
  assert.equal(shield(1440).scale,1.25);
});
test('shield light uses four times native colour scaled by mesh size and alpha+128 radius',()=>{
  assert.deepEqual(shield(0).light,{color:[0,0,1020],radius:0});
  assert.deepEqual(shield(1080).light,{color:[855,0,356.25],radius:383});
  assert.deepEqual(shield(1440).light,{color:[1275,0,0],radius:383});
});
