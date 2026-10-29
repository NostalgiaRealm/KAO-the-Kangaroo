/**45d6f0 input admission and45f4b0 ground-event latches. These are native
 * transient globals, not checkpoint fields. See native-player-jump-input.md. */
const f=Math.fround;
const keys=['stationaryCount','stationaryCooldown','stationaryReady','walkableGrace','stationaryJump','previousGrounded','jumpPrevious','jumpStart','airFrames','groundFrames','groundLow','groundHigh','noGround','gravityTicks','forcedGround'];
export function createPlayerInputState(){return Object.fromEntries(keys.map(key=>[key,0]));}
export function resetPlayerInputState(state){
 //460600 deliberately retains the two accumulated contact counters.
 for(const key of keys)if(key!=='airFrames'&&key!=='groundFrames')state[key]=0;
 state.forcedGround=1;
}
export function playerStationary(previous,current){
 const x=f(previous.x-current.x),y=f(previous.y-current.y),z=f(previous.z-current.z);
 return f(Math.sqrt(f(f(f(x*x)+f(y*y))+f(z*z))))<1;
}
/**Floor query has already selected its height, before the body solver. This
 * function records events without performing collision or changing velocity. */
export function advancePlayerFloorInput(state,{height,velocity=0,descending=true,noGravity=false,floorHeight=0,contactHeight=height,contactFloorHeight=floorHeight,grounded=false,config={}}){
 height=f(height);velocity=f(velocity);
 if(noGravity){state.gravityTicks=0;return{grounded,positionY:height};}
 const floor=Number.isFinite(floorHeight)?f(floorHeight):-65536;
 let delta=0;
 if(descending){state.gravityTicks++;delta=config.GravityLinear?-f(config.GravityDelta??.2):velocity;}
 else state.gravityTicks=0;
 grounded=f(contactHeight)<=f((Number.isFinite(contactFloorHeight)?f(contactFloorHeight):-65536)+10);
 let positionY;
 if(height<=f(floor+1)){positionY=floor;state.groundLow=1;}
 else{
  positionY=f(height+delta);
  if(positionY>floor){if(f(positionY-floor)>f(config.GravityNOGNDMinH??10))state.noGround=1;}
  else{
   positionY=floor;state.jumpPrevious=0;state.jumpStart=0;
   if(state.gravityTicks>(config.GravityTimeGNDLO??1)*4){
    if(state.gravityTicks>=(config.GravityTimeGNDHI??5)*4)state.groundHigh=1;else state.groundLow=1;
   }
   state.gravityTicks=0;
  }
  if(state.forcedGround){state.groundHigh=1;state.groundLow=1;}
 }
 return{grounded,positionY};
}
/**The previous effective key survives timeout. A new airborne press requires
 * the walkable-floor grace or the source stationary escape admission. */
export function samplePlayerInputState(state,{held=false,grounded=false,normalY=1,surfaceFlags=0,stationary=false,tick=0,config={}}={}){
 normalY=f(normalY);
 if(!stationary){state.stationaryCount=0;if(state.stationaryCooldown>0){state.stationaryCooldown--;if(!state.stationaryCooldown)state.stationaryReady=0;}}
 else if(++state.stationaryCount>10){state.stationaryReady=1;state.stationaryCooldown=10;}
 if(grounded)state.jumpPrevious=0;
 //The comparison loads the double literal004c77b0 without a float store:
 //a stored normal0.8f is slightly greater than the threshold.
 const walkable=normalY>.8||!!(surfaceFlags&0x8000);
 if(grounded&&walkable)state.walkableGrace=1;
 if((!grounded||state.previousGrounded)&&state.airFrames>=8){
  state.walkableGrace=0;state.stationaryJump=state.stationaryReady?1:0;
 }else{
  if(grounded&&!state.previousGrounded)state.walkableGrace=walkable?1:0;
  if(state.walkableGrace){state.stationaryReady=0;state.stationaryCooldown=0;state.stationaryCount=0;}
  state.stationaryJump=(state.airFrames>=8||normalY<=.8)&&state.stationaryReady?1:0;
 }
 let jump=!!held;
 if(jump&&!state.jumpPrevious&&!state.walkableGrace&&!state.stationaryJump)jump=false;
 const previousEffective=jump?1:0;
 if(!jump)state.jumpStart=0;
 if((state.jumpStart|0)>=0&&state.jumpPrevious!==previousEffective)state.jumpStart=jump?tick>>>0:0;
 else if(jump&&((state.jumpStart+(config.JmpTimeOut??40)*4)>>>0)<=(tick>>>0)){state.jumpStart=0xffffffff;jump=false;}
 state.jumpPrevious=previousEffective;state.previousGrounded=grounded?1:0;
 if(grounded){state.airFrames=0;state.groundFrames++;}else{state.airFrames++;state.groundFrames=0;}
 const flags=new Set();
 if(jump)flags.add('JUMP');
 if(state.groundLow)flags.add('GNDLO');if(state.groundHigh)flags.add('GNDHI');
 if(state.groundLow||state.groundHigh)flags.add('GNDXX');if(state.noGround)flags.add('NOGND');
 if(grounded||state.airFrames<=9||normalY>.8)flags.add('ONGND');
 state.groundLow=state.groundHigh=state.noGround=0;
 return flags;
}
