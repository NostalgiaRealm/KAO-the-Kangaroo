/** One persistent engine/prad voice, created by475bd0 and moved by477270.
 * Class10 contributes at the end of47dcc0, after mode1 target replacement.
 * No global particle slot, random draw or explicit volume change is involved. */
const f=Math.fround;
const nativePoint=(p,z)=>Array.isArray(p)?[f(p[0]),f(p[1]),f(p[2]*z)]:[f(p.x),f(p.y),f(p.z*z)];
const length=v=>f(Math.sqrt(f(f(f(v[2]*v[2])+f(v[1]*v[1]))+f(v[0]*v[0]))));
export function nativeElectricalContribution(origin,target,hero,{coordinateZ=-1}={}){
 const a=nativePoint(origin,coordinateZ),b=nativePoint(target,coordinateZ),h=nativePoint(hero,coordinateZ);
 const distance=length(a.map((n,k)=>f(n-b[k]))),center=a.map((n,k)=>f(f(n+b[k])*.5));
 if(!(length(h.map((n,k)=>f(n-center[k])))<f(distance+distance)))return null;
 return {origin:a,target:b,length:distance};
}

export class NativeParticleAmbientAudio {
 constructor({sounds,coordinateZ=-1,isBeamActive=()=>true,id='particle:electrical-ambience'}={}){
  this.sounds=sounds;this.coordinateZ=coordinateZ;this.isBeamActive=isBeamActive;this.id=id;
  this.position=[-65535,-65535,-65535];this.range=0;this.contributions=[];
 }
 preparedPosition(){return [this.position[0],this.position[1],f(this.position[2]*this.coordinateZ)];}
 /** Call at475bd0 startup, after any full-reset sound clear, before named
  * constructors. Range survives that reset; checkpoint load does not call it. */
 start(tick){
  this.position=[-65535,-65535,-65535];this.contributions=[];
  this.sounds?.play('engine/prad',tick,{id:this.id,position:this.preparedPosition(),near:this.range,far:f(this.range*1.5)});
 }
 beginRenderBatch(){this.contributions=[];}
 /** Call only from an actual class10 update, in shared slot order. The
  * scheduler owns visibility/suspension gates; a later scan would lose them. */
 collectBeam(beam,player){
  if(!player)return false;const item=nativeElectricalContribution(beam.origin,beam.target,player.position,{coordinateZ:this.coordinateZ});
  if(!item)return false;this.contributions.push({...item,id:beam.id});return true;
 }
 endRenderBatch(tick){
  const count=this.contributions.length;
  if(count){let sumLength=0;const sums=[0,0,0];
   for(const item of this.contributions)if(this.isBeamActive(item.id)){
    sumLength=f(sumLength+item.length);
    for(let k=0;k<3;k++)sums[k]=f(sums[k]+f(f(item.origin[k]+item.target[k])*.5));
   }
   // Native divides by appended count, including an owner removed after
   // contributing. It skips that owner's sums without changing denominator.
   const reciprocal=f(1/count);this.position=sums.map(n=>f(n*reciprocal));this.range=f(sumLength/count);
   if(this.range>8&&this.range<256)this.range=256;
  }else this.range=0;
  this.sounds?.move(this.id,this.preparedPosition(),tick,{near:f(this.range*.4),far:f(this.range*2.5)});
 }
 capture(){return structuredClone({position:this.position,range:this.range,contributions:this.contributions});}
 /** Component replay only. Native checkpoint load preserves the live voice
  * and these globals instead of restoring an old audio/particle snapshot. */
 restore(state){this.position=state.position.slice();this.range=state.range;this.contributions=structuredClone(state.contributions);}
 dispose(tick){this.sounds?.stop(this.id,tick);}
}
