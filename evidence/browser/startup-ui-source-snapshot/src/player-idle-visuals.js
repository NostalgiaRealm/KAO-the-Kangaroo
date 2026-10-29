import {Matrix4} from'three';

/**0046c3b0 selects props from TARGET animation and its integer frame. During
 * a hero crossfade the prop still uses adjacent motion0 keys and quarter time. */
export function nativeIdlePropState(player,models,{visible=true,alpha=255}={}){
 if(!visible||!alpha)return null;
 const pose=player.retryPresentation??player;
 const descriptor=player.idleAnimations.find(r=>r.name===pose.animation&&r.prop);if(!descriptor)return null;
 const data=models.get(descriptor.prop)?.data||models.get(descriptor.prop),motion=data?.motions[0];if(!motion)return null;
 const frame=Math.trunc(pose.targetFrame)-descriptor.frame;if(frame<0||frame>=motion.frameCount)return null;
 return {prop:descriptor.prop,motion:motion.name,frame,nextFrame:Math.min(frame+1,motion.frameCount-1),weight:pose.drawPhase*.25};
}

/** Uses only the authored clock/skiprope models. update(heroMesh) runs after
 * the hero's render interpolation, before scene.render's lighting pass. */
export async function createPlayerIdleVisuals(scene,player,{signal}={}){
 const objects=new Map(),parentInverse=new Matrix4();let disposed=false;
 function dispose(){if(disposed)return;disposed=true;
  for(const object of objects.values()){
   scene.removeModelDraw?.(object.mesh);
   object.mesh.removeFromParent();
   const index=scene.animations?.indexOf(object.animation)??-1;if(index>=0)scene.animations.splice(index,1);
   const lightIndex=scene.lighting?.findIndex(entry=>entry.mesh===object.mesh)??-1;
   if(lightIndex>=0){scene.lighting[lightIndex].light.dispose();scene.lighting.splice(lightIndex,1);}
   object.mesh.geometry.dispose();scene.resources?.delete(object.mesh.geometry);
   for(const material of Array.isArray(object.mesh.material)?object.mesh.material:[object.mesh.material]){material.dispose();scene.resources?.delete(material);}
  }
  objects.clear();
 }
 try{
  for(const descriptor of player.idleAnimations)if(descriptor.prop&&!objects.has(descriptor.prop)){
   const object=await scene.model(`charact/denis.win/${descriptor.prop}/output.bin`,signal);
   scene.worldOwner?.(object.mesh,{kind:'idle-prop',sourceIndex:4});
   object.mesh.visible=false;object.mesh.matrixAutoUpdate=false;scene.scene.add(object.mesh);scene.lightModel(object);objects.set(descriptor.prop,object);
  }
 }catch(error){dispose();throw error;}
 return {objects,
  update(heroMesh){
   if(disposed)return null;if(!heroMesh)throw new TypeError('Idle prop rendering requires the current hero mesh');
   for(const object of objects.values())object.mesh.visible=false;
   const material=Array.isArray(heroMesh.material)?heroMesh.material[0]:heroMesh.material,alpha=Math.round((material?.opacity??1)*255);
   const state=nativeIdlePropState(player,objects,{visible:heroMesh.visible,alpha});if(!state)return null;
   const object=objects.get(state.prop),mesh=object.mesh;object.animation.blend(state.motion,state.frame,state.motion,state.nextFrame,state.weight);
   //The source passes the exact same transform to hero and prop, without
   //bone attachment, offset or an extra model-axis conversion.
   heroMesh.updateWorldMatrix(true,false);scene.scene.updateWorldMatrix(true,false);parentInverse.copy(scene.scene.matrixWorld).invert();mesh.matrix.multiplyMatrices(parentInverse,heroMesh.matrixWorld);mesh.matrixWorldNeedsUpdate=true;
   mesh.visible=true;
   for(const m of Array.isArray(mesh.material)?mesh.material:[mesh.material]){
    m.opacity=alpha/255;const transparent=alpha!==255;if(m.transparent!==transparent){m.transparent=transparent;m.needsUpdate=true;}
   }
   return state;
  },dispose,
 };
}
