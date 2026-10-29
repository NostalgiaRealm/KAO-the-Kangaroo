/**Two singleton presentation records:41aff0 life award and41b080 random
 * result. These are independent of pooled class15 pickup sparkles. */
const f=Math.fround,vector=p=>Array.isArray(p)?p:[p.x,p.y,p.z];
export const PICKUP_BILLBOARD_TYPES=Object.freeze([0,1,4,6]);
const billboard=type=>PICKUP_BILLBOARD_TYPES.includes(type);
/**419de0: global animation clock, integer quarter-frame interpolation. */
export function nativeBonusModelFrame(tick,frameCount){
 if(!Number.isInteger(frameCount)||frameCount<=0)throw new RangeError('Bonus motion requires a positive frame count');
 const sourceFrame=(tick>>>2)%frameCount;return{sourceFrame,targetFrame:(sourceFrame+1)%frameCount,weight:0};
}
function alpha(age,ramp,holdEnd,lifetime){return age<ramp?Math.trunc(age*255/ramp):age<holdEnd?255:Math.trunc((lifetime-age)*255/ramp);}
export function nativePickupPopupState(kind,record,tick){
 const life=kind==='life';if(!life&&kind!=='random')throw new TypeError('Unknown pickup popup');
 const age=((tick>>>0)-(record.startTick>>>0))>>>0,lifetime=life?125:250;
 if(!record.active||age>lifetime)return null;
 const computedAlpha=life?alpha(age,31,94,125):alpha(age,62,188,250),type=life?2:record.type;
 const sprite=billboard(type),drawAlpha=life||sprite?255:computedAlpha;
 //Original PC24: each double-constant multiply, sum, then baseY addition.
 const position=[record.position[0],f(f(f(age*.3)+f(age*age*.002))+record.position[1]),record.position[2]];
 return{kind,type,age,position,computedAlpha,drawAlpha,billboard:sprite,
  blendMode:(life?computedAlpha:drawAlpha)===255?0:2,
  depthWrite:life?undefined:drawAlpha===255,stencil:type===12&&drawAlpha!==255,
  scale:type===9||type===10||type===12?.25:.5,modelSource:`bonus/${type===12?'8-hurt':`${type}-avail`}/output.bin`,
  //419de0 truncates (tick&3)*.25 to an integer before calling4136d0.
  frame:tick>>>2,weight:0};
}
export class NativePickupPopups{
 constructor(){this.tick=0;this.life={active:false,startTick:0,position:[0,0,0]};this.random={active:false,startTick:0,position:[0,0,0],type:0};}
 awardLife(coins,position,tick=this.tick){if((coins>>>0)%50!==0)return false;this.life={active:true,startTick:tick>>>0,position:vector(position).map(f)};return true;}
 revealRandom(type,position,tick=this.tick){if(!Number.isInteger(type)||type<0||type>10)throw new RangeError('Random pickup result must be0..10');this.random={active:true,startTick:tick>>>0,position:vector(position).map(f),type:type===8?12:type};}
 update(tick){this.tick=tick>>>0;for(const [record,lifetime]of[[this.life,125],[this.random,250]])if(record.active&&((this.tick-record.startTick)>>>0)>lifetime)record.active=false;}
 stateAt(tick=this.tick){return{life:nativePickupPopupState('life',this.life,tick),random:nativePickupPopupState('random',this.random,tick)};}
 reset(){this.life.active=false;this.random.active=false;}
 capture(){return structuredClone({tick:this.tick,life:this.life,random:this.random});}
 restore(snapshot,{mode='replay',reset=false}={}){if(mode==='native-world'){if(reset)this.reset();return;}if(snapshot)Object.assign(this,structuredClone(snapshot));}
}
