/** Marked-edge acquisition00443ee0/00444010/00443710 and player catch004668c0.
 * Uses original per-edge flags, source polygon order and static/pushable owners. */
import {sampleRootMotion} from './player.js';
import {nativeMultiply} from './native-float.js';
const f=Math.fround,short=n=>(n<<16)>>16,axes=['x','y','z'];
const sin=y=>{const i=(y&65535)>>>3;return !(i&2047)?[0,1,0,-1][i>>>11]:f(Math.sin(i*.0007669904152862728));};
const cos=y=>sin(y+16384);
const native=(p,z)=>({x:p.x,y:p.y,z:p.z*z});
/** One original face. Vertices must be supplied in native winding/coordinates. */
export function nativeLedgeFace(vertices,type,query,yaw,radius,maxYawDelta=16384){
 if(!(type&0xf00))return null;
 for(const axis of axes)if(vertices.every(v=>v[axis]<f(query[axis]-radius))||vertices.every(v=>v[axis]>f(query[axis]+radius)))return null;
 for(let i=0;i<vertices.length;i++){
  if(!(type&(0x100<<i)))continue;const a=vertices[i],b=vertices[(i+1)%vertices.length],d=Object.fromEntries(axes.map(k=>[k,f(b[k]-a[k])]));
  const length=f(Math.sqrt(f(f(f(d.z*d.z)+f(d.y*d.y))+f(d.x*d.x))));if(!length)continue;
  const reciprocal=f(1/length),direction=Object.fromEntries(axes.map(k=>[k,f(d[k]*reciprocal)]));
  const dot=v=>f(f(f(v.z*direction.z)+f(v.y*direction.y))+f(v.x*direction.x));
  const along=f(dot(query)-dot(a));
  if(along<0||along>length)continue;
  const delta=Object.fromEntries(axes.map(k=>[k,f(f(query[k]-f(direction[k]*along))-a[k])]));
  if(f(f(f(delta.x*delta.x)+f(delta.y*delta.y))+f(delta.z*delta.z))>f(radius*radius))continue;
  const targetYaw=(Math.trunc(nativeMultiply(f(Math.atan2(d.x,d.z)*65536),.15915493866300567))-16384)&65535;
  if(Math.abs(short(targetYaw-yaw))>maxYawDelta)continue;
  return {position:Object.fromEntries(axes.map(k=>[k,f(f(direction[k]*along)+a[k])])),yawUnits:targetYaw,edge:i};
 }
 return null;
}
/** Prepared map polygons reverse native winding. Z reflection is independent
 * of winding; callers using a native-coordinate fixture can select either. */
