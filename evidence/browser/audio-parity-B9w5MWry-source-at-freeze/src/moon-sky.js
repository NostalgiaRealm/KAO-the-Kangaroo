/** Static sky sprites:45b770 descriptors,4a2190 vertices,4a2b70 draw pass.
 * These belong to the background sky, not the empty444630 flare pass. */
import * as THREE from 'three';
import {nativeMultiply as mul} from './game/native-float.js';
import {nativeAdditiveDiffuse} from './native-additive.js';
const f=Math.fround;
const sine=q=>!(q&2047)?[0,1,0,-1][(q>>>11)&3]:f(Math.sin((q&8191)*.0007669904152862728));
const number=(p,k,d)=>f(p[k]===undefined?d:Number.parseFloat(p[k]));
export function nativeMoonDescriptors(properties={}){
 const result=[];
 for(let index=0;index<8;index++){
  const prefix=`moon${index||''}.`;
  if(!['true','t','1'].includes(String(properties[`${prefix}enable`]??0).toLowerCase()))continue;
  result.push({index,texture:String(properties[`${prefix}texture`]??'none').toLowerCase(),angle:number(properties,`${prefix}angle`,0),height:number(properties,`${prefix}height`,128),alpha:Math.trunc(number(properties,`${prefix}alpha`,128)),scale:number(properties,`${prefix}scale`,1),scaleX:number(properties,`${prefix}scalex`,1),scaleY:number(properties,`${prefix}scaley`,1),horizontal:Math.trunc(number(properties,`${prefix}horizontal`,0))});
 }return result;
}
export function nativeMoonData(record,{correctTextureCorner=false}={}){
 const q=((Math.trunc(mul(record.angle,182.04444444444445))&65535)>>>3),sn=sine(q),cs=sine(q+2048),vertices=[],positions=[];
 for(let i=0;i<4;i++){
  const right=i===1||i===2,bottom=i>1;
  const x=mul(mul(mul((right?256:0)-128,.8),record.scaleX),record.scale);
  const y=record.horizontal?f(record.height-(bottom?64:0)):mul(mul(mul(f(record.height-(bottom?128:0)),19.2),record.scaleY),record.scale);
  const z=record.horizontal?f(mul(mul(mul(record.scaleY,record.scale),Number(bottom)),128)-1024):-576-(bottom?32:0);
  const v=[f(f(x*cs)+f(z*sn)),y,f(f(z*cs)-f(x*sn))];vertices.push(v);positions.push(f(v[0]*40),f(v[1]*2),f(v[2]*-40));
 }
 const color=Math.trunc(mul(mul(f(record.alpha),1/255),255))&255;
 // Original4a2374 duplicates corner1's UV at corner3. The optional correction
 // restores the fourth corner of this quad; native fixtures remain unchanged.
 const u=[0,255,255,correctTextureCorner?0:255],v=[0,0,255,correctTextureCorner?255:0];
 return{vertices,positions,rgba:[color,color,color,254],indices:[0,1,2,0,2,3],u,v,uvs:u.flatMap((x,i)=>[x/256,1-v[i]/256])};
}
/** Original4a2f80 PC24 projection, used to validate the GPU background formula.
 * The caller supplies the native sky scale*camera-rotation matrix. */
export function projectNativeMoon(vertex,matrix,width=640,height=480){
 const [x,y,z]=vertex,m=matrix;
 const eye=[0,1,2].map(k=>f(f(f(f(y*m[4+k])+f(z*m[8+k]))+f(x*m[k]))+m[12+k]));eye[2]=f(eye[2]+460);
 const visible=eye[2]>=32;if(!visible)return{eye,screen:[0,0],visible};
 const reciprocal=f(460/eye[2]),screen=[f(f(f(width*f(.0012499999720603228))*f(reciprocal*eye[0]))+f(width*.5)),f(f(height*.5)-f(f(height*f(.0016666667070239782))*f(reciprocal*eye[1])))];
 return{eye,screen,visible};
}
const vertexShader=`
 uniform vec2 uAspect;
 varying vec2 vUv;
 void main(){
  vec3 eye=mat3(viewMatrix)*position;
  float depth=460.0-eye.z;
  vUv=uv;
  // Native clips at depth32. z=64-depth preserves that plane without a far
  // clip while retaining the original fixed sky projection.
  gl_Position=vec4(eye.x*1.149999974295497*uAspect.x,eye.y*1.53333337046206*uAspect.y,64.0-depth,depth);
 }
`;
const fragmentShader=`
 uniform sampler2D uMap;
 uniform float uIntensity;
 varying vec2 vUv;
 void main(){
  vec4 tex=texture2D(uMap,vUv);
  vec3 encoded=sRGBTransferOETF(tex).rgb*uIntensity;
  gl_FragColor=sRGBTransferEOTF(vec4(encoded,1.0));
  #include <colorspace_fragment>
 }
`;
export async function createNativeMoons(properties,loadTexture){
 const object=new THREE.Group(),records=nativeMoonDescriptors(properties),owned=[];
 for(const record of records){
  //45b0b0 uses normal BMP mode0, without the panorama atlas repacking.
  const texture=await loadTexture(`/assets/images/misc/sky/${record.texture}.bmp.png`),data=nativeMoonData(record,{correctTextureCorner:true});
  const geometry=new THREE.BufferGeometry();geometry.setAttribute('position',new THREE.Float32BufferAttribute(data.positions,3));geometry.setAttribute('uv',new THREE.Float32BufferAttribute(data.uvs,2));geometry.setIndex(data.indices);
  // Keep this in the opaque sorting list before world geometry. The custom
  // blend equation still performs native ONE+ONE in the sky background pass.
  // Native frontend retains alpha254 as the sky fog exemption marker; the
  // later rdx6f mode1 upload scales RGB by that alpha and writes alpha255.
  const diffuse=nativeAdditiveDiffuse(((254<<24)|data.rgba[0]*0x10101)>>>0);
  const material=new THREE.ShaderMaterial({vertexShader,fragmentShader,side:THREE.DoubleSide,depthTest:false,depthWrite:false,fog:false,transparent:false,toneMapped:false,blending:THREE.CustomBlending,blendSrc:THREE.OneFactor,blendDst:THREE.OneFactor,blendEquation:THREE.AddEquation,uniforms:{uMap:{value:texture},uIntensity:{value:(diffuse&255)/255},uAspect:{value:[1,1]}}});
  const mesh=new THREE.Mesh(geometry,material);mesh.name=`native-${record.index?`moon${record.index}`:'moon'}`;mesh.frustumCulled=false;mesh.renderOrder=-9990+record.index;object.add(mesh);owned.push(geometry,material);
 }
 return{object,records,aspect(aspect){if(!(aspect>0&&Number.isFinite(aspect)))throw new RangeError('Expected positive sky aspect');const scale=aspect>=4/3?[(4/3)/aspect,1]:[1,aspect/(4/3)];for(const item of owned)if(item.isShaderMaterial)item.uniforms.uAspect.value=scale;},dispose(){for(const item of owned)item.dispose();}};
}
