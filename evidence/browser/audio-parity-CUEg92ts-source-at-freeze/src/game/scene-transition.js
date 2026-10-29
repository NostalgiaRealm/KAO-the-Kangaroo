/**44cf00 rejects vBonus while any request or parent archive exists.
 *44cd20 vNext rejects only pending next/outro/return (14/16/13), and can
 *replace a checkpoint(4) or bonus entry(12). Legacy misc flags are unused. */
export function queueNativeSceneTransition(request, tick, {pending = null, bonusArchive = null} = {}) {
  if(request.kind==='bonus'?(pending||bonusArchive):pending&&['next','return'].includes(pending.kind))return null;
  return {...request, start: tick, due: tick + 125};
}
