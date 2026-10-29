import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import vm from 'node:vm';
import {parseContinuousRoute,createObservedRouteController,routeCompletionFailure} from '../tools/observed_route_controller.mjs';

const owner=375092;
const observation=(tick,extra={})=>({tick,mode:'playing',scene:'level.12',grounded:true,groundObject:owner,
 state:{x:-13291,y:360,z:384,yawUnits:0,health:100,fallTicks:0},...extra});
const config=(steps=[{kind:'wait',ticks:8,supportOwner:owner,pauseAfter:true}])=>parseContinuousRoute({scene:'level.12',driverContract:{stopOnDamage:true,minimumY:-430},sections:{carry:steps}},'carry');

test('supported wait stays neutral on its exact owner and retains the final pause guard',()=>{
 const c=config(),controller=createObservedRouteController(c,observation(100));
 assert.equal(c.requiresGrounded,true);assert.equal(c.completionOwner,owner);
 for(const tick of [100,104,107]){const d=controller.update(observation(tick));assert.equal(d.done,false);assert.deepEqual(d.keys,[]);assert.equal(d.requiredSupportOwner,owner);}
 const done=controller.update(observation(108));assert.equal(done.success,true);assert.equal(done.milestones[0].supportOwner,owner);
 assert.equal(routeCompletionFailure(c,observation(110,{mode:'paused'})),null);
 assert.match(routeCompletionFailure(c,observation(110,{mode:'paused',groundObject:7178})),/support owner changed/);
});

test('supported wait rejects wrong initial owner and support loss at any observation, including its deadline',()=>{
 for(const at of [100,104,108])for(const changed of [{groundObject:7178},{grounded:false}]){
  const c=config(),controller=createObservedRouteController(c,observation(100));
  if(at!==100)controller.update(observation(100));
  const d=controller.update(observation(at,changed));assert.equal(d.success,false);assert.equal(d.done,true);assert.deepEqual(d.keys,[]);assert.match(d.reason,/support .* during supported wait/);
 }
});

test('controller output supplies the per-tick guard needed between model observations',()=>{
 const c=config(),d=createObservedRouteController(c,observation(100)).update(observation(100));
 const guard={...c,requiresGrounded:true,completionOwner:d.requiredSupportOwner};
 assert.match(routeCompletionFailure(guard,observation(101,{grounded:false})),/support lost/);
 assert.match(routeCompletionFailure(guard,observation(102,{groundObject:7178})),/owner changed/);
 assert.equal(routeCompletionFailure(guard,observation(103)),null);
});

test('actual generic planner loop stops a transient support change before its next cadence observation',()=>{
 const source=fs.readFileSync(new URL('../tools/campaign_plan_ordinary.mjs',import.meta.url),'utf8');
 const start=source.indexOf('const controls=[];'),end=source.indexOf('const completionFailure=',start);assert(start>=0&&end>start);
 const c=config(),p={tick:100,position:observation(100).state,yawUnits:0,grounded:true,groundObject:owner};
 const detached=()=>observation(p.tick,{grounded:p.grounded,groundObject:p.groundObject});
 const context=vm.createContext({p,cadence:5,engine:{stopReason:null},controller:createObservedRouteController(c,detached()),detached,
  milestones:[],keyChanges:[],keyMap:{},stepGuardConfig:{...c,requiresGrounded:false,completionOwner:null},routeCompletionFailure,
  step(){p.tick++;p.groundObject=p.tick===101?7178:owner;}});
 vm.runInContext(source.slice(start,end)+'\nglobalThis.result={routeFailure,tick:p.tick,controlObservations:controls.length};',context);
 assert.match(context.result.routeFailure,/support owner changed/);assert.equal(context.result.tick,101);assert.equal(context.result.controlObservations,1);
});

test('support requirement ends when the bounded wait advances into an ordinary movement step',()=>{
 const c=config([{kind:'wait',ticks:8,supportOwner:owner},{kind:'walk',target:[-13291,500],maxTicks:50}]);
 const controller=createObservedRouteController(c,observation(100));assert.equal(controller.update(observation(100)).requiredSupportOwner,owner);
 const d=controller.update(observation(108));assert.equal(d.kind,'walk');assert.equal(d.requiredSupportOwner,undefined);assert.equal(c.completionOwner,null);
});

test('supported waits require a positive owner and a bounded nonzero duration',()=>{
 for(const supportOwner of [0,-1,1.5,'375092',null])assert.throws(()=>config([{kind:'wait',ticks:8,supportOwner}]),/wait support owner/);
 for(const ticks of [0,801])assert.throws(()=>config([{kind:'wait',ticks,supportOwner:owner}]),/1\.\.800/);
 assert.equal(config([{kind:'wait',ticks:800,supportOwner:owner}]).steps[0].ticks,800);
});

test('old waits retain their parsing and steering behavior; factory remains serializable',()=>{
 const c=config([{kind:'wait',ticks:8,pauseAfter:true}]);assert.equal(c.requiresGrounded,false);assert.equal(c.completionOwner,null);assert.equal(Object.hasOwn(c.steps[0],'supportOwner'),false);
 const factory=(0,eval)(`(${createObservedRouteController.toString()})`),controller=factory(c,observation(100,{grounded:false}));
 const first=controller.update(observation(100,{grounded:false}));assert.equal(first.requiredSupportOwner,undefined);assert.equal(first.done,false);
 assert.equal(controller.update(observation(108,{grounded:false})).success,true);
 const supported=factory(config(),observation(100));assert.equal(supported.update(observation(100)).requiredSupportOwner,owner);
 assert.equal(supported.update(observation(104,{groundObject:7178})).success,false);
});
