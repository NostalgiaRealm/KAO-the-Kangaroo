/** Detached Level11 player contract, independent of historical Level09
 * admission. Never receives a browser handle or restores live state. */
import {BASE_PLAYER_FIELDS,CAMPAIGN_BUNDLES} from './campaign_contract.mjs';

export const LEVEL11_SUPPORTED_BUNDLES=Object.freeze([...new Set([
  'index-BJtlFwMf.js','index-CRP2wjzP.js',...CAMPAIGN_BUNDLES,
])]);
export const LEVEL11_SOURCE_BUNDLE=process.env.KAO_PLANNING_SOURCE_BUNDLE??'index-D7-wt8RR.js';
if(!LEVEL11_SUPPORTED_BUNDLES.includes(LEVEL11_SOURCE_BUNDLE))throw Error('Unsupported frozen Level11 planner build');
export const LEVEL11_HAS_CAMERA_POLICY=true;
export const LEVEL11_HAS_ACTION_AUDIO=true;
export const LEVEL11_PLAYER_FIELDS=BASE_PLAYER_FIELDS;

export function captureLevel11Player(player){
  return {bundle:LEVEL11_SOURCE_BUNDLE,
    fields:Object.fromEntries(LEVEL11_PLAYER_FIELDS.filter(k=>Object.hasOwn(player,k)).map(k=>[k,structuredClone(player[k])])),
    phase:player.capturePhase(),sampledFlags:[...player.sampledFlags],externalFlags:[...player.externalFlags]};
}

export function restoreLevel11Player(player,snapshot){
  if(snapshot?.bundle!==LEVEL11_SOURCE_BUNDLE)throw Error(`Player snapshot must identify frozen ${LEVEL11_SOURCE_BUNDLE}`);
  const state=snapshot.fields,cache=state?.cachedControls;
  if(!cache||!['turn','forward','strafe'].every(k=>Number.isFinite(cache[k])))throw Error('Missing finite persistent cachedControls');
  if(!snapshot.phase||!state.inputState||!state.directionDelay||!state.inputPreviousPosition)throw Error('Player snapshot is missing local phase or input history');
  if(!['floorQueryFound','cameraKillLatched','cameraKill2Latched'].every(k=>typeof state[k]==='boolean'))throw Error('Missing boolean floor-query and camera latches');
  for(const key of LEVEL11_PLAYER_FIELDS)if(Object.hasOwn(state,key))player[key]=structuredClone(state[key]);
  player.sampledFlags=new Set(snapshot.sampledFlags);player.externalFlags=new Set(snapshot.externalFlags);player.restorePhase(snapshot.phase);
}
