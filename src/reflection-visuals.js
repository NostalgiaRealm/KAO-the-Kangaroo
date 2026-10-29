import * as THREE from 'three';
import {createNativeModelDrawViews,nativeModelCommandState} from './model-draw.js';
import {applyNativeColorModulation,createNativeModelLighting} from './model-lighting.js';
import {nativeWorldModelPasses,applyNativeWorldDrawState,setNativeWorldRenderOrder,nativeWorldPassState} from './world-render-order.js';
import {nativeReflectionMatrix} from './game/reflections.js';
import {authoredBillboardViewVertices} from './authored-billboards.js';
import {nativeParticleViewFromPreparedMatrix} from './particle-visibility.js';
const f=Math.fround,byte=n=>Math.max(0,Math.min(255,Math.round(n*255)));
const family=kind=>['hero','accessory','idle-prop'].includes(kind)?'hero':kind;
const supported=new Set(['hero','character','pickup','proxy','accessory','idle-prop']);
const positionOf=p=>Array.isArray(p)||ArrayBuffer.isView(p)?p:[p.x,p.y,p.z];
function visible(source){for(let p=source;p;p=p.parent)if(!p.visible)return false;return true;}
function attributesFrom(target,source,ownColor){
 for(const key of Object.keys(target.attributes))if(key!=='color'&&!source.attributes[key])target.deleteAttribute(key);
 for(const[key,attr]of Object.entries(source.attributes))if(key!=='color'||!ownColor)target.setAttribute(key,attr);
 if(!ownColor&&!source.attributes.color)target.deleteAttribute('color');target.setIndex(source.index);
}
/**4441e0 reflected upright pickup. Reflect each already rounded top/bottom Y
 * BEFORE494e60, retaining its view-X width and original UV orientation. */
export function nativeReflectedPickupVertices(position,width,height,planeHeight,view){
 const p=positionOf(position),w=f(f(width)*.5),h=f(f(height)*.5),twice=f(f(planeHeight)+f(planeHeight));
 const top=f(twice-f(f(p[1])+h)),bottom=f(twice-f(f(p[1])-h));
 return authoredBillboardViewVertices({position:[p[0],0,p[2]],vertexCount:4,orientation:1,linkIndex:-1,difficulty:0xffffffff,
  cornersRaw:[-w,top,w,top,w,bottom,-w,bottom]},view);
}

/**Source-supported mirrors only. Explicit registration/getState is required;
 * no spatial inference enables arbitrary proxies. These meshes deliberately
 * are NOT registered in scene.modelDraws or ordinary nativeWorldOwner tables.
 * Call update AFTER normal pose/light/model-view/world-order preparation and
 * BEFORE native fog/additive preparation. No async assets or borrowed disposal.
 *
 * getState returns null or{enabled,height,alpha?,deformed?,activated?}.
 * Character RGB copies main lit colors as a documented correction of the
 * original uninitialized reflected-buffer RGB, not native heap-color parity.
 * Deformed/activated proxies deliberately use the computed mirror: native
 * 4aa480 generated it but46d8f0 ignored its selector and drew main twice.
 */
