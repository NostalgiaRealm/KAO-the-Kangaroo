/** Test response only. All original Level1 geometry, spawn and running rules
 * remain intact; one original queued script command causes a bounded death. */
export const CHECKPOINT_RETRY_COMMAND='\nc_Denis.vHurt(200):80\n';
export const CHECKPOINT_RETRY_DAMAGE_TICK=320;
export const CHECKPOINT_RETRY_SCOPE='Fresh isolated Normal game reached through trusted startup/New Game UI. Only the Level1 response appends original c_Denis.vHurt(200):80 to initialization, causing lethal damage at tick320 after release-mode protection. Geometry, spawn, running scripts, health/death/animation/clock controllers and archive code are unchanged. The checkpoint variant uses trusted Enter. Read-only RAF diagnostics observe production retry rendering and subsequent simulation. This is a test-triggered death, not an earned hazard route, a matched native pixel trace, or full campaign validation.';

export function checkpointRetryFixture(source){
  if(source.id!=='level.01'||typeof source.scripts?.prog_ini!=='string')throw new Error('Retry fixture requires the original Level1 response');
  const data=structuredClone(source);data.scripts.prog_ini+=CHECKPOINT_RETRY_COMMAND;return data;
}
