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
  const owner=mesh.userData.nativeWorldOwner;if(!owner||mesh.userData.nativeCulled)continue;
  const alpha=owner.kind==='proxy'?(scene.objectStates?.get(owner.sourceOffset)?.alpha??255):byte(mesh.material.opacity);
  //PD120: the world passes follow from these and the synchronized views.
  const applied=draw.nativeWorldApplied,exploded=!!owner.exploded;
  if(applied&&applied.revision===draw.revision&&applied.alpha===alpha&&applied.exploded===exploded&&applied.owner===owner)continue;
  draw.nativeWorldApplied={revision:draw.revision,alpha,exploded,owner};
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
      target.userData.nativeModelDrawView=true;target.userData.nativeModelCommand=entry.mesh.userData.nativeModelCommand;draw.object.add(target);target.updateWorldMatrix(true,false);repeats[i-1]=target; //PD131: a frozen owner's walk no longer reaches it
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
 //PD108: draw-view groups hold only views and their repeats, which have no owner.
 const prepare=mesh=>{
  const owner=mesh.userData.nativeWorldOwner;if(!owner||scene.modelDraws.has(mesh))return;
  let state,family=owner.kind,command=0;
  //PD118: the draw state follows from these alone; it is reapplied when one changes.
  const alpha=owner.part?scene.objectStates?.get(owner.sourceOffset)?.alpha??255:255,exploded=!!owner.exploded,material=mesh.material,applied=mesh.userData.nativeWorldApplied;
  if(applied&&applied.material===material&&applied.alpha===alpha&&applied.exploded===exploded&&applied.owner===owner&&!mesh.userData.objectMaterial)return;
  mesh.userData.nativeWorldApplied={material,alpha,exploded,owner};
  if(owner.part){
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
 };
 //PD152: a flat list of the owners, refreshed when the top level changes and periodically.
 const cache=scene.worldOwnerList??={list:[],children:-1,age:0},root=scene.scene;
 if(cache.children!==root.children.length||++cache.age>=64){
  cache.children=root.children.length;cache.age=0;cache.list.length=0;
  const visit=mesh=>{
   if(mesh.userData.nativeWorldOwner&&!scene.modelDraws.has(mesh))cache.list.push(mesh);
   const children=mesh.children;
   for(let i=0;i<children.length;i++)if(!children[i].userData.nativeModelDrawViews)visit(children[i]);
  };
  visit(root);
 }
 for(let i=0;i<cache.list.length;i++)prepare(cache.list[i]);
}
