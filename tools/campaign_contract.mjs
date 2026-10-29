/** Shared ordinary-campaign replay admission. Pure apart from explicit file readers. */
import fs from 'node:fs';
import {validateCampaignPushContext} from './campaign_push_context.mjs';
import path from 'node:path';
import crypto from 'node:crypto';
export const BASE_PLAYER_FIELDS=Object.freeze([
  'tick','totalTicks','position','previousPosition','yawUnits','animation','sourceAnimation',
  'sourceFrame','targetFrame','frame','blendFrames','blendProgress','multipliers','rootScale',
  'verticalVelocity','descending','floorHeight','floorPlane','surfaceFlags','grounded','landed',
  'groundNormal','groundNormalY','groundObject','groundMotion','noGndFrames','inputState',
  'inputPreviousPosition','stationary','directionDelay','cachedControls','animationBreak',
  'surfaceMaterial','surfaceAnimationMaterial','surfaceGrounded','iceInertiaActive','iceInertia',
  'health','coins','lives','gloves','checkpoints','speedupFrames','invulnerableUntil',
  'enemyContactUntil','deathTicks','deathMode','fallTicks','nextCheckpointTick',
  'floorQueryFound','cameraKillLatched','cameraKill2Latched'
]);
export const CAMPAIGN_BUNDLES=Object.freeze(['index-D7-wt8RR.js','index-DAkDqJGT.js','index-CcNev4b6.js','index-BVhGgTMA.js','index-Ct-EOBnV.js']);
export const CAMPAIGN_PLAYER_FIELDS=Object.freeze([...new Set([...BASE_PLAYER_FIELDS,'lastDamageTick','hurtDirection','underwater','waterHeight','lavaActive','idleCount','idleDelay','idleVerticalBlocked','cameraLookActive','cameraFollow','attackAvailability','attackExplodeRange','cameraYawOverride','pushStarted','pushBlocked'])]);
export const sha=data=>crypto.createHash('sha256').update(data).digest('hex');
export function ordinaryScene(id){if(!/^level\.\d{2}$/.test(id??''))throw Error('Ordinary replay requires a level.NN scene; bosses/bonus/extra need an explicit adapter');return id;}
export function replayIdentity(bundle,scene,label,observation){
 if(!CAMPAIGN_BUNDLES.includes(bundle))throw Error(`Unreviewed ordinary replay source bundle: ${bundle}`);
 ordinaryScene(scene);
 if(!/^earned-[a-zA-Z0-9_-]+$/.test(label??'')||!/^[a-z0-9-]+$/.test(observation??''))throw Error('Invalid earned label or observation');
 return {bundle,scene,label,observation};
}
export function authoredSea(config){return {enabled:!['0','false','f'].includes(String(config['sea.enable']??0).toLowerCase()),active:true,height:Math.fround(Number(String(config['sea.point1']||'0,0,0').split(',')[1]))};}
export function ordinaryAdmission(data,context,{definitions=new Map(),experimentalPush=false}={}){
 const blockers=[],warnings=[];
 if(!/^level\.\d{2}$/.test(data.id??''))blockers.push('boss/bonus/extra scene adapter');
 if(data.proxies.some(p=>p.flags&0x2000))blockers.push('rideable vehicle scene adapter');
 const pushables=data.objectStates.filter(o=>o.kind==='pushable');
 if(pushables.length)warnings.push(experimentalPush?`${pushables.length} authored pushable(s): experimental source mechanics enabled; audio and real snapshot/input comparison unvalidated`:`${pushables.length} authored pushable(s): admission allows distant objects, but active pushing or any push acquisition stops replay`);
 for(const e of data.enemies.filter(e=>e.enabledWin)){
  const definition=definitions.get(e.id)??'';
  if(/particle\s+class\s*=\s*class_swietlik/i.test(definition)||e.id.toLowerCase()==='swietlik')blockers.push(`enemy attachment context: ${e.id}`);
  if(/^boss/i.test(e.id))blockers.push(`boss actor adapter: ${e.id}`);
 }
 if(context){
  if(context.scene!==data.id)blockers.push('snapshot scene mismatch');
  if(!context.active||!['push','vehicle','boss'].every(k=>typeof context.active[k]==='boolean'))blockers.push('missing active-context admission flags');
  if(!context.events||!context.enemies||!Array.isArray(context.pickups)||!context.sliding||!context.camera||!context.cameraRuntime||!context.ledge)blockers.push('missing ordinary component snapshot');
  if(!context.props||!context.sea||typeof context.sea.enabled!=='boolean'||typeof context.sea.active!=='boolean'||!Number.isFinite(context.sea.height))blockers.push('missing authored sea/configuration context');
  if(!context.runtimePickups||!Number.isInteger(context.runtimePickups.freezeTicks)||typeof context.runtimeCombat?.gloveInFlight!=='boolean')blockers.push('missing pickup/combat runtime admission');
  if(!Array.isArray(context.pendingSystems)||!Array.isArray(context.unsupportedEvents))blockers.push('missing unsupported-system observation');
  if(context.pendingSystems?.length||context.unsupportedEvents?.length)blockers.push('runtime already reports unsupported systems');
  const pf=context.player?.fields;if(!pf||!['FIRE1','FIRE2','FIRE3'].every(k=>typeof pf.attackAvailability?.[k]==='boolean')||!Number.isFinite(pf.attackExplodeRange)||!(pf.cameraYawOverride===null||Number.isFinite(pf.cameraYawOverride)))blockers.push('missing mutable attack/camera player state');
  if(!context.bonePresentation||!Number.isInteger(context.bonePresentation.eyeFrame)||!Number.isInteger(context.bonePresentation.eyeInterval))blockers.push('missing hero blink/RNG component');
  if(context.bonePresentation&&JSON.stringify(context.bonePresentation)!==JSON.stringify(context.events?.playerBones))blockers.push('hero blink snapshots disagree');
  if(!context.lifecycle||!Number.isInteger(context.lifecycle.lastLoadTick)||typeof context.lifecycle.suspended!=='boolean')blockers.push('missing checkpoint suspension context');
  else {const elapsed=(context.tick-context.lifecycle.lastLoadTick)|0;if(context.lifecycle.suspended||(elapsed>=0&&elapsed<=186))blockers.push('checkpoint/bonus-return suspension window is not modeled');}
  blockers.push(...validateCampaignPushContext(data,context.pushContext));
  if(context.pushContext&&!!context.pushContext.active!==context.active?.push)blockers.push('push active flags disagree');
  if(context.active?.push&&!experimentalPush)blockers.push('active push context requires explicit experimental opt-in');
  if(context.active?.push&&experimentalPush){
   const id=context.pushContext?.active?.id,owner=context.events?.objectStates?.find(([key])=>key===id)?.[1];
   if(!owner||!Number.isInteger(owner.runtimeFlags)||typeof owner.zoneHidden!=='boolean')blockers.push('missing active push owner flags');
   if(typeof pf?.pushStarted!=='boolean'||typeof pf?.pushBlocked!=='boolean')blockers.push('missing active push player latches');
  }
  if(context.active?.vehicle)blockers.push('active vehicle context');
  if(context.active?.boss)blockers.push('active boss context');
  if(context.runtimeCombat?.gloveInFlight)blockers.push('active glove projectile context');
  if(context.runtimePickups?.pendingCheckpoint)blockers.push('pending checkpoint commit');
  if(!context.water||!context.effectEmitters)blockers.push('missing water/player-emitter component context');
  if(context.water?.loopSound!==null&&context.water?.loopSound!==undefined)blockers.push('active water audio loop ownership is not reconstructed');
  if(context.player?.fields?.health<=0||context.player?.fields?.fallTicks>0)blockers.push('death/fall recovery context');
 }
 return {supported:blockers.length===0,blockers:[...new Set(blockers)],warnings,sea:authoredSea(data.config),cameraFollow:(context?.props??data.config)['cma.follow']!=='0',pushableCount:pushables.length};
}
// Generic contract is independent of historical Level09/11 bundle guards.
const playerBundle=()=>process.env.KAO_PLANNING_SOURCE_BUNDLE??'index-D7-wt8RR.js';
export function restoreCampaignPlayer(player,snapshot){
 const bundle=playerBundle();if(!CAMPAIGN_BUNDLES.includes(bundle)||snapshot?.bundle!==bundle)throw Error(`Player snapshot must identify frozen ${bundle}`);
 const state=snapshot.fields,cache=state?.cachedControls;
 if(!cache||!['turn','forward','strafe'].every(k=>Number.isFinite(cache[k])))throw Error('Missing finite persistent cachedControls');
 if(!snapshot.phase||!state.inputState||!state.directionDelay||!state.inputPreviousPosition)throw Error('Player snapshot is missing local phase or input history');
 if(!['floorQueryFound','cameraKillLatched','cameraKill2Latched'].every(k=>typeof state[k]==='boolean'))throw Error('Missing boolean floor-query and camera latches');
 for(const key of CAMPAIGN_PLAYER_FIELDS)if(Object.hasOwn(state,key))player[key]=structuredClone(state[key]);
 player.sampledFlags=new Set(snapshot.sampledFlags);player.externalFlags=new Set(snapshot.externalFlags);player.restorePhase(snapshot.phase);
}
export function captureCampaignPlayer(player){
 const bundle=playerBundle();if(!CAMPAIGN_BUNDLES.includes(bundle))throw Error('Unreviewed campaign player bundle');
 return {bundle,fields:Object.fromEntries(CAMPAIGN_PLAYER_FIELDS.filter(k=>Object.hasOwn(player,k)).map(k=>[k,structuredClone(player[k])])),phase:player.capturePhase(),sampledFlags:[...player.sampledFlags],externalFlags:[...player.externalFlags]};
}
export const CAMPAIGN_SOURCE_REVIEWS=Object.freeze({
 'index-D7-wt8RR.js':{indexSha256:'918e311c76f5aec116ad8a9aa40a6a2ce11d574f8534248b5f3054f3f39d6ab3',bundleSha256:'cd03d4e4df91eb1414578307072e11ee6becbd0c367638bfb85764affcc661d3'},
 'index-DAkDqJGT.js':{indexSha256:'994a97c531889a7ea294274dc0e634a2c6142a70e7e932938d29111b791a9281',bundleSha256:'69303cab0dd2c26770f4580d5f4cafa3aa0cdaf0bfd4bb14e050ac9baf4859e3'},
 'index-CcNev4b6.js':{indexSha256:'83bd47003e3e967b153f4954cff7b5444d22fd4fe14cc524be5fb63e9027e86b',bundleSha256:'bb9d2a3ecde853afeef37c5c11336e1654d8160c845f8225580e13b6b56abf3a',sourceCount:184},
 'index-BVhGgTMA.js':{indexSha256:'2d57eb4ae422c8a0341967e20641ead7aabf22c3012e39abd6c190123179acc0',bundleSha256:'384f9d9fe07d1f31a5c48ecfe4c1aeefd9817b666094596751967faabd06d830',sourceCount:185},
 'index-Ct-EOBnV.js':{indexSha256:'ed0ed82fe5816a0e3b323bb874f5bbd241723b5e0e402f307b2334fd742c55d7',bundleSha256:'0d9f5c17fb9009963c0bc7205c709ba6fd7034d478d062b9df65a788e6986e95',sourceCount:185},
});
export function readReviewedSource(root,bundle,{verifyProduct=true}={}){
 const review=CAMPAIGN_SOURCE_REVIEWS[bundle];if(!review)throw Error('Unreviewed source bundle');
 const tag=bundle.slice(6,-3),indexPath=path.join(root,'evidence/browser',`${tag}-validation-index.json`),bytes=fs.readFileSync(indexPath);
 if(sha(bytes)!==review.indexSha256)throw Error('Reviewed validation index changed');
 const index=JSON.parse(bytes);if(index.bundle!==bundle||index.sourceCoverage?.startsWith('Built runtime only'))throw Error('Matching archived product source is required');
 const assetRoot=path.join(root,'.local/reference',`validated-${tag}-site/assets`),bundlePath=path.join(assetRoot,bundle);
 if(sha(fs.readFileSync(bundlePath))!==review.bundleSha256)throw Error('Reviewed runtime bundle changed');
 const product=index.files.filter(row=>row.source.startsWith('src/'));
 const sourceCount=review.sourceCount??183;
 if(product.length!==sourceCount||new Set(product.map(row=>row.source)).size!==sourceCount)throw Error('Reviewed product source inventory differs');
 if(verifyProduct)for(const row of product){
  if(row.archive!==`evidence/browser/build-${tag}/${row.source}`||row.source.split('/').includes('..'))throw Error('Unexpected archived source path');
  const file=path.join(root,row.archive);if(fs.lstatSync(file).isSymbolicLink()||sha(fs.readFileSync(file))!==row.sha256)throw Error('Modified archived product source: '+row.source);
 }
 return {index,indexPath,assetRoot,bundlePath,product,review};
}
export function readImmutableInputs(root,bundle,scene){
 if(!CAMPAIGN_BUNDLES.includes(bundle))throw Error('Unsupported source bundle');ordinaryScene(scene);
 const {index,assetRoot,bundlePath}=readReviewedSource(root,bundle,{verifyProduct:false}),scenePath=path.join(assetRoot,'scenes',scene+'.json');
 const sceneHash=sha(fs.readFileSync(scenePath)),record=index.runtime.files.find(row=>row.source===`dist/assets/scenes/${scene}.json`);
 if(!record||record.sha256!==sceneHash)throw Error('Reviewed scene asset changed');
 return {assetRoot,bundlePath,bundleSha256:sha(fs.readFileSync(bundlePath)),scenePath,sceneSha256:sha(fs.readFileSync(scenePath)),data:JSON.parse(fs.readFileSync(scenePath))};
}
