/** Original unattached movement modes1(ice) and3(steep ground).
 * Source0046a7b0 mode selection,004681e0 controls,00468e00 movement.
 * The same arithmetic kernel serves attached vehicles; no rideable is invented. */
import {NativeVehicleMotion} from './vehicles.js';
const f=Math.fround,copy=p=>({...p});
const PROFILE={minspeed:f(.3),maxspeed:3,maxstrafe:1,vspeed:1,hspeed:1,acceleration:f(.02)};
export class NativePlayerSliding {
 constructor(player,{onParticle}={}){this.player=player;this.onParticle=onParticle;player.sliding=this;this.reset();}
 reset(){this.mode=0;this.steepFrames=0;this.previousSample=copy(this.player.position);this.normal={x:0,y:1,z:0};this.floorPresent=false;this.material=0;this.normalModeReady=true;this.exitAnimation=null;this.motion=new NativeVehicleMotion(PROFILE,{},this.player.yawUnits);}
 snapshot(){return {mode:this.mode,steepFrames:this.steepFrames,previousSample:copy(this.previousSample),normal:copy(this.normal),floorPresent:this.floorPresent,material:this.material,normalModeReady:this.normalModeReady,exitAnimation:this.exitAnimation,motion:this.motion.snapshot()};}
 restore(s){const {motion,...fields}=s;Object.assign(this,structuredClone(fields));this.motion.restore(motion);}
 /** Called after original floor/gravity result, before body narrowphase. */
 beforeCollision(position,{floorHeight,normal,surfaceFlags=0}){const p=this.player,z=p.coordinateZ;
  this.floorPresent=Number.isFinite(floorHeight);this.normal=normal?{...normal,z:normal.z*z}:{x:0,y:1,z:0};
  this.material=this.floorPresent?(surfaceFlags&0x3c)>>>2:p.animation===String(p.config.SnowbordAni).toLowerCase()?5:0;
  if(!this.mode||p.health<=0)return position;
  if(this.material!==5){for(const k of ['x','y','z'])position[k]=f(position[k]+this.normal[k]*(k==='z'?z:1));p.multipliers=[0,0,0,0];return position;}
  this.motion.yaw=p.yawUnits;const delta=this.motion.displacement();
  for(const k of ['x','y','z'])position[k]=f(position[k]+delta[k]*(k==='z'?z:1));p.yawUnits=this.motion.yaw;
  this.motion.roll=Math.trunc(f(this.motion.strafe*2000));return position;
 }
 /** After sampling inputs, returns true when source mode owns frame ticking. */
 advance(){const p=this.player,old=this.mode,n=this.normal,stationary=Math.hypot(p.position.x-this.previousSample.x,p.position.y-this.previousSample.y,p.position.z-this.previousSample.z)<1;
  this.previousSample=copy(p.position);
  if(p.airFrames>9||n.y>=.8)this.steepFrames=0;else this.steepFrames++;
  if((!old&&this.material===5&&p.grounded)||(old&&this.material===5))this.mode=1;
  else this.mode=this.steepFrames>=16&&!stationary&&p.grounded?3:0;
  p.effectEmitters?.movement(old,this.mode);
  if(this.mode){this.exitAnimation=this.mode===1?String(this.floorPresent?p.config.PainFAni:p.config.FallAni).toLowerCase():String(p.config.StopAnim).toLowerCase();
   const snow=String(p.config.SnowbordAni).toLowerCase(),pain=[p.config.PainFAni,p.config.PainBAni].map(s=>String(s).toLowerCase()),death=String(p.config.DeathAni).toLowerCase();
   const atEnd=p.targetFrame===p.motions.get(p.animation).frameCount-1;
   if(p.animation!==snow&&(!pain.includes(p.animation)||atEnd)&&p.animation!==death){
    this.motion.velocity={x:f(n.x+n.x),y:0,z:f(n.z+n.z)};this.motion.bank=this.motion.strafe=this.motion.roll=0;this.normalModeReady=false;
    p.transition({target:snow,targetFrame:0,blend:0,multipliers:[.5,.5,0,1],rootScale:p.rootScale,edgeCatchAllowed:false});
   }
   const flags=p.sampledFlags;this.motion.yaw=p.yawUnits;this.motion.advanceControls({forward:flags.has('FORW'),backward:flags.has('BACK'),left:flags.has('TRNL'),right:flags.has('TRNR'),strafeLeft:flags.has('STRL'),strafeRight:flags.has('STRR')},{floorNormal:n});
   p.sourceFrame=(p.sourceFrame+1)%p.motions.get(p.sourceAnimation).frameCount;p.targetFrame=(p.targetFrame+1)%p.motions.get(p.animation).frameCount;
  }else if(!this.normalModeReady&&!p.blendFrames){this.motion.pitch=this.motion.roll=0;this.normalModeReady=true;
   p.transition({target:this.exitAnimation,targetFrame:0,blend:10,multipliers:[0,0,0,0],rootScale:p.rootScale,edgeCatchAllowed:false});}
  if(!old&&this.mode)this.onParticle?.({type:'sliding-start',particleType:this.mode===1?42:18,position:copy(p.position)});
  else if(old&&!this.mode)this.onParticle?.({type:'sliding-stop'});
  return this.mode!==0;
 }
 get rollUnits(){return this.mode?this.motion.roll:0;}
}
