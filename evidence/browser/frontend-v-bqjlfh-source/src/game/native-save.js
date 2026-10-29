/** Original WorldMap save v4. 004aeca0 writer, 004af120 reader.
 * This describes campaign persistence, not the in-memory checkpoint archive. */
const MAGIC = new TextEncoder().encode('[kao] Save Game\n');
const FIELDS = ['unlocked', 'mainCoins', 'mainGloves', 'mainLives',
  'bonusCoins', 'bonusGloves', 'bonusLives', 'mainItemCount', 'bonusItemCount'];

export function createNativeCampaign(levelCount = 31, difficulty = 2) {
  if (!Number.isInteger(levelCount) || levelCount < 1 || levelCount > 8191) throw new Error('Invalid original level count');
  if (![1, 2, 4].includes(difficulty)) throw new Error('Difficulty must be 1 (easy), 2 (normal), or 4 (hard)');
  // 004af730: checkpoints=1 is separate transient state, never serialized.
  return { version: 4, difficulty, cheated: false, currentLevel: 0, coins: 0, gloves: 1, lives: 3,
    levels: Array.from({ length: levelCount }, (_, i) => ({ ...Object.fromEntries(FIELDS.map(f => [f, 0])),
      unlocked: i === 0 ? 1 : 0, mainCollected: [], bonusCollected: [] })),
    vehicleTicks: [0, 0, 0, 0, 0] };
}

function asBytes(buffer) {
  return buffer instanceof Uint8Array ? buffer : new Uint8Array(buffer);
}
function wordCount(count) {
  if (!Number.isInteger(count) || count < 0 || count > 256) throw new Error('Original item bitmap exceeds 256 items');
  return Math.ceil(count / 32);
}
export function parseNativeSave(buffer, expectedLevelCount = 31) {
  const bytes = asBytes(buffer), data = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
  if (bytes.length < 52 || (bytes.length & 3)) throw new Error('Invalid native save length');
  if (!MAGIC.every((v, i) => bytes[i] === v)) throw new Error('Invalid native save signature');
  let sum = 0;
  for (let i = 0; i < bytes.length; i += 4) sum = (sum + data.getUint32(i, true)) >>> 0;
  if (sum !== 0) throw new Error('Invalid native save checksum');
  const version = data.getUint32(16, true), flags = data.getUint16(20, true);
  const levelCount = flags & 8191, currentLevel = data.getUint16(22, true);
  if (version !== 4 || levelCount !== expectedLevelCount || currentLevel >= levelCount) throw new Error('Native save version, level count, or selected level mismatch');
  const result = { version, difficulty: 1 << (flags >>> 14), cheated: !!(flags & 8192), currentLevel,
    coins: data.getUint16(28, true), gloves: data.getUint8(30), lives: data.getUint8(31), levels: [], vehicleTicks: [] };
  let offset = 32;
  for (let i = 0; i < levelCount; i++) {
    if (offset + 36 > bytes.length) throw new Error('Truncated native level record');
    const level = Object.fromEntries(FIELDS.map((f, j) => [f, data.getUint32(offset + j * 4, true)]));
    offset += 36;
    for (const prefix of ['main', 'bonus']) {
      const count = wordCount(level[`${prefix}ItemCount`]);
      if (offset + count * 4 > bytes.length) throw new Error('Truncated native item bitmap');
      level[`${prefix}Collected`] = Array.from({ length: count }, (_, j) => data.getUint32(offset + j * 4, true));
      offset += count * 4;
    }
    result.levels.push(level);
  }
  if (offset + 20 > bytes.length) throw new Error('Truncated native vehicle records');
  result.vehicleTicks = Array.from({ length: 5 }, (_, j) => data.getUint32(offset + j * 4, true));
  // Native accepts extra DWORDs after the known records. Retain for lossless inspection.
  result.trailingWords = Array.from({ length: (bytes.length - offset - 20) / 4 }, (_, j) => data.getUint32(offset + 20 + j * 4, true));
  return result;
}

export function writeNativeSave(state) {
  const count = state.levels.length;
  if (count < 1 || count > 8191 || ![1, 2, 4].includes(state.difficulty) || state.currentLevel < 0 || state.currentLevel >= count) throw new Error('Invalid native campaign state');
  let size = 52 + (state.trailingWords?.length || 0) * 4;
  for (const level of state.levels) size += 36 + 4 * (wordCount(level.mainItemCount) + wordCount(level.bonusItemCount));
  const bytes = new Uint8Array(size), data = new DataView(bytes.buffer);
  bytes.set(MAGIC);
  data.setUint32(16, 4, true);
  data.setUint16(20, count | (state.cheated ? 8192 : 0) | (Math.log2(state.difficulty) << 14), true);
  data.setUint16(22, state.currentLevel, true);
  data.setUint16(28, state.coins, true); data.setUint8(30, state.gloves); data.setUint8(31, state.lives);
  let offset = 32;
  for (const level of state.levels) {
    for (const field of FIELDS) { data.setUint32(offset, level[field], true); offset += 4; }
    for (const prefix of ['main', 'bonus']) {
      for (let j = 0; j < wordCount(level[`${prefix}ItemCount`]); j++) {
        data.setUint32(offset, level[`${prefix}Collected`]?.[j] || 0, true); offset += 4;
      }
    }
  }
  for (let j = 0; j < 5; j++) { data.setUint32(offset, state.vehicleTicks[j], true); offset += 4; }
  for (const word of state.trailingWords || []) { data.setUint32(offset, word, true); offset += 4; }
  let sum = 0;
  for (let i = 0; i < bytes.length; i += 4) sum = (sum + data.getUint32(i, true)) >>> 0;
  data.setUint32(24, -sum >>> 0, true);
  return bytes;
}

/** 004b18e0: EXTRA requires all 30 regular campaign entries unlocked and
 * all configured coins, normal/hard only, and no cheats used. */
export function completeNativeLevel(state, completedIndex, coinTotals) {
  if (completedIndex + 2 < state.levels.length) {
    state.currentLevel = completedIndex + 1; state.levels[state.currentLevel].unlocked = 1;
  }
  if (state.difficulty === 1 || state.cheated || !coinTotals) return false;
  for (let i = 0; i < state.levels.length - 1; i++) {
    const level = state.levels[i], required = coinTotals[i];
    if (!level.unlocked || !Number.isInteger(required) || level.mainCoins + level.bonusCoins < required) return false;
  }
  state.currentLevel = state.levels.length - 1; state.levels.at(-1).unlocked = 1;
  return true;
}
