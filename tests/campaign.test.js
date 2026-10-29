import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { NativeCampaign } from '../src/game/campaign.js';
import { parseNativeSave, writeNativeSave } from '../src/game/native-save.js';
import { BrowserStore, StorageFailure } from '../src/platform/storage.js';

const metadata = JSON.parse(readFileSync(new URL('../public/assets/progression.json', import.meta.url)));
function fixture() {
  const values = new Map();
  const storage = { getItem: key => values.get(key) ?? null, setItem: (key, value) => values.set(key, value) };
  const store = new BrowserStore(storage);
  return { campaign: new NativeCampaign(store, metadata), values, storage, store };
}
const snapshot = (types = [], overrides = {}) => ({
  player: { coins: 0, gloves: 1, lives: 3, checkpoints: 1, health: 100, ...overrides },
  pickups: { items: types.map(type => ({ type, active: false, collected: true })) }
});
const decode = (campaign, slot = 0) => parseNativeSave(campaign.exportSlot(slot));

test('new game writes current immediately, starts level1, and Continue opens committed map', () => {
  const { campaign, store } = fixture();
  assert.equal(campaign.slots().filter(s => s.exists).length, 0);
  const entry = campaign.newGame(4);
  assert.equal(entry.sceneId, 'level.01'); assert.equal(entry.difficulty, 4);
  assert.deepEqual(entry.inventory, { coins: 0, gloves: 1, lives: 3, checkpoints: 1, health: 100 });
  const reloaded = new NativeCampaign(store, metadata);
  const map = reloaded.loadSlot(0);
  assert.equal(map.selected, 0); assert.equal(map.unlocked.filter(Boolean).length, 1);
  assert.equal(reloaded.active, null); assert.equal(decode(campaign).difficulty, 4);
});

test('Back to Map discards temporary records and inventory; reentry resets checkpoints and health', () => {
  const { campaign } = fixture(); campaign.newGame();
  campaign.snapshot(snapshot([0, 6, 2, 5], { coins: 11, lives: 4, gloves: 2, checkpoints: 0, health: 40 }));
  assert.equal(campaign.active.record.mainCoins, 11);
  assert.deepEqual(campaign.backToMap().inventory, { coins: 0, gloves: 1, lives: 3 });
  assert.equal(campaign.state.levels[0].mainCoins, 0);
  assert.equal(campaign.state.levels[1].unlocked, 0);
  assert.deepEqual(campaign.enterLevel().inventory, { coins: 0, gloves: 1, lives: 3, checkpoints: 1, health: 100 });
  assert.equal(decode(campaign).levels[0].mainItemCount, 0);
});

test('completion commits inactive item bitmap, random result and native inventory widths once', () => {
  const { campaign } = fixture(); campaign.newGame();
  const state = snapshot([0, 6, 2, 5, 8], { coins: 65547, lives: 258, gloves: 259, checkpoints: 6 });
  state.pickups.items[4].resolvedType = 6;
  // Original tests the active flag, not a separate collected flag.
  state.pickups.items[0].collected = false;
  campaign.snapshot(state); campaign.snapshot(state);
  assert.equal(campaign.active.record.mainCoins, 21);
  const map = campaign.finishScene(state), saved = decode(campaign);
  assert.equal(map.kind, 'map'); assert.equal(map.selected, 1);
  assert.equal(saved.levels[0].mainCoins, 21); assert.equal(saved.levels[0].mainGloves, 1);
  assert.equal(saved.levels[0].mainLives, 1); assert.deepEqual(saved.levels[0].mainCollected, [31]);
  assert.deepEqual(map.inventory, { coins: 11, lives: 2, gloves: 3 });
  assert.equal(saved.levels[1].unlocked, 1);
  campaign.select('left');
  const entry = campaign.enterLevel();
  assert.deepEqual(entry.collectedWords, [31]); assert.equal(entry.inventory.checkpoints, 1);
});

test('map follows the shipped directional graph, blocks locked neighbors, and saves dirty selection', () => {
  const { campaign } = fixture(); campaign.newGame(); campaign.backToMap();
  assert.equal(campaign.select('right'), false);
  for (let i = 0; i < 8; i++) campaign.state.levels[i].unlocked = 1;
  campaign.selectLevel(6);
  const expected = metadata.levels[6].neighbors.down;
  assert.equal(campaign.select('down'), expected !== 6);
  assert.equal(campaign.state.currentLevel, expected);
  assert.equal(campaign.dirty, true); assert.equal(campaign.flushCurrent(), true);
  assert.equal(decode(campaign).currentLevel, expected); assert.equal(campaign.flushCurrent(), false);
  assert.equal(campaign.selectLevel('0'), false); assert.equal(campaign.selectLevel(30), false);
  assert.throws(() => campaign.select('north'), { code: 'invalid-direction' });
});