export function createNativeReflectionVisuals(scene){
 const root=scene.scene||scene,object=new THREE.Group(),entries=[];object.name='native-reflections';root.add(object);
 const mirror=new THREE.Matrix4(),inverse=new THREE.Matrix4();let disposed=false;
 function remove(entry){const index=entries.indexOf(entry);if(index<0)return;entries.splice(index,1);entry.draw?.dispose();for(const repeat of entry.repeats||[]){repeat.removeFromParent();repeat.material.dispose();}
  entry.light?.dispose();entry.mesh.removeFromParent();entry.geometry.dispose();entry.material.dispose();
 }
 function model(source,data,{kind='character',index=0,subdraw=1,getState,lighting=kind==='character'?'copy':kind==='proxy'?'baked':kind==='pickup'&&!data.motions?.length?'constant':'recompute',getPositions,baseColor=[255,255,255]}={}){
  if(disposed)throw new Error('Reflection visuals disposed');if(!supported.has(kind))throw new Error(`Unsupported reflected owner${kind}`);if(typeof getState!=='function')throw new TypeError('Reflection owner requires explicit getState');
  if(!['copy','baked','constant','recompute'].includes(lighting))throw new TypeError('Invalid reflection lighting policy');
  const geometry=new THREE.BufferGeometry(),material=applyNativeColorModulation(source.material.clone()),mesh=new THREE.Mesh(geometry,material);
  attributesFrom(geometry,source.geometry,lighting!=='baked');mesh.name=`${source.name}:reflection`;mesh.frustumCulled=false;mesh.matrixAutoUpdate=false;mesh.visible=false;mesh.userData.nativeReflection={kind,index,lighting};object.add(mesh);
  const light=lighting==='recompute'?createNativeModelLighting(data,mesh,{getPositions,baseColor}):null;
  const draw=createNativeModelDrawViews(mesh,data,{policy:'owner',reflected:true}).attach();
  const entry={source,data,kind,index,subdraw,getState,lighting,geometry,material,mesh,light,draw,repeats:[]};entries.push(entry);return entry;
 }
 function sprite(source,{width,height,index=0,subdraw=1,getState,getPosition,getVisible=()=>visible(source)}={}){
  if(disposed)throw new Error('Reflection visuals disposed');if(typeof getState!=='function')throw new TypeError('Reflection pickup requires explicit getState');if(typeof getPosition!=='function')throw new TypeError('Reflection sprite requires authored world getPosition');if(!(width>0&&height>0))throw new RangeError('Original pickup dimensions required');
  const geometry=new THREE.BufferGeometry();geometry.setAttribute('position',new THREE.Float32BufferAttribute(new Float32Array(12),3));geometry.setAttribute('uv',new THREE.Float32BufferAttribute([0,1,1,1,1,0,0,0],2));geometry.setIndex([0,1,2,0,2,3]);
  const material=applyNativeColorModulation(source.material.clone()),mesh=new THREE.Mesh(geometry,material);mesh.name=`${source.name}:reflection`;mesh.frustumCulled=false;mesh.matrixAutoUpdate=false;mesh.visible=false;mesh.userData.nativeReflection={kind:'pickup',index,sprite:true};object.add(mesh);
  const entry={source,width,height,index,subdraw,getState,getPosition,getVisible,geometry,material,mesh,sprite:true};entries.push(entry);return entry;
 }
 function update(camera=scene.camera){if(disposed)return;camera.updateWorldMatrix(true,false);object.updateWorldMatrix(true,false);inverse.copy(object.matrixWorld).invert();
  const view=nativeParticleViewFromPreparedMatrix(camera.matrixWorldInverse);
  for(const entry of entries){const {source,mesh,geometry,material}=entry,state=entry.getState();mesh.visible=(entry.sprite?entry.getVisible():visible(source))&&!!state?.enabled&&Number.isFinite(state.height);if(!mesh.visible)continue;
   source.updateWorldMatrix(true,false);mesh.layers.mask=source.layers.mask;material.copy(source.material);material.stencilWrite=false;
   if(entry.sprite){const vertices=nativeReflectedPickupVertices(entry.getPosition(),entry.width,entry.height,state.height,view);mesh.visible=!!vertices;if(!vertices)continue;
    const p=geometry.getAttribute('position');vertices.forEach((v,i)=>p.setXYZ(i,v[0],v[1],-v[2]));p.needsUpdate=true;mesh.matrix.multiplyMatrices(inverse,camera.matrixWorld);mesh.matrixWorldNeedsUpdate=true;
    material.opacity=1;material.side=THREE.DoubleSide;applyNativeWorldDrawState(material,{blendMode:0,fog:true,...nativeWorldPassState(0)});setNativeWorldRenderOrder(mesh,{pass:0,family:'pickup',index:entry.index,subdraw:entry.subdraw});continue;
   }
   attributesFrom(geometry,source.geometry,entry.lighting!=='baked');mirror.fromArray(nativeReflectionMatrix(state.height));mesh.matrix.multiplyMatrices(inverse,mirror).multiply(source.matrixWorld);mesh.matrixWorldNeedsUpdate=true;
   if(entry.light){material.vertexColors=true;entry.light.update(camera);}
   else if(entry.lighting!=='baked'){
    const count=geometry.getAttribute('position').count;let color=geometry.getAttribute('color');if(!color||color.count!==count){color=new THREE.Float32BufferAttribute(new Float32Array(count*3),3);geometry.setAttribute('color',color);}
    const src=entry.lighting==='copy'?source.geometry.getAttribute('color'):null;
    for(let i=0;i<count;i++)color.setXYZ(i,src?src.getX(i):1,src?src.getY(i):1,src?src.getZ(i):1);color.needsUpdate=true;material.vertexColors=true;
   }
   const alpha=state.alpha??byte(source.material.opacity),passes=nativeWorldModelPasses(entry.kind,alpha,{hasAlpha:entry.draw.views.some(v=>v.group.alpha<255),reflected:true,deformed:!!state.deformed,activated:!!state.activated});
   entry.draw.setPolicy({reflected:true,actorAlpha:alpha,passMask:3}).update();for(const repeat of entry.repeats)repeat.visible=false;
   let used=0;
   for(const item of entry.draw.views){item.mesh.visible=false;
    const calls=passes.map(pass=>({pass,command:nativeModelCommandState(item.group,pass.actorAlpha,{passMask:pass.passMask,reflected:true,matrixMirrored:mesh.matrixWorld.determinant()<0})})).filter(c=>c.command.visible);
    for(let i=0;i<calls.length;i++){const {pass,command}=calls[i];let target=item.mesh;
     if(i){target=entry.repeats[used];if(!target){target=new THREE.Mesh(item.geometry,applyNativeColorModulation(item.material.clone()));target.frustumCulled=false;target.userData.nativeModelDrawView=true;target.userData.nativeReflection=mesh.userData.nativeReflection;entry.draw.object.add(target);entry.repeats[used]=target;}used++;target.geometry=item.geometry;target.material.copy(item.material);}
     target.visible=true;target.layers.mask=mesh.layers.mask;target.material.opacity=command.alpha/255;target.material.stencilWrite=false;applyNativeWorldDrawState(target.material,{...pass,side:pass.expanded?THREE.DoubleSide:command.side});
     setNativeWorldRenderOrder(target,{pass:pass.pass,family:family(entry.kind),index:entry.index,subdraw:entry.subdraw,command:item.group.start});
    }
   }
  }
 }
 return{object,entries,registerModel:model,registerSprite:sprite,update,remove,
  dispose(){if(disposed)return;for(const entry of [...entries])remove(entry);disposed=true;object.removeFromParent();object.clear();},
 };
}
