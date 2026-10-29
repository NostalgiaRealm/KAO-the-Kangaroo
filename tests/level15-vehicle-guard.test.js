import test from 'node:test';
import assert from 'node:assert/strict';
import {SKUTER_OWNER,createLevel15VehicleController,validateLevel15VehicleObservation,validateLevel15VehiclePlan,captureLevel15VehicleHandles} from '../tools/level15_vehicle_guard.mjs';
const observation=(attached=false)=>({scene:'level.15',sampledScene:'level.15',mode:'paused',tick:300,coordinateZ:-1,
 player:{position:{x:1264,y:1329,z:-300},health:100,lives:3,grounded:true,fallTicks:0,deathTicks:0,yawUnits:32768,animation:'skuter.normal.gnd'},
 lifecycle:{lastLoadTick:0,suspended:false},playerLeave:{state:0,transition:null},pending:[],unsupportedEvents:[],vehicle:{activeId:attached?SKUTER_OWNER:null,playerVehicleId:attached?SKUTER_OWNER:null,lastDetach:null,motion:attached?{velocity:{x:0,y:0,z:1},yaw:32768,strafe:0,bank:0}:null,records:[{sourceOffset:SKUTER_OWNER,id:'skuter',name:'maxobj',attached,dead:false}]}});
const next=o=>({...structuredClone(o),mode:'playing',tick:o.tick+4});
const board=()=>({mode:'board',maxTicks:100,maxWallMs:3000,maxTravel:300,minimumY:1200,maximumY:1500,corridor:{min:[1200,-600],max:[1350,-200]},boardControls:'forward-jump'});
const ride=()=>({mode:'ride',maxTicks:100,maxWallMs:3000,maxTravel:150,minimumY:1200,maximumY:1500,path:[[1264,-300],[1264,-400]],maxCrossTrack:40,lookahead:50,speed:'brake'});
test('boarding stops only on the observed exact owner and does not infer animation attachment',()=>{
 const a=observation(),controller=createLevel15VehicleController(board(),a),o=next(a);
 assert.deepEqual(controller.update(o).keys,['ArrowUp','Space']);
 const attached=next(observation(true));attached.tick=308;
 assert.deepEqual(controller.update(attached).keys,[]);assert.equal(controller.update(attached).reason,'expected SKUTER attached');
 const wrong=next(observation(true));wrong.vehicle.activeId=42;assert.match(validateLevel15VehicleObservation(wrong),/unexpected/);
});
test('ride uses actual attachment and velocity while honoring explicit brake/coast/accelerate choices',()=>{
 for(const [speed,expected]of[['brake',['ArrowDown']],['coast',[]],['accelerate',['ArrowUp']]]){
  const a=observation(true),controller=createLevel15VehicleController({...ride(),speed},a),o=next(a);o.player.animation='not-a-snowboard-animation';
  const d=controller.update(o);assert.deepEqual(d.keys,expected);assert.equal(d.motionHeading,32768);assert.equal(d.vehicleOwner,SKUTER_OWNER);
 }
});
test('health, fall, lifecycle, attachment, gaps and corridor loss stop and release all controls',()=>{
 const changes=[o=>o.player.health=80,o=>o.player.health=110,o=>o.player.lives--,o=>o.player.fallTicks=1,o=>o.lifecycle.lastLoadTick=1,o=>delete o.lifecycle.suspended,o=>o.playerLeave.transition={start:o.tick},o=>o.playerLeave.state=1,o=>delete o.vehicle.records[0].attached,o=>o.tick=299,o=>o.tick=333,o=>o.pending=['x'],o=>o.unsupportedEvents=['x'],o=>o.player.position.x+=100,o=>o.player.position.y=1100,o=>o.vehicle.lastDetach={fatal:false},o=>o.vehicle.records[0].dead=true,o=>{o.vehicle.activeId=null;o.vehicle.playerVehicleId=null;o.vehicle.records[0].attached=false;}];
 for(const change of changes){const a=observation(true),o=next(a);change(o);const result=createLevel15VehicleController(ride(),a).update(o);assert.equal(result.done,true);assert.equal(result.success,false);assert.deepEqual(result.keys,[]);}
});
test('plan limits reject full-course paths; short target and time limit are distinct outcomes',()=>{
 const a=observation(true);assert.throws(()=>validateLevel15VehiclePlan({...ride(),maxTicks:1000},a));assert.throws(()=>validateLevel15VehiclePlan({...ride(),path:[[1264,-300],[1264,-1000]]},a));
 assert.throws(()=>validateLevel15VehiclePlan({...board(),corridor:{min:[0,0],max:[1,1]}},observation()),/Initial position/);
 const c=createLevel15VehicleController(ride(),a),end=next(a);end.player.position.z=-395;assert.equal(c.update(end).success,true);
 const limited=createLevel15VehicleController(ride(),a);let result;
 for(const tick of [320,340,360,380,400]){const limit=next(a);limit.tick=tick;result=limited.update(limit);}
 assert.equal(result.reason,'bounded tick limit reached');
});
test('serialized observer retains complete owner/motion state without attaching, stepping or querying floor',()=>{
 const o=observation(true),shared={count:1},copy=()=>structuredClone(shared),p={...o.player,vehicle:{sourceOffset:SKUTER_OWNER},capturePhase:()=>({phase:0}),sampledFlags:new Set(['FORW'])};
 const vehicle={coordinateZ:-1,records:[{sourceOffset:SKUTER_OWNER,id:'skuter',name:'maxobj'}],snapshot:()=>structuredClone(o.vehicle),attach(){throw Error('No attachment mutation');}};
 const scene={id:'level.15',vehicles:vehicle,events:{player:p,capture:copy},followCamera:{snapshot:copy},enemies:{snapshot:copy},characterParticles:{capture:copy},vehicleEffectEmitters:{capture:copy},playerSliding:{snapshot:copy},sea:{enabled:false},props:{},collisionWorld:{floorAt(){throw Error('No collision query');}}};
 globalThis.__kao={tick:300,scene:'level.15',mode:'paused',lifecycle:o.lifecycle,pendingSystems:[],unsupportedEvents:[],playerLeave:o.playerLeave};
 try{const observe=Function('return ('+captureLevel15VehicleHandles.toString()+')')(),result=observe.call(scene,{full:true});assert.equal(result.vehicle.activeId,SKUTER_OWNER);assert.equal(result.replaySupported,false);assert.equal(result.campaignCompletionVerified,false);result.player.position.x=999;assert.equal(p.position.x,1264);assert.deepEqual(result.characterParticles,{count:1});}finally{delete globalThis.__kao;}
});
