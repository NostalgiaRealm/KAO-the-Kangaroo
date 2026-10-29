/** Shared bounded ordinary-campaign replay. No browser, Wine, save or runtime writes.
 * Initial engine wiring is based on the proven Level11 planner; that tool stays unchanged. */
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import {replayIdentity,ordinaryAdmission,captureCampaignPlayer} from './campaign_contract.mjs';
import {createCampaignEngine} from './campaign_engine.mjs';
import {captureCampaignPushContext} from './campaign_push_context.mjs';
import {campaignCadence,requireFreshCampaignPrediction,writeCampaignPrediction} from './campaign_prediction_paths.mjs';

import {parseContinuousRoute,createObservedRouteController,routeCompletionFailure} from './observed_route_controller.mjs';

const [assetRoot,snapshotFile,routeFile,section,cadenceText='5']=process.argv.slice(2);
const bundle=process.env.KAO_PLANNING_SOURCE_BUNDLE,manifestPath=process.env.KAO_PLANNING_MANIFEST;
if(!manifestPath||!bundle)throw Error('Run through campaign_run_frozen.mjs');
const provenance=JSON.parse(fs.readFileSync(manifestPath));
if(provenance.bundle!==bundle||path.resolve(provenance.workspace)!==process.cwd())throw Error('Frozen source workspace mismatch');
for(const row of provenance.productSources??[]){
 if(!row.path.startsWith('src/')||row.path.includes('..')||crypto.createHash('sha256').update(fs.readFileSync(row.path)).digest('hex')!==row.sha256)throw Error('Frozen product source changed');
}
if(!provenance.productSources?.length)throw Error('No frozen product source manifest');
const context=JSON.parse(fs.readFileSync(snapshotFile));
const sceneId=context.scene,observation=context.observation,runLabel=context.label;
replayIdentity(bundle,sceneId,runLabel,observation);
if(context.format!=='kao-ordinary-component-snapshot-v1'||context.bundle!==bundle||context.player?.bundle!==bundle||context.tick!==context.player.fields.tick||context.before?.mode!=='paused'||JSON.stringify(context.before)!==JSON.stringify(context.after))throw Error('Mismatched paused ordinary snapshot');
if(context.difficulty!==2)throw Error('Ordinary replay currently supports captured Normal difficulty only');
const base=path.resolve(assetRoot),tag=bundle.slice(6,-3),cadence=campaignCadence(cadenceText);
if(!base.endsWith(`/validated-${tag}-site/assets`))throw Error('Invalid exact asset root');
// Ordinary continuation reports are usable only from a supported endpoint;
// route authors cannot accidentally omit this by leaving every land flag off.
const route=JSON.parse(fs.readFileSync(routeFile)),config={...parseContinuousRoute(route,section),requiresGrounded:true};
if(config.scene!==sceneId)throw Error('Route and snapshot scenes differ');
if(!/^[a-z0-9-]+$/.test(section??''))throw Error('Invalid section');
const output=requireFreshCampaignPrediction(process.cwd(),{label:runLabel,observation,section,bundle,cadence});
const sources={},sha=data=>crypto.createHash('sha256').update(data).digest('hex');
function read(relative){const name=path.join(base,relative),bytes=fs.readFileSync(name);sources[name]=sha(bytes);return bytes.toString();}
const json=relative=>JSON.parse(read(relative));
const data=json(`scenes/${sceneId}.json`),model=json('models/charact/denis.win/output.bin.json'),definition=read('text/charact/denis.win/anim3.def');
const models=new Map(),definitions=new Map();
for(const e of data.enemies)if(e.enabledWin&&!models.has(e.id)){
  models.set(e.id,json(`models/charact/${e.id}/output.bin.json`));definitions.set(e.id,read(`text/charact/${e.id}/enemy.def`));
}
if(sha(fs.readFileSync(path.join(base,`${bundle}`)))!==context.bundleSha256||sha(fs.readFileSync(path.join(base,`scenes/${sceneId}.json`)))!==context.sceneSha256)throw Error('Snapshot immutable source/scene hash mismatch');
const experimentalPush=process.env.KAO_EXPERIMENTAL_PUSH==='1';
if(process.env.KAO_EXPERIMENTAL_PUSH&&!experimentalPush)throw Error('KAO_EXPERIMENTAL_PUSH must be1 when set');
if(!!provenance.experimentalPush!==experimentalPush)throw Error('Experimental push option differs from frozen invocation');
const admission=ordinaryAdmission(data,context,{definitions,experimentalPush});if(!admission.supported)throw Error('Unsupported active context: '+admission.blockers.join('; '));
const engine=createCampaignEngine({data,model,definition,models,definitions,json,context,admission,experimentalPush});
const {p,events,enemies,water,effectEmitters,sample,step,pendingSystems,samples,soundInitializationEvents,soundEvents}=engine;
const milestones=[],keyChanges=[];
const detached=()=>({tick:p.tick,mode:'playing',scene:sceneId,grounded:p.grounded,groundObject:p.groundObject,
 state:{x:p.position.x,y:p.position.y,z:p.position.z,yawUnits:p.yawUnits,health:p.health,deathTicks:p.deathTicks,fallTicks:p.fallTicks}});
