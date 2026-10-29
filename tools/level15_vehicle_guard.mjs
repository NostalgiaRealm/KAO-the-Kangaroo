/** Tool-only Level15 controls. No transport, engine mutation or simulation. */
import {ObservedSlideController} from './observed_slide_controller.mjs';
export const SKUTER_OWNER=574334;
const point=p=>p&&[p.x,p.y,p.z].every(Number.isFinite);
const position=o=>o.player.position;
export function validateLevel15VehicleObservation(o,{paused=false}={}) {
 if(o?.scene!=='level.15'||o.sampledScene!=='level.15'||(paused?o.mode!=='paused':o.mode!=='playing'))return 'wrong scene or mode';
 if(o.coordinateZ!==-1)return 'unexpected vehicle coordinate convention';
 if(!Number.isInteger(o.tick)||!point(o.player?.position)||![o.player.health,o.player.lives,o.player.yawUnits].every(Number.isFinite)||typeof o.player.grounded!=='boolean')return 'missing player observation';
 if(o.player.health<=0||o.player.deathTicks!==0||o.player.fallTicks!==0)return 'death or fall';
 if(!o.lifecycle||!Number.isInteger(o.lifecycle.lastLoadTick)||typeof o.lifecycle.suspended!=='boolean'||o.lifecycle.suspended||o.tick-o.lifecycle.lastLoadTick<=186)return 'entry/checkpoint suspension';
 if(!o.playerLeave||o.playerLeave.state!==0||o.playerLeave.transition!==null)return 'pending player departure';
 if(!Array.isArray(o.pending)||o.pending.length||!Array.isArray(o.unsupportedEvents)||o.unsupportedEvents.length)return 'pending or unsupported subsystem';
 const v=o.vehicle;
 if(!v||!Array.isArray(v.records)||v.records.length!==1||v.records[0].sourceOffset!==SKUTER_OWNER||v.records[0].id!=='skuter'||typeof v.records[0].attached!=='boolean'||typeof v.records[0].dead!=='boolean')return 'expected single authored SKUTER owner';
 if(![null,SKUTER_OWNER].includes(v.activeId)||v.playerVehicleId!==v.activeId)return 'unexpected or inconsistent vehicle attachment';
 if(v.activeId!==null&&(!v.records[0].attached||v.records[0].dead||!point(v.motion?.velocity)||![v.motion.yaw,v.motion.strafe,v.motion.bank].every(Number.isFinite)))return 'incomplete attached vehicle motion';
 if(v.activeId===null&&v.records[0].attached)return 'inconsistent inactive vehicle record';
 return null;
}
export function validateLevel15VehiclePlan(plan,initial) {
 const invalid=validateLevel15VehicleObservation(initial,{paused:true});if(invalid)throw Error(invalid);
 if(!['board','ride'].includes(plan.mode))throw Error('Explicit board or ride mode required');
 if(!Number.isInteger(plan.maxTicks)||plan.maxTicks<1||plan.maxTicks>250||!Number.isInteger(plan.maxWallMs)||plan.maxWallMs<1||plan.maxWallMs>10000)throw Error('Bounded1..250ticks and1..10000ms required');
 if(!Number.isFinite(plan.maxTravel)||plan.maxTravel<=0||plan.maxTravel>800)throw Error('Explicit maxTravel in(0,800] required');
 if(!Number.isFinite(plan.minimumY)||!Number.isFinite(plan.maximumY)||plan.minimumY>=plan.maximumY)throw Error('Explicit vertical corridor required');
 if(position(initial).y<plan.minimumY||position(initial).y>plan.maximumY)throw Error('Initial height outside planned corridor');
 if(plan.mode==='board'){
  if(initial.vehicle.activeId!==null||initial.vehicle.records[0].dead||initial.vehicle.lastDetach||!initial.player.grounded)throw Error('Boarding requires grounded fresh unattached SKUTER');
  if(!plan.corridor||!['min','max'].every(k=>Array.isArray(plan.corridor[k])&&plan.corridor[k].length===2&&plan.corridor[k].every(Number.isFinite))||plan.corridor.min.some((v,i)=>v>=plan.corridor.max[i]))throw Error('Boarding requires finite XZ corridor');
  if(position(initial).x<plan.corridor.min[0]||position(initial).x>plan.corridor.max[0]||position(initial).z<plan.corridor.min[1]||position(initial).z>plan.corridor.max[1])throw Error('Initial position outside boarding corridor');
  if(!['forward','forward-jump'].includes(plan.boardControls))throw Error('Explicit reviewed boarding controls required');
 }else{
  if(initial.vehicle.activeId!==SKUTER_OWNER)throw Error('Ride requires observed SKUTER attachment');
  if(!['brake','coast','accelerate'].includes(plan.speed))throw Error('Explicit ride speed choice required');
  if(!Array.isArray(plan.path)||plan.path.length<2||plan.path.length>16||plan.path.some(p=>!Array.isArray(p)||p.length!==2||!p.every(Number.isFinite)))throw Error('Ride needs2..16finite XZ waypoints');
  const length=plan.path.slice(1).reduce((n,p,i)=>n+Math.hypot(p[0]-plan.path[i][0],p[1]-plan.path[i][1]),0);
  if(length<=0||length>600||Math.hypot(plan.path[0][0]-position(initial).x,plan.path[0][1]-position(initial).z)>20)throw Error('Ride path must start within20units and span at most600units');
  if(!Number.isFinite(plan.maxCrossTrack)||plan.maxCrossTrack<=0||plan.maxCrossTrack>128||!Number.isFinite(plan.lookahead)||plan.lookahead<=0||plan.lookahead>200)throw Error('Explicit short ride corridor/lookahead required');
 }
}
export function createLevel15VehicleController(plan,initial) {
 validateLevel15VehiclePlan(plan,initial);
 const route=plan.mode==='ride'?new ObservedSlideController(plan.path,{lookahead:plan.lookahead,maxCrossTrack:plan.maxCrossTrack,maxSampleGap:32,finishRadius:8}):null;
 let previous=initial,travel=0;
 const initialDetach=JSON.stringify(initial.vehicle.lastDetach);
 return {update(o){
  const stop=(reason,success=false)=>({done:true,success,reason,keys:[],travel});
  const invalid=validateLevel15VehicleObservation(o);if(invalid)return stop(invalid);
  if(o.tick<previous.tick||o.tick-previous.tick>32)return stop('clock rewind or observation gap');
  const p=position(o);travel+=Math.hypot(p.x-position(previous).x,p.y-position(previous).y,p.z-position(previous).z);previous=o;
  if(o.player.health!==initial.player.health||o.player.lives!==initial.player.lives)return stop('health or life changed');
  if(o.lifecycle.lastLoadTick!==initial.lifecycle.lastLoadTick)return stop('lifecycle checkpoint changed');
  if(JSON.stringify(o.vehicle.lastDetach)!==initialDetach||o.vehicle.records[0].dead)return stop('vehicle detached or destroyed');
  if(p.y<plan.minimumY||p.y>plan.maximumY||travel>plan.maxTravel)return stop('left bounded movement corridor');
  if(plan.mode==='board'){
   const b=plan.corridor;if(p.x<b.min[0]||p.x>b.max[0]||p.z<b.min[1]||p.z>b.max[1])return stop('outside boarding corridor');
   if(o.vehicle.activeId===SKUTER_OWNER)return stop('expected SKUTER attached',true);
  }else if(o.vehicle.activeId!==SKUTER_OWNER)return stop('expected attachment lost');
  if(o.tick-initial.tick>=plan.maxTicks)return stop('bounded tick limit reached');
  if(plan.mode==='board')return {done:false,success:false,keys:plan.boardControls==='forward-jump'?['ArrowUp','Space']:['ArrowUp'],travel};
  // Derive the initial heading from actual native velocity; subsequent
  // heading comes from observed displacement in the shared pure path policy.
  const velocity=o.vehicle.motion.velocity,heading=Math.hypot(velocity.x,velocity.z)>1e-8?(Math.round(Math.atan2(-velocity.x,-velocity.z)*32768/Math.PI)&65535):o.vehicle.motion.yaw;
  const d=route.update({...p,tick:o.tick,yawUnits:heading,slidingMode:2,fallTicks:o.player.fallTicks});
  if(d.done)return stop(d.reason,d.reason==='path endpoint reached');
  const keys=d.keys.filter(k=>k!=='ArrowUp'&&k!=='ArrowDown');
  if(plan.speed==='brake')keys.push('ArrowDown');else if(plan.speed==='accelerate')keys.push('ArrowUp');
  return {...d,keys,success:false,travel,vehicleOwner:SKUTER_OWNER,motionHeading:heading};
 }};
}

