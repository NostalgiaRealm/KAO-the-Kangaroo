/** Attached rideable objects: loader0042a950/reset0042bc90, animation
 * 0042bf60/00467ce0, attach0045f320, control004681e0, motion00468e00.
 * Mode2 is attached riding; ice/slope modes1/3 are separate. */
import {sampleRootMotion} from './player.js';
import {nativeDeathRootSample} from './death-angel.js';
import {applyIceBodyRoot,clearIceInertia,finishIceFloor} from './player-ice.js';
import {nativeMultiply as mul,nativeAdd as add} from './native-float.js';
import {nativeVehicleFireAllowed} from './zone-types.js';
const f=Math.fround,TAU=Math.PI*2,DEG_TO_UNITS=65536/360;
const STATES=['wait','enter','leave','normal.gnd','normal.fly','speedup','slowdown'];
/**45f333 sets the ridden object's word0 bit1 on attach; 45fd60 sets it again
 * on leave. A safe leave then clears bits1 and0x10 (45fe37-45fe43) except in
 * level.03 and level.22 (578dec/578df4). Fatal leaves keep bit1. */
export function nativeVehicleObjectFlags(flags,event,sceneId){
  if(event!=='attach'&&event!=='leave')return flags;
  flags|=1;
  if(event==='leave'&&sceneId!=='level.03'&&sceneId!=='level.22')flags&=~0x11;
  return flags;
}
const PROFILE=['minspeed','maxspeed','maxstrafe','gravity','hspeed','vspeed','acceleration','trnx','strx','forw','back'];
const copy=p=>({...p}),v3=a=>({x:f(a[0]),y:f(a[1]),z:f(a[2])}),short=x=>(x<<16)>>16;
//004a56a0 explicitly replaces the four cardinal entries with exact0/±1.
const sin=y=>{const q=(y&65535)>>>3;return !(q&2047)?[0,1,0,-1][q>>>11]:f(Math.sin(q*.0007669904152862728));};
const cos=y=>sin(y+16384);
export function parseVehicleDefinition(text){const out={};for(let line of text.split(/\r?\n/)){line=line.replace(/\/\/.*$/,'').replace(/;.*/,'');const m=line.match(/^\s*([^=]+)=\s*(.*?)\s*$/);if(!m)continue;const s=m[2].trim();out[m[1].trim().toLowerCase()]=/^-?(?:\d+\.?\d*|\.\d+)$/.test(s)?f(Number(s)):/^(true|false)$/i.test(s)?/^true$/i.test(s):s;}return out;}
export function vehicleProfile(definition,difficulty){const d=typeof definition==='string'?parseVehicleDefinition(definition):definition,prefix=difficulty===1?'em':difficulty===2?'nm':'hm';return Object.fromEntries(PROFILE.map(k=>[k,f(Number(d[`${prefix}_${k}`]??0))]));}
export function vehicleAnimationTable(definition,model,kind='object'){
 const d=typeof definition==='string'?parseVehicleDefinition(definition):definition;
 const entry=(name,once=0)=>{if(!d[name])return {name:null,motion:-1,count:1,interpolation:0,once:false};const [motion,blend]=String(d[name]).split(',').map(x=>x.trim());const index=model.motions.findIndex(m=>m.name.toLowerCase()===motion.toLowerCase());if(index<0)throw new Error(`Missing vehicle motion ${name}=${motion}`);return {name:motion,motion:index,count:model.motions[index].frameCount,interpolation:Math.trunc(Number(blend)),once:!!once};};
 const table=Array.from({length:14},(_,i)=>entry(`${i<7?1:2}.${kind}.${STATES[i%7]}`,d[`${i<7?1:2}.${kind}.${STATES[i%7]}.once`]));
 table.push(entry(`${kind}.fire`,1));
 const enabled=String(d['fire.anims']||'').toLowerCase().split(',').map(x=>x.trim());for(let i=0;i<14;i++){const name=STATES[i%7],prefix=i<7?'1':'2';table[i].fire=enabled.some(x=>[name,`${prefix}.${name}`,`${prefix}.object.${name}`].includes(x));}
 return table;
}
/** Original enter/leave/ground/air/speed/brake/fire animation state machine.
 * Interpolation length comes from the old row, not the target row. */
