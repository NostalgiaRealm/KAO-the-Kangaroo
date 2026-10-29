import * as THREE from 'three';
import {createNativeMoons} from './moon-sky.js';
import {NATIVE_FOG_GLSL} from './native-fog.js';

const number=(properties,key,fallback)=>properties[key]===undefined?fallback:Number.parseFloat(properties[key]);
const rgb=(text,fallback)=>String(text??fallback).split(',').map(Number).slice(0,3).map(v=>v/255);

// Native 0x4a2410: 64 vertices /49 quads, with source packed UV units.
export function nativeDomeData(properties) {
  const type=number(properties,'sky.type',0),height=type===1?number(properties,'sky.height',512):512;
  const repeat=Math.trunc(number(properties,'sky.urepeat',1));
  const positions=[],uvs=[],indices=[];
  for(let z=0;z<8;z++) for(let x=0;x<8;x++) {
    positions.push(Math.fround((x*146.2857208251953-512)*0.5)*40,
      Math.fround(height*(Math.sin(x*0.4363323129985824)+Math.sin(z*0.4363323129985824)-1)-64)*2,
      -Math.fround((z*146.2857208251953-512)*0.5)*40);
    uvs.push(repeat*x/7,1-repeat*z/7);
  }
  for(let z=0;z<7;z++) for(let x=0;x<7;x++) {
    const a=z*8+x,b=a+1,c=a+9,d=a+8;
    indices.push(a,c,b,a,d,c);
  }
  return {positions,uvs,indices};
}

// Native 0x4a2670: 32 angles in11-degree steps, four vertical rings.
// UV splits follow the original packed texture, including500px padding.
export function nativePanoramaData(properties,sourceWidth=500,sourceHeight=128) {
  const height=number(properties,'sky.height',512),repeat=Math.trunc(number(properties,'sky.urepeat',1));
  const positions=[],uvs=[],alphas=[],indices=[];
  const y=[height-2560,height-2048,height+2048,height+2560];
  const texV=[126,113.4000015258789,12.600000381469727,2];
  const step=repeat*(sourceWidth===256&&sourceHeight===128?8:sourceWidth===500?15.625:16);
  const point=(ring,segment)=>{
    const angle=segment*11*0.01745329238474369;
    const c=Math.cos(angle),s=Math.sin(Math.fround(angle));
    return [Math.fround((c-s)*192)*40,y[ring]*2,-Math.fround((c+s)*192)*40];
  };
  for(let ring=0;ring<3;ring++) for(let segment=0;segment<32;segment++) {
    const start=segment*step;let u1,u2,v1,v2;
    if(sourceWidth===500) {
      const wrapped=start%500,lower=wrapped>=250;
      u1=wrapped-(lower?250:0)+3;u2=u1+step;
      v1=texV[ring]+(lower?128:0);v2=texV[ring+1]+(lower?128:0);
    } else if(sourceWidth===512&&sourceHeight===128) {u1=start;u2=start+step;v1=2;v2=252;}
    else {const wrapped=start%512,lower=wrapped>=256;u1=wrapped-(lower?256:0);u2=u1+step-0.01;v1=lower?130:2;v2=lower?254:126;}
    const base=positions.length/3;
    for(const [r,s,u,v] of [[ring,segment,u1,v1],[ring,(segment+1)%32,u2,v1],[ring+1,(segment+1)%32,u2,v2],[ring+1,segment,u1,v2]]) {
      positions.push(...point(r,s));uvs.push(u/256,1-v/256);alphas.push(r===1||r===2?1:0);
    }
    indices.push(base,base+2,base+1,base,base+3,base+2);
  }
  return {positions,uvs,alphas,indices};
}

// Native sky uses its own fixed screen projection, independent of cma.fov.
export function nativeSkyProject(viewPosition) {
  const depth=460-viewPosition[2];
  return [viewPosition[0]*(2*0.0012499999720603228*460)/depth,
    viewPosition[1]*(2*0.0016666667070239782*460)/depth,depth];
}

export function nativeSkyAspect(aspect) {
  if(!Number.isFinite(aspect)||aspect<=0)throw new RangeError('Expected positive viewport aspect');
  const reference=4/3;
  return aspect>=reference?[reference/aspect,1]:[1,aspect/reference];
}

export function nativeSkyScroll(ticks,moveDelta=1) {
  if(!Number.isFinite(ticks)||ticks<0) throw new RangeError('Expected nonnegative native clock ticks');
  // 0x4485b0/0x448b80 add0.07 each fourth tick;0x4a2b70 adds twice that to V.
  return (Math.floor(ticks/4)*0.14*moveDelta/256)%256;
}

