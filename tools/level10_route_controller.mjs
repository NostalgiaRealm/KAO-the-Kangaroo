/** External ordinary-key policy. Never edits simulation, vehicle or save state. */
export function createLevel10RouteController(config,before){
 let index=0,lastTick=before.tick,nearest=Infinity,nearestTick=before.tick,terminal=null;
 const initialHealth=before.state.health,startTick=before.tick;
 const finish=(reason,success=false)=>terminal={keys:[],done:true,success,reason,index};
 if(!Array.isArray(config.points)||!config.points.length||config.points.some(p=>!Array.isArray(p.target)||p.target.length!==2||!p.target.every(Number.isFinite)||!Number.isFinite(p.radius)||p.radius<=0))throw Error('Invalid bounded Level10 route');
 if(config.points.some(p=>p.arrivalOnInventory&&!Number.isInteger(p.requiredCoins)))throw Error('Inventory arrival requires an explicit earned coin total');
 return{update(o){
  const milestones=[];if(terminal)return{...terminal,milestones};
  const s=o.state,v=o.vehicle,tick=o.tick;
  if(o.mode!=='playing'||o.scene!=='level.10')return{...finish('scene or mode changed'),milestones};
  if(!s||!Number.isInteger(tick)||![s.x,s.y,s.z,s.health].every(Number.isFinite))return{...finish('invalid state'),milestones};
  const gap=tick-lastTick;lastTick=tick;
  if(gap<0||gap>config.maxObservationGapTicks)return{...finish('observation cadence or clock mismatch'),milestones};
  if(s.health<initialHealth||s.health<=0||s.fallTicks)return{...finish('damage or fall'),milestones};
  if(!v||v.activeId===null||v.lastDetach||!v.motion)return{...finish('vehicle detached or unavailable'),milestones};
  if(tick-startTick>config.maxTicks)return{...finish('bounded route duration exceeded'),milestones};
  let p=config.points[index],arrival=p.arrival??p.target;
  if((p.arrivalOnInventory||Math.hypot(arrival[0]-s.x,arrival[1]-s.z)<p.radius)&&(p.requiredCoins==null||s.coins===p.requiredCoins)){
   milestones.push({index,tick,state:{...s},target:p.target,arrival,radius:p.radius});index++;nearest=Infinity;nearestTick=tick;
   if(index===config.points.length)return{...finish('all required route points reached',true),milestones};p=config.points[index];
  }
  const distance=Math.hypot(p.target[0]-s.x,p.target[1]-s.z);
  if(distance<nearest){nearest=distance;nearestTick=tick;}
  if(config.recedingGuard&&nearest<config.recedingGuard.nearestBelow&&distance>nearest+config.recedingGuard.distanceIncrease&&tick-nearestTick>config.recedingGuard.ticksSinceNearestAbove)return{...finish('route waypoint receding'),milestones};
  const velocity=v.motion.velocity;
  if(!velocity||![velocity.x,velocity.z,v.motion.strafe].every(Number.isFinite))return{...finish('invalid vehicle motion'),milestones};
  const desired=Math.round(Math.atan2(-(p.target[0]-s.x),p.target[1]-s.z)*32768/Math.PI)&65535;
  const heading=Math.round(Math.atan2(-velocity.x,-velocity.z)*32768/Math.PI)&65535;
  const neutralTurnLead=p.neutralTurnLead?Math.round((4/(1-.9))*.02*v.motion.strafe/Math.max(.1,Math.hypot(velocity.x,velocity.z))*32768/Math.PI):0;
  const predictedHeading=(heading+neutralTurnLead)&65535,delta=((desired-predictedHeading)<<16)>>16,keys=['ArrowDown'];
  if(p.jump)keys.push('Space');
  if(delta< -config.turnDeadband)keys.push('ArrowLeft');if(delta>config.turnDeadband)keys.push('ArrowRight');
  return{keys,done:false,index,milestones,target:p.target,distance,velocityHeading:heading,neutralTurnLead,predictedHeading,desired,delta,sampleGap:gap};
 }};
}