export class NativeVehicleAnimation {
 constructor(table,{kind='object',initialSlot=0}={}){this.table=table;this.kind=kind;this.state=initialSlot;this.sourceSlot=initialSlot;this.targetSlot=initialSlot;this.sourceFrame=0;this.targetFrame=1;this.blendFrames=0;this.blendProgress=0;this.locked=false;this.previousSpeedup=false;this.previousSlowdown=false;}
 snapshot(){return Object.fromEntries(Object.entries(this).filter(([k])=>!['table','kind'].includes(k)));}
 restore(s){Object.assign(this,structuredClone(s));}
 update({waiting=false,water=false,grounded=true,speedup=false,slowdown=false,fire=false,fireEligible,initial=false}={}){
  if(!this.blendFrames||++this.blendProgress<this.blendFrames){this.sourceFrame++;this.targetFrame++;}
  else{this.sourceFrame=this.targetFrame;this.targetFrame++;this.sourceSlot=this.targetSlot;this.blendFrames=0;this.blendProgress=0;}
  if(this.locked&&this.targetFrame===this.table[this.targetSlot].count)this.locked=false;
  const old=initial&&this.kind==='denis'?0:this.state,base=water?7:0,eligibleFire=fire&&(fireEligible??this.table[old].fire);
  if(!this.blendFrames&&(!this.locked||eligibleFire)){
   if(!this.table[base+6].once)this.previousSlowdown=!slowdown;
   if(!this.table[base+5].once)this.previousSpeedup=!speedup;
   let state=waiting?0:eligibleFire?14:4;
   if(!waiting&&!eligibleFire&&grounded){const prev=old%7;
    if(prev===6&&speedup)state=5;else if(prev===5&&slowdown)state=6;
    else if(speedup&&!this.previousSpeedup)state=5;else if(slowdown&&!this.previousSlowdown)state=6;
    else if(prev===3)state=3;else if(speedup&&prev!==5&&prev!==4)state=5;else if(slowdown&&prev!==6&&prev!==4)state=6;else state=3;
   }
   if(old===0&&state!==0)state=1;else if(old!==2&&state===0)state=2;
   const next=state===14?14:state+base,prior=this.table[old],target=this.table[next];
   if(prior.motion!==target.motion||(this.kind==='denis'?next===1:state===base+2)){
    this.targetSlot=next;this.targetFrame=0;this.blendFrames=prior.interpolation;this.blendProgress=0;
    if(!this.blendFrames){this.sourceSlot=next;this.sourceFrame=0;this.targetFrame=1%target.count;}
    this.locked=state===1||state===2||state===14||target.once;
   }
   this.state=next;this.previousSpeedup=speedup;this.previousSlowdown=slowdown;
   if(state===5)this.previousSlowdown=false;else if(state===6)this.previousSpeedup=false;
  }
  this.sourceFrame%=this.table[this.sourceSlot].count;this.targetFrame%=this.table[this.targetSlot].count;return this;
 }
 visualState(phase){const q=(phase&3)/4,a=this.table[this.sourceSlot],b=this.table[this.targetSlot];return {source:a.name,target:b.name,sourceFrame:this.sourceFrame+(this.blendFrames?q:0),targetFrame:this.targetFrame+(this.blendFrames?q:0),blend:this.blendFrames?(this.blendProgress+q)/this.blendFrames:q};}
}
//467ce0/4681e0 consume the globals produced by45d6f0, including admitted
//JUMP, available attacks and Look/opposite filtering, never raw device keys.
function controls(flags){const has=x=>!!flags?.has(x);return {forward:has('FORW'),backward:has('BACK'),left:has('TRNL'),right:has('TRNR'),strafeLeft:has('STRL'),strafeRight:has('STRR'),fire:has('JUMP')||has('FIRE1')||has('FIRE2')};}
/** Pure source motion kernel. advanceControls runs every4 ticks, displacement
 * every tick. Vectors are native coordinates; storage reflection is outside. */
