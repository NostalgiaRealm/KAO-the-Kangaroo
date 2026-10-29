/** Original466f50/4671c0/467550 support keys and cached local anchors.
 * Matrices/anchors use native coordinates; serialized identities are numeric.
 * Native460600 clears this state; only detached replay archives preserve it. */
import {keyQuaternion,nativeSlerp} from '../animation.js';
import {nativeSin,nativeCos} from './native-trig.js';
const f=Math.fround,identity=()=>[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1];
const product=(a,b)=>f(a*b),difference=(a,b,c,d)=>f(product(a,b)-product(c,d));

//42cbd0 stores the native row-vector product. Translation has its own order.
export function nativeSupportMultiply(a,b){const out=identity();
 for(let r=0;r<3;r++)for(let c=0;c<3;c++)out[r*4+c]=f(f(product(a[r*4+2],b[8+c])+product(a[r*4],b[c]))+product(a[r*4+1],b[4+c]));
 for(let c=0;c<3;c++)out[12+c]=f(f(f(product(a[12],b[c])+product(a[14],b[8+c]))+product(a[13],b[4+c]))+b[12+c]);
 return out;
}
export function nativeSupportPlacement(placement){let out=identity();out[0]=out[5]=out[10]=f(placement.scale??1);
 for(let n=0;n<3;n++){const angle=(placement.rotationRaw?.[n]??0)&65535;if(!angle)continue;const axis=[2,1,0][n],s=nativeSin(angle),c=nativeCos(angle),r=identity();
  if(axis===0){r[5]=c;r[6]=s;r[9]=-s;r[10]=c;}
  else if(axis===1){r[0]=c;r[2]=-s;r[8]=s;r[10]=c;}
  else{r[0]=c;r[1]=s;r[4]=-s;r[5]=c;}out=nativeSupportMultiply(out,r);
 }const p=placement.position??[0,0,0];out[12]=f(p[0]);out[13]=f(p[1]);out[14]=f(-p[2]);return out;
}
export function nativeSupportKeyMatrix(a,b=a,t=0){
 const [x,y,z,w]=t?nativeSlerp(keyQuaternion(a),keyQuaternion(b),t):keyQuaternion(a);
 const xx=f(x+x),yy=f(y+y),zz=f(z+z),xxx=product(xx,x),yyy=product(yy,y),zzz=product(zz,z),xy=product(yy,x),zw=product(zz,w),yw=product(yy,w),xz=product(zz,x),yz=product(zz,y),xw=product(xx,w);
 const m=[f(1-f(zzz+yyy)),f(xy-zw),f(yw+xz),0,f(zw+xy),f(1-f(zzz+xxx)),f(yz-xw),0,f(xz-yw),f(xw+yz),f(1-f(yyy+xxx)),0,...[5,6,7].map(i=>t?f(product(f(b[i]-a[i]),t)+a[i]):f(a[i])),1];
 if(a[1]&128)for(const i of[0,1,2,4,5,6,8,9,10])m[i]=-m[i];return m;
}
export const nativeSupportModelExchange=Object.freeze([1,0,0,0,0,0,1,0,0,1,0,0,0,0,0,1]);
export function nativeSupportFromThree(matrix){return Array.from(matrix.elements??matrix,(v,i)=>f(v*((i%4===2)!==(Math.floor(i/4)===2)?-1:1)));}

