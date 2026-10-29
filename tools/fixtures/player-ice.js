/** Spawn-only Level11 integration fixture. No authored geometry/programs change. */
export const PLAYER_ICE_FIXTURE={scene:'level.11',levelIndex:10,position:[4940,-357.75628662109375,-2400],yaw:49152,iceOwner:3988};
export function playerIceFixtureScene(source){
 const result=structuredClone(source);result.spawn.position=[...PLAYER_ICE_FIXTURE.position];result.spawn.rotationRaw[1]=PLAYER_ICE_FIXTURE.yaw;return result;
}
/** Counterfactual original root integral with the missing inertia contribution.
 * Requires a fully settled ICE animation, fixed east heading, empty input and
 * the existing detached frame/local-phase snapshot after a completed tick.
 * This intentionally does not call the new inertia helper. PC24 sample/store
 * order comes from414910/4644c0; phase wraps after the current tick's root. */
export function iceRootOnlyEndpoint(start,endTick,motion){
 const f=Math.fround,count=motion.frameCount;let frame=Math.floor(start.state.frame),phase=start.phase.phase,x=start.state.x;
 for(let tick=start.tick;tick<endTick;tick++){
  const wrap=phase>=4;if(wrap)phase=0;
  const a=motion.rootMotion[frame][1],b=motion.rootMotion[(frame+1)%count][1],raw=f(a+f(f(b-a)*f(phase*.25)));
  x=f(x-f(raw*.25));if(wrap)frame=(frame+1)%count;phase++;
 }
 return {x,frame,phase};
}
