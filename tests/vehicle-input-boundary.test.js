import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativePlayer} from '../src/game/player.js';
import {NativeVehicleAnimation,NativeVehicleMotion,NativeVehicles,parseVehicleDefinition,vehicleProfile} from '../src/game/vehicles.js';
const read=p=>fs.readFileSync(new URL(`../${p}`,import.meta.url),'utf8'),json=p=>JSON.parse(read(p));
const evidence=json('evidence/native/vehicle-input-boundary-emulated.json');
const hero=json('public/assets/models/charact/denis.win/output.bin.json'),board=json('public/assets/models/objects/decha/output.bin.json');
const definition=read('decoded/charact/denis.win/anim3.def'),control=parseVehicleDefinition(read('decoded/objects/decha/control.def'));
const placement=json('public/assets/scenes/level.10.json').proxies.find(x=>x.flags&0x2000);
const held=(...keys)=>({held:new Set(keys)});
function ready({coordinateZ=1,gap=100,airFrames=0,tick=200,phase=4}={}){
 const p=new NativePlayer(hero,definition,{initialAnimation:'stop',coordinateZ});
 const v=new NativeVehicles(p,[placement],{models:{decha:board},definitions:{decha:control},floorAt:q=>({height:q.y-gap,surfaceFlags:12,normal:{x:0,y:1,z:0}}),sphereContacts:()=>[]});
 v.attach(placement.sourceOffset);v.initial=false;p.tick=tick;p.phase=phase;p.airFrames=airFrames;
 for(const a of [v.active.animation,v.active.heroAnimation])Object.assign(a,{state:3,sourceSlot:3,targetSlot:3,sourceFrame:0,targetFrame:1,blendFrames:0,blendProgress:0,locked:false});
 v.syncPlayerAnimation();p.inputPreviousPosition={...p.position,x:p.position.x+100};return {p,v};
}
const filtered=flags=>Object.fromEntries([['forward','FORW'],['backward','BACK'],['left','TRNL'],['right','TRNR'],['strafeLeft','STRL'],['strafeRight','STRR']].map(([k,f])=>[k,flags.includes(f)]));

test('47 original full vehicle routines select ground/fly/fire and slope carry from filtered globals',()=>{
 assert.equal(evidence.binarySha256,'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754');assert.equal(evidence.cases.length,47);
 for(const c of evidence.cases){
  const flags=c.flags??[],input=filtered(flags);input.fire=flags.some(x=>['JUMP','FIRE1','FIRE2'].includes(x));
  const motion=new NativeVehicleMotion(vehicleProfile(control,2),control,0);
  const delta=motion.displacement({airTicks:c.airFrames,slopeRise:c.slopeRise??7.25});
  assert.equal(delta.y,c.native.movementY,c.name);
  for(const kind of ['denis','object']){
   const a=new NativeVehicleAnimation(evidence.tables[kind],{kind,initialSlot:3});
   a.update({grounded:c.airFrames<4,fire:input.fire,speedup:input.forward,slowdown:input.backward,initial:!!c.initial});
   const prefix=kind==='denis'?'hero':'object';
   assert.equal(a.state,c.native[prefix+'State'],c.name+kind);assert.equal(a.sourceFrame,c.native[prefix+'SourceFrame'],c.name+kind);assert.equal(a.targetFrame,c.native[prefix+'TargetFrame'],c.name+kind);
  }
  assert.deepEqual(c.native.objectInputs,[{strafeRight:input.strafeRight,strafeLeft:input.strafeLeft,forward:input.forward,backward:input.backward,grounded:c.airFrames<4,water:false,fire:input.fire}],c.name);
 }
});

test('actual vehicle uses jump admission and timeout instead of raw held Jump in both coordinates',()=>{
 for(const coordinateZ of [1,-1])for(const mode of ['rejected-new-airborne','timed-out-held','admitted-held','admitted-ground']){
  const {p,v}=ready({coordinateZ,airFrames:mode==='rejected-new-airborne'?8:1,gap:mode==='admitted-ground'?5:100});
  if(mode!=='rejected-new-airborne')Object.assign(p.inputState,{jumpPrevious:1,jumpStart:mode==='timed-out-held'?40:100});
  p.update(held('jump'));
  const accepted=mode.startsWith('admitted');assert.equal(p.sampledFlags.has('JUMP'),accepted,mode);assert.equal(v.control.fire,accepted,mode);
  assert.equal(v.active.heroAnimation.state===14,accepted,mode);assert.equal(v.active.animation.state===14,accepted,mode);
  if(mode==='timed-out-held')assert.equal(p.inputState.jumpStart,0xffffffff);
 }
});

