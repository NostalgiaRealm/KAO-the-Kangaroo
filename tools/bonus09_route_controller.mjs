/** Pure optional Bonus09 external-controller policy. No game/browser/storage access.
 * The fourth argument permits serialization with the same generic controller. */
import {createObservedRouteController} from './observed_route_controller.mjs';

// An optional, explicit external input substep for an observed ledge hang.
// It changes only keys/controller progress, never the detached observation or
// game state. Unmarked waypoints still use the shared controller unchanged.
export function createBonus09Controller(config,route,before,createController=createObservedRouteController){
 let offset=0,inner=createController(config,before),climb=null;
 const map=d=>({...d,index:d.index+offset,milestones:d.milestones.map(m=>({...m,waypoint:m.waypoint+offset}))});
 return {update(observation){
  let d=map(inner.update(observation));if(d.done)return d;
  if(climb&&climb.index!==d.index)climb=null;
  if(!climb&&route.sections.collection[d.index]?.climbOnHang&&observation.animation==='hang')
   climb={index:d.index,startTick:observation.tick-d.elapsed};
  if(!climb)return d;
  if(observation.grounded&&observation.groundKind==='static'&&!['catch','hang','edgeup'].includes(observation.animation)){
   const milestone={waypoint:climb.index,kind:'ledge-climb',tick:observation.tick,state:{...observation.state},grounded:true,
    groundKind:observation.groundKind,elapsed:observation.tick-climb.startTick,acceptance:'observed static support after forward climb'};
   offset=climb.index+1;climb=null;inner=createController({...config,steps:config.steps.slice(offset)},observation);
   const next=map(inner.update(observation));return {...next,milestones:[...d.milestones,milestone,...next.milestones]};
  }
  return {...d,routeKeys:[...d.keys],keys:observation.animation==='hang'?['ArrowUp']:[],
   climbStage:observation.animation==='hang'?'ordinary-forward':'wait-for-static-support',animation:observation.animation};
 }};
}

