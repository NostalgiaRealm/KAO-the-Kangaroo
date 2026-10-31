import {NativeDeathAngel}from'./game/death-angel.js';
/**46bfc0 ordinary-pass angel: authored model and texture, adjacent motion0
 * keys, saved yaw only, unit scale, native normal lighting and mode2 alpha.
 * Updates do not advance simulation or interpolate the saved world position. */
export async function createDeathAngelVisuals(scene,player,{signal,sounds=scene.sounds}={}){
 const object=await scene.model('charact/angel/output.bin',signal);scene.worldOwner?.(object.mesh,{kind:'angel',sourceIndex:5});let disposed=false,controller;
 function dispose(){if(disposed)return;disposed=true;scene.removeModelDraw?.(object.mesh);object.mesh.removeFromParent();
  const animation=scene.animations?.indexOf(object.animation)??-1;if(animation>=0)scene.animations.splice(animation,1);
  const lighting=scene.lighting?.findIndex(e=>e.mesh===object.mesh)??-1;if(lighting>=0){scene.lighting[lighting].light.dispose();scene.lighting.splice(lighting,1);}
  object.mesh.geometry.dispose();scene.resources?.delete(object.mesh.geometry);for(const m of Array.isArray(object.mesh.material)?object.mesh.material:[object.mesh.material]){m.dispose();scene.resources?.delete(m);}
 }
 try{signal?.throwIfAborted();controller=new NativeDeathAngel(player,object.data,{sounds,deferSound:true});object.mesh.visible=false;scene.scene.add(object.mesh);scene.lightModel(object);
  for(const m of Array.isArray(object.mesh.material)?object.mesh.material:[object.mesh.material]){m.alphaTest=0;m.transparent=true;m.depthWrite=true;m.needsUpdate=true;}
 }catch(error){dispose();throw error;}
 return {object,controller,update(heroMesh,{heroVisible=true,pass=0}={}){if(disposed)return null;const state=controller.visualState;
  if(heroMesh){heroMesh.visible=heroVisible&&state.heroAlpha!==0;for(const m of Array.isArray(heroMesh.material)?heroMesh.material:[heroMesh.material]){m.opacity=state.heroAlpha/255;const transparent=state.heroAlpha!==255;if(!heroMesh.userData.nativeWorldOwner&&m.transparent!==transparent){m.transparent=transparent;m.needsUpdate=true;}}}
  const mesh=object.mesh;mesh.visible=heroVisible&&pass===0&&state.active&&state.angelAlpha!==0;if(!mesh.visible)return state;
  object.animation.blend(object.data.motions[0].name,state.frame,object.data.motions[0].name,state.nextFrame,state.weight);
  mesh.position.set(state.position.x,state.position.y,state.position.z);mesh.rotation.set(0,controller.coordinateZ*(state.yawUnits&~7)*Math.PI/32768,0);mesh.scale.setScalar(1);
  for(const m of Array.isArray(mesh.material)?mesh.material:[mesh.material])m.opacity=state.angelAlpha/255;
  return state;
 },dispose};
}
