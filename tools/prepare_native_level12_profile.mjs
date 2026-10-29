/** Bind the next native capture to an existing earned completion; no game writes. */
import fs from 'node:fs/promises';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {readEarnedBoundary} from './earned_boundary.mjs';
const [summaryFile,output]=process.argv.slice(2);
assert(output?.startsWith('evidence/reference/')&&output.endsWith('.json'),'Use a fresh reference profile JSON');
const {summary,storage}=await readEarnedBoundary(summaryFile,12);
assert.equal(summary.map.sceneId,'level.12');assert.equal(summary.campaign.difficulty,2);
const save=summaryFile.replace(/-completion-summary\.json$/,'-slot0.sav');
const payload=await fs.readFile(save),exported=Buffer.from(JSON.parse(storage['kao-port-v1:campaign:0']).data.bytes);
assert.deepEqual(payload,exported,'Existing save export differs from actual completion');
const sha=b=>crypto.createHash('sha256').update(b).digest('hex');
const profile={schema:1,scope:'Unchanged browser-earned Level11 completion transferred to cloned native Current; prior campaign was not earned in native.',
 scene:'level.12',mapIndex:11,difficulty:2,save,saveBytes:payload.length,saveSha256:sha(payload),
 completionSummary:summaryFile,completionSummarySha256:sha(await fs.readFile(summaryFile)),
 inventory:{health:100,coins:summary.map.inventory.coins,lives:summary.map.inventory.lives},
 comparisonQuestions:['Exact earned save acceptance and ordinary Level12 entry inventory','Authored entry player/camera pose, sea, fog, hero texture and ambient audio','Visible moving geometry only when present; no platform traversal/carry claim from idle entry']};
await fs.writeFile(output,JSON.stringify(profile,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({output,save,saveSha256:profile.saveSha256,inventory:profile.inventory}));
