import * as THREE from 'three';
import {nativeModelCommandState} from './model-draw.js';
import {applyNativeColorModulation} from './model-lighting.js';
import {nativeMapBlockState,nativeWorldModelPasses,nativeWorldPassState,applyNativeWorldDrawState,setNativeWorldRenderOrder} from './world-render-order.js';

const byte=opacity=>Math.max(0,Math.min(255,Math.round(opacity*255)));
const familyFor=kind=>['angel','glove','idle-prop','accessory'].includes(kind)?'hero':kind;

/** Apply the original owner traversal after animation/light/draw-view sync.
 * Each command belongs to its owner's call, not a camera-depth-sorted batch.
 * Scene owns any extra material needed by source calls that repeat a command. */
export function prepareNativeWorldRendering(scene){
 for(const [mesh,draw]of scene.modelDraws){
  const owner=mesh.userData.nativeWorldOwner;if(!owner)continue;
  const alpha=owner.kind==='proxy'?(scene.objectStates?.get(owner.sourceOffset)?.alpha??255):byte(mesh.material.opacity);
  const passes=nativeWorldModelPasses(owner.kind,alpha,{hasAlpha:draw.views.some(v=>v.group.alpha<255),activated:!!owner.exploded});
  for(const entry of draw.views){
   const calls=passes.map(pass=>({pass,state:nativeModelCommandState(entry.group,pass.actorAlpha,{passMask:pass.passMask})})).filter(c=>c.state.visible);
   const repeats=entry.worldRepeats||[];for(const repeat of repeats)repeat.visible=false;
   entry.mesh.visible=false;
   for(const [i,{pass,state}]of calls.entries()){
    let target=entry.mesh;
    if(i){
     if(!repeats[i-1]){
      const material=scene.own(applyNativeColorModulation(entry.material.clone()));
      target=new THREE.Mesh(entry.geometry,material);target.frustumCulled=false;target.name=`${entry.mesh.name}:world-repeat-${i}`;
      target.userData.nativeModelDrawView=true;target.userData.nativeModelCommand=entry.mesh.userData.nativeModelCommand;draw.object.add(target);repeats[i-1]=target;
     }else target=repeats[i-1];
     target.geometry=entry.geometry;target.material.copy(entry.material);target.layers.mask=entry.mesh.layers.mask;
    }
    target.visible=true;target.material.opacity=state.alpha/255;
    applyNativeWorldDrawState(target.material,{...pass,side:owner.exploded?THREE.DoubleSide:entry.material.side});
    setNativeWorldRenderOrder(target,{pass:pass.pass,family:familyFor(owner.kind),index:owner.sourceIndex,subdraw:owner.subdraw??0,command:entry.group.start});
   }
   entry.worldRepeats=repeats;
  }
 }
 scene.scene.traverse(mesh=>{
  const owner=mesh.userData.nativeWorldOwner;if(!owner||scene.modelDraws.has(mesh))return;
  let state,family=owner.kind,command=0;
  if(owner.part){
   const alpha=scene.objectStates?.get(owner.sourceOffset)?.alpha??255;
   state=nativeMapBlockState(owner.part,alpha,{exploded:!!owner.exploded});
   state.side=state.doubleSided?THREE.DoubleSide:THREE.FrontSide;command=owner.part.displayOrder;
   mesh.material.opacity=1;
  }else if(owner.kind==='pickupShadow'){
   state={pass:1,blendMode:2,fog:true,...nativeWorldPassState(1)};family='pickup';
  }else if(owner.kind==='pickup'){
   state={pass:0,blendMode:0,fog:true,...nativeWorldPassState(0)};
  }else if(owner.kind==='billboard'){
   state={pass:owner.pass,blendMode:owner.blendMode,fog:owner.blendMode===0||owner.blendMode===2,...nativeWorldPassState(owner.pass)};
  }else return;
  applyNativeWorldDrawState(mesh.material,state);
  setNativeWorldRenderOrder(mesh,{pass:state.pass,family,index:owner.sourceIndex,subdraw:owner.subdraw??0,command});
 });
}
