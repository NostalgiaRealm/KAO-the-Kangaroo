/** Bounded source-admission check only. No browser, simulation, save or input. */
import fs from 'node:fs';
import path from 'node:path';
import assert from 'node:assert/strict';
import crypto from 'node:crypto';
import {spawnSync} from 'node:child_process';
import {CAMPAIGN_BUNDLES,readReviewedSource,readImmutableInputs,ordinaryAdmission,sha} from './campaign_contract.mjs';
import {reviewedCampaignMotion} from './campaign_motion_review.mjs';
const root=process.cwd(),results=[],requested=process.argv.slice(2);
if(requested.some(bundle=>!CAMPAIGN_BUNDLES.includes(bundle)))throw Error('Expected reviewed source bundle names');
assert.throws(()=>readReviewedSource(root,'index-unreviewed.js'),/Unreviewed/);
assert.throws(()=>reviewedCampaignMotion('0'.repeat(64)),/Unreviewed object-motion/);
assert.throws(()=>reviewedCampaignMotion('toString'),/Unreviewed object-motion/);
for(const bundle of requested.length?requested:CAMPAIGN_BUNDLES){
 const archive=readReviewedSource(root,bundle),inputs=readImmutableInputs(root,bundle,'level.12');
 const motionSource=archive.product.find(row=>row.source==='src/object-motion.js');
 assert(motionSource,'Reviewed archive lacks object-motion source');
 const motionSourceSha256=sha(fs.readFileSync(path.join(root,motionSource.archive)));
 assert.equal(motionSourceSha256,motionSource.sha256);
 const motionReview=reviewedCampaignMotion(motionSourceSha256);
 assert.equal(ordinaryAdmission(inputs.data).supported,true);
 const run=spawnSync(process.execPath,['tools/campaign_run_frozen.mjs',bundle,'--verify-only'],{encoding:'utf8'});
 assert.equal(run.status,0,run.stderr);const frozen=JSON.parse(run.stdout.trim()),manifest=JSON.parse(fs.readFileSync(frozen.manifest));
 for(const row of manifest.productSources)assert.equal(sha(fs.readFileSync(path.join(frozen.workspace,row.path))),row.sha256,row.path);
 const check=spawnSync(process.execPath,['--input-type=module','-e',`
  import assert from 'node:assert/strict';
  import {sampleTrackPosition} from './src/object-motion.js';
  import {captureCampaignPlayer,restoreCampaignPlayer} from './tools/campaign_contract.mjs';
  import {createCampaignEngine} from './tools/campaign_engine.mjs';
  import fs from 'node:fs';
  assert.equal(typeof createCampaignEngine,'function');
  const data=JSON.parse(fs.readFileSync(${JSON.stringify(inputs.scenePath)}));
  const track=data.motionObjects.find(o=>o.name==='szalupa_end2').tracks[0];
  const point=sampleTrackPosition(track,1,1);
  const player={tick:347,cachedControls:{turn:1,forward:0,strafe:-1},inputState:{forward:true},directionDelay:{forward:500},inputPreviousPosition:{x:1,y:2,z:3},floorQueryFound:true,cameraKillLatched:false,cameraKill2Latched:true,sampledFlags:new Set(['FORW']),externalFlags:new Set(),capturePhase:()=>({phase:2,drawPhase:1})};
  const snapshot=captureCampaignPlayer(player),copy={restorePhase:v=>{copy.phase=v;}};
  assert.equal(snapshot.bundle,process.env.KAO_PLANNING_SOURCE_BUNDLE);restoreCampaignPlayer(copy,snapshot);
  assert.deepEqual(copy.cachedControls,player.cachedControls);assert.deepEqual(copy.phase,snapshot.phase);assert.notEqual(copy.cachedControls,player.cachedControls);
  assert.throws(()=>restoreCampaignPlayer(copy,{...snapshot,bundle:'index-unreviewed.js'}),/frozen/);
  assert.throws(()=>restoreCampaignPlayer(copy,{...snapshot,fields:{...snapshot.fields,cameraKillLatched:undefined}}),/camera latches/);
  console.log(JSON.stringify({point,playerBundle:snapshot.bundle,playerFields:Object.keys(snapshot.fields)}));
 `],{cwd:frozen.workspace,env:{...process.env,KAO_PLANNING_SOURCE_BUNDLE:bundle},encoding:'utf8'});
 assert.equal(check.status,0,check.stderr);const checked=JSON.parse(check.stdout.trim());
 assert.deepEqual(checked.point,motionReview.point,'Frozen sampler must preserve reviewed archived source arithmetic');
 results.push({bundle,index:archive.indexPath,indexSha256:sha(fs.readFileSync(archive.indexPath)),bundleSha256:inputs.bundleSha256,sceneSha256:inputs.sceneSha256,manifest:frozen.manifest,sourceCount:manifest.productSources.length,motionSourceSha256,motionReview,checked});
}
const report={scope:'Generic source-admission and frozen import checks only. Verified the requested archives, imported each exact frozen generic engine, checked detached player contract and one arithmetic-discriminating native translation sample classified by exact reviewed archived source hash. No browser, earned snapshot, route simulation or campaign verification.',checks:['unreviewed bundle rejected','requested pinned archive/runtime hashes verified','reviewed source count and every source hash verified per frozen copy','generic engine imports under admitted bundle environments','detached player phase/cache/camera fields retained','foreign player build rejected','missing camera latch rejected','unknown motion source hash rejected','source-classified translation arithmetic matches exact expected point'],results};
const output='evidence/browser/campaign-source-admission-'+crypto.randomUUID()+'.json';fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});console.log(JSON.stringify({output,checks:report.checks,bundles:results.map(r=>r.bundle)}));
