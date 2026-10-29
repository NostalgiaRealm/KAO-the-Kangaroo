/** Read-only continuation contract for a recorded, actually earned completion. */
import fs from 'node:fs/promises';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {parseNativeSave} from '../src/game/native-save.js';
export const saveSha = value => crypto.createHash('sha256').update(Uint8Array.from(JSON.parse(value).data.bytes)).digest('hex');
export async function readEarnedBoundary(file, stage) {
  assert.match(file, /^evidence\/browser\/earned-[a-zA-Z0-9_-]+-completion-summary\.json$/);
  const summary = JSON.parse(await fs.readFile(file, 'utf8'));
  assert.equal(summary.scope, 'Actual original-exit world map and ordinary named save; read-only export, no storage/state injection.');
  assert.equal(summary.mode, 'worldmap');
  assert.equal(summary.map.selected, stage - 1);
  assert.equal(summary.campaign.currentLevel, stage - 1);
  assert.equal(summary.campaign.cheated, false);
  assert.match(summary.map.sceneId, /^(level|boss)\.\d{2}$|^extra$/);
  assert(summary.map.unlocked[stage - 1]);
  assert(Number.isInteger(summary.slot) && summary.slot >= 1 && summary.slot <= 9);
  const storagePath = file.replace(/-summary\.json$/, '-storage.json');
  const storageBytes = await fs.readFile(storagePath), storage = JSON.parse(storageBytes);
  verifyBoundaryStorage(storage, summary);
  return {summary, storagePath, storageBytes, storage};
}
export function verifyBoundaryStorage(storage, summary) {
  for (const slot of [0, summary.slot]) {
    const value = storage[`kao-port-v1:campaign:${slot}`];
    assert(value, `Missing earned slot ${slot}`);
    assert.equal(saveSha(value), summary.nativeSave.sha256, `Earned slot ${slot} changed`);
    const bytes = Uint8Array.from(JSON.parse(value).data.bytes);
    assert.equal(bytes.length, summary.nativeSave.bytes);
    const state = parseNativeSave(bytes);
    assert.equal(state.cheated, false);
    assert.equal(state.currentLevel, summary.map.selected);
    for (const key of ['coins', 'lives', 'gloves']) assert.equal(state[key], summary.map.inventory[key]);
  }
}
