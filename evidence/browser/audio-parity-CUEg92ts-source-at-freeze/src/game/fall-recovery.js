/**45f4b0 abyss/underwater timer578d84. This is separate from health and
 * ordinary deathTicks:4485b0 fades at126..134 and retries after500. */
const f=Math.fround;
const point=p=>Array.isArray(p)?p:[p.x,p.y,p.z];
export function nativeSeaHeight(position,{enabled=false,active=true,height=0,tick=0}={}){
 if(!enabled||!active||!(point(position)[1]<height))return null;
 const q=(Math.imul(tick,25)&8191),sin=!(q&2047)?[0,1,0,-1][q>>>11]:f(Math.sin(q*.0007669904152862728));
 return f(f(sin*10)+height);
}
export function nativeFallCounter(counter,{position,floorFound,objects=[],attachedId=null,subframe=0,noGravity=false,sea={}}){
 if(subframe||noGravity)return counter;
 const p=point(position).map(f),water=nativeSeaHeight(p,sea);
 if(floorFound)return water!==null&&f(water-96)>p[1]?(counter+4)>>>0:0;
 // Native scans all three object arrays without visibility/collision filters.
 const support=objects.some(o=>o.id!==attachedId&&o.min[1]<p[1]&&o.min[0]<=f(p[0]+600)&&o.min[2]<=f(p[2]+600)&&f(p[0]-600)<=o.max[0]&&f(p[2]-600)<=o.max[2]);
 return !support||(water!==null&&p[1]<f(water-32))?(counter+4)>>>0:counter;
}
export class NativeFallRecovery {
 constructor(player,{objects=()=>[],sea={}}={}){this.player=player;this.objects=objects;this.sea=sea;player.fallRecovery=this;this.reset();}
 reset(){this.player.fallTicks=0;}
 update({position=this.player.position,floorFound=false,noGravity=false}={}){
  const p=this.player;if(p.phase||noGravity)return;
  p.fallTicks=nativeFallCounter(p.fallTicks,{position,floorFound,noGravity,objects:floorFound?[]:this.objects(),attachedId:p.vehicle?.sourceOffset??null,sea:{...this.sea,tick:p.tick}});
 }
}