const vertexShader=`
  attribute float skyAlpha;
  uniform float uScroll;
  uniform float uMirror;
  uniform vec2 uAspect;
  uniform float uFogEnabled;
  uniform float uFogCoefficient;
  uniform vec2 uFogRange;
  varying vec2 vUv;
  varying float vAlpha;
  varying float vFogAmount;
  ${NATIVE_FOG_GLSL}
  void main(){
    vec3 p=position; p.y*=uMirror;
    vec3 eye=mat3(viewMatrix)*p;
    float depth=460.0-eye.z;
    //4a2b70 updates quad offsets32..44, the four V fields consumed by4a1fc0.
    //nativeDomeData reflects V, so positive source motion subtracts here.
    vUv=uv+vec2(0.0,-uScroll);vAlpha=skyAlpha;
    //4a1ea0 gives the backend depth*sky.fogcoef; rdx6f quantizes it before
    //rasterization. Panorama/celestial layers explicitly disable fog.
    vFogAmount=uFogEnabled*kaoFogAmount(depth*uFogCoefficient,uFogRange.x,uFogRange.y);
    gl_Position=vec4(eye.x*1.149999974295497*uAspect.x,eye.y*1.53333337046206*uAspect.y,0.0,depth);
  }
`;
const fragmentShader=`
  uniform sampler2D uMap;
  uniform vec3 uTint;
  uniform vec3 uFogColor;
  uniform float uKeyed;
  varying vec2 vUv;
  varying float vAlpha;
  varying float vFogAmount;
  void main(){
    vec4 tex=texture2D(uMap,vUv);
    if(uKeyed>0.5 && tex.a<0.5) discard;
    // The original fixed-function renderer multiplies encoded RGB values.
    vec3 encoded=sRGBTransferOETF(tex).rgb*uTint;
    encoded=mix(encoded,uFogColor,vFogAmount);
    gl_FragColor=sRGBTransferEOTF(vec4(encoded,tex.a*vAlpha));
    #include <colorspace_fragment>
  }
`;

// Loader accepts manifest.skyTextures and the owning scene's texture cache.
// Object geometry/materials are owned here; original textures remain cache-owned.
export async function createNativeSky(properties,skyTextures,loadTexture) {
  const type=number(properties,'sky.type',0),object=new THREE.Group(),owned=[],scrollMaterials=[],fogMaterials=[],fogColor=new THREE.Color();let moons;
  const result={object,type,aspect(value){const scale=nativeSkyAspect(value);for(const r of owned)if(r.isShaderMaterial)r.uniforms.uAspect.value=scale;moons?.aspect(value);},updateNativeTicks(ticks){for(const m of scrollMaterials)m.uniforms.uScroll.value=nativeSkyScroll(ticks,number(properties,'sky.movedelta',1));},updateFog(fog){if(fog)fog.color.getRGB(fogColor,THREE.SRGBColorSpace);for(const m of fogMaterials){m.uniforms.uFogEnabled.value=fog?1:0;if(fog){m.uniforms.uFogColor.value=[fogColor.r,fogColor.g,fogColor.b];m.uniforms.uFogRange.value=[fog.near,fog.far];}}},dispose(){for(const r of owned)r.dispose();moons?.dispose();}};
  if(type<1||type>4)return result;
  async function layer(kind,textureKey,mirror=1){
    const name=String(properties[textureKey]||'').toLowerCase(),meta=skyTextures?.[name];
    if(!meta)return;
    const keyed=number(properties,textureKey.replace('name','alpha'),0)!==0;
    const texture=await loadTexture(keyed?meta.keyedUrl:meta.url);
    const data=kind==='dome'?nativeDomeData(properties):nativePanoramaData(properties,meta.width,meta.height);
    const g=new THREE.BufferGeometry();g.setAttribute('position',new THREE.Float32BufferAttribute(data.positions,3));g.setAttribute('uv',new THREE.Float32BufferAttribute(data.uvs,2));
    g.setAttribute('skyAlpha',new THREE.Float32BufferAttribute(data.alphas||new Array(data.positions.length/3).fill(1),1));g.setIndex(data.indices);
    const m=new THREE.ShaderMaterial({vertexShader,fragmentShader,side:THREE.DoubleSide,depthTest:false,depthWrite:false,transparent:false,
      blending:THREE.CustomBlending,blendSrc:THREE.SrcAlphaFactor,blendDst:THREE.OneMinusSrcAlphaFactor,blendEquation:THREE.AddEquation,
      uniforms:{uMap:{value:texture},uScroll:{value:0},uMirror:{value:mirror},uAspect:{value:[1,1]},uTint:{value:kind==='dome'?rgb(properties['sky.color'],'255,255,255'):[250/255,250/255,250/255]},uFogColor:{value:rgb(properties['fog.color'],'190,190,190')},uFogEnabled:{value:kind==='dome'&&number(properties,'fog.enable',0)?1:0},uFogCoefficient:{value:number(properties,'sky.fogcoef',1)},uFogRange:{value:[number(properties,'fog.min',1024),number(properties,'fog.max',2048)]},uKeyed:{value:keyed?1:0}}});
    const mesh=new THREE.Mesh(g,m);mesh.frustumCulled=false;mesh.renderOrder=-10000+object.children.length;object.add(mesh);owned.push(g,m);
    if(kind==='dome'){scrollMaterials.push(m);fogMaterials.push(m);}
  }
  if(type===1||type===2) {await layer('dome','sky.tex1name');if(type===2)await layer('dome','sky.tex1name',-1);}
  else if(type===3)await layer('panorama','sky.tex1name');
  else {await layer('dome','sky.tex2name');await layer('panorama','sky.tex1name');}
  moons=await createNativeMoons(properties,loadTexture);if(moons.records.length)object.add(moons.object);
  return result;
}