export function nativeLedgeQuery(world,position,yaw,radius,{coordinateZ=-1,sourceWindingReversed=true}={}){
 const query=native(position,coordinateZ),seen=new Set();
 const candidates=world.nearby(position,radius,{objectMask:1}).filter(p=>!p.kind||p.kind==='static'||p.kind==='pushable').sort((a,b)=>
  Number(a.kind==='pushable')-Number(b.kind==='pushable')||(a.sourceOffset??0)-(b.sourceOffset??0)||(a.faceIndex??0)-(b.faceIndex??0));
 for(const item of candidates){const key=item.sourceOffset!==undefined?`${item.sourceOffset}:${item.faceIndex}`:item;if(seen.has(key))continue;seen.add(key);
  if(item.ownerBox&&axes.some(k=>!(item.ownerBox.min[k]<f(position[k]+radius)&&f(position[k]-radius)<item.ownerBox.max[k])))continue;
  const n=item.normal,plane=item.planeDistance??-(n.x*item.triangle.a.x+n.y*item.triangle.a.y+n.z*item.triangle.a.z);
  if(Math.abs(f(f(f(f(n.z*position.z)+f(n.y*position.y))+f(n.x*position.x))+plane))>radius)continue;
  let polygon=item.polygon||[item.triangle.a,item.triangle.b,item.triangle.c];if(sourceWindingReversed)polygon=[...polygon].reverse();
  const hit=nativeLedgeFace(polygon.map(p=>native(p,coordinateZ)),item.type||0,query,yaw,radius);
  if(hit)return {...hit,position:native(hit.position,coordinateZ),sourceOffset:item.sourceOffset,item};
 }
 return null;
}
export class NativePlayerLedge {
 constructor(player,{world,objects=world?.objectStates,sourceWindingReversed=true,query=nativeLedgeQuery}={}){Object.assign(this,{player,world,objects,sourceWindingReversed,query});this.owner=null;this.correction={x:0,y:0,z:0};player.ledge=this;}
 reset(){this.owner=null;this.correction={x:0,y:0,z:0};}
 snapshot(){return {owner:this.owner,correction:{...this.correction},edgeCatchAllowed:!!this.player.edgeCatchAllowed};}
 restore(s){this.owner=s.owner;this.correction={...s.correction};this.player.edgeCatchAllowed=!!s.edgeCatchAllowed;}
 get broken(){const o=this.owner===null?null:this.objects?.get(this.owner);return !!o&&(o.activatedTick>=0||!!(o.runtimeFlags&1));}
 applyCorrection(position){const p=this.player;if(!p.edgeCatchAllowed&&p.animation===String(p.config.EdgeCatchAni||'catch').toLowerCase()&&p.blendFrames)
  for(const k of axes)position[k]=f(position[k]+this.correction[k]);}
 tryCatch(){const p=this.player,c=p.config,z=p.coordinateZ;if(!p.edgeCatchAllowed||!p.descending||p.health<=0||p.vehicle)return false;
  const query={x:f(p.position.x-f(sin(p.yawUnits)*c.EdgeCatchZ)),y:f(p.position.y+c.EdgeCatchY),z:f(p.position.z-f(cos(p.yawUnits)*c.EdgeCatchZ)*z)};
  const hit=this.query(this.world,query,p.yawUnits,c.EdgeCatchDist,{coordinateZ:z,sourceWindingReversed:this.sourceWindingReversed});
  if(!hit||!(f(query.y+c.EdgeCatchMinY)<hit.position.y&&hit.position.y<f(query.y+c.EdgeCatchMaxY)))return false;
  const floor=this.world.floorAt(p.position,{above:50,objectMask:1});if(floor&&floor.y>f(query.y-c.EdgeCatchMinH))return false;
  for(const prefix of ['CDLoSphere','CDHiSphere'])if(this.world.sphereBlocked({...hit.position,y:f(hit.position.y+c[`${prefix}Y`])},c[`${prefix}Rad`],{objectMask:1}))return false;
  const count=c.EdgeCatchNumIFrames,source=p.motions.get(p.sourceAnimation),target=p.motions.get(String(c.EdgeCatchAni).toLowerCase());
  p.effectEmitters?.clearLava();
  p.yawUnits=hit.yawUnits;p.transition({target:target.name.toLowerCase(),targetFrame:0,blend:count,multipliers:[0,0,0,0],rootScale:1,edgeCatchAllowed:false});
  const predicted=native(query,z),s=sin(hit.yawUnits),co=cos(hit.yawUnits);
  for(let i=0;i<count;i++){const a=sampleRootMotion(source,p.sourceFrame+i+1),b=sampleRootMotion(target,i+1),weight=f(i/count),root=a.map((v,k)=>f(v+f(f(b[k]-v)*weight)));
   predicted.x=f(predicted.x-f(f(-root[0]*co)+f(-root[1]*s)));predicted.y=f(predicted.y+root[2]);predicted.z=f(predicted.z-f(f(-root[1]*co)-f(-root[0]*s)));}
  const destination=native(hit.position,z);this.correction=Object.fromEntries(axes.map(k=>[k,f(f(destination[k]-predicted[k])*f(.25/count))]));this.correction.z*=z;
  this.owner=hit.sourceOffset;p.events.push({type:'ledge-catch',sourceOffset:hit.sourceOffset,edge:hit.edge,tick:p.tick});return true;
 }
}
