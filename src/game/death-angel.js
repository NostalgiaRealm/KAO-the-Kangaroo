import {advanceIceInertia,applyIceBodyRoot,clearIceInertia} from './player-ice.js';
const f=Math.fround,point=p=>[p.x,p.y,p.z],object=p=>({x:p[0],y:p[1],z:p[2]});
const sine=q=>!(q&2047)?[0,1,0,-1][(q>>>11)&3]:f(Math.sin((q&8191)*.0007669904152862728));
const wrap=(frame,count,start)=>frame<count?frame:(frame-start)%(count-start)+start;
function sample(motion,frame){const count=motion.frameCount,index=Math.floor(frame)%count,next=(index+1)%count,t=f(frame-Math.floor(frame)),a=motion.rootMotion[index],b=motion.rootMotion[next];return a.map((v,k)=>f(f(f(b[k]-v)*t)+v));}
/**414910 retains two independent key samples before blending; raw motion
 * displacements convert to native controller axes(-X,Z,-Y). */
export function nativeDeathRootSample(source,sourceFrame,target,targetFrame,weight){
 const a=sample(source,sourceFrame),b=sample(target,targetFrame),raw=a.map((v,k)=>f(f(f(b[k]-v)*f(weight))+v));return [-raw[0],raw[2],-raw[1]];
}
/**4695f0 tests this raw integer fade before applying hurt opacity. */
export function nativePlayerBodyFade({deathTicks=0,deathFrames=41}={}){
 const limit=(deathFrames*12-12)>>>0;
 return !deathTicks?255:deathTicks<limit?Math.trunc(((limit*255-deathTicks*255)>>>0)/limit):0;
}
/**4695f0: hurt opacity has a70% middle plateau. Both ends ramp over one
 * NoHurtTime interval; the complete immunity interval is four times as long. */
export function nativePlayerOpacity({tick=0,lastDamageTick=-248,noHurtTime=62,deathTicks=0,deathFrames=41,deathMode=0,active=false}){
 const elapsed=(tick-lastDamageTick)>>>0,duration=(noHurtTime*4)>>>0,quarter=duration>>>2;let hurt=1;
 if(elapsed<=duration){let ratio=1;if(quarter&&elapsed<quarter)ratio=f(elapsed/quarter);else if(quarter&&duration-quarter<elapsed)ratio=f((duration-elapsed)/quarter);hurt=f(1-f(ratio*.3));}
 const body=nativePlayerBodyFade({deathTicks,deathFrames});
 return {heroAlpha:deathMode?0:Math.trunc(f((body&255)*hurt))&255,angelAlpha:!active?0:deathMode===2?128:Math.trunc(f(Math.min(deathTicks,128)*hurt))&255,hurt};
}
function move(position,root,yaw,scale,coordinateZ){const q=(yaw&65535)>>>3,s=sine(q),c=sine(q+2048),[x,y,z]=root,raw=point(position);raw[2]=f(raw[2]*coordinateZ);
 //4644c0 multiplies each rotated term by1/4 before summing on the angel
 //branch. scale is applied before rotation only on the ordinary body branch.
 return object([f(raw[0]-f(f(f(c*x)*scale)+f(f(s*z)*scale))),f(raw[1]+f(y*scale)),f(f(raw[2]-f(f(f(c*z)*scale)-f(f(s*x)*scale)))*coordinateZ)]);
}
/** Ordinary dead-body4644c0 remains active until the angel takes over.
 * The caller owns other displacement, gravity and floor handling. */
export function advanceDeadBodyRoot(player,phase=player.phase){
 const q=phase*.25,source=player.motions.get(player.sourceAnimation),target=player.motions.get(player.animation);
 const blend=player.blendFrames?f(f(player.blendProgress+q)/player.blendFrames):q;
 const root=nativeDeathRootSample(source,player.sourceFrame+(player.blendFrames?q:0),target,player.targetFrame+(player.blendFrames?q:0),blend),scale=f(player.rootScale*.25),scaled=root.map(v=>f(v*scale));
 if(scaled[1]>0)player.descending=false;else{if(!player.descending)player.verticalVelocity=scaled[1];player.descending=true;}
 if(player.iceInertiaActive)applyIceBodyRoot(player,player.position,root);
 else{clearIceInertia(player);player.position=move(player.position,scaled,player.yawUnits,1,player.coordinateZ??1);}return player.position;
}
/** Separate saved-pose controller, not a particle group. Hooks receive the
 * pre-update logical tick: beforePlayerTick, player.update, afterPlayerTick.
 * Native reset clears activation/mode but leaves old pose/frame storage. */
