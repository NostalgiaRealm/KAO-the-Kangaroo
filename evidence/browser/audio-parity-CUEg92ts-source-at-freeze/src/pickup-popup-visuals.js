import * as THREE from 'three';
import {PICKUP_BILLBOARD_TYPES,nativeBonusModelFrame} from './game/pickup-popups.js';
import {textureFrameAtNativeTick} from './texture-animation.js';
import {applyNativeColorModulation,createNativeModelLighting} from './model-lighting.js';
import {authoredBillboardViewVertices} from './authored-billboards.js';
import {nativeParticleViewFromPreparedMatrix} from './particle-visibility.js';
import {applyNativeWorldDrawState,nativeWorldPassState,setNativeWorldRenderOrder} from './world-render-order.js';

/**4441e0 shares the original494e60 upright transform with418a20. Width is
 * expanded in view X after the top/bottom world Y points are transformed. */
export function pickupPopupBillboardVertices(position,width,height,view){
 const w=Math.fround(width*.5),h=Math.fround(height*.5);
 return authoredBillboardViewVertices({position,vertexCount:4,orientation:1,linkIndex:-1,difficulty:0xffffffff,cornersRaw:[-w,h,w,h,w,-h,-w,-h]},view);
}
function stencil(material,enabled){
 material.stencilWrite=enabled;material.stencilRef=1;material.stencilFuncMask=1;material.stencilFunc=THREE.GreaterStencilFunc;
 material.stencilFail=THREE.KeepStencilOp;material.stencilZFail=THREE.KeepStencilOp;material.stencilZPass=THREE.ReplaceStencilOp;
}

/**Call update(tick) for pose/texture state, then prepareRender() AFTER model
 * draw-view synchronization and ordinary world ordering. These two source
 * singleton draws intentionally occur in BOTH world passes. They are not
 * pooled particles, do not acquire inventory, and emit no additional sound. */
export async function createPickupPopupVisuals(scene,manager,{signal,sourceIndex=(scene.data?.bonuses?.length??0)+1}={}){
 const entries=[],masters=new Map(),sprites=new Map(),object=new THREE.Group();object.name='pickup-popups';let disposed=false,tick=0;
 const own=r=>scene.own?scene.own(r):r;
 function removeResource(r){r?.dispose();scene.resources?.delete(r);}
 function dispose(){if(disposed)return;disposed=true;object.removeFromParent();
  for(const e of entries){e.light?.dispose();scene.removeModelDraw?.(e.mesh);removeResource(e.mesh.material);removeResource(e.mesh.geometry);}
  for(const master of masters.values()){scene.removeModelDraw?.(master.mesh);const i=scene.animations?.indexOf(master.animation)??-1;if(i>=0)scene.animations.splice(i,1);removeResource(master.mesh.geometry);removeResource(master.mesh.material);}
  object.clear();entries.length=0;
 }
 try{
  for(const type of[2,3,5,7,9,10,12]){signal?.throwIfAborted();masters.set(type,await scene.model(`bonus/${type===12?'8-hurt':`${type}-avail`}/output.bin`,signal));}
  for(const type of PICKUP_BILLBOARD_TYPES){const descriptor=scene.manifest.pickupTextures[type];if(!descriptor)throw new Error(`Missing original pickup texture${type}`);
   sprites.set(type,{descriptor,frames:await Promise.all(descriptor.frames.map(f=>scene.texture(f.url)))});
  }
  signal?.throwIfAborted();if(scene.disposed)throw new Error('Popup scene unloaded during loading');
  for(const kind of['life','random'])for(const type of(kind==='life'?[2]:[0,1,2,3,4,5,6,7,9,10,12]))for(const pass of[0,1]){
   const sprite=sprites.get(type);let mesh,draw,light;
   if(sprite){const geometry=own(new THREE.BufferGeometry());geometry.setAttribute('position',new THREE.Float32BufferAttribute(new Float32Array(12),3));geometry.setAttribute('uv',new THREE.Float32BufferAttribute([0,1,1,1,1,0,0,0],2));geometry.setIndex([0,1,2,0,2,3]);
    const material=own(applyNativeColorModulation(new THREE.MeshBasicMaterial({map:sprite.frames[0],side:THREE.DoubleSide,alphaTest:.5,fog:true})));mesh=new THREE.Mesh(geometry,material);mesh.matrixAutoUpdate=false;
   }else{const master=masters.get(type);mesh=master.mesh.clone();mesh.material=own(applyNativeColorModulation(master.mesh.material.clone()));
    //The original415580 shades each submitted instance in camera space.
    //Share animated positions while retaining independent mutable RGB buffers.
    mesh.geometry=own(master.mesh.geometry.clone());mesh.geometry.setAttribute('position',master.mesh.geometry.getAttribute('position'));
    light=createNativeModelLighting(master.data,mesh,{getPositions:()=>master.animation.vertices});draw=scene.cloneModelDraw?.(master.mesh,mesh);
   }
   mesh.name=`pickup-popup-${kind}-${type}-pass${pass}`;mesh.visible=false;mesh.frustumCulled=false;object.add(mesh);entries.push({kind,type,pass,mesh,draw,sprite,light,state:null});
  }
  scene.scene.add(object);
 }catch(error){dispose();throw error;}
 return{object,entries,masters,
  update(nextTick=manager.tick){if(disposed)return;tick=nextTick>>>0;const states=manager.stateAt(tick);scene.camera.updateWorldMatrix(true,false);const view=nativeParticleViewFromPreparedMatrix(scene.camera.matrixWorldInverse);
   for(const master of masters.values()){const motion=master.data.motions[0];if(motion){const frame=nativeBonusModelFrame(tick,motion.frameCount);master.animation.blend(motion.name,frame.sourceFrame,motion.name,frame.targetFrame,frame.weight);}}
   for(const e of entries){const s=states[e.kind];e.state=s?.type===e.type?s:null;e.mesh.visible=!!e.state;if(!e.state)continue;
    e.mesh.material.opacity=s.drawAlpha/255;e.mesh.material.transparent=true;
    if(e.sprite){const d=e.sprite.descriptor,vertices=pickupPopupBillboardVertices(s.position,d.width,d.height,view);e.mesh.visible=!!vertices;if(!vertices)continue;
     e.mesh.material.map=e.sprite.frames[textureFrameAtNativeTick(d,tick)];const p=e.mesh.geometry.getAttribute('position');vertices.forEach((v,i)=>p.setXYZ(i,v[0],v[1],-v[2]));p.needsUpdate=true;e.mesh.matrix.copy(scene.camera.matrixWorld);e.mesh.matrixWorldNeedsUpdate=true;
    }else{e.mesh.position.fromArray(s.position);e.mesh.rotation.set(0,0,0);e.mesh.scale.setScalar(s.scale);e.light.update(scene.camera);}
   }
  },
  prepareRender(){if(disposed)return;
   for(const e of entries){const s=e.state;if(!s||!e.mesh.visible)continue;const state={...nativeWorldPassState(e.pass),blendMode:s.blendMode,fog:true};if(s.depthWrite!==undefined)state.depthWrite=s.depthWrite;
    //The model adapter already multiplied source command alpha by drawAlpha.
    const views=e.draw?.views??[{mesh:e.mesh,material:e.mesh.material,group:{start:0}}];
    for(const v of views){applyNativeWorldDrawState(v.material,state);stencil(v.material,s.stencil);setNativeWorldRenderOrder(v.mesh,{pass:e.pass,family:'pickup',index:sourceIndex,subdraw:e.kind==='life'?0:1,command:v.group.start});}
   }
  },dispose};
}