test('native named slots overwrite on selection and loading copies the selected save to current', () => {
  const { campaign } = fixture(); campaign.newGame(); campaign.backToMap(); campaign.saveSlot(3);
  const before = campaign.exportSlot(3);
  campaign.newGame(1); campaign.backToMap();
  assert.throws(() => campaign.saveSlot(3, { overwrite: false }), { code: 'slot-occupied' });
  assert.deepEqual(campaign.exportSlot(3), before);
  assert.equal(campaign.loadSlot(3).difficulty, 2); assert.deepEqual(campaign.exportSlot(0), before);
  campaign.newGame(4); campaign.backToMap(); campaign.saveSlot(3);
  assert.equal(decode(campaign, 3).difficulty, 4);
  assert.throws(() => campaign.loadSlot(7), { code: 'empty-slot' });
  campaign.enterLevel(); assert.throws(() => campaign.saveSlot(1), { code: 'not-on-map' });
});

test('bonus return restores the caller archive and carries health separately from committed inventory', () => {
  const { campaign } = fixture(); campaign.newGame();
  const world = { sceneId: 'level.01', tick: 756, player: { x: 1, y: 2, z: 3 }, checkpoint: { tick: 200 }, objects: [true, false] };
  const entry = campaign.beginBonus('bonus.01', snapshot([0], { coins: 1, health: 65 }), world);
  assert.equal(entry.kind, 'bonus'); assert.equal(entry.sceneId, 'bonus.01'); assert.equal('health' in entry.inventory, false);
  assert.equal(entry.entryHealth,65);
  world.objects[0] = false;
  assert.throws(() => campaign.beginBonus('bonus.01', snapshot(), world), { code: 'bonus-state' });
  const returned = campaign.finishScene(snapshot([6, 5], { coins: 11, gloves: 2, health: 35, checkpoints: 2 }));
  assert.equal(returned.kind, 'main'); assert.equal(returned.sceneId, 'level.01'); assert.equal(returned.levelEntry, false);
  assert.equal(returned.restore.tick, 756); assert.equal(returned.restore.objects[0], true);
  assert.equal('health' in returned.inventory, false); assert.equal(returned.inventory.checkpoints, 2);
  assert.equal(returned.returnHealth,35);assert.equal('returnHealth' in entry,false);
  assert.equal(decode(campaign).levels[0].mainCoins, 0);
  campaign.finishScene(snapshot([0], { coins: 11, gloves: 2, health: 35, checkpoints: 2 }));
  const record = decode(campaign).levels[0];
  assert.equal(record.mainCoins, 1); assert.equal(record.bonusCoins, 10); assert.equal(record.bonusGloves, 1);
  assert.deepEqual(record.mainCollected, [1]); assert.deepEqual(record.bonusCollected, [3]);
});

test('leaving a bonus through Back to Map discards main and bonus temporary progress', () => {
  const { campaign } = fixture(); campaign.newGame();
  campaign.beginBonus('bonus.01', snapshot([0], { coins: 1 }), { tick: 44 });
  campaign.snapshot(snapshot([6], { coins: 11 })); campaign.backToMap();
  assert.equal(campaign.state.coins, 0); assert.equal(campaign.state.levels[0].bonusCoins, 0);
  assert.equal(campaign.enterLevel().collectedWords.length, 0);
});

test('final boss waits for the outro before committing, and EXTRA follows original requirements', () => {
  const { campaign } = fixture(); campaign.newGame(); campaign.backToMap();
  for (let i = 0; i < 30; i++) {
    campaign.state.levels[i].unlocked = 1;
    campaign.state.levels[i].mainCoins = metadata.levels[i].required[2].coins;
  }
  campaign.selectLevel(29); campaign.enterLevel();
  const before = campaign.exportSlot(0);
  assert.deepEqual(campaign.finishScene(snapshot()), { kind: 'outro', sceneId: 'movies/outro' });
  assert.deepEqual(campaign.exportSlot(0), before);
  const map = campaign.finishOutro();
  assert.equal(map.extraUnlocked, true); assert.equal(map.selected, 30); assert.equal(map.unlocked[30], true);
  assert.throws(() => campaign.finishOutro(), { code: 'outro-state' });
});

