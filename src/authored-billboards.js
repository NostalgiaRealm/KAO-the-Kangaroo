import * as THREE from 'three';
import {applyNativeColorModulation} from './model-lighting.js';
import {nativeParticleViewFromPreparedMatrix} from './particle-visibility.js';
const f=Math.fround;
/**455200 disk124-byte record -> runtime140-byte record. Keep source integers;
 * the prepared world position already reflects Z, corners/UV remain native. */
export function decodeAuthoredBillboard(record){
 const u=record.unknown,count=u[0]&255;if(count!==3&&count!==4)throw new Error('Invalid native billboard vertex count');
 return{...record,vertexCount:count,orientation:u[0]>>>8,blendMode:u[1]&255,alpha:u[1]>>>8,color:((u[3]|u[4]<<16)>>>0),linkIndex:u[5]|0,uv:record.uvRaw.map(v=>f(v/256)),enabled:true};
}
export function authoredBillboardDrawState(record){
 if(record.texture&0x8000){const c=record.texture,channel=shift=>Math.trunc(((c>>>shift)&31)*255/31);return{pass:0,blendMode:0,rgba:(0xff000000|channel(10)<<16|channel(5)<<8|channel(0))>>>0};}
 const pass=record.blendMode===0?0:record.blendMode===1?1:Number(record.alpha!==255);
 return{pass,blendMode:record.blendMode,rgba:((record.alpha<<24)|(record.color&0xffffff))>>>0};
}
function transform(position,view,bulk){
 const [x,y,z]=position,out=[];
 for(let i=0;i<3;i++){
  const a=f(x*f(view[i])),b=f(y*f(view[4+i])),c=f(z*f(view[8+i]));
  //494e60 adds X+Y then Z for X, but Z+Y then X for Y/Z.
  //42e7f0 adds Z+Y then X for every component.
  out.push(f(f(!bulk||i!==0?f(c+b)+a:f(a+b)+c)+f(view[12+i])));
 }return out;
}
/**418a20 geometry before projection. Native camera depth is positive. A
 * crossing of the16-unit near plane rejects the entire authored sprite. */
export function authoredBillboardViewVertices(record,view,{difficulty=2,enabled=record.enabled!==false,pass,link}={}){
 if(!enabled||!(record.difficulty&difficulty)||(pass!==undefined&&pass!==authoredBillboardDrawState(record).pass))return null;
 let p=record.position.map((v,k)=>f(k===2?-v:v));
 if(record.linkIndex>=0){if(!link)throw new Error('Linked billboard requires original and current native moving-object positions');p=p.map((v,k)=>f(f(v-link.initial[k])+link.current[k]));}
 const positions=[];
 if(!record.orientation){
  const center=transform(p,view,false);if(center[2]<16)return null;
  for(let i=0;i<record.vertexCount;i++)positions.push([f(center[0]+record.cornersRaw[i*2]),f(center[1]+record.cornersRaw[i*2+1]),center[2]]);
 }else{
  for(let i=0;i<record.vertexCount;i++){const v=transform([p[0],f(p[1]+record.cornersRaw[i*2+1]),p[2]],view,true);v[0]=f(v[0]+record.cornersRaw[i*2]);if(v[2]<16)return null;positions.push(v);}
 }return positions;
}
function configureMaterial(material,state){
 material.transparent=true;material.forceSinglePass=true;material.depthWrite=state.pass===0;material.depthFunc=state.pass===0?THREE.LessEqualDepth:THREE.LessDepth;
 material.blending=state.blendMode===0?THREE.NoBlending:THREE.CustomBlending;material.blendEquation=THREE.AddEquation;
 material.blendSrc=[THREE.OneFactor,THREE.OneFactor,THREE.SrcAlphaFactor,THREE.ZeroFactor][state.blendMode];material.blendDst=[THREE.ZeroFactor,THREE.OneFactor,THREE.OneMinusSrcAlphaFactor,THREE.SrcColorFactor][state.blendMode];
 material.opacity=(state.rgba>>>24)/255;material.color.setRGB((state.rgba>>>16&255)/255,(state.rgba>>>8&255)/255,(state.rgba&255)/255,THREE.LinearSRGBColorSpace);
 material.fog=state.blendMode===0||state.blendMode===2;
}
/**Create before scene texture animation/procedural preparation, so the exact
 * same texture-index bindings include these materials. No pooled particles
 * or artificial animation timers are introduced for authored world sprites. */
