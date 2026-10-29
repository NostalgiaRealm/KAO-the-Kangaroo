import test from 'node:test';
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {createNativeCampaign, completeNativeLevel} from '../src/game/native-save.js';
import {validateCompletionMap, validateCompletionTraceIndex} from '../tools/completion_contract.mjs';

const metadata = JSON.parse(readFileSync(new URL('../public/assets/progression.json', import.meta.url)));
// Synthetic unit fixtures exercise the contract; none is earned evidence.
function completed(stage, allCoins = false) {
  const campaign = createNativeCampaign(31, 2), totals = metadata.levels.map(level => level.required[2].coins);
  campaign.currentLevel = stage - 1;
  for (let i = 0; i < stage; i++) {
    campaign.levels[i].unlocked = 1;
    campaign.levels[i].mainCoins = allCoins ? totals[i] : 0;
  }
  completeNativeLevel(campaign, stage - 1, totals);
  const map = {selected: campaign.currentLevel, sceneId: metadata.levels[campaign.currentLevel].scene,
    unlocked: campaign.levels.map(level => !!level.unlocked), inventory: {coins: campaign.coins, lives: campaign.lives, gloves: campaign.gloves}};
  return {stage, mode: 'worldmap', map, campaign};
}

test('ordinary first-progress completion retains existing selections 1 through 29', () => {
  for (let stage = 1; stage <= 29; stage++) assert.equal(validateCompletionMap(completed(stage)).selected, stage);
});

test('Boss5 with EXTRA locked commits to Boss5 selection 29, never nonexistent 31', () => {
  const data = completed(30);
  assert.deepEqual({...validateCompletionMap(data), scope: undefined}, {
    completedStage: 30, selected: 29, extraUnlocked: false, terminal: true, scope: undefined,
  });
  for (const invalid of [28, 30, 31]) {
    const changed = structuredClone(data); changed.map.selected = changed.campaign.currentLevel = invalid;
    assert.throws(() => validateCompletionMap(changed), /selection/);
  }
});

test('Boss5 can select unlocked EXTRA; completed EXTRA stays at 30', () => {
  for (const stage of [30, 31]) {
    const data = completed(stage, true);
    assert.equal(validateCompletionMap(data).selected, 30);
    const locked = structuredClone(data); locked.campaign.levels[30].unlocked = 0; locked.map.unlocked[30] = false;
    assert.throws(() => validateCompletionMap(locked), /locked|selection/);
    const wrongScene = structuredClone(data); wrongScene.map.sceneId = 'boss.05';
    assert.throws(() => validateCompletionMap(wrongScene));
  }
});

test('premature outro, inconsistent unlocks, inventory and incomplete regular unlocks are rejected', () => {
  const data = completed(30, true);
  for (const mode of ['intro', 'loading', 'playing', 'paused']) {
    assert.throws(() => validateCompletionMap({...data, mode}), /committed to the world map/);
  }
  const unlocked = structuredClone(data); unlocked.map.unlocked[29] = false;
  assert.throws(() => validateCompletionMap(unlocked), /unlocks differ/);
  const missing = structuredClone(data); missing.map.unlocked[20] = false; missing.campaign.levels[20].unlocked = 0;
  assert.throws(() => validateCompletionMap(missing), /all regular stages/);
  const inventory = structuredClone(data); inventory.map.inventory.gloves++;
  assert.throws(() => validateCompletionMap(inventory), /gloves differ/);
});

test('early EXTRA unlock at Level29 remains outside the ordinary first-progress contract', () => {
  const data = completed(29, true);
  assert.equal(data.campaign.currentLevel, 30);
  assert.throws(() => validateCompletionMap(data), /selection/);
});

test('optional trace index records scoped artifacts, owner/stage and rejects unsafe or mismatched inputs', () => {
  const trace = {schema: 'kao-completion-observation-index-v1', owner: 'earned-boss05', completedStage: 30,
    scope: 'Supplemental read-only observations; not standalone completion proof.',
    artifacts: [{path: 'evidence/browser/earned-boss05.json', sha256: 'a'.repeat(64), description: 'Sparse owner journal; not full film timing proof.'}]};
  assert.equal(validateCompletionTraceIndex(trace, {owner: 'earned-boss05', stage: 30}), trace);
  assert.throws(() => validateCompletionTraceIndex(trace, {owner: 'earned-other', stage: 30}));
  assert.throws(() => validateCompletionTraceIndex(trace, {owner: 'earned-boss05', stage: 31}));
  const bad = structuredClone(trace); bad.artifacts[0].path = 'evidence/browser/../outside.json';
  assert.throws(() => validateCompletionTraceIndex(bad, {owner: 'earned-boss05', stage: 30}), /Unsafe/);
});
