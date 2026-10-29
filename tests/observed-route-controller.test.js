import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import vm from 'node:vm';
import {parseContinuousRoute,readOnlySceneHandle,createObservedRouteController,routeCompletionFailure} from '../tools/observed_route_controller.mjs';

const observation=(tick,extra={})=>({tick,mode:'playing',scene:'level.06',state:{x:0,y:0,z:0,yawUnits:0,health:100,fallTicks:0,...extra.state},...Object.fromEntries(Object.entries(extra).filter(([k])=>k!=='state'))});
const configuration=(steps,rest={})=>parseContinuousRoute({sections:{route:steps},...rest},'route');
const walk={kind:'walk',target:[0,100],radius:5};

test('legacy walking routes keep their steering and unbounded held-jump defaults',()=>{
  const config=configuration([{...walk,jump:true,attack:true}]);
  assert.equal(config.scene,'level.06');assert.equal(config.requiresGrounded,false);
  const c=createObservedRouteController(config,observation(0));
  for(const tick of[0,32,64,96,128])assert.deepEqual(c.update(observation(tick)).keys,['ArrowUp','Space','ControlLeft']);
  const end=c.update(observation(129,{state:{z:99}}));assert.equal(end.success,true);assert.deepEqual(end.keys,[]);
});

test('timed jump releases at the observed72-tick deadline and never rearms',()=>{
  const c=createObservedRouteController(configuration([{...walk,jump:true,jumpTicks:72,land:true}]),observation(100,{grounded:true}));
  for(const tick of[100,132,164,171])assert.ok(c.update(observation(tick,{grounded:false})).keys.includes('Space'));
  assert.ok(!c.update(observation(172,{grounded:false})).keys.includes('Space'));
  assert.ok(!c.update(observation(180,{grounded:true})).keys.includes('Space'));
  assert.ok(!c.update(observation(184,{grounded:false})).keys.includes('Space'));
});

test('landing gate requires both target radius and actual grounded, with no circling',()=>{
  const c=createObservedRouteController(configuration([{...walk,jump:true,jumpTicks:8,land:true}]),observation(0,{grounded:true}));
  const air=c.update(observation(10,{state:{z:100},grounded:false}));assert.equal(air.done,false);assert.deepEqual(air.keys,[]);
  const outside=c.update(observation(11,{state:{z:90},grounded:true}));assert.equal(outside.done,false);assert.deepEqual(outside.keys,['ArrowUp']);
  const landed=c.update(observation(12,{state:{z:99},grounded:true}));assert.equal(landed.success,true);assert.equal(landed.milestones[0].grounded,true);
});

test('opted-in landing settlement does not steer back after actual pal11 airborne overshoot',()=>{
  const actual=JSON.parse(fs.readFileSync('evidence/browser/earned-level11-course2-latest-pal10-pal11-wait260-pal10-edge-continuous.json'));
  const samples=[29011,29020,29026].map(t=>actual.samples.find(s=>s.tick===t));
  const config=configuration([{kind:'walk',target:[11100.59,-1154.76],radius:10,jump:true,jumpTicks:0,land:true,settleOnLanding:true,landingOwner:341552},{kind:'wait',ticks:24,pauseAfter:true}],{scene:'level.11'});
  const factory=vm.runInNewContext(`(${createObservedRouteController.toString()})`);
  const c=factory(config,samples[0]);
  assert.deepEqual(Array.from(c.update(samples[0]).keys),[]);
  const coasting=c.update(samples[1]);assert.equal(coasting.done,false);assert.deepEqual(Array.from(coasting.keys),[]);
  const landed=c.update(samples[2]);assert.equal(landed.kind,'wait');assert.deepEqual(Array.from(landed.keys),[]);assert.equal(landed.milestones[0].grounded,true);
  const end=c.update({...samples[2],tick:29050});assert.equal(end.success,true);
  const wrong=factory(config,samples[0]);wrong.update(samples[0]);
  assert.equal(wrong.update({...samples[2],groundObject:343386}).reason,'landing support differs from route owner');
  const lost=factory(config,samples[0]);lost.update(samples[0]);lost.update(samples[2]);
  assert.equal(lost.update({...samples[2],tick:29050,grounded:false}).success,false);
});

test('landing settlement options require explicit grounded jump routes',()=>{
  for(const command of [{...walk,settleOnLanding:true},{...walk,jump:true,landingOwner:341552},{...walk,jump:true,land:true,landingOwner:0}])assert.throws(()=>configuration([command]));
});