export async function createAuthoredBillboardVisuals(scene,{maps,bindings,difficulty=scene.difficulty,signal,getLink}={}){
 const entries=[],object=new THREE.Group();object.name='authored-billboards';let disposed=false;
 try{
  for(const[index,source]of(scene.data.billboards||[]).entries()){
   signal?.throwIfAborted();const record=decodeAuthoredBillboard(source),state=authoredBillboardDrawState(record),descriptor=scene.data.textures[record.texture];
   const map=record.texture&0x8000?null:maps?.[record.texture]??await scene.texture(descriptor?.url);
   signal?.throwIfAborted();if(scene.disposed)throw new Error('Scene unloaded during authored billboard loading');
   const geometry=new THREE.BufferGeometry(),position=new THREE.BufferAttribute(new Float32Array(record.vertexCount*3),3);geometry.setAttribute('position',position);
   geometry.setAttribute('uv',new THREE.Float32BufferAttribute(record.uv.slice(0,record.vertexCount*2).map((v,k)=>k&1?1-v:v),2));geometry.setIndex(record.vertexCount===3?[0,1,2]:[0,1,2,0,2,3]);
   const material=applyNativeColorModulation(new THREE.MeshBasicMaterial({map,side:THREE.DoubleSide,alphaTest:descriptor?.transparent ? .5 : 0}));configureMaterial(material,state);
   const mesh=new THREE.Mesh(geometry,material);mesh.name=record.name;mesh.frustumCulled=false;mesh.matrixAutoUpdate=false;mesh.userData.nativeAuthoredBillboard={index,pass:state.pass,blendMode:state.blendMode};object.add(mesh);
   entries.push({record,state,mesh,geometry,material,position});bindings?.[record.texture]?.push(material);scene.worldOwner?.(mesh,{kind:'billboard',sourceIndex:index,pass:state.pass,blendMode:state.blendMode});
  }
  scene.scene.add(object);
 }catch(error){for(const entry of entries){entry.geometry.dispose();entry.material.dispose();const bound=bindings?.[entry.record.texture];if(bound){const index=bound.indexOf(entry.material);if(index>=0)bound.splice(index,1);}}object.clear();throw error;}
 return{object,entries,
  update(camera=scene.camera){if(disposed)return;camera.updateWorldMatrix(true,false);const view=nativeParticleViewFromPreparedMatrix(camera.matrixWorldInverse);
   for(const entry of entries){const vertices=authoredBillboardViewVertices(entry.record,view,{difficulty,link:getLink?.(entry.record.linkIndex)});entry.nativeViewVertices=vertices;entry.mesh.visible=!!vertices;if(!vertices)continue;
    for(let i=0;i<vertices.length;i++)entry.position.setXYZ(i,vertices[i][0],vertices[i][1],-vertices[i][2]);entry.position.needsUpdate=true;entry.mesh.matrix.copy(camera.matrixWorld);entry.mesh.matrixWorldNeedsUpdate=true;
   }
  },
  setVisible(index,enabled){if(entries[index])entries[index].record.enabled=!!enabled;},
  resolve(command){if(!command.object?.startsWith('g_'))return;const entry=entries.find(e=>e.record.name.toLowerCase()===command.object.slice(2).toLowerCase());if(!entry)return;if(command.method==='bvisible')return()=>entry.record.enabled;if(command.method==='vvisible')return()=>{entry.record.enabled=!!command.args[0];};},
  capture(){return entries.map(e=>e.record.enabled);},restore(values){entries.forEach((e,i)=>e.record.enabled=values[i]??true);},reset(){for(const e of entries)e.record.enabled=true;},
  dispose(){if(disposed)return;disposed=true;object.removeFromParent();for(const entry of entries){entry.geometry.dispose();entry.material.dispose();const bound=bindings?.[entry.record.texture];if(bound){const index=bound.indexOf(entry.material);if(index>=0)bound.splice(index,1);}}object.clear();},
 };
}
