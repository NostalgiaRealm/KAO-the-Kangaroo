/** 00465740 writes5669f0/5661a4/5661b4 once at the local quarter tail.
 * The next movement consumes those values even if attachment/profile changes
 * in between. This helper covers the port's filtered digital input path. */
import {delayedForwardDisplacement} from './player-direction-delay.js';
const f=Math.fround;
export function nativePlayerControlCache(flags,{forwardSpeed,backwardSpeed,strafeSpeed,turnSpeed,objectTurn=0,objectStrafeTurn=0,delayed=false,directionDelay}={}){
 let turn=flags.has('TRNL')?Math.trunc(-turnSpeed):0;
 if(flags.has('TRNR'))turn=Math.trunc(f(turn+turnSpeed));
 if(flags.has('TRNL'))turn-=objectTurn;if(flags.has('TRNR'))turn+=objectTurn;
 if(flags.has('STRL'))turn-=objectStrafeTurn;if(flags.has('STRR'))turn+=objectStrafeTurn;
 let forward=delayed?delayedForwardDisplacement(directionDelay,forwardSpeed,backwardSpeed):(flags.has('FORW')?forwardSpeed:0);
 if(!delayed&&flags.has('BACK'))forward=f(forward-backwardSpeed);
 let strafe=flags.has('STRR')?strafeSpeed:0;if(flags.has('STRL'))strafe=f(strafe-strafeSpeed);
 if(turnSpeed<0)turn=flags.has('FORW')?-turn:0;
 return {turn,forward,strafe};
}
