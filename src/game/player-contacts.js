/** Original player contact callback00469ed0 (thunk00401604).
 * Body solver supplies native ordered contacts. Geometry is never inferred
 * from rendered proximity. Push acquisition is distinct from ledge grabbing. */
import {damagePlayer} from './pickups.js';
import {nativeSin,nativeCos} from './native-trig.js';
import {nativeAdd as add,nativeMultiply as mul} from './native-float.js';
const f=Math.fround,short=x=>(x<<16)>>16;
const native=(p,z)=>({x:p.x,y:p.y,z:p.z*z});
//46a044/46a175 read the native sine/cosine tables.
const sine=nativeSin,cosine=nativeCos;
export function nativeWallTurn(yaw,direction){const normalAngle=Math.trunc(mul(f(Math.atan2(direction.x,direction.z)*65536),.15915493866300567)) /*46a285: FPATAN, PC24 FMUL 65536 then FMUL*/,relative=short(normalAngle-yaw);
 let desired=yaw;if(relative>8192&&relative<16384)desired=normalAngle-16384;else if(relative>-16384&&relative<-8192)desired=normalAngle+16384;
 return (yaw+Math.max(-1024,Math.min(1024,short(desired-yaw))))&65535;}
/** Return native face-aligned yaw and push axis only when the player lies
 * strictly between positive and negative lateral vertex projections. */
export function nativePushAcquisition(player,item,position=player.position,coordinateZ=player.coordinateZ??1){const n=native(item.normal,coordinateZ),p=native(position,coordinateZ);
 const b=32768-Math.trunc(mul(f(Math.atan2(-n.z,n.x)*65536),-.15915493866300567)) /*469fb9-469fc7*/,yaw=(b-16384)&65535;
 if(Math.abs(short(yaw-player.yawUnits))>=4096)return null;
 const side=b+16384,c=cosine(side),s=-sine(side),offset=-add(f(p.x*c),f(p.z*s));let positive=false,negative=false;
 const vertices=item.polygon||[item.triangle.a,item.triangle.b,item.triangle.c];
 for(const vertex of vertices){const v=native(vertex,coordinateZ),distance=add(add(f(s*v.z),f(c*v.x)),offset);positive||=distance>0;negative||=distance<0;}
 if(!positive||!negative)return null;
 let dx=cosine(b),dz=-sine(b);if(Math.abs(dz)<.001){dx=dx>0?1:-1;dz=0;}else if(Math.abs(dx)<.001){dx=0;dz=dz>0?1:-1;}
 return {yawUnits:yaw,direction:[dx,0,dz*coordinateZ]};}
export class NativePlayerContacts {
 constructor(player,{objects,pushables,vehicles,activate,hurt,onDamageOwner,coordinateZ=player.coordinateZ??1}={}){Object.assign(this,{player,objects,pushables,vehicles,activate,hurt,onDamageOwner,coordinateZ});this.pending=new Set();this.events=[];player.pushables=pushables;}
 beforeMove(position){const p=this.player,push=this.pushables;this.suppressedOwner=null;p.pushBlocked=false;
  if(!push?.active){p.actionAudio?.updatePush();return;}
  const owner=this.objects?.get?.(push.active.id);if(owner&&(owner.runtimeFlags&1)){push.release();p.actionAudio?.updatePush();return;}
  p.pushBlocked=!!push.advance([position.x,position.y,position.z],{testOnly:true});
  p.actionAudio?.updatePush();
  if(!p.pushBlocked&&owner){this.suppressedOwner={owner,bit:owner.runtimeFlags&8};owner.runtimeFlags|=8;}
 }
 afterMove(){if(this.suppressedOwner){const {owner,bit}=this.suppressedOwner;owner.runtimeFlags=(owner.runtimeFlags&~8)|bit;this.suppressedOwner=null;}}
 process(contacts,{position=this.player.position,grounded=this.player.grounded,tick=this.player.tick}={}){
  const p=this.player,flags=p.sampledFlags||new Set();this.events=[];let vehicleCandidate=null,ceiling=false;
  for(const {item,direction,mode}of contacts){const id=item.sourceOffset,owner=this.objects?.get?.(id),ownerFlags=owner?.nativeFlags??owner?.flags??item.ownerFlags??0;
   if(mode===2)ceiling=true;
   const damage=owner?.damage||item.damage||((item.type&0x1000)?20:0);
   if(damage){const applied=this.hurt?this.hurt(damage,{tick,direction:32768}):damagePlayer(p,damage,{tick,direction:32768});
    if(applied){this.events.push({type:'contact-damage',sourceOffset:id,damage});if(owner?.hasAnimatedGeometry)this.onDamageOwner?.(owner);}}
   if(ownerFlags&0x8000){if(this.activate)this.activate(id,{tick,flags:0x8000,speed:1,spread:1,gravity:.2,rate:1});else this.pending.add('contact object activation');}
   if(mode===1){const pushable=item.kind==='pushable'||item.pushable===true;
    if(pushable&&owner&&!this.pushables?.active&&flags.has('FORW')&&grounded){const acquired=nativePushAcquisition(p,item,position,this.coordinateZ);
     if(acquired){if(!this.pushables)this.pending.add('push acquisition adapter');else if(this.pushables.begin(id,[position.x,position.y,position.z],acquired.direction)){
      p.yawUnits=acquired.yawUnits;p.pushStarted=true;p.pushBlocked=false;this.events.push({type:'push-acquired',sourceOffset:id,direction:acquired.direction});}}}
    else if(flags.has('TRNL')===flags.has('TRNR')&&!flags.has('TRNH')&&direction)p.yawUnits=nativeWallTurn(p.yawUnits,native(direction,this.coordinateZ));
   }
   // Last qualifying callback wins; caller attaches after body resolution.
   if(!p.vehicle&&p.phase===0&&(ownerFlags&0x2000)&&!(ownerFlags&0x80000000))vehicleCandidate=id;
  }
  return {ceiling,vehicleCandidate,events:this.events};
 }
}