export class NativeVehicleMotion {
 constructor(profile,definition,yaw=0){this.profile=profile;this.definition=definition;this.velocity={x:-sin(yaw),y:0,z:-cos(yaw)};this.strafe=0;this.bank=0;this.pitch=0;this.roll=0;this.yaw=yaw&65535;this.control={};}
 snapshot(){return {velocity:copy(this.velocity),strafe:this.strafe,bank:this.bank,pitch:this.pitch,roll:this.roll,yaw:this.yaw,control:copy(this.control)};}
 restore(s){Object.assign(this,structuredClone(s));}
 advanceControls(control,{floorNormal}={}){this.control={...control};const p=this.profile,c=control;
  this.strafe=mul(this.strafe,.9);const left=c.left||c.strafeLeft,right=c.right||c.strafeRight;
  if(left!==right)this.strafe=f(Math.max(-p.maxstrafe,Math.min(p.maxstrafe,add(this.strafe,right?.1:-.1))));
  this.bank=mul(this.bank,.9);if(c.left!==c.right)this.bank=f(Math.max(-1,Math.min(1,add(this.bank,c.right?.1:-.1))));
  let factor=f(.95);if(c.forward!==c.backward)factor=c.forward?f(f(p.acceleration+1)*.949999988079071):f(.949999988079071/f(p.acceleration+1));
  //The native runtime sets x87 PC24; preserve basic-operation order as well as stores.
  let x=this.velocity.x,z=this.velocity.z;
  if(floorNormal){const length=f(Math.sqrt(f(f(floorNormal.z*floorNormal.z)+f(floorNormal.x*floorNormal.x)))),scale=f((length>1e-5?(length<.2?f(.2/length):1):length)*.4);x=f(x+f(floorNormal.x*scale));z=f(z+f(floorNormal.z*scale));}
  else{x=f(x-mul(sin(this.yaw),.1));z=f(z-mul(cos(this.yaw),.1));}
  this.velocity.x=f(x*factor);this.velocity.y=f(this.velocity.y*factor);this.velocity.z=f(f(z)*factor);
  const v=this.velocity,length=f(Math.sqrt(f(f(f(v.z*v.z)+f(v.x*v.x))+f(v.y*v.y))));
  if(length<.1)this.velocity={x:-sin(this.yaw),y:0,z:-cos(this.yaw)};
  else if(length<p.minspeed||length>p.maxspeed){const scale=f((length<p.minspeed?p.minspeed:p.maxspeed)/length);for(const k of ['x','y','z'])this.velocity[k]=f(this.velocity[k]*scale);}
 }
 displacement({airTicks=0,slopeRise=0}={}){const p=this.profile,v=this.velocity,length=f(Math.sqrt(f(f(f(v.x*v.x)+f(v.y*v.y))+f(v.z*v.z)))),reciprocal=length?f(1/length):0,side={x:f(v.z*reciprocal),y:f(v.y*reciprocal),z:f(-v.x*reciprocal)};
  const velocityScale=f(p.vspeed*3),strafeScale=f(p.hspeed*this.strafe),turnScale=mul(this.strafe,.02);
  const delta={};for(const k of ['x','y','z']){delta[k]=f(f(v[k]*velocityScale)+f(side[k]*strafeScale));v[k]=f(v[k]+f(side[k]*turnScale));}
  if(airTicks)delta.y=Math.min(slopeRise,Number(this.definition['jump.height']??5));
  const desired=-32768-Math.trunc(f(f(Math.atan2(delta.x,delta.z)*65536)*-.15915493866300567));this.yaw=Math.trunc(f(this.yaw+mul(short(desired-this.yaw),.02)))&65535;
  const rotate=Math.trunc(Number(this.definition['object.rotate.z']??10)*DEG_TO_UNITS),strafe=Math.trunc(Number(this.definition['object.strafe.z']??5)*DEG_TO_UNITS);
  const a=short(Math.trunc(f(rotate*this.bank))),b=short(Math.trunc(f(strafe*f(this.strafe/p.maxstrafe))));this.roll=a*b>0?(a<0?Math.min(a,b):Math.max(a,b)):short(a+b);
  return delta;
 }
 banking(normal={x:0,y:1,z:0}){const banking=Number(this.definition.banking??0);if(!banking){this.pitch=0;return;}
  //00469c50 uses the live PC24 precision for each basic x87 operation.
  const side=16384-this.yaw,slope=-f(f(f(cos(side)*normal.x)+f(sin(side)*normal.z))/normal.y);
  const desired=-Math.trunc(mul(f(Math.atan2(slope,1)*65536),.15915493866300567)),difference=short(desired-this.pitch);
  if(banking>=0)this.pitch=Math.trunc(f((this.pitch&65535)+f(difference*banking)))&65535;
  else {const maximum=Math.trunc(mul(-banking,182.04444444444445))&65535;this.pitch=(this.pitch+Math.max(-maximum,Math.min(maximum,difference)))&65535;}
 }
}
/** Scene adapter owns floor polygons, obstacle queries and object visibility.
 * floorAt(position,{objectMask:24,above:50,ignoreOwner}) returns native floor fields
 * {y,normal:{x,y,z},surfaceFlags,ownerFlags,object,objectDamage}.
 * sphereContacts(position,radius,{objectMask:21,ignoreOwner}) returns contacts.
 * Definitions/models are keyed by lower-case original object model id. */
