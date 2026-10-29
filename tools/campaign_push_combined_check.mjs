/** One bounded CPU integration/snapshot check on verified frozen D7 source.
 * No live page, browser launch, controls, saves or current-product imports. */
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {spawnSync} from 'node:child_process';
const sha=b=>crypto.createHash('sha256').update(b).digest('hex');
if(!process.env.KAO_PUSH_CHECK_FROZEN){
 const root=process.cwd(),id=crypto.randomUUID(),workspace=path.join(root,'.local/reference','D7-campaign-push-check-'+id),indexFile=path.join(root,'evidence/browser/D7-wt8RR-validation-index.json'),index=JSON.parse(fs.readFileSync(indexFile));
 assert.equal(index.bundle,'index-D7-wt8RR.js');fs.mkdirSync(workspace,{recursive:true});
 const files=[];
 for(const item of index.files.filter(r=>r.source.startsWith('src/'))){const bytes=fs.readFileSync(path.join(root,item.archive));assert.equal(sha(bytes),item.sha256);const dest=path.join(workspace,item.source);fs.mkdirSync(path.dirname(dest),{recursive:true});fs.writeFileSync(dest,bytes);files.push({path:item.source,sha256:item.sha256});}
 fs.mkdirSync(path.join(workspace,'tools'));
 for(const file of fs.readdirSync(path.join(root,'tools')).filter(n=>n.endsWith('.mjs'))){const bytes=fs.readFileSync(path.join(root,'tools',file));fs.writeFileSync(path.join(workspace,'tools',file),bytes);files.push({path:'tools/'+file,sha256:sha(bytes)});}
 fs.symlinkSync(path.join(root,'node_modules'),path.join(workspace,'node_modules'),'dir');fs.writeFileSync(path.join(workspace,'package.json'),'{"type":"module"}\n');
 const reportFile=path.join(root,'evidence/native/campaign-level12/push-combined-'+id+'.json'),manifest=path.join(root,'evidence/native/campaign-level12/push-combined-provenance-'+id+'.json');
 fs.writeFileSync(manifest,JSON.stringify({root,workspace,indexFile,indexSha256:sha(fs.readFileSync(indexFile)),bundle:index.bundle,files,reportFile}));
 const run=spawnSync(process.execPath,['tools/campaign_push_combined_check.mjs'],{cwd:workspace,env:{...process.env,KAO_PLANNING_SOURCE_BUNDLE:index.bundle,KAO_PUSH_CHECK_FROZEN:manifest},stdio:'inherit'});process.exit(run.status??1);
}
const provenance=JSON.parse(fs.readFileSync(process.env.KAO_PUSH_CHECK_FROZEN));assert.equal(process.cwd(),provenance.workspace);
for(const file of provenance.files)assert.equal(sha(fs.readFileSync(file.path)),file.sha256,file.path);
const {createCampaignEngine}=await import('./campaign_engine.mjs');
const {ordinaryAdmission}=await import('./campaign_contract.mjs');
const base=path.join(provenance.root,'.local/reference/validated-D7-wt8RR-site/assets'),assets={};
const read=relative=>{const bytes=fs.readFileSync(path.join(base,relative));assets[relative]=sha(bytes);return bytes.toString();};
const json=relative=>JSON.parse(read(relative));
const data=json('scenes/level.12.json'),model=json('models/charact/denis.win/output.bin.json'),definition=read('text/charact/denis.win/anim3.def'),models=new Map(),definitions=new Map();
for(const e of data.enemies)if(e.enabledWin&&!models.has(e.id)){models.set(e.id,json(`models/charact/${e.id}/output.bin.json`));definitions.set(e.id,read(`text/charact/${e.id}/enemy.def`));}
function make(context,experimentalPush=true){const admission=ordinaryAdmission(data,context,{definitions,experimentalPush});assert.equal(admission.supported,true,admission.blockers.join('; '));return createCampaignEngine({data,model,definition,models,definitions,json,context,admission,experimentalPush,syntheticFixture:!context});}
const full=make();full.p.reset({x:-15050,y:-236.01287841796875,z:128},16384,'stop');
let split=null,splitAt=null,activeSnapshot=null,compared=0;const progress=[];
for(let i=0;i<220;i++){
 const held=new Set(i<180?['forward']:[]);assert(full.step(held),full.stopReason);
 if(!split&&full.scene.pushables.active&&i>=66){activeSnapshot=full.capture();splitAt=i;split=make(activeSnapshot);}
 else if(split){assert(split.step(held),split.stopReason);assert.deepEqual(split.capture(),full.capture(),`combined split at update${i}`);compared++;}
 if(!(i%40))progress.push(full.sample('fixture'));
}
assert(split,'Actual source acquisition required');assert.equal(full.scene.pushables.active,null,'FORW release required');
assert(full.scene.pushables.records.values().next().value.offset[0]<-10,'Committed push required');
assert(ordinaryAdmission(data,activeSnapshot,{definitions}).blockers.some(s=>s.includes('experimental opt-in')),'Default admission must refuse active push');
const missingOwner=structuredClone(activeSnapshot);missingOwner.events.objectStates=missingOwner.events.objectStates.filter(([id])=>id!==missingOwner.pushContext.active.id);
assert(ordinaryAdmission(data,missingOwner,{definitions,experimentalPush:true}).blockers.includes('missing active push owner flags'));
const badDirection=structuredClone(activeSnapshot);badDirection.pushContext.active.direction=[.5,0,.5];assert.throws(()=>make(badDirection),/Unsupported push direction/);
const disabled=make();disabled.p.reset({x:-15050,y:-236.01287841796875,z:128},16384,'stop');
// Reconstruct with the same engine but retain default contact admission.
const passive=make(disabled.capture(),false);for(let i=0;i<100&&!passive.stopReason;i++)passive.step(new Set(['forward']));
assert.equal(passive.stopReason,'unsupported contact context');assert(passive.contacts.pending.has('push acquisition adapter'));
const probe=make(activeSnapshot),advance=probe.scene.pushables.advance.bind(probe.scene.pushables),calls=[];
probe.scene.pushables.advance=(position,options)=>{calls.push(options?.testOnly?'probe':'commit');return advance(position,options);};
assert(probe.step(new Set(['forward'])));assert.deepEqual(calls,['probe','commit'],'Floor probe must run once and commit only at player tail');
const damageState=full.capture();damageState.player.fields.health=80;
const healed=make(damageState);healed.p.health=100;assert(healed.step(new Set()),healed.stopReason);
healed.p.health=90;assert.equal(healed.step(new Set()),false);assert.equal(healed.stopReason,'damage','A hit after healing must stop even above initial health');
const report={scope:'Synthetic controlled placement on original Level12 mesh, using the exact shared generic engine and verified archived D7 product source. Full scene events, enemies, camera, pickups, particles and player effects participate. CPU split equivalence is not a native run, earned progress or actual browser snapshot/input parity. Physical audio/voice history and viewport visibility evolution excluded. The damage guard fixture supplies controlled80→100→90 health values between detached steps only.',bundle:provenance.bundle,provenance:process.env.KAO_PUSH_CHECK_FROZEN,provenanceSha256:sha(fs.readFileSync(process.env.KAO_PUSH_CHECK_FROZEN)),assets,splitAt,comparedUpdates:compared,checks:['source body-contact acquisition and commit','complete combined component equality after each restored update','ordinary FORW release','default active admission refused','default first acquisition stops','missing owner rejected','non-native push direction rejected','one pre-body probe then one tail commit','heal-then-hit stops above initial health'],progress,final:full.sample('final')};
fs.writeFileSync(provenance.reportFile,JSON.stringify(report,null,2)+'\n',{flag:'wx'});console.log(JSON.stringify({report:provenance.reportFile,splitAt,comparedUpdates:compared,checks:report.checks,final:report.final.position}));