/**42e030/42e360 affine inverse, including cofactor and determinant rounding. */
export function nativeSupportInverse(m){
 const [a,b,c,,e,g,h,,i,j,k,,x,y,z]=m;
 const det=f(product(difference(j,e,i,g),c)+f(product(difference(k,g,j,h),a)-product(difference(k,e,i,h),b)));
 if(Math.abs(det)<1e-6)return m.slice(); //Native leaves its copied input.
 const kj=difference(z,j,y,k),ki=difference(z,i,x,k),ji=difference(y,i,x,j);
 const out=identity();
 out[0]=difference(k,g,j,h);out[4]=-difference(k,e,i,h);out[8]=difference(j,e,i,g);
 out[12]=-f(product(ji,h)+f(product(kj,e)-product(ki,g)));
 out[1]=-difference(k,b,j,c);out[5]=difference(k,a,i,c);out[9]=-difference(j,a,i,b);
 out[13]=f(product(ji,c)+f(product(kj,a)-product(ki,b)));
 out[2]=difference(h,b,g,c);out[6]=-difference(h,a,e,c);out[10]=difference(g,a,e,b);
 out[14]=-f(product(difference(y,e,x,g),c)+f(product(difference(z,g,y,h),a)-product(difference(z,e,x,h),b)));
 for(const index of[0,1,2,4,5,6,8,9,10,12,13,14])out[index]=f(out[index]/det);return out;
}
//4671c0/467550 evaluate Z, Y, X, translation for every anchor component.
export function nativeSupportPoint(m,p){return [0,1,2].map(c=>f(f(f(product(m[8+c],p[2])+product(m[4+c],p[1]))+product(m[c],p[0]))+m[12+c]));}
const position=p=>[f(p.position.x),f(p.position.y),f(p.position.z*(p.coordinateZ??1))];

export class NativePlayerSupport {
 constructor(player){this.player=player;this.reset();}
 reset(){this.owner=null;this.part=-1;this.face=-1;this.local=[0,0,0];this.heading=[0,0,0];this.normalY=0;this.changed=false;this.managed=false;this.before=null;}
 capture(){return structuredClone({owner:this.owner,part:this.part,face:this.face,local:this.local,heading:this.heading,normalY:this.normalY,changed:this.changed});}
 restore(state){this.reset();if(state)for(const key of['owner','part','face','local','heading','normalY','changed'])this[key]=structuredClone(state[key]);}
 select(hit){
  const owner=hit?.support?.owner??null,part=hit?.support?.part??-1;
  this.changed=this.owner!==owner||(owner!==null&&this.part!==part);
  this.owner=owner;this.part=part;this.face=hit?.support?.face??-1;
 }
 begin(world){
  this.world=world;this.managed=typeof world?.supportPose==='function';
  if(!this.managed){this.before=null;return;}
  const p=this.player,state=this.owner===null?null:world.supportPose(this);
  if(state){
   if(f(this.normalY*state.normalY)<=0)this.owner=null;
   else{
    const next=nativeSupportPoint(state.matrix,this.local),head=nativeSupportPoint(state.matrix,this.heading),old=position(p),d=next.map((v,i)=>f(v-old[i]));
    const length=f(Math.sqrt(f(f(product(d[2],d[2])+product(d[1],d[1]))+product(d[0],d[0]))));
    if(length<=f(p.config?.MovingObjMaxDelta??100)){
     p.position={x:next[0],y:next[1],z:next[2]*(p.coordinateZ??1)};
     //4673d0 uses the two original doubles, including its approximate -1/2pi.
     p.yawUnits=Math.trunc(f(f(Math.atan2(f(head[2]-next[2]),f(head[0]-next[0]))*65536)*-0.15915493866300567))&65535;
    }
   }
  }else if(this.owner!==null)this.owner=null;
  this.before={position:position(p),yaw:p.yawUnits};
 }
 finish(){
  if(!this.managed||!this.before||this.owner===null)return;
  const state=this.world.supportPose(this);if(!state)return;
  const p=this.player,now=position(p),moved=this.changed||now.some((v,i)=>Math.abs(f(v-this.before.position[i]))>.001),turned=this.changed||p.yawUnits!==this.before.yaw;
  if(moved||turned){
   const inverse=nativeSupportInverse(state.matrix),head=[f(now[0]+product(nativeCos(-p.yawUnits),1000)),now[1],f(now[2]+product(nativeSin(-p.yawUnits),1000))];
   if(moved)this.local=nativeSupportPoint(inverse,now);
   this.heading=nativeSupportPoint(inverse,head);
  }
  this.normalY=state.normalY;
 }
}
