/** Input policy for the trusted playthrough harness, not game physics.
 * Reads successive visible player poses and returns ordinary keyboard keys.
 * No product object, saved state, or native movement field is modified. */
const short=n=>(Math.round(n)<<16)>>16;
const angle=(x,z)=>Math.atan2(-x,z)*32768/Math.PI;

export class ObservedSlideController {
 constructor(path,{lookahead=300,predictTicks=0,threshold=500,maxCrossTrack=240,maxSampleGap=32,startIndex=0,stopAtIndex=null,finishBox=null,finishRadius=8}={}){
  if(!Array.isArray(path)||path.length<2||path.some(p=>!Array.isArray(p)||p.length!==2||p.some(v=>!Number.isFinite(v))))throw Error('slide path must contain finite XZ pairs');
  this.path=path.map(p=>p.slice());this.lengths=[0];
  for(let i=1;i<path.length;i++){const d=Math.hypot(path[i][0]-path[i-1][0],path[i][1]-path[i-1][1]);if(!d)throw Error('slide path has a duplicate segment');this.lengths.push(this.lengths.at(-1)+d);}
  Object.assign(this,{lookahead,predictTicks,threshold,maxCrossTrack,maxSampleGap,stopAtIndex,finishBox,finishRadius});
  if(!Number.isInteger(startIndex)||startIndex<0||startIndex>=path.length-1)throw Error('slide startIndex is outside the route');
  this.index=startIndex;this.progress=this.lengths[startIndex];this.previous=null;this.motionHeading=null;
 }
 along(distance){let i=0;while(i<this.path.length-2&&this.lengths[i+1]<distance)i++;const t=Math.max(0,Math.min(1,(distance-this.lengths[i])/(this.lengths[i+1]-this.lengths[i]))),a=this.path[i],b=this.path[i+1];return[a[0]+t*(b[0]-a[0]),a[1]+t*(b[1]-a[1])];}
 update(s){
  let nearest=null;
  for(let i=this.index;i<Math.min(this.index+3,this.path.length-1);i++){
   const a=this.path[i],b=this.path[i+1],dx=b[0]-a[0],dz=b[1]-a[1],t=Math.max(0,Math.min(1,((s.x-a[0])*dx+(s.z-a[1])*dz)/(dx*dx+dz*dz)));
   const distance=Math.hypot(s.x-a[0]-t*dx,s.z-a[1]-t*dz);
   if(!nearest||distance<nearest.distance)nearest={index:i,progress:this.lengths[i]+t*(this.lengths[i+1]-this.lengths[i]),distance};
  }
  this.index=nearest.index;this.progress=Math.max(this.progress,nearest.progress);
  const target=this.along(this.progress+this.lookahead),desired=angle(target[0]-s.x,target[1]-s.z),sampleGap=this.previous?s.tick-this.previous.tick:0;
  const sliding=s.slidingMode===undefined?s.animation==='snowbord':s.slidingMode!==0;
  let heading=s.yawUnits,turnRate=0;
  if(sliding&&this.previous&&sampleGap>0){
   const dx=s.x-this.previous.x,dz=s.z-this.previous.z;
   if(Math.hypot(dx,dz)>.01){heading=angle(dx,dz);if(this.motionHeading!==null)turnRate=short(heading-this.motionHeading)/sampleGap;this.motionHeading=heading;}
  }
  const delta=short(desired-heading-turnRate*this.predictTicks),keys=[];
  const inside=this.finishBox&&['x','y','z'].every((k,i)=>s[k]>=this.finishBox.min[i]&&s[k]<=this.finishBox.max[i]);
  let reason=null;
  if(sampleGap<0)reason='simulation clock rewound';
  else if(sampleGap>this.maxSampleGap)reason='observation cadence exceeded limit';
  else if(nearest.distance>this.maxCrossTrack)reason='outside bounded chute corridor';
  else if(s.fallTicks>0)reason='native fall counter started';
  else if(this.stopAtIndex!==null&&this.index>=this.stopAtIndex)reason='section boundary reached';
  else if(inside)reason='inside requested finish volume';
  else if(!this.finishBox&&this.progress>=this.lengths.at(-1)-this.finishRadius&&Math.hypot(s.x-this.path.at(-1)[0],s.z-this.path.at(-1)[1])<this.finishRadius)reason='path endpoint reached';
  if(!reason){
   if(delta< -this.threshold)keys.push('ArrowLeft');if(delta>this.threshold)keys.push('ArrowRight');
   if(sliding)keys.push('ArrowDown');else if(Math.abs(delta)<4096)keys.push('ArrowUp');
  }
  this.previous={x:s.x,z:s.z,tick:s.tick};
  return{keys,done:!!reason,reason,index:this.index,progress:this.progress,crossTrack:nearest.distance,target,sliding,heading,turnRate,delta,sampleGap};
 }
}
