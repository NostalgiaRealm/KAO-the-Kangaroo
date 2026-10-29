/** Validate an actual trusted-keyboard interactive_playthrough trace.
 * This reads evidence only; it does not launch a browser or inject game state.
 * Usage: node tools/verify_bonus_entrance.mjs <isolated-label> <1|2>
 */
import fs from 'node:fs';
import assert from 'node:assert/strict';
import crypto from 'node:crypto';
import {parseNativeSave} from '../src/game/native-save.js';

const [label,number]=process.argv.slice(2),level=Number(number);
assert.match(label||'',/^[a-zA-Z0-9_-]+$/);assert.ok([1,2].includes(level));
const file=`evidence/browser/${label}.json`,bytes=fs.readFileSync(file),run=JSON.parse(bytes);
const parent=`level.${String(level).padStart(2,'0')}`,target=`bonus.${String(level).padStart(2,'0')}`;
const build=JSON.parse(fs.readFileSync('evidence/browser/bonus-transition-build.json'));
assert.ok(run.bundles.some(url=>url.endsWith('/'+build.bundle)),'Trace must use the frozen correction build');
assert.deepEqual(run.errors,[]);assert.deepEqual(run.requests,[]);
assert.ok(!run.failure,run.failure);
assert.ok(run.actions.some(a=>a.key==='ArrowUp'&&a.pressed),'No trusted movement input recorded');
assert.ok(run.samples.some(s=>s.scene===parent&&s.mode==='playing'&&s.state?.health>0));
const at=run.samples.findIndex(s=>s.scene===target&&s.mode==='playing'&&s.state?.health>0);
assert.ok(at>0,'No live bonus entry observed');
assert.equal(run.samples.slice(0,at).findLast(s=>s.mode==='playing'&&s.state?.health>0)?.scene,parent);
const first=run.samples[at],last=run.samples.findLast(s=>s.scene===target&&s.mode==='playing');
assert.ok(last.tick>=first.tick+125,'Bonus must remain active for125 subsequent simulation ticks');
assert.ok(last.state.health>0,'Bonus entry must not merely be an already-dead player');
assert.equal(run.final.scene,target);assert.ok(run.final.state.health>0);
assert.deepEqual(run.final.pending,[]);assert.deepEqual(run.final.unsupportedEvents,[]);
let provenance;
if(level===1){
  assert.equal(run.migration,undefined);
  assert.match(run.scope,/Fresh empty browser storage, New Game Normal/);
  provenance='Fresh separate profile and ordinary New Game Normal; no migrated or generated save.';
}else{
  assert.ok(run.migration?.source?.endsWith('/evidence/browser/fresh-level01-completed-storage.json'));
  const source=fs.readFileSync(run.migration.source);
  assert.equal(crypto.createHash('sha256').update(source).digest('hex'),run.migration.sourceSha256);
  const storage=JSON.parse(source),save=parseNativeSave(Uint8Array.from(JSON.parse(storage['kao-port-v1:campaign:0']).data.bytes));
  assert.equal(save.currentLevel,1);assert.equal(save.coins,50);assert.equal(save.levels.filter(l=>l.unlocked).length,2);
  assert.equal(run.initialMap.sceneId,parent);assert.equal(run.initialMap.inventory.coins,50);
  provenance='Exact genuinely earned Level1 completion storage copied into a separate profile, then ordinary Continue/map entry; original earned profile untouched.';
}
const result={passed:true,scope:'Trusted browser bonus entrance and125 subsequent live simulation ticks. No claim of bonus route completion, return, all-difficulty traversal or full campaign.',parent,target,build:build.bundle,provenance,trace:file,traceSha256:crypto.createHash('sha256').update(bytes).digest('hex'),first,last,final:run.final};
fs.writeFileSync(`evidence/browser/${label}-verified.json`,JSON.stringify(result,null,2)+'\n');
console.log(JSON.stringify({passed:true,parent,target,build:build.bundle,firstTick:first.tick,lastTick:last.tick,health:last.state.health}));