test('vehicle records retain maximum time and game over deletes current only', () => {
  const { campaign } = fixture(); campaign.newGame(); campaign.backToMap(); campaign.saveSlot(1);
  campaign.state.levels[2].unlocked = 1; campaign.state.vehicleTicks[0] = 500;
  campaign.selectLevel(2); campaign.enterLevel();
  campaign.finishScene({ ...snapshot(), vehicleTicks: 400 });
  assert.equal(decode(campaign).vehicleTicks[0], 500);
  campaign.selectLevel(2); campaign.enterLevel(); campaign.finishScene({ ...snapshot(), vehicleTicks: 600 });
  assert.equal(decode(campaign).vehicleTicks[0], 600);
  assert.equal(campaign.gameOver().continueAvailable, false);
  assert.equal(campaign.slots()[0].exists, false); assert.equal(campaign.slots()[1].valid, true);
});

test('save validation rejects corruption without replacing active campaign or valid slots', () => {
  const { campaign, store } = fixture(); campaign.newGame();
  const current = campaign.exportSlot(0), corrupt = current.slice(); corrupt[40] ^= 1;
  assert.throws(() => campaign.importSlot(corrupt, 2), /checksum/);
  assert.deepEqual(campaign.exportSlot(0), current); assert.equal(campaign.active.sceneId, 'level.01');
  store.write('campaign:2', { format: 'kao-save-v4', bytes: [...corrupt] });
  assert.equal(campaign.slots()[2].valid, false); assert.throws(() => campaign.loadSlot(2), /checksum/);
  assert.equal(campaign.active.sceneId, 'level.01');
  assert.throws(() => campaign.importSlot(current, -1), { code: 'invalid-slot' });
  assert.throws(() => campaign.snapshot(snapshot(Array(257).fill(0))), { code: 'item-count' });
});

test('failed persistence leaves completion pending and a retry cannot duplicate collection', () => {
  const { campaign, storage } = fixture(); campaign.newGame();
  const before = campaign.exportSlot(0), set = storage.setItem;
  storage.setItem = () => { throw new Error('quota exceeded'); };
  const stage = snapshot([0], { coins: 1 });
  assert.throws(() => campaign.finishScene(stage), StorageFailure);
  assert.equal(campaign.active.sceneId, 'level.01'); assert.equal(campaign.state.levels[0].mainCoins, 0);
  assert.deepEqual(campaign.exportSlot(0), before);
  storage.setItem = set;
  campaign.finishScene(stage); assert.equal(decode(campaign).levels[0].mainCoins, 1);
});

test('native save import and export preserve exact checksum and trailing words', () => {
  const { campaign } = fixture(); campaign.newGame();
  const state = decode(campaign); state.trailingWords = [0x12345678, 0xffffffff];
  const bytes = writeNativeSave(state);
  assert.equal(campaign.importSlot(bytes, 9).valid, true);
  assert.deepEqual(campaign.exportSlot(9), bytes);
  //PD061: 4aecfa sizes written files from their records, so current.sav drops trailing words.
  const { trailingWords, ...records } = state;
  campaign.loadSlot(9); assert.deepEqual(campaign.exportSlot(0), writeNativeSave(records));
});

test('browser map metadata retains all31 original regions, navigation and difficulty totals', () => {
  assert.equal(metadata.levels.length, 31);
  assert.deepEqual(metadata.levels.map(l => l.map.alphaRegion), Array.from({ length: 31 }, (_, i) => 100 + i));
  for (const row of metadata.levels) {
    assert.ok(Object.values(row.neighbors).every(n => n >= 0 && n < 31));
    const [x, y, w, h] = row.map.logicalRect;
    assert.ok(w > 0 && h > 0 && x >= 0 && y >= 0 && x + w <= 640 && y + h <= 480);
  }
  assert.equal(metadata.levels[0].required[2].coins, 100);
  assert.deepEqual(metadata.levels[0].bonusScenes, ['bonus.01']);
});

test('slot map previews never change current campaign or persistent saves',()=>{
  const {campaign,values}=fixture();campaign.newGame(4);campaign.backToMap();campaign.saveSlot(1);
  campaign.newGame(2);const state=structuredClone(campaign.state),active=structuredClone(campaign.active),saved=[...values];
  const preview=campaign.previewSlot(1);assert.equal(preview.difficulty,4);assert.equal(preview.sceneId,'level.01');
  assert.equal(campaign.previewSlot(2),null);assert.deepEqual(campaign.state,state);assert.deepEqual(campaign.active,active);assert.deepEqual([...values],saved);
});
