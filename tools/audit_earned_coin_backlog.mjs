/** Read a previously exported storage snapshot; never open or edit a profile. */
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import {parseNativeSave} from '../src/game/native-save.js';

const [input, output, slot = '0', ...extra] = process.argv.slice(2);
if (!input || !output || !/^[0-9]$/.test(slot) || extra.length) {
  throw new Error('Usage: node tools/audit_earned_coin_backlog.mjs STORAGE_JSON NEW_REPORT_JSON [SLOT_0_TO_9]');
}
if (path.resolve(input) === path.resolve(output) || fs.existsSync(output)) {
  throw new Error('The output must be a new report; refusing to overwrite existing data');
}
const storage = JSON.parse(fs.readFileSync(input, 'utf8'));
const key = `kao-port-v1:campaign:${slot}`;
if (typeof storage[key] !== 'string') throw new Error(`No exported ${key} record`);
const envelope = JSON.parse(storage[key]);
if (envelope.version !== 1 || envelope.data?.format !== 'kao-save-v4' ||
    !Array.isArray(envelope.data.bytes) || !envelope.data.bytes.every(n => Number.isInteger(n) && n >= 0 && n <= 255)) {
  throw new Error('Invalid exported native save envelope or byte values');
}
const nativeBytes = Uint8Array.from(envelope.data.bytes);
const metadataPath = 'public/assets/progression.json';
const metadata = JSON.parse(fs.readFileSync(metadataPath, 'utf8'));
const campaign = parseNativeSave(nativeBytes, metadata.levels.length);
if (![1, 2, 4].includes(campaign.difficulty)) throw new Error('Unsupported saved difficulty');
const rows = metadata.levels.map((entry, index) => {
  if (entry.index !== index) throw new Error('Unexpected progression index order');
  const saved = campaign.levels[index], required = entry.required[campaign.difficulty]?.coins;
  if (!Number.isInteger(required) || required < 0) throw new Error(`Missing coin requirement for ${entry.scene}`);
  return {index, scene: entry.scene, unlocked: !!saved.unlocked,
    mainCoins: saved.mainCoins, bonusCoins: saved.bonusCoins, required,
    shortfall: Math.max(0, required - saved.mainCoins - saved.bonusCoins)};
});
const regular = rows.slice(0, -1);
if (rows.at(-1).scene !== 'extra') throw new Error('Expected final EXTRA entry');
const sum = subset => subset.reduce((total, row) => total + row.shortfall, 0);
const sha256 = data => crypto.createHash('sha256').update(data).digest('hex');
const sources = [input, metadataPath, 'src/game/native-save.js', 'tools/audit_earned_coin_backlog.mjs'];
const report = {
  scope: 'Read-only audit of committed coin records in an exported storage snapshot. No profile access, save writes or gameplay. Coin shortfalls apply to EXTRA eligibility, not ordinary stage entry. Unlock flags and coin counts do not establish completion or bonus visitation. Uncommitted active-level pickups are absent.',
  input, slot: Number(slot), key,
  sources: Object.fromEntries(sources.map(file => [file, sha256(fs.readFileSync(file))])),
  nativeSave: {bytes: nativeBytes.length, sha256: sha256(nativeBytes)},
  difficulty: campaign.difficulty, cheated: campaign.cheated,
  currentLevel: campaign.currentLevel, inventoryCoins: campaign.coins,
  summary: {
    unlockedRegularEntries: regular.filter(row => row.unlocked).length,
    lockedRegularEntries: regular.filter(row => !row.unlocked).length,
    unlockedRegularCoinShortfall: sum(regular.filter(row => row.unlocked)),
    allRegularCoinShortfall: sum(regular),
    coinEligibleRegularEntries: regular.filter(row => row.unlocked && row.shortfall === 0).length,
    extraPredicateSatisfied: campaign.difficulty !== 1 && !campaign.cheated && regular.every(row => row.unlocked && row.shortfall === 0),
    savedExtraUnlocked: rows.at(-1).unlocked
  }, rows
};
fs.writeFileSync(output, JSON.stringify(report, null, 2) + '\n', {flag: 'wx'});
console.log(JSON.stringify({output, nativeSave: report.nativeSave, ...report.summary}, null, 2));