export class NativeDeathAngel {
 constructor(player,model,{sounds,soundId='angel',advanceBodyRoot=true,deferSound=false}={}){
  if(!model?.motions?.[0]?.rootMotion)throw new Error('Original angel model/root motion is required');
  this.player=player;this.model=model;this.motion=model.motions[0];this.sounds=sounds;this.soundId=soundId;this.advanceBodyRoot=advanceBodyRoot;this.deferSound=deferSound;
  this.coordinateZ=player.coordinateZ??1;this.loopStart=Number(player.config.AngelLoopStart);this.cameraRotTime=Number(player.config.AngelCameraRotTime);
  this.deathFrames=player.motions.get(String(player.config.DeathAni).toLowerCase()).frameCount;
  if(!(this.loopStart>=0&&this.loopStart<this.motion.frameCount&&this.cameraRotTime>0))throw new Error('Original angel animation configuration is required');
  this.active=false;this.frame=0;this.position={x:0,y:0,z:0};this.angles=[0,0,0];this.quarter=0;this.lastTick=player.tick;this.presentation={heroAlpha:255,angelAlpha:0};
 }
 get mode(){return this.player.deathMode||0;}
 get cameraPosition(){return this.active?{...this.position}:null;}
 get cameraAngleUnits(){const ticks=this.player.deathTicks||0,limit=this.cameraRotTime*4;return ticks>limit?32768:Math.trunc(((ticks<<15)>>>0)/limit)&65535;}
 reset(){this.active=false;this.player.deathMode=0;this.quarter=0;this.lastTick=this.player.tick;this.presentation={heroAlpha:255,angelAlpha:0};}
 beforePlayerTick(tick=this.player.tick){
  if(this.active){advanceIceInertia(this.player);const q=this.player.phase*.25,weight=this.player.blendFrames?f(f(this.player.blendProgress+q)/this.player.blendFrames):q;const a=wrap(this.frame,this.motion.frameCount,this.loopStart),b=wrap(this.frame+1,this.motion.frameCount,this.loopStart),root=nativeDeathRootSample(this.motion,a,this.motion,b,weight);this.position=move(this.position,root,this.player.yawUnits,.25,this.coordinateZ);}
  else if(this.advanceBodyRoot&&this.player.health<=0)advanceDeadBodyRoot(this.player);
 }
 afterPlayerTick(tick=this.player.tick-1){
  const p=this.player;if(p.quarterStep){
   if(this.active)this.frame=(this.frame+1)>>>0;
   else if(this.mode===2||this.deathFrames*4<=p.deathTicks){this.active=true;this.frame=this.mode===2?this.loopStart:0;this.position=object(point(p.position).map(f));this.angles=[p.pitchUnits||0,p.yawUnits&65535,p.rollUnits||0];}
  }
  this.lastTick=tick;this.quarter=p.phase;this.presentation=nativePlayerOpacity({tick,lastDamageTick:p.lastDamageTick??-(p.config.NoHurtTime??62)*4,noHurtTime:p.config.NoHurtTime??62,deathTicks:p.deathTicks,deathFrames:this.deathFrames,deathMode:this.mode,active:this.active});
  //4695f0 calls the observer whenever active, even if opacity becomes zero.
  //Its nonzero blend duration selects the NEXT frame for sound cue matching.
  if(!this.deferSound)this.scheduleSound(tick);
  return this.visualState;
 }
 scheduleSound(tick=this.lastTick){
  if(this.active){const state=this.visualState;this.sounds?.animation(this.soundId,this.model,{source:this.motion.name,sourceFrame:state.frame,target:this.motion.name,targetFrame:state.nextFrame,blendFrames:4,position:this.position},tick,{near:0,far:100000});}
 }
 get visualState(){if(this.player.retryDraw?.deathAngel)return structuredClone(this.player.retryDraw.deathAngel);return {...this.presentation,heroShadowVisible:!!this.presentation.heroAlpha&&!(this.active&&this.presentation.angelAlpha),active:this.active,position:{...this.position},yawUnits:this.angles[1],frame:wrap(this.frame,this.motion.frameCount,this.loopStart),nextFrame:wrap(this.frame+1,this.motion.frameCount,this.loopStart),weight:this.quarter*.25};}
 capture(){return structuredClone({active:this.active,frame:this.frame,position:this.position,angles:this.angles,quarter:this.quarter,lastTick:this.lastTick,presentation:this.presentation,mode:this.mode});}
 restore(s){const {mode,...state}=structuredClone(s);Object.assign(this,state);this.player.deathMode=mode;}
}