test('actual vehicle respects eligible Look, opposite cancellation and unavailable attack flags',()=>{
 for(const coordinateZ of [1,-1])for(const row of [
  {keys:['look','forward','turnRight','strafeLeft'],look:true,expected:{forward:false,right:false,strafeLeft:true,fire:false}},
  {keys:['forward','backward','turnLeft','turnRight','strafeLeft','strafeRight'],expected:{forward:false,backward:false,left:false,right:false,strafeLeft:false,strafeRight:false,fire:false}},
  {keys:['punch','tail'],unavailable:true,expected:{fire:false}},
  {keys:['punch'],expected:{fire:true}},
  {keys:['tail'],expected:{fire:true}},
 ]){
  const {p,v}=ready({coordinateZ,airFrames:1});if(row.look)p.animation='stop';if(row.unavailable)p.attackAvailability={FIRE1:false,FIRE2:false,FIRE3:false};
  p.update(held(...row.keys));for(const [key,value]of Object.entries(row.expected))assert.equal(v.control[key],value,`${row.keys}/${key}`);
  assert.equal(v.active.heroAnimation.state===14,row.expected.fire);assert.equal(v.active.animation.state===14,row.expected.fire);
 }
});

test('public standalone vehicle update delegates to the player; internal fallback samples once without raw bypass',()=>{
 for(const internal of [false,true]){
  const {p,v}=ready({airFrames:8});let samples=0;const sample=p.sampleQuarterInput.bind(p);
  p.sampleQuarterInput=(...args)=>{samples++;sample(...args);};
  if(internal){p.quarterStep=true;v.update(held('jump'),{playerTick:true});}
  else v.update(held('jump'));
  assert.equal(samples,1);assert.equal(v.control.fire,false);assert.equal(p.airFrames,9);assert.equal(p.tick,internal?200:201);
 }
});

test('vehicle displacement uses the old air sample and animations the new sample at the same wrap',()=>{
 for(const coordinateZ of [1,-1])for(const airFrames of [0,2,3,4]){
  const {p,v}=ready({coordinateZ,airFrames});v.slopeRise=2.75;const start={...p.position};
  p.update(held());
  assert.equal(p.position.y,Math.fround(start.y+(airFrames?2.75:0)),`old sample ${airFrames}`);
  assert.equal(p.airFrames,airFrames+1);assert.equal(v.active.heroAnimation.state,airFrames+1<4?3:4);assert.equal(v.active.animation.state,airFrames+1<4?3:4);
  assert.equal(v.slopeRise,2.75,'airborne sample retains the prior rising-floor carry');
 }
});

test('ground grace within ten units resets quarter air count and slope carry despite missing the one-unit snap',()=>{
 for(const coordinateZ of [1,-1]){
  const {p,v}=ready({coordinateZ,airFrames:8,gap:5});v.slopeRise=2.75;v.hadFloor=true;v.previousFloor=p.position.y-25;
  const start={...p.position};p.update(held());
  assert.equal(p.position.y,Math.fround(start.y+2.75),'old air sample still applies before input');assert.equal(p.grounded,true);assert.equal(p.airFrames,0);
  assert.equal(v.active.heroAnimation.state,3);assert.equal(v.active.animation.state,3);assert.equal(v.slopeRise,5);
 }
});

test('no quarter wrap means no air counter change, and attachment/reset do not reset the native retained counter',()=>{
 const {p,v}=ready({phase:1,airFrames:3});v.slopeRise=1.5;
 for(let i=0;i<3;i++){p.update(held());assert.equal(p.airFrames,3);assert.equal(v.active.heroAnimation.state,3);}
 p.update(held());assert.equal(p.airFrames,4);assert.equal(v.active.heroAnimation.state,4);
 const snapshot=v.snapshot();assert.equal(Object.hasOwn(snapshot,'airTicks'),false);
 p.airFrames=12;v.restore(snapshot);assert.equal(p.airFrames,12,'only replay playerInput owns this global');
 p.reset(p.position);assert.equal(p.airFrames,12);v.attach(placement.sourceOffset);assert.equal(p.airFrames,12);
});

test('actual vehicle slopeRise matches original467ce0 floor boundaries after the quarter sampler',()=>{
 for(const c of evidence.cases.filter(c=>c.name.startsWith('floor-'))){
  const {p,v}=ready();v.initial=!!c.initial;v.slopeRise=c.slopeRise??7.25;v.hadFloor=c.previousFloorFound;v.previousFloor=c.previousFloor??100;
  //The explicit callback supplies an already-completed native sampler row,
  //isolating467ce0's consumer from independently tested admission/floor logic.
  v.floorAt=()=>c.floorFound?{height:c.floorHeight,surfaceFlags:12,normal:{x:0,y:1,z:0}}:null;
  p.position={x:0,y:1000,z:0};p.quarterStep=true;p.airFrames=c.airFrames;
  v.update(held(),{playerTick:true,beforeControls:()=>{p.sampledFlags=new Set();p.airFrames=c.airFrames;}});
  assert.equal(v.slopeRise,c.native.slopeRise,c.name);
 }
});