export class NativeVehicles {
 constructor(player,placements,{models,definitions,difficulty=2,sceneId='',zones=()=>[],floorAt,sphereContacts,onObjectState,onSurface,onObstacle}={}){
  Object.assign(this,{player,difficulty,sceneId,zones,floorAt,sphereContacts,onObjectState,onSurface,onObstacle});this.coordinateZ=player.coordinateZ??1;this.records=[];this.active=null;this.lastDetach=null;this.pending=new Set();this.events=[];this.timer=0;this.heightOffset=0;this.countStopped=true;this.countValue=0;this.countBounces=0;this.countResults=false;this.countDownTicks=0;
  const get=(m,k)=>m instanceof Map?m.get(k):m?.[k];const heroModel={motions:[...player.motions.values()]};
  for(const placement of placements){if(!(placement.flags&0x2000))continue;const id=placement.model.toLowerCase(),model=get(models,id),text=get(definitions,id);if(!model||!text){this.pending.add(`vehicle assets ${id}`);continue;}
   const definition=typeof text==='string'?parseVehicleDefinition(text):text;
   this.records.push({id,sourceOffset:placement.sourceOffset,name:placement.name,flags:placement.flags,position:v3(placement.position),rotationRaw:[...placement.rotationRaw],scale:placement.scale??1,yawUnits:placement.rotationRaw[1]&65535,model,definition,profile:vehicleProfile(definition,difficulty),animation:new NativeVehicleAnimation(vehicleAnimationTable(definition,model)),heroAnimation:new NativeVehicleAnimation(vehicleAnimationTable(definition,heroModel,'denis'),{kind:'denis'}),dead:false,attached:false});
  }
  player.vehicles=this;
 }
 attach(id){const a=this.records.find(a=>a.sourceOffset===id||a.name===id);if(!a||a.dead||(a.flags&0x80000000))return false;
  this.active=a;this.events=[];this.lastDetach=null;a.attached=true;this.motion=new NativeVehicleMotion(a.profile,a.definition,a.yawUnits);this.player.position=copy(a.position);this.player.yawUnits=a.yawUnits;this.player.vehicle=a;
  //Only the player reset 00460600 (4609ba) clears the ride timer578de4; attaching keeps it.
  this.player.cameraLookActive=false;this.previousFloor=0;this.hadFloor=false;this.slopeRise=0;this.initial=true;this.control={};this.heightOffset=0;
  this.events.push({type:'vehicle-attach',vehicle:a});this.onObjectState?.(a,'attach');return true;
 }
 stepInactive(tick=this.player.tick){if(tick&3)return;for(const a of this.records)if(!a.attached&&!a.dead){a.animation.update({waiting:true});this.onObjectState?.(a,'update');}}
 /**00460600 clears the player attachment pointer without calling00469380.
  * attached is port bookkeeping, not an archived object flag. */
 resetTransientPlayerAttachment(){for(const a of this.records)a.attached=false;this.active=null;this.player.vehicle=null;this.motion=null;this.lastDetach=null;this.control={};this.timer=0;this.heightOffset=0;this.previousFloor=0;this.hadFloor=false;this.slopeRise=0;this.initial=false;}
 /**00443080 decrements the independent countdown before the script batch. The
  * compare is unsigned (44308d JC), so a negative vCountDown wraps and keeps counting. */
 stepCountdown(tick=this.player.tick){if(!(tick&3)){const ticks=this.countDownTicks>>>0;this.countDownTicks=ticks<4?0:(ticks-4)|0;}}
 resolve(command){const method=String(command.method).toLowerCase(),args=command.args||[];
  if(method==='vcountstart')return ()=>{if(!this.countStopped)throw new Error('Native vCountStart: already started');if(args[0]){this.countValue=0;this.countBounces=0;}this.countStopped=false;this.countValue=this.player.tick-this.countValue;return true;};
  if(method==='vcountstop')return ()=>{if(this.countStopped)throw new Error('Native vCountStop: not started');this.countValue=this.player.tick-this.countValue;this.countStopped=true;return true;};
  if(method==='vcountdown')return ()=>{this.countDownTicks=Math.imul(Math.trunc(Number(args[0])),125);this.countResults=true;return true;};
  if(method==='vcountresults')return ()=>{this.countResults=true;return true;};
 }
 get countElapsed(){return this.countStopped?this.countValue:this.player.tick-this.countValue;}
 get countRemaining(){return 7200-(this.countDownTicks||this.countElapsed);}
 detach(fatal=false,details={}){const a=this.active;if(!a)return;this.lastDetach={tick:this.player.tick,fatal,...structuredClone(details)};a.attached=false;a.flags|=0x80000000;a.dead=fatal;if(fatal){this.player.health=Math.max(0,this.player.health-100);this.player.enemyContactUntil=this.player.tick+999999;this.player.vehicleDeath=true;this.player.deathMode=2;this.player.pitchUnits=this.player.rollUnits=0;}
  this.onObjectState?.(a,fatal?'destroy':'leave');this.events.push({type:fatal?'vehicle-destroy':'vehicle-leave',vehicle:a,...this.lastDetach});this.active=null;this.player.vehicle=null;
  //Fatal paths only clear the attachment and set angel mode2.46a7b0's
  //ordinary fourth-tick animation graph selects DeathAni later that tick.
  if(!fatal)this.player.transition({target:a.heroAnimation.table[2].name,targetFrame:0,blend:a.heroAnimation.table[2].interpolation,multipliers:[0,0,0,0],rootScale:1});
 }
 snapshot(){return {lastDetach:structuredClone(this.lastDetach),countDownTicks:this.countDownTicks,countStopped:this.countStopped,countValue:this.countValue,countBounces:this.countBounces,countResults:this.countResults,activeId:this.active?.sourceOffset??null,timer:this.timer,heightOffset:this.heightOffset,previousFloor:this.previousFloor,hadFloor:this.hadFloor,slopeRise:this.slopeRise,initial:this.initial,control:structuredClone(this.control),motion:this.motion?.snapshot(),records:this.records.map(a=>({sourceOffset:a.sourceOffset,position:copy(a.position),yawUnits:a.yawUnits,flags:a.flags,dead:a.dead,attached:a.attached,animation:a.animation.snapshot(),heroAnimation:a.heroAnimation.snapshot()}))};}
 restore(s){const {records,motion,activeId,...fields}=s;this.countDownTicks=0;this.lastDetach=null;Object.assign(this,structuredClone(fields));for(const r of records){const a=this.records.find(a=>a.sourceOffset===r.sourceOffset);if(!a)continue;const {animation,heroAnimation,...state}=r;Object.assign(a,structuredClone(state));a.animation.restore(animation);a.heroAnimation.restore(heroAnimation);}
  this.active=this.records.find(a=>a.sourceOffset===activeId)||null;this.player.vehicle=this.active;if(this.active){this.motion=new NativeVehicleMotion(this.active.profile,this.active.definition,this.active.yawUnits);if(motion)this.motion.restore(motion);}}
 get visualState(){const a=this.active;if(!a)return null;return {position:copy(a.position),yawUnits:a.yawUnits,pitchUnits:this.motion.pitch,rollUnits:this.motion.roll,...a.animation.visualState(this.player.drawPhase)};}
 syncPlayerAnimation(){const p=this.player,a=this.active.heroAnimation,t=a.table;p.sourceAnimation=t[a.sourceSlot].name;p.animation=t[a.targetSlot].name;p.sourceFrame=a.sourceFrame;p.targetFrame=a.targetFrame;p.blendFrames=a.blendFrames;p.blendProgress=a.blendProgress;p.rootScale=1;}
 /**468e00 then469380, after the floor pass. Also runs on the very
  * tick45f4b0 acquires a ride; body-callback acquisition is later and skips it. */
 advanceMovement(){const p=this.player,a=this.active;if(!a)return false;const d=a.definition;
  const delta=this.motion.displacement({airTicks:p.airFrames,slopeRise:this.slopeRise});p.position.x=f(p.position.x+delta.x);p.position.y=f(p.position.y+delta.y);p.position.z=f(p.position.z+delta.z*this.coordinateZ);p.yawUnits=this.motion.yaw;
  a.position=copy(p.position);a.yawUnits=p.yawUnits;
  //46a7b0 runs the push probe/audio between468e00 displacement and469380
  //obstacle handling, even while an attachment suppresses ordinary body tests.
  p.actionAudio?.probePush(p.position);
  const radius=Number(d['collide.rad']??0),center={...p.position,y:p.position.y+(this.sceneId==='level.03'?-2:2)*radius};
  if(d['collide.mesh'])this.pending.add('vehicle mesh collision mask21');
  else if(!this.sphereContacts)this.pending.add('vehicle obstacle sphere mask21');
  else {const contacts=this.sphereContacts(center,radius,{objectMask:21,ignoreOwner:a.sourceOffset,limit:128})||[];
   if(contacts.length){for(const item of contacts)this.onObstacle?.(item);this.detach(true,{reason:'obstacle',center,radius,contacts:contacts.map(item=>({sourceOffset:item.sourceOffset,name:item.name,faceIndex:item.faceIndex,type:item.type}))});return false;}}
  return true;
 }
 finishBoarding({normal={x:0,y:1,z:0}}={}){if(this.active){
   this.motion.yaw=this.player.yawUnits;this.motion.banking({...normal,z:normal.z*this.coordinateZ});
   this.onObjectState?.(this.active,'update');
  }this.finish();
 }
 /**4681e0 quarter tail, shared by existing rides and same-tick boarding. */
 advanceQuarter({floorHeight=null,material=0}={}){const p=this.player,a=this.active;if(!a)return;
  this.motion.yaw=p.yawUnits;
  this.control=controls(p.sampledFlags);if(this.initial)this.slopeRise=0;else if(!p.airFrames)this.slopeRise=!this.hadFloor||floorHeight===null?0:Math.max(0,f((floorHeight-this.previousFloor)*.25));this.hadFloor=floorHeight!==null;this.previousFloor=floorHeight??0;
  //467ce0 and4681e0 independently test the same current player base point.
  //Keep sampled flags intact: this suppresses the attached vehicle action only.
  if(this.control.fire)this.control.fire=nativeVehicleFireAllowed(p.position,this.zones());
  const animationInput={water:material===2,grounded:p.airFrames<4,speedup:this.control.forward,slowdown:this.control.backward,fire:this.control.fire,initial:this.initial};
  //The hero reads the object's old row, even when their animation slots differ.
  a.heroAnimation.update({...animationInput,fireEligible:!!a.animation.table[a.animation.state].fire});a.animation.update(animationInput);this.syncPlayerAnimation();this.motion.advanceControls(this.control);this.initial=false;
 }
 finish(){this.player.events.push(...this.events);return true;}
 update(input={},{playerTick=false,beforeControls,afterMovement}={}){const p=this.player,a=this.active;if(!a)return false;
  //Active riding is a branch of46a7b0, sharing its local phase and tail.
  if(!playerTick){p.update(input);return true;}
  this.events=[];p.events=[];p.previousPosition=copy(p.position);const tick=p.tick,sub=p.phase,q=sub/4,c=this.control,d=a.definition,profile=a.profile;
  if(p.health<=0){p.actionAudio?.probePush(p.position);this.detach(true,{reason:'health'});return this.finish();}
  const {turn,forward,strafe}=p.cachedControls;
  p.yawUnits=(p.yawUnits+turn)&65535;this.motion.yaw=p.yawUnits;
  const ss=sin(p.yawUnits),cc=cos(p.yawUnits);p.position.x=f(p.position.x-ss*forward-cc*strafe);p.position.z=f(p.position.z-(cc*forward-ss*strafe)*this.coordinateZ);
  const source=p.motions.get(p.sourceAnimation),target=p.motions.get(p.animation),blend=p.blendFrames?(p.blendProgress+q)/p.blendFrames:q;
  const rootA=sampleRootMotion(source,p.sourceFrame+(p.blendFrames?q:0)),rootB=sampleRootMotion(target,p.targetFrame+(p.blendFrames?q:0)),root=rootA.map((v,i)=>(v+(rootB[i]-v)*blend)/4);
  if(p.iceInertiaActive){const offset=p.blendFrames?q:0,weight=p.blendFrames?f(f(p.blendProgress+q)/p.blendFrames):q;root[2]=applyIceBodyRoot(p,p.position,nativeDeathRootSample(source,p.sourceFrame+offset,target,p.targetFrame+offset,weight));}
  else{
  clearIceInertia(p);
  p.position.x=f(p.position.x+cc*root[0]+ss*root[1]);p.position.y=f(p.position.y+root[2]);p.position.z=f(p.position.z+(cc*root[1]-ss*root[0])*this.coordinateZ);
  }
  if(root[2]>0)p.descending=false;else if(!p.descending){p.verticalVelocity=root[2];p.descending=true;}
  if(p.noGravity?.has(p.animation))clearIceInertia(p);
  const preGravityPosition=copy(p.position),floorVelocity=p.verticalVelocity,query={...p.position,y:p.position.y-this.heightOffset};const floor=this.floorAt?.(query,{objectMask:24,above:50,ignoreOwner:a.sourceOffset});
  if(!this.floorAt)this.pending.add('vehicle native floor query mask24');
  p.fallRecovery?.update({position:query,floorFound:!!floor});
  const h=Number.isFinite(floor?.y??floor?.height)?f((floor.y??floor.height)+this.heightOffset):null,material=((floor?.surfaceFlags||0)&0x3c)>>>2;
  p.grounded=h!==null&&p.position.y<=h+10;p.floorHeight=h;p.surfaceMaterial=material;
  p.floorPlane=p.noGravity?.has(p.animation)?[0,0,0,0]:floor?floor.plane:[0,1,0,65536];p.surfaceFlags=floor?.surfaceFlags??0;
  if(h!==null){if(p.position.y<=h+1){p.position.y=h;p.verticalVelocity=0;}else if(p.descending){p.position.y=f(Math.max(h,p.position.y+p.verticalVelocity));p.verticalVelocity=f(p.verticalVelocity-profile.gravity);}}
  else if(p.descending){p.position.y=f(p.position.y+p.verticalVelocity);p.verticalVelocity=f(p.verticalVelocity-profile.gravity);}
  p.recordFloorInput?.({floorHeight:h,floorQueryFound:!!floor,normal:floor?.normal,surfaceFlags:floor?.surfaceFlags??0},{preGravityPosition,velocity:floorVelocity,noGravity:p.noGravity?.has(p.animation)});
  const waterEffects=()=>{p.waterEffects?.floor({position:p.position,preGravityPosition,surfaceFlags:floor?.surfaceFlags},tick);p.waterEffects?.step(p.position,tick);};
  const unsafeSurface=p.grounded&&![2,3].includes(material);
  //The native floor tail still updates/clears inertia after a fatal detach.
  //Ordinary production onSurface owns this same floor state viaPlayerEffects.
  if(unsafeSurface||!this.onSurface){finishIceFloor(p,{found:h!==null});if(!p.noGravity?.has(p.animation)){p.surfaceAnimationMaterial=h!==null?material:0;p.surfaceGrounded=p.grounded;}}
  if(unsafeSurface){const safe=!!(floor?.ownerFlags&0x4000);this.detach(!safe,{reason:'surface',material,owner:floor?.object??null,ownerFlags:floor?.ownerFlags??0});waterEffects();p.actionAudio?.probePush(p.position);return this.finish();}
  this.onSurface?.({...floor,floorHeight:h,position:p.position,grounded:p.grounded});
  waterEffects(); //4689f0 runs before vehicle displacement and469380 overlap.
  //468e00 uses the previous sample of566c74;45d6f0 updates it later on
  //the local wrap. It is not a per-physics-tick fall duration.
  if(!this.advanceMovement())return this.finish();

  //46a7b0's common Turn180 tail follows468e00/469380, and precedes
  //the quarter input/animation calls. The proxy pose above retains the yaw
  //written by468e00; following control/banking uses the updated hero yaw.
  if(afterMovement)afterMovement();else p.advanceTurnAround();
  this.motion.yaw=p.yawUnits;
  if(this.sceneId!=='bonus.26')this.timer++;
  if(p.quarterStep){
   //Public update delegates to NativePlayer. Direct internal callers without
   //a callback still run its sampler, with no external pickup/checkpoint hooks.
   if(beforeControls)beforeControls();else p.sampleQuarterInput(input,{},tick);
   this.advanceQuarter({floorHeight:h,material});
  }
  if(this.sceneId==='level.03')this.heightOffset=f(this.control.backward?this.heightOffset-.25:Math.min(0,this.heightOffset+.25));
  const normal=floor?.normal||(floor?.plane?{x:floor.plane[0],y:floor.plane[1],z:floor.plane[2]}:{x:0,y:1,z:0});this.motion.banking({...normal,z:normal.z*this.coordinateZ});
  this.onObjectState?.(a,'update');p.frame=p.sourceFrame+q;return this.finish();
 }
}