test('landing settlement resets per step and retains its bounded airborne deadline',()=>{
  const jump={...walk,jump:true,jumpTicks:0,land:true,settleOnLanding:true,landingOwner:5,maxTicks:20};
  const config=configuration([jump,{...jump,target:[0,200],landingOwner:6}]);
  const factory=vm.runInNewContext(`(${createObservedRouteController.toString()})`);
  const c=factory(config,observation(0,{grounded:false}));
  assert.deepEqual(Array.from(c.update(observation(4,{state:{z:100},grounded:false})).keys),[]);
  const second=c.update(observation(8,{state:{z:110},grounded:true,groundObject:5}));
  assert.equal(second.index,1);assert.deepEqual(Array.from(second.keys),['ArrowUp']);
  assert.equal(c.update(observation(12,{state:{z:200},grounded:false})).done,false);
  assert.equal(c.update(observation(29,{state:{z:220},grounded:false})).reason,'waypoint duration exceeded');
});

test('terminal jump owner remains required through neutral wait and ordinary final Pause only',()=>{
  const jump={...walk,jump:true,jumpTicks:0,land:true,settleOnLanding:true,landingOwner:5};
  const config=configuration([jump,{kind:'wait',ticks:8,pauseAfter:true}]);
  assert.equal(config.completionOwner,5);
  const factory=vm.runInNewContext(`(${createObservedRouteController.toString()})`);
  const guard=vm.runInNewContext(`(${routeCompletionFailure.toString()})`);
  const landed=observation(8,{state:{z:110},grounded:true,groundObject:5});
  const c=factory(config,observation(0,{grounded:false}));
  c.update(observation(4,{state:{z:100},grounded:false}));assert.equal(c.update(landed).kind,'wait');
  assert.equal(c.update({...landed,tick:16,groundObject:6}).reason,'ground support owner changed before route completion');
  assert.equal(guard(config,{...landed,mode:'paused'}),null);
  assert.equal(guard(config,{...landed,mode:'paused',groundObject:6}),'ground support owner changed before route completion');
  assert.equal(guard(config,{...landed,mode:'paused',groundObject:undefined}),'ground support owner changed before route completion');
  for(const trailing of [walk,{kind:'face',target:[0,200]},{kind:'keys',keys:['ArrowUp'],ticks:4}]) {
    assert.equal(configuration([jump,trailing,{kind:'wait',ticks:8}]).completionOwner,null);
  }
  // The generic intermediate safety gate must allow airborne travel to the owner.
  assert.equal(guard({...config,requiresGrounded:false,completionOwner:null},observation(4,{grounded:false})),null);
});

test('explicit neutral waits preserve duration and reset the next leg jump clock',()=>{
  const config=configuration([{kind:'walk',target:[0,0]},{kind:'wait',ticks:24},{...walk,jump:true,jumpTicks:72}, {kind:'wait',ticks:60,pauseAfter:true}]);
  const c=createObservedRouteController(config,observation(20));
  const entered=c.update(observation(20));assert.equal(entered.kind,'wait');assert.deepEqual(entered.keys,[]);assert.equal(entered.deadline,44);
  assert.deepEqual(c.update(observation(43)).keys,[]);
  const next=c.update(observation(44));assert.equal(next.index,2);assert.equal(next.jumpDeadline,116);assert.deepEqual(next.keys,['ArrowUp','Space']);
  for(const tick of[76,108,115])assert.ok(c.update(observation(tick)).keys.includes('Space'));
  assert.ok(!c.update(observation(116)).keys.includes('Space'));
  const rest=c.update(observation(120,{state:{z:100}}));assert.equal(rest.kind,'wait');assert.equal(rest.deadline,180);assert.deepEqual(rest.keys,[]);
  assert.equal(c.update(observation(150,{state:{z:100}})).done,false);
  assert.equal(c.update(observation(179,{state:{z:100}})).done,false);
  assert.equal(c.update(observation(180,{state:{z:100}})).success,true);
});

test('walk boundaries retain forward intent without inserting a neutral frame',()=>{
  const c=createObservedRouteController(configuration([{...walk,target:[0,10]},{...walk,target:[0,200]}]),observation(0));
  assert.deepEqual(c.update(observation(0)).keys,['ArrowUp']);
  const next=c.update(observation(8,{state:{z:10}}));assert.equal(next.index,1);assert.deepEqual(next.keys,['ArrowUp']);assert.equal(next.milestones.length,1);
});

test('bounded ordinary glove key releases at observed deadline without starting a punch',()=>{
  const config=configuration([{kind:'keys',keys:['ShiftRight'],ticks:12},{kind:'wait',ticks:0,pauseAfter:true}]);
  const c=createObservedRouteController(config,observation(100));
  assert.deepEqual(c.update(observation(100)).keys,['ShiftRight']);
  assert.deepEqual(c.update(observation(111)).keys,['ShiftRight']);
  const end=c.update(observation(113));assert.equal(end.success,true);assert.deepEqual(end.keys,[]);
  assert.equal(end.milestones[0].kind,'keys');assert.equal(end.milestones[0].elapsed,13);
});

