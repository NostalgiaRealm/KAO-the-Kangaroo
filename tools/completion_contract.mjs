/** Map/save consistency only. A save has no terminal completion or film-history
 * bit; actual exit/outro evidence must be retained separately by the owner. */
import assert from 'node:assert/strict';

export function validateCompletionMap({stage, mode, map, campaign}) {
  assert(Number.isInteger(stage) && stage >= 1 && stage <= 31, 'Invalid completed stage');
  assert.equal(mode, 'worldmap', 'Completion must be committed to the world map; an outro in progress is not completion');
  assert.equal(campaign.cheated, false, 'Cheated saves are not earned boundaries');
  assert.equal(campaign.levels.length, 31);
  assert.equal(map.unlocked.length, 31);
  assert.deepEqual(map.unlocked.map(Boolean), campaign.levels.map(level => !!level.unlocked), 'Map/save unlocks differ');
  assert(campaign.levels[stage - 1].unlocked, 'Reported completed stage is locked');
  const extraUnlocked = !!campaign.levels[30].unlocked;
  // First-progress ordinary receipts retain the existing stage+1 contract.
  // Boss5 does not advance unless EXTRA unlocks. EXTRA has no successor.
  const expectedSelection = stage === 30 ? (extraUnlocked ? 30 : 29) : stage === 31 ? 30 : stage;
  assert.equal(campaign.currentLevel, expectedSelection, 'Unexpected post-completion save selection');
  assert.equal(map.selected, expectedSelection, 'Unexpected post-completion map selection');
  assert(map.unlocked[expectedSelection], 'Selected next stage is locked');
  if (stage >= 30) {
    assert(campaign.levels.slice(0, 30).every(level => !!level.unlocked), 'Terminal receipt requires all regular stages unlocked');
    assert.equal(map.sceneId, expectedSelection === 30 ? 'extra' : 'boss.05');
  }
  for (const key of ['coins', 'lives', 'gloves']) assert.equal(campaign[key], map.inventory[key], `Map/save ${key} differ`);
  return {
    completedStage: stage, selected: expectedSelection, extraUnlocked,
    terminal: stage >= 30,
    scope: 'Map/save consistency only; this does not prove an original exit, boss defeat, or natural outro playback.',
  };
}

/** Optional supplemental observation index, never an authentication token.
 * Paths/hashes are checked by the exporter; this schema deliberately has no
 * boolean claiming that a few sparse observations prove uninterrupted playback. */
export function validateCompletionTraceIndex(trace, {owner, stage}) {
  assert.equal(trace.schema, 'kao-completion-observation-index-v1');
  assert.equal(trace.owner, owner);
  assert.equal(trace.completedStage, stage);
  assert.equal(trace.scope, 'Supplemental read-only observations; not standalone completion proof.');
  assert(Array.isArray(trace.artifacts) && trace.artifacts.length > 0, 'Trace index has no evidence');
  const paths = new Set();
  for (const artifact of trace.artifacts) {
    assert.match(artifact.path, /^evidence\/browser\/[a-zA-Z0-9_./-]+$/);
    assert(!artifact.path.split('/').includes('..') && !paths.has(artifact.path), 'Unsafe or duplicate evidence path');
    paths.add(artifact.path);
    assert.match(artifact.sha256, /^[a-f0-9]{64}$/);
    assert(typeof artifact.description === 'string' && artifact.description.trim(), 'Describe the observation and its limits');
  }
  return trace;
}
