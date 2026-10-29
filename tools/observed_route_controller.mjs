/** Pure route parsing/steering for detached observations. No engine imports,
 * browser access, storage access or mutation of the supplied observations. */
export function parseContinuousRoute(route, section) {
  const input=route?.sections?.[section];
  if(!Array.isArray(input)||!input.length)throw Error('Route section is empty or missing');
  const integer=(value,name,min=0)=>{
    if(!Number.isInteger(value)||value<min)throw Error(`Invalid ${name}`);
    return value;
  };
  const steps=input.map((source,index)=>{
    if(source.kind==='keys'){
      const allowed=['ArrowLeft','ArrowRight','ArrowUp','ArrowDown','Space','ControlLeft','ShiftRight'];
      if(!Array.isArray(source.keys)||!source.keys.length||source.keys.some(key=>!allowed.includes(key))||new Set(source.keys).size!==source.keys.length)throw Error(`Invalid ordinary keys at${index}`);
      return {kind:'keys',keys:[...source.keys],ticks:integer(source.ticks,`key ticks at${index}`,1)};
    }
    if(source.kind==='wait'){
      if(source.pauseAfter&&index!==input.length-1)throw Error('pauseAfter must be the final route command');
      const ticks=integer(source.ticks,`wait ticks at${index}`);
      const supportOwner=source.supportOwner===undefined?null:integer(source.supportOwner,`wait support owner at${index}`,1);
      if(supportOwner!==null&&(ticks<1||ticks>800))throw Error('Supported wait must be bounded to1..800 ticks');
      return {kind:'wait',ticks,pauseAfter:!!source.pauseAfter,...(supportOwner===null?{}:{supportOwner})};
    }
    if(source.kind!=='walk'&&source.kind!=='face')throw Error(`Unsupported continuous route command ${source.kind} at${index}`);
    if(!Array.isArray(source.target)||source.target.length!==2||!source.target.every(Number.isFinite))throw Error(`Invalid target at${index}`);
    if(source.kind==='face'){
      const tolerance=source.tolerance??650;
      if(!Number.isFinite(tolerance)||tolerance<0||tolerance>=32768)throw Error(`Invalid heading tolerance at${index}`);
      if(source.jump||source.attack)throw Error(`Grounded face cannot jump or attack at${index}`);
      return {kind:'face',target:[...source.target],tolerance,maxTicks:integer(source.maxTicks??240,`maxTicks at${index}`,1)};
    }
    const radius=source.radius??18;
    if(!Number.isFinite(radius)||radius<=0)throw Error(`Invalid arrival radius at${index}`);
    if(source.jumpTicks!==undefined&&!source.jump)throw Error(`jumpTicks requires jump at${index}`);
    if((source.settleOnLanding||source.landingOwner!==undefined)&&(!source.jump||!source.land))throw Error(`Landing settlement requires jump and land at${index}`);
    return {kind:'walk',target:[...source.target],radius,maxTicks:integer(source.maxTicks??1000,`maxTicks at${index}`,1),
      jump:!!source.jump,...(source.jumpTicks===undefined?{}:{jumpTicks:integer(source.jumpTicks,`jumpTicks at${index}`)}),
      settleOnLanding:!!source.settleOnLanding,...(source.landingOwner===undefined?{}:{landingOwner:integer(source.landingOwner,`landing owner at${index}`,1)}),
      land:!!source.land,attack:!!source.attack,milestone:source.milestone??null};
  });
  const contract=route.driverContract??{},scene=route.scene??'level.06';
  if(typeof scene!=='string'||!scene)throw Error('Invalid route scene');
  const turnDeadband=contract.turnDeadband??650,forwardCone=contract.forwardCone??4096;
  if(!Number.isFinite(turnDeadband)||turnDeadband<0||!Number.isFinite(forwardCone)||forwardCone<=0)throw Error('Invalid steering thresholds');
  if(contract.minimumHealth!==undefined&&(!Number.isInteger(contract.minimumHealth)||contract.minimumHealth<1||contract.minimumHealth>100))throw Error('Invalid minimumHealth');
  if(contract.minimumY!==undefined&&!Number.isFinite(contract.minimumY))throw Error('Invalid minimumY');
  const lastMovement=steps.findLast(step=>step.kind!=='wait'||step.supportOwner!==undefined);
  const completionOwner=lastMovement?.kind==='wait'?lastMovement.supportOwner:
    lastMovement?.kind==='walk'&&lastMovement.jump&&lastMovement.landingOwner!==undefined?lastMovement.landingOwner:null;
  return {scene,steps,turnDeadband,forwardCone,maxObservationGapTicks:integer(contract.maxObservationGapTicks??32,'observation gap',1),
    stopOnDamage:!!contract.stopOnDamage,minimumHealth:contract.minimumHealth??null,minimumY:contract.minimumY??null,requiresGrounded:steps.some(s=>s.land||s.kind==='face'||s.supportOwner!==undefined),completionOwner};
}