test('bounded keys retain damage, fall and observation guards and reject unknown codes',()=>{
  const config=configuration([{kind:'keys',keys:['ShiftRight'],ticks:100}],{driverContract:{stopOnDamage:true}});
  for(const [sample,reason]of [[observation(1,{state:{health:80}}),'health decreased'],[observation(1,{state:{fallTicks:1}}),'death or fall'],[observation(33),'observation gap exceeded32 ticks']]){
    const end=createObservedRouteController(config,observation(0)).update(sample);
    assert.equal(end.reason,reason);assert.deepEqual(end.keys,[]);
  }
  for(const keys of [[],['ShiftRight','ShiftRight'],['KeyR'],['glove']])assert.throws(()=>configuration([{kind:'keys',keys,ticks:5}]));
  assert.throws(()=>configuration([{kind:'keys',keys:['ShiftRight'],ticks:0}]));
});

test('supported alignment releases forward/jump until heading is ready, then starts the run-up',()=>{
  const config=configuration([{kind:'face',target:[-100,0],tolerance:650},{kind:'walk',target:[-100,0],radius:5}]);
  assert.equal(config.requiresGrounded,true);
  const c=createObservedRouteController(config,observation(0,{grounded:true}));
  assert.deepEqual(c.update(observation(0,{grounded:true})).keys,['ArrowRight']);
  const near=c.update(observation(8,{grounded:true,state:{yawUnits:16384-651}}));
  assert.deepEqual(near.keys,['ArrowRight']);assert.equal(near.index,0);
  const aligned=c.update(observation(12,{grounded:true,state:{yawUnits:16384-650}}));
  assert.equal(aligned.index,1);assert.deepEqual(aligned.keys,['ArrowUp']);
  assert.equal(aligned.milestones[0].kind,'face');assert.equal(aligned.milestones[0].headingError,650);
});

test('alignment uses signed wrap and stops on lost support, missing support or expiry',()=>{
  const config=configuration([{kind:'face',target:[0,100],tolerance:10,maxTicks:8}]);
  const c=createObservedRouteController(config,observation(0,{grounded:true,state:{yawUnits:65500}}));
  assert.deepEqual(c.update(observation(0,{grounded:true,state:{yawUnits:65500}})).keys,['ArrowRight']);
  assert.deepEqual(c.update(observation(4,{grounded:true,state:{yawUnits:36}})).keys,['ArrowLeft']);
  for(const [sample,reason]of[
    [observation(1,{grounded:false}),'ground support lost during alignment'],
    [observation(1),'grounded observation missing'],
    [observation(9,{grounded:true,state:{yawUnits:100}}),'alignment duration exceeded'],
  ]){
    const end=createObservedRouteController(config,observation(0,{grounded:true})).update(sample);
    assert.equal(end.reason,reason);assert.deepEqual(end.keys,[]);assert.equal(end.success,false);
  }
  for(const face of [{kind:'face',target:[0,10],jump:true},{kind:'face',target:[0,10],tolerance:32768}])assert.throws(()=>configuration([face]));
});

test('unsafe observations stop with all keys released; missing grounded is not inferred',()=>{
  const cases=[
    [observation(9),'simulation clock rewind'],
    [observation(43),'observation gap exceeded32 ticks'],
    [observation(11,{mode:'paused'}),'scene or mode transition'],
    [observation(11,{state:{health:0}}),'death or fall'],
    [observation(11,{state:{health:99}}),'health decreased'],
    [observation(11,{state:{y:-781}}),'below route minimumY'],
    [observation(11),'grounded observation missing'],
  ];
  for(const [sample,reason]of cases){
    const config=configuration([{...walk,land:true}],{driverContract:{stopOnDamage:true,minimumY:-780}});
    const c=createObservedRouteController(config,observation(10,{grounded:true}));
    const end=c.update(sample);assert.equal(end.reason,reason);assert.deepEqual(end.keys,[]);assert.equal(end.success,false);
  }
});

test('actual Level08 JSON preserves all waits, landing gates and retained candidate targets',()=>{
  const route=JSON.parse(fs.readFileSync('tools/routes/level08-opening-candidate.json'));
  const config=parseContinuousRoute(route,'spawn-to-kra00');assert.equal(config.scene,'level.08');assert.equal(config.requiresGrounded,true);
  assert.deepEqual(config.steps.filter(s=>s.kind==='wait').map(s=>s.ticks),[24,24,24,60]);
  assert.equal(config.steps.filter(s=>s.jump).every(s=>s.jumpTicks===72&&s.land),true);
  for(const file of route.evidence){const saved=JSON.parse(fs.readFileSync('evidence/browser/'+file)).results[0];assert.equal(saved.ok,true);assert.deepEqual(config.steps.filter(s=>s.kind==='walk').map(s=>s.target),saved.legs.map(s=>s.target));}
});

