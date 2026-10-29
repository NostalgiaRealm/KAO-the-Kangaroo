/** Experimental source-component wiring for detached planning.
 * Selected only with the explicit KAO_EXPERIMENTAL_PUSH=1 option.
 * Audio is deliberately absent. NativePlayerActionAudio still supplies the
 * production probe-once gate; no physical/logical sound continuity is claimed. */
import {NativePlayerActionAudio} from '../src/game/player-action-audio.js';
import {NativePlayerContacts} from '../src/game/player-contacts.js';
export function attachCampaignPushMechanics(scene,player,{hurt}={}){
 if(!scene.pushables||!scene.objectStates)throw Error('Restored push world required');
 const actionAudio=new NativePlayerActionAudio(player);
 const contacts=new NativePlayerContacts(player,{objects:scene.objectStates,pushables:scene.pushables,
  activate:(id,options)=>scene.objectStates.activate(id,options),hurt});
 return {contacts,actionAudio};
}
/** An owner can legitimately have been activated after the preceding player
 * update; retain that state so production beforeMove releases it next tick. */
export function validateCampaignPushOwner(scene,player){
 const active=scene.pushables.active;if(!active)return;
 const owner=scene.objectStates.get(active.id),record=scene.pushables.records.get(active.id);
 if(!owner||owner.kind!=='pushable'||!record||record.part.sourceOffset!==active.id)throw Error('Active push owner is not the restored authored pushable');
 if(!Number.isInteger(owner.runtimeFlags)||typeof owner.zoneHidden!=='boolean')throw Error('Active push owner flags are incomplete');
 if(typeof player.pushStarted!=='boolean'||typeof player.pushBlocked!=='boolean')throw Error('Active push player latches are incomplete');
 if(!Array.isArray(active.direction)||active.direction[1]!==0||Math.abs(active.direction[0])+Math.abs(active.direction[2])!==1||!active.direction.every(v=>v===0||v===1||v===-1))throw Error('Unsupported push direction');
}