/** Same read-only closure handle format used by the bounded Boss1 drivers. */
export function readOnlySceneHandle(saved) {
  const name=/return\s+([A-Za-z_$][\w$]*)\s*\?\.\s*id/.exec(saved?.getter??'')?.[1];
  const handle=saved?.scopes?.flatMap(s=>s.vars??[]).find(v=>v.name===name);
  if(!name||!handle?.objectId)throw Error('Fresh read-only scene handle missing');
  return handle.objectId;
}

/** Final observation admission, including the interval between releasing keys
 * and ordinary Pause. Airborne intermediate observations remain legitimate. */
export function routeCompletionFailure(config, observation, {previousHealth}={}) {
  const s=observation?.state;
  if(!observation||!['playing','paused'].includes(observation.mode)||observation.scene!==config.scene)return 'scene or mode transition before route completion';
  if(!s||![s.x,s.y,s.z,s.yawUnits,s.health].every(Number.isFinite))return 'invalid detached observation before route completion';
  if(s.health<=0||s.fallTicks>0)return 'death or fall before route completion';
  if(config.minimumY!=null&&s.y<config.minimumY)return 'below route minimumY before route completion';
  if(config.minimumHealth!=null&&s.health<config.minimumHealth)return 'below route minimumHealth before route completion';
  if(config.stopOnDamage&&Number.isFinite(previousHealth)&&s.health<previousHealth)return 'health decreased before route completion';
  if(config.requiresGrounded&&(observation.grounded??s.grounded)!==true)return 'ground support lost before route completion';
  if(config.completionOwner!=null&&observation.groundObject!==config.completionOwner)return 'ground support owner changed before route completion';
  return null;
}

/** Self-contained so the trusted-page runner can serialize this factory.
 * Tick deadlines are observed: a key is released on the first observation at
 * or after its deadline. No hidden timer, state write or simulation step. */