test('route parser rejects silently skipped commands and malformed timing',()=>{
  for(const steps of [[{kind:'fly'}],[{...walk,jumpTicks:72}],[{kind:'wait',ticks:-1}],[{...walk,jump:true,jumpTicks:1.5}],[{kind:'wait',ticks:1,pauseAfter:true},walk]])assert.throws(()=>configuration(steps));
  assert.throws(()=>parseContinuousRoute({sections:{}},'missing'));
  assert.equal(readOnlySceneHandle({getter:'function(){return abc?.id}',scopes:[{vars:[{name:'abc',objectId:'owned-scene'}]}]}),'owned-scene');
  assert.throws(()=>readOnlySceneHandle({getter:'function(){return abc?.id}',scopes:[]}));
});

test('serialized controller is self-contained and leaves frozen observations untouched',()=>{
  const factory=vm.runInNewContext(`(${createObservedRouteController.toString()})`);
  const config=configuration([walk]),initial=observation(0);Object.freeze(initial.state);Object.freeze(initial);
  const original=JSON.stringify(initial),c=factory(config,initial);assert.deepEqual(Array.from(c.update(initial).keys),['ArrowUp']);assert.equal(JSON.stringify(initial),original);
});


test('damage guard follows recovered health instead of the lower route-entry health',()=>{
  const config=configuration([{kind:'wait',ticks:100}],{driverContract:{stopOnDamage:true}});
  const c=createObservedRouteController(config,observation(0,{state:{health:80}}));
  assert.equal(c.update(observation(4,{state:{health:100}})).done,false);
  const hit=c.update(observation(8,{state:{health:95}}));
  assert.equal(hit.done,true);assert.equal(hit.success,false);assert.equal(hit.reason,'health decreased');
});


test('explicit health floor permits ordinary hits but stops below the chosen reserve',()=>{
  const config=configuration([{kind:'wait',ticks:100}],{driverContract:{stopOnDamage:false,minimumHealth:40}});
  const c=createObservedRouteController(config,observation(0,{state:{health:80}}));
  assert.equal(c.update(observation(4,{state:{health:60}})).done,false);
  assert.equal(c.update(observation(8,{state:{health:40}})).done,false);
  assert.equal(c.update(observation(12,{state:{health:20}})).reason,'below route minimumHealth');
  for(const minimumHealth of [0,101,2.5])assert.throws(()=>configuration([{kind:'wait',ticks:100}],{driverContract:{minimumHealth}}));
});

test('moving-platform edge cannot pass after losing support during the final neutral wait',()=>{
 const config=configuration([{kind:'face',target:[0,100]},{kind:'wait',ticks:16,pauseAfter:true}]);
 const factory=vm.runInNewContext(`(${createObservedRouteController.toString()})`);
 const c=factory(config,observation(0,{grounded:true}));
 assert.equal(c.update(observation(0,{grounded:true})).done,false);
 const lost=c.update(observation(16,{grounded:false}));
 assert.equal(lost.done,true);assert.equal(lost.success,false);assert.equal(lost.reason,'ground support lost before route completion');
});

test('final-pause guard rejects actual pal4 off-edge observation and retains ordinary airborne movement',()=>{
 const config=configuration([{...walk,land:true}],{scene:'level.11',driverContract:{stopOnDamage:true,minimumHealth:30,minimumY:-620}});
 const after={tick:22205,mode:'paused',scene:'level.11',grounded:false,state:{x:9159.4951171875,y:-519.1788940429688,z:-2331.0283203125,yawUnits:46077,health:50,fallTicks:0}};
 const guard=vm.runInNewContext(`(${routeCompletionFailure.toString()})`);
 assert.equal(guard(config,after,{previousHealth:50}),'ground support lost before route completion');
 const supported={...after,grounded:true,state:{...after.state,y:-480}};
 assert.equal(guard(config,supported,{previousHealth:50}),null);
 assert.match(guard({...config,minimumY:-470},supported),/minimumY/);
 assert.match(guard(config,supported,{previousHealth:70}),/health decreased/);
 assert.match(guard(config,{...supported,state:{...supported.state,health:20}}),/minimumHealth/);
 const c=createObservedRouteController(config,{...supported,mode:'playing'});
 assert.equal(c.update({...supported,mode:'playing',grounded:false}).done,false,'airtime before reaching a landing target is permitted');
});
