import test from 'node:test';
import assert from 'node:assert/strict';
import { createNativeCampaign, parseNativeSave, writeNativeSave, completeNativeLevel } from '../src/game/native-save.js';

test('native campaign defaults and v4 byte layout match executable initialization', () => {
  const state = createNativeCampaign(), bytes = writeNativeSave(state), view = new DataView(bytes.buffer);
  assert.equal(bytes.length, 52 + 31 * 36);
  assert.equal(new TextDecoder().decode(bytes.slice(0, 16)), '[kao] Save Game\n');
  assert.equal(view.getUint16(20, true), 31 | 0x4000);
  assert.equal(view.getUint32(28, true), 0x03010000);
  assert.equal(state.levels.filter(l => l.unlocked).length, 1);
  assert.deepEqual(parseNativeSave(bytes), { ...state, trailingWords: [] });
});
test('native bitmap packing spans 32-bit boundaries and validates full-file checksum', () => {
  const state = createNativeCampaign();
  state.levels[0].mainItemCount = 33; state.levels[0].mainCollected = [0x80000001, 1];
  state.levels[0].bonusItemCount = 256; state.levels[0].bonusCollected = Array(8).fill(0xffffffff);
  state.lives = 9; state.coins = 143; state.gloves = 5; state.vehicleTicks[1] = 1500;
  const bytes = writeNativeSave(state);
  assert.deepEqual(parseNativeSave(bytes), { ...state, trailingWords: [] });
  bytes[40] ^= 1; assert.throws(() => parseNativeSave(bytes), /checksum/);
  state.levels[0].mainItemCount = 257; assert.throws(() => writeNativeSave(state), /256/);
});
test('EXTRA unlock requires all regular levels and all required coins without cheats', () => {
  const state = createNativeCampaign();
  const totals = Array(30).fill(2);
  for (const level of state.levels.slice(0, -1)) { level.unlocked = 1; level.mainCoins = 1; level.bonusCoins = 1; }
  state.levels[0].bonusCoins = 0; assert.equal(completeNativeLevel(state, 29, totals), false);
  state.levels[0].bonusCoins = 1; state.cheated = true; assert.equal(completeNativeLevel(state, 29, totals), false);
  state.cheated = false; assert.equal(completeNativeLevel(state, 29, totals), true); assert.equal(state.currentLevel, 30);
});