export function createObservedRouteController(config, before) {
  let index=0,startTick=before.tick,lastTick=before.tick,terminal=null,arrivalIndex=-1;
  let lastHealth=before.state.health;
  const finish=(reason,success=false)=>terminal={keys:[],done:true,success,reason,index};
  return {
    update(observation) {
      if(terminal)return {...terminal,milestones:[]};
      const milestones=[],s=observation.state,tick=observation.tick;
      if(observation.mode!=='playing'||observation.scene!==config.scene)return {...finish('scene or mode transition'),milestones};
      if(!Number.isInteger(tick)||!s||![s.x,s.y,s.z,s.yawUnits,s.health].every(Number.isFinite))return {...finish('invalid detached observation'),milestones};
      const gap=tick-lastTick;lastTick=tick;
      if(gap<0)return {...finish('simulation clock rewind'),milestones};
      if(gap>config.maxObservationGapTicks)return {...finish(`observation gap exceeded${config.maxObservationGapTicks} ticks`),milestones};
      if(s.health<=0||s.fallTicks>0)return {...finish('death or fall'),milestones};
      if(config.stopOnDamage&&s.health<lastHealth)return {...finish('health decreased'),milestones};
      lastHealth=s.health;
      if(config.minimumHealth!=null&&s.health<config.minimumHealth)return {...finish('below route minimumHealth'),milestones};
      if(config.minimumY!==null&&s.y<config.minimumY)return {...finish('below route minimumY'),milestones};
      const grounded=observation.grounded??s.grounded;
      if(config.requiresGrounded&&typeof grounded!=='boolean')return {...finish('grounded observation missing'),milestones};
      const reached=()=>config.requiresGrounded&&!grounded?finish('ground support lost before route completion'):
        config.completionOwner!=null&&observation.groundObject!==config.completionOwner?finish('ground support owner changed before route completion'):finish('all observed targets reached',true);
      while(index<config.steps.length){
        const step=config.steps[index],elapsed=tick-startTick;
        if(step.kind==='keys'){
          if(elapsed<step.ticks)return {keys:[...step.keys],done:false,index,kind:'keys',elapsed,deadline:startTick+step.ticks,milestones};
          milestones.push({waypoint:index,kind:'keys',tick,state:{...s},elapsed,ticks:step.ticks});
          index++;startTick=tick;continue;
        }
        if(step.kind==='wait'){
          if(step.supportOwner!==undefined){
            if(grounded!==true)return {...finish('ground support lost during supported wait'),milestones};
            if(observation.groundObject!==step.supportOwner)return {...finish('ground support owner changed during supported wait'),milestones};
          }
          if(elapsed<step.ticks)return {keys:[],done:false,index,kind:'wait',elapsed,deadline:startTick+step.ticks,
            ...(step.supportOwner===undefined?{}:{requiredSupportOwner:step.supportOwner}),milestones};
          milestones.push({waypoint:index,kind:'wait',tick,state:{...s},elapsed,ticks:step.ticks,
            ...(step.supportOwner===undefined?{}:{supportOwner:step.supportOwner})});
          index++;startTick=tick;
          if(step.pauseAfter)return {...reached(),milestones};
          continue;
        }
        const dx=step.target[0]-s.x,dz=step.target[1]-s.z,distance=Math.hypot(dx,dz),inside=distance<step.radius;
        if(step.kind==='face'){
          // This is a bounded sequence of ordinary turn keys on support,
          // not an automatic airborne steering/jump assist in the game.
          if(!grounded)return {...finish('ground support lost during alignment'),milestones};
          if(distance<.001)return {...finish('alignment target coincides with player'),milestones};
          const desired=Math.round(Math.atan2(-dx,dz)*32768/Math.PI)&65535,delta=((desired-s.yawUnits)<<16)>>16;
          if(Math.abs(delta)<=step.tolerance){
            milestones.push({waypoint:index,kind:'face',target:[...step.target],tick,state:{...s},grounded,elapsed,headingError:delta});
            index++;startTick=tick;continue;
          }
          if(elapsed>step.maxTicks)return {...finish('alignment duration exceeded'),milestones};
          return {keys:[delta<0?'ArrowLeft':'ArrowRight'],done:false,index,kind:'face',target:[...step.target],distance,elapsed,grounded,headingError:delta,milestones};
        }
        if(step.settleOnLanding&&inside&&!grounded)arrivalIndex=index;
        const settling=arrivalIndex===index;
        if((inside||settling)&&(!step.land||grounded)){
          if(step.landingOwner!==undefined&&observation.groundObject!==step.landingOwner)return {...finish('landing support differs from route owner'),milestones};
          milestones.push({waypoint:index,kind:'walk',target:[...step.target],tick,state:{...s},grounded,elapsed});
          index++;startTick=tick;continue;
        }
        if(elapsed>step.maxTicks)return {...finish('waypoint duration exceeded'),milestones};
        const desired=Math.round(Math.atan2(-dx,dz)*32768/Math.PI)&65535,delta=((desired-s.yawUnits)<<16)>>16,keys=[];
        // Opted-in jump routes retain neutral input after crossing the XZ
        // target. Jump root motion may coast beyond its radius before landing;
        // steering back then can walk off an otherwise successful platform.
        if(!inside&&!settling){
          if(delta< -config.turnDeadband)keys.push('ArrowLeft');
          if(delta>config.turnDeadband)keys.push('ArrowRight');
          if(Math.abs(delta)<config.forwardCone)keys.push('ArrowUp');
        }
        if(step.jump&&(step.jumpTicks===undefined||elapsed<step.jumpTicks))keys.push('Space');
        if(step.attack)keys.push('ControlLeft');
        return {keys,done:false,index,kind:'walk',target:[...step.target],distance,elapsed,grounded,
          jumpDeadline:step.jumpTicks===undefined?null:startTick+step.jumpTicks,milestones};
      }
      return {...reached(),milestones};
    },
  };
}
