/** Bounded synthetic adapter check; never connects to a browser or Wine. */
import fs from 'node:fs';
import path from 'node:path';
import assert from 'node:assert/strict';
import {spawnSync} from 'node:child_process';
import {sha,readImmutableInputs,ordinaryAdmission} from './campaign_contract.mjs';

if(!process.env.KAO_ADAPTER_CHECK_MANIFEST){
  const bundle=process.argv[2];
  const frozen=spawnSync(process.execPath,['tools/campaign_run_frozen.mjs',bundle,'--verify-only'],{encoding:'utf8'});
  assert.equal(frozen.status,0,frozen.stderr);
  const {manifest,workspace}=JSON.parse(frozen.stdout.trim());
  const run=spawnSync(process.execPath,['tools/check_campaign_audio_adapter.mjs'],{cwd:workspace,
    env:{...process.env,KAO_ADAPTER_CHECK_MANIFEST:manifest,KAO_PLANNING_SOURCE_BUNDLE:bundle},stdio:'inherit'});
  process.exit(run.status??1);
}

const manifestPath=process.env.KAO_ADAPTER_CHECK_MANIFEST,provenance=JSON.parse(fs.readFileSync(manifestPath));
assert.equal(path.resolve(provenance.workspace),process.cwd());
for(const row of provenance.productSources)assert.equal(sha(fs.readFileSync(row.path)),row.sha256,row.path);
for(const row of provenance.tools)assert.equal(sha(fs.readFileSync(row.path)),row.sha256,row.path);
const root=path.dirname(path.dirname(path.dirname(provenance.index))),bundle=provenance.bundle;
const {assetRoot,scenePath}=readImmutableInputs(root,bundle,'level.11');
const assets={},read=relative=>{const bytes=fs.readFileSync(path.join(assetRoot,relative));assets[relative]=sha(bytes);return bytes.toString();},json=relative=>JSON.parse(read(relative));
const data=json('scenes/level.11.json'),model=json('models/charact/denis.win/output.bin.json'),definition=read('text/charact/denis.win/anim3.def'),models=new Map(),definitions=new Map();
for(const e of data.enemies)if(e.enabledWin&&!models.has(e.id)){models.set(e.id,json(`models/charact/${e.id}/output.bin.json`));definitions.set(e.id,read(`text/charact/${e.id}/enemy.def`));}
const {createCampaignEngine}=await import('./campaign_engine.mjs');
function make(context){
  const admission=ordinaryAdmission(data,context,{definitions});assert.equal(admission.supported,true,admission.blockers.join('; '));
  return createCampaignEngine({data,model,definition,models,definitions,json,context,admission,syntheticFixture:!context});
}
const full=make();
assert(full.events.proxySoundBounds,'The selected source must include the new proxy sound cache');
assert(full.events.proxySoundBounds.capture().length>0,'Level11 must exercise actual proxy sound owners');
for(const [name,actor]of full.scene.proxyActors)assert.equal(actor.mesh.name.toLowerCase(),name);
for(let i=0;i<4;i++)assert(full.step(new Set()),full.stopReason);
const snapshot=full.capture(),restored=make(snapshot);
assert.deepEqual(restored.events.proxySoundBounds.capture(),snapshot.events.proxySoundBounds);
let compared=0;
for(let i=0;i<4;i++){
  assert(full.step(new Set()),full.stopReason);assert(restored.step(new Set()),restored.stopReason);
  assert.deepEqual(restored.capture(),full.capture());compared++;
}
const missing=structuredClone(snapshot);delete missing.events.proxySoundBounds;
assert.throws(()=>make(missing),/Fresh captured proxy sound bounds/);
const output=path.join(root,'evidence/browser',`campaign-audio-adapter-${bundle.slice(6,-3)}-${path.basename(provenance.workspace).split('-').slice(-5).join('-')}.json`);
const report={scope:'Synthetic CPU scene construction and four-update split equivalence after eight total initial-source updates. Verified frozen product and tool sources, original Level11 assets, real named proxy geometry and its sound-position cache. No browser, Wine, earned snapshot, route traversal, physical audio or save manipulation.',bundle,manifest:manifestPath,manifestSha256:sha(fs.readFileSync(manifestPath)),sourceCount:provenance.productSources.length,scenePath,assets,comparedUpdates:compared,totalUpdates:8,proxySoundOwners:snapshot.events.proxySoundBounds.map(([name])=>name),checks:['exact proxy mesh names','new proxy cache exists and has source owners','captured cache restored exactly','full component snapshots agree for four updates after split','missing fresh cache rejected'],final:full.sample('synthetic-final')};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({output,bundle,comparedUpdates:compared,proxySoundOwners:report.proxySoundOwners,checks:report.checks}));
