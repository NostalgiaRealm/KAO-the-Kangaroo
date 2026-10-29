/** Pure detached observation for the existing owned scene handle.
 * No browser connection, input, runtime assignment, restore or storage write.
 * The caller serializes this function and passes bundle + field names as
 * Runtime.callFunctionOn arguments; its `this` is the observed OriginalScene.
 */
import {LEVEL09_PLAYER_FIELDS} from './plan_level09_state.mjs';
export const LEVEL10_PLAYER_FIELDS=Object.freeze([...LEVEL09_PLAYER_FIELDS,'pitchUnits','rollUnits','vehicleDeath']);

export function observeLevel10PlannerContext(bundle, fieldNames) {
  if (this.id !== 'level.10') throw Error('Expected the actual Level10 scene');
  const player = this.events?.player;
  if (!player || !Array.isArray(fieldNames) || typeof bundle !== 'string')
    throw Error('Missing detached player observation arguments');
  const fields = Object.fromEntries(fieldNames.filter(key => Object.hasOwn(player, key))
    .map(key => [key, structuredClone(player[key])]));
  if (!['turn', 'forward', 'strafe'].every(key => Number.isFinite(fields.cachedControls?.[key])))
    throw Error('Persistent control cache is absent');
  return {
    scope: 'Read-only detached Level10 player and SceneEvents component replay context. No state restoration or save/input change. Physical audio and other external/process context are not captured here.',
    scene: this.id,
    tick: player.tick,
    player: {bundle, fields, phase: player.capturePhase(),
      sampledFlags: [...player.sampledFlags], externalFlags: [...player.externalFlags]},
    runtimePickups: {freezeTicks:this.pickups.freezeTicks,pendingCheckpoint:!!this.pickups.pendingCheckpoint},
    runtimeCombat: {gloveInFlight:!!player.gloveInFlight},
    events: this.events.capture(),
    vehicles:this.vehicles.snapshot(),sliding:player.sliding.snapshot(),camera:this.followCamera.snapshot(),
    pickups:this.pickups.items.map(item=>structuredClone(item)),
  };
}