/** Serializable detached observer. Snapshot/capture methods are read-only;
 * no collision query, restore, update or attachment method is called. */
export function captureLevel15VehicleHandles({full=false}={}) {
 const p=this.id===__kao.scene?this.events?.player:null,v=this.vehicles;
 if(this.id!=='level.15'||!p||!v)throw Error('Stale Level15 vehicle scene handle');
 const keys=['position','yawUnits','health','lives','coins','gloves','checkpoints','grounded','groundObject','groundNormalY','floorHeight','surfaceFlags','surfaceMaterial','floorQueryFound','airFrames','verticalVelocity','descending','deathTicks','fallTicks','animation','sourceAnimation','sourceFrame','targetFrame','blendFrames','blendProgress','cachedControls','inputState','attackAvailability','pitchUnits','rollUnits'];
 const snapshot=v.snapshot();
 return {format:'kao-level15-vehicle-observation-v1',scene:__kao.scene,sampledScene:this.id,mode:__kao.mode,tick:__kao.tick,coordinateZ:v.coordinateZ,
  player:Object.fromEntries(keys.map(key=>[key,structuredClone(p[key])])),playerPhase:p.capturePhase(),sampledFlags:[...p.sampledFlags],
  vehicle:{...snapshot,playerVehicleId:p.vehicle?.sourceOffset??null,records:snapshot.records.map(r=>{const a=v.records.find(a=>a.sourceOffset===r.sourceOffset);return {...r,id:a.id,name:a.name};})},
  lifecycle:structuredClone(__kao.lifecycle),pending:structuredClone(__kao.pendingSystems),unsupportedEvents:structuredClone(__kao.unsupportedEvents),playerLeave:structuredClone(__kao.playerLeave),
  ...(full?{events:this.events.capture(),camera:this.followCamera.snapshot(),enemies:this.enemies.snapshot(),characterParticles:this.characterParticles.capture(),vehicleEffects:this.vehicleEffectEmitters.capture(),sliding:this.playerSliding.snapshot(),water:this.playerWaterEffects?.capture(),playerEffects:this.playerEffectEmitters?.capture(),sea:structuredClone(this.sea),props:structuredClone(this.props)}:{}),
  campaignCompletionVerified:false,replaySupported:false};
}
