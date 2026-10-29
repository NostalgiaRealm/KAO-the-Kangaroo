/** Detached CPU-planner state only. Never receives a live browser handle. */
export const LEVEL09_SOURCE_BUNDLE=process.env.KAO_PLANNING_SOURCE_BUNDLE??'index-DjH1NqmF.js';
if(!['index-DjH1NqmF.js','index-ChFM9HDm.js','index-Cw89kEZO.js','index-BJtlFwMf.js','index-CRP2wjzP.js','index-D7-wt8RR.js'].includes(LEVEL09_SOURCE_BUNDLE))throw Error('Unsupported frozen Level09 planner build');
export const LEVEL09_HAS_CAMERA_POLICY=['index-Cw89kEZO.js','index-BJtlFwMf.js','index-CRP2wjzP.js','index-D7-wt8RR.js'].includes(LEVEL09_SOURCE_BUNDLE);
// This is a source-version capability, not an attached planner sound owner.
export const LEVEL09_HAS_ACTION_AUDIO=['index-BJtlFwMf.js','index-CRP2wjzP.js','index-D7-wt8RR.js'].includes(LEVEL09_SOURCE_BUNDLE);
const cameraPolicyFields=['floorQueryFound','cameraKillLatched','cameraKill2Latched'];

export const LEVEL09_PLAYER_FIELDS=Object.freeze([
  'tick','totalTicks','position','previousPosition','yawUnits','animation','sourceAnimation',
  'sourceFrame','targetFrame','frame','blendFrames','blendProgress','multipliers','rootScale',
  'verticalVelocity','descending','floorHeight','floorPlane','surfaceFlags','grounded','landed',
  'groundNormal','groundNormalY','groundObject','groundMotion','noGndFrames','inputState',
  'inputPreviousPosition','stationary','directionDelay','cachedControls','animationBreak',
  'surfaceMaterial','surfaceAnimationMaterial','surfaceGrounded','iceInertiaActive','iceInertia',
  'health','coins','lives','gloves','checkpoints','speedupFrames','invulnerableUntil',
  'enemyContactUntil','deathTicks','deathMode','fallTicks','nextCheckpointTick',
  ...cameraPolicyFields
]);
const fields=LEVEL09_PLAYER_FIELDS;

export function captureLevel09Player(player){
  return {bundle:LEVEL09_SOURCE_BUNDLE,
    fields:Object.fromEntries(fields.filter(k=>Object.hasOwn(player,k)).map(k=>[k,structuredClone(player[k])])),
    phase:player.capturePhase(),sampledFlags:[...player.sampledFlags],externalFlags:[...player.externalFlags]};
}

/** Future actual snapshots must retain the already-computed465740 cache.
 * Recomputing it from sampledFlags at a between-wrap snapshot is incorrect.
 * This restores only player values into a NEW CPU instance. Scene, script,
 * enemy, camera, proxy/moving and shared-RNG restoration remain caller-owned.
 * Cw/BJ's raw floor-query and persistent camera latches are player values, not
 * reconstructed from grounded/floorHeight. Fall-voice/audio state is excluded:
 * the opening planner does not construct its sound owner or voice producer.
 * BJ's playerActionAudio handle is likewise excluded, not reset or fabricated.
 * Active pushing needs separate object/push-controller restoration; this
 * player-only capture is not sufficient to resume a live push. */
export function restoreLevel09Player(player,snapshot){
  if(snapshot?.bundle!==LEVEL09_SOURCE_BUNDLE)throw Error(`Player snapshot must identify frozen ${LEVEL09_SOURCE_BUNDLE}`);
  const state=snapshot.fields,cache=state?.cachedControls;
  if(!cache||!['turn','forward','strafe'].every(k=>Number.isFinite(cache[k])))
    throw Error(`${LEVEL09_SOURCE_BUNDLE} snapshot requires finite persistent cachedControls`);
  if(!snapshot.phase||!state.inputState||!state.directionDelay||!state.inputPreviousPosition)
    throw Error('Player snapshot is missing local phase or input history');
  if(LEVEL09_HAS_CAMERA_POLICY&&!cameraPolicyFields.every(k=>typeof state[k]==='boolean'))
    throw Error(`${LEVEL09_SOURCE_BUNDLE} snapshot requires boolean floor-query and camera latches`);
  for(const name of fields)if(Object.hasOwn(state,name))player[name]=structuredClone(state[name]);
  player.sampledFlags=new Set(snapshot.sampledFlags);player.externalFlags=new Set(snapshot.externalFlags);
  player.restorePhase(snapshot.phase);
}