const start=sample('restored-actual-context'),controller=createObservedRouteController(config,detached());
const keyMap={ArrowUp:'forward',ArrowDown:'backward',ArrowLeft:'turnLeft',ArrowRight:'turnRight',Space:'jump',ControlLeft:'punch',ShiftRight:'glove'};
// Route minima apply on every CPU tick, even between controller observations.
// Airborne movement is valid mid-route; support is required only at completion.
const stepGuardConfig={...config,requiresGrounded:false,completionOwner:null};
const controls=[];let held=new Set(),terminal=null,routeFailure=null,activeStepGuard=stepGuardConfig;
for(let elapsed=0;elapsed<10000&&!engine.stopReason&&!routeFailure;elapsed++){
  if(elapsed%cadence===0){
    const decision=controller.update(detached());controls.push({...decision,tick:p.tick,position:{...p.position},yaw:p.yawUnits,cachedControls:{...p.cachedControls},directionDelay:{...p.directionDelay},grounded:p.grounded});
    milestones.push(...decision.milestones);
    if(decision.done){terminal=decision;break;}
    // A neutral mover observation requires continuous support, including the
    // modeled ticks between controller observations. Other steps permit airtime.
    activeStepGuard=decision.requiredSupportOwner===undefined?stepGuardConfig:
      {...stepGuardConfig,requiresGrounded:true,completionOwner:decision.requiredSupportOwner};
    const next=new Set(decision.keys.map(key=>keyMap[key]));
    if([...next].join()!==[...held].join())keyChanges.push({tick:p.tick,held:[...next]});held=next;
  }
  step(held);
  routeFailure=routeCompletionFailure(activeStepGuard,detached());
}
const completionFailure=terminal?.success?routeCompletionFailure(config,detached(),{previousHealth:start.health}):null;
const stopReason=engine.stopReason??routeFailure??completionFailure??(!terminal?'bounded10000tick limit':null);
const {minimumHealth,maximumFall,minimumEnemyDistance}=engine;
for(const file of ['tools/campaign_plan_ordinary.mjs','tools/campaign_prediction_paths.mjs','tools/campaign_engine.mjs','tools/campaign_push_mechanics.mjs','tools/campaign_contract.mjs','tools/campaign_push_context.mjs','tools/observed_route_controller.mjs',snapshotFile,routeFile])sources[file]=sha(fs.readFileSync(file));
const manifest=process.env.KAO_PLANNING_MANIFEST;
const finalComponents=events.capture();
const report={scope:'One bounded CPU-only hypothetical continuation from detached actual paused ordinary-level observation. Exact archived product source and immutable assets. Restores captured SceneEvents gameplay components (including particles/scheduler, explosion groups, script queue, RNG, proxies/moving/objects), exact player cache/phase/input/surface/blink contract, observed enemies, pickups, sliding and camera. Uses original NativeSoundEvents metadata/resolver and current object centers for script cues; soundInitializationEvents distinguish reconstruction emissions from subsequent soundEvents. Physical voice history, native audio admission/lifetime and action-audio are not reconstructed. This is not a native or earned run, nor a complete runtime archive replay: omitted process-global/visual component history, viewport-derived particle visibility updates, real input delivery and full death/retry are excluded. Captured passive pushable geometry, previous transforms and polyhedron scratch are restored. Existing visibility snapshot is restored but later visibility is not recalculated. Models authored sea plus captured water/emitter latches, hero blink/RNG state and fixed/follow camera setting. Rejects the complete 0..186 tick checkpoint/bonus-return grace window; later bounded continuations stop before scene requests. Stops on damage/fall/scene request. Active pushing stops by default; explicit experimentalPush enables the captured source controller and silent geometric probe gate, without audio lifetime or live validation. No health, phase, counter or timing overrides.',
 bundle,scene:sceneId,admission,experimentalPush,sourceManifest:manifest,sourceManifestSha256:sha(fs.readFileSync(manifest)),sources,observation,snapshotFile,routeFile,section,cadence,
 start,result:{ok:!!terminal?.success&&!stopReason,stopReason:stopReason??terminal?.reason,completionChecked:!!terminal?.success,completionFailure,minimumHealth,maximumFall,minimumEnemyDistance:Number.isFinite(minimumEnemyDistance)?minimumEnemyDistance:null,end:sample('end')},
 milestones,keyChanges,controls,samples,soundInitializationEvents,soundEvents,finalPlayer:captureCampaignPlayer(p),enemies:enemies.snapshot(),
 finalPush:captureCampaignPushContext(engine.scene),finalWater:water.capture(),finalEffectEmitters:effectEmitters.capture(),finalWorld:{moving:finalComponents.moving,objectStates:finalComponents.objectStates,scripts:finalComponents.events},
 pendingSystems:pendingSystems(),unsupported:[...events.events.unsupported],pendingEnemies:[...enemies.pending],requests:events.requests};
writeCampaignPrediction(output,report);
console.log(JSON.stringify({output,result:report.result,unsupported:report.unsupported},null,2));
