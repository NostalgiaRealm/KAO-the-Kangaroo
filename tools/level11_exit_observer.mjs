/** Pure bounded-observation classification, not completion/save validation. */
export function validateLevel11ExitRoute(route, section) {
  const expected={scene:'level.11',zone:'zone_finish',kind:'next',target:'statek.24'};
  if(route.scene!=='level.11'||JSON.stringify(route.expectedOriginalExit)!==JSON.stringify(expected))throw Error('Exact explicit Level11 exit contract required');
  const steps=route.sections?.[section];
  if(steps?.length!==2||steps[0].kind!=='walk'||JSON.stringify(steps[0].target)!=='[17168,-3536]'||!steps[0].land||steps[0].jump||steps[0].attack||steps[1].kind!=='wait'||steps[1].ticks<20||steps[1].ticks>64||!steps[1].pauseAfter)throw Error('Dedicated ordinary Level11 exit approach required');
  return expected;
}

/** Self-contained for serialization into the owned harness. No input or writes. */
export function createLevel11ExitObserver() {
  let request=null;
  return {
    update(observation) {
      const transition=observation?.playerLeave?.transition;
      if(request&&(observation?.state?.health<=0||observation?.state?.fallTicks>0))return {kind:'error',reason:'Death or fall during exit observation'};
      if(request&&observation?.mode==='paused')return {kind:'error',reason:'Exit observation unexpectedly paused'};
      if(transition){
        if(observation.scene!=='level.11'||transition.kind!=='next'||transition.target!=='statek.24'||!Number.isInteger(transition.start)||transition.due!==transition.start+125)
          return {kind:'error',reason:'Unexpected scene request during Level11 exit observation'};
        if(!request){
          const s=observation.state;
          if(observation.mode!=='playing'||!s||s.health<=0||s.fallTicks!==0||![s.x,s.y,s.z,s.health].every(Number.isFinite)||s.x<17104||s.x>17232||s.y+64< -82.0114974975586||s.y+64>607.988525390625||s.z< -3600||s.z> -3472)
            return {kind:'error',reason:'Actual exit request lacks healthy finish-volume observation'};
          request=structuredClone(observation);
        }
        if(transition.start!==request.playerLeave.transition.start)return {kind:'error',reason:'Exit request timing changed during observation'};
        return {kind:'pending',request};
      }
      if(observation?.mode==='worldmap'){
        const map=observation.map;
        if(!request)return {kind:'error',reason:'Map arrived without observing the exact Level11 request'};
        if(observation.loading||map?.selected!==11||map?.sceneId!=='level.12'||map?.unlocked?.length!==31||!map.unlocked[11])
          return {kind:'error',reason:'Unexpected post-Level11 map selection/unlock'};
        return {kind:'map-observed',request,mapObservation:structuredClone(observation)};
      }
      return {kind:request?'waiting':'none',request};
    },
  };
}
