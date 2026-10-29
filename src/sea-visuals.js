import * as THREE from'three';
import{nativeSeaDescriptor,nativeSeaGrid,nativeSeaQuads,nativeSeaWave}from'./game/sea.js';
import{prepareProceduralTextures}from'./procedural-texture.js';
import{NATIVE_RENDER_LAYERS}from'./render-passes.js';

export function nativeSeaRenderData(descriptor){
 const grid=nativeSeaGrid(descriptor),quads=nativeSeaQuads(grid,descriptor),positions=[],uvs=[],colors=[],indices=[];
 for(const quad of quads){const base=positions.length/3;
  for(const p of quad){const v=grid.vertices[p.index].position;positions.push(v[0],v[1],-v[2]);uvs.push(p.uv[0],1-p.uv[1]);
   colors.push((p.color>>>16&255)/255,(p.color>>>8&255)/255,(p.color&255)/255,(p.color>>>24)/255);
  }
  indices.push(base,base+2,base+1,base,base+3,base+2);
 }
 return {positions,uvs,colors,indices};
}

const vertexShader=`
 attribute vec4 seaColor;
 varying vec2 vUv;
 varying vec4 vColor;
 varying float vDepth;
 void main(){
  vec4 eye=modelViewMatrix*vec4(position,1.0);
  vUv=uv;vColor=seaColor;vDepth=-eye.z;
  gl_Position=projectionMatrix*eye;
  //448d60 gives sea far32767 while the world can use fog.max. Preserve the
  //world depth mapping, extending only the otherwise clipped far region.
  gl_Position.z=min(gl_Position.z,gl_Position.w*(1.0-0.0000001));
 }
`;
const fragmentShader=`
 uniform sampler2D uMap;
 varying vec2 vUv;
 varying vec4 vColor;
 varying float vDepth;
 void main(){
  if(vDepth>32767.0)discard;
  vec4 tex=texture2D(uMap,vUv);
  vec3 encoded=tex.rgb*vColor.rgb;
  gl_FragColor=sRGBTransferEOTF(vec4(encoded,tex.a*vColor.a));
  #include <colorspace_fragment>
 }
`;

/** The source sea is independent of collision geometry and ignores scene fog.
 * Owns grid/material/generated texture; original PNG remains scene-cache owned.
 * Root calls updateNativeTicks at its existing simulation/render clock. */
export async function createNativeSeaVisuals(scene,{signal}={}){
 const descriptor=nativeSeaDescriptor(scene.props),object=new THREE.Group();
 let mesh=null,procedural=null,disposed=false;
 const result={object,descriptor,get mesh(){return mesh;},updateNativeTicks(tick,{proceduralPhase}={}){
  if(disposed)return;object.visible=Boolean(scene.sea?.enabled??descriptor.enabled)&&Boolean(scene.sea?.active??true);
  object.position.y=nativeSeaWave(tick);if(object.visible&&!scene.proceduralCollection){
   if(proceduralPhase===undefined)procedural?.updateNativeTicks(tick);
   else procedural?.updateNativePhase(proceduralPhase);
  }
 },activateProcedural(){if(object.visible)procedural?.activate?.(0);},dispose(){if(disposed)return;disposed=true;object.removeFromParent();procedural?.dispose();mesh?.geometry.dispose();mesh?.material.dispose();}};
 if(!descriptor.enabled)return result;
 try{
  signal?.throwIfAborted();
  const texture=scene.manifest.seaTextures?.[descriptor.texture];
  if(!texture?.procedural?.supported)throw new Error(`Missing original procedural sea texture ${descriptor.texture}`);
  const data=nativeSeaRenderData(descriptor),geometry=new THREE.BufferGeometry();
  geometry.setAttribute('position',new THREE.Float32BufferAttribute(data.positions,3));geometry.setAttribute('uv',new THREE.Float32BufferAttribute(data.uvs,2));geometry.setAttribute('seaColor',new THREE.Float32BufferAttribute(data.colors,4));geometry.setIndex(data.indices);
  //4a0470 selects ZFUNC5 (GREATER, strict) for the sea.
  const material=new THREE.ShaderMaterial({vertexShader,fragmentShader,uniforms:{uMap:{value:null}},side:THREE.DoubleSide,transparent:true,depthTest:true,depthWrite:false,depthFunc:THREE.LessDepth,fog:false,toneMapped:false,
   blending:THREE.CustomBlending,blendSrc:THREE.SrcAlphaFactor,blendDst:THREE.OneMinusSrcAlphaFactor,blendEquation:THREE.AddEquation});
  mesh=new THREE.Mesh(geometry,material);mesh.frustumCulled=false;mesh.layers.set(NATIVE_RENDER_LAYERS.sea);mesh.renderOrder=1000;object.add(mesh);
  // The procedural helper binds .map; the shader consumes the same generated
  //DataTexture through its explicit sampler, keeping the generator reusable.
  procedural=await prepareProceduralTextures([texture],url=>scene.texture(url),[[material]],{collection:scene.proceduralCollection});
  signal?.throwIfAborted();if(scene.disposed)throw new Error('Sea owner disposed while loading');material.uniforms.uMap.value=material.map;
  result.updateNativeTicks(0);scene.scene.add(object);return result;
 }catch(error){result.dispose();throw error;}
}
