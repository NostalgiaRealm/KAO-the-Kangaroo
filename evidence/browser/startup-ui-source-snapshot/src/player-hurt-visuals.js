import * as THREE from 'three';
import {createNativeModelDrawViews} from './model-draw.js';
import {applyNativeColorModulation,createNativeModelLighting} from './model-lighting.js';
import {nativeWorldModelPasses,applyNativeWorldDrawState,setNativeWorldRenderOrder} from './world-render-order.js';
const f=Math.fround;

/**415580's red shell uses the SUM of unit face normals, without normalizing
 * that sum. Prepared Z reflection converts the source negative cross into
 * this positive cross. No arbitrary polygon offset or scale inflation. */
export function nativePlayerHurtShell(positions,faces,output=new Float32Array(positions.length)){
 const normals=new Float32Array(positions.length);
 for(const face of faces){const[a,b,c]=face.map(v=>v*3),u=[0,1,2].map(i=>f(positions[b+i]-positions[a+i])),v=[0,1,2].map(i=>f(positions[c+i]-positions[a+i]));
  let n=[f(f(u[1]*v[2])-f(u[2]*v[1])),f(f(u[2]*v[0])-f(u[0]*v[2])),f(f(u[0]*v[1])-f(u[1]*v[0]))],length=f(Math.sqrt(f(f(f(n[0]*n[0])+f(n[1]*n[1]))+f(n[2]*n[2]))));
  if(length){const inv=f(1/length);n=n.map(x=>f(x*inv));}for(const i of[a,b,c])for(let j=0;j<3;j++)normals[i+j]=f(normals[i+j]+n[j]);
 }
 for(let i=0;i<positions.length;i++)output[i]=f(positions[i]+f(normals[i]*.4));return output;
}

export function nativePlayerHurtDraw(player,heroAlpha){
 return player.health>0&&heroAlpha>0&&heroAlpha<255?nativeWorldModelPasses('hero',heroAlpha,{hurtOverlay:true})[0]:null;
}

/**Source46c3b0 pass1. The shell has separate geometry/colors/material and
 * borrows only the original UV/index. Call update after hero pose/opacity and
 * camera updates, before fog/additive preparation. It registers its own world
 * tuples, so it must not be added to scene.modelDraws/nativeWorldOwner. */
export function createPlayerHurtVisuals(scene,player,hero,{index=1}={}){
 const data={...hero.data,modelFlags:hero.data.modelFlags|1},geometry=new THREE.BufferGeometry(),material=applyNativeColorModulation(new THREE.MeshBasicMaterial({map:null,vertexColors:true,alphaTest:0})),mesh=new THREE.Mesh(geometry,material);
 const source=new Float32Array(data.mesh.sourcePositions),shell=new Float32Array(source.length),transformed=new Float32Array(source.length),vertices=new Float32Array(data.mesh.sourceIndices.length*3),view=new THREE.Matrix4(),toLocal=new THREE.Matrix4();
 geometry.setAttribute('position',new THREE.BufferAttribute(vertices,3));geometry.setIndex(hero.mesh.geometry.index);const uv=hero.mesh.geometry.getAttribute('uv');if(uv)geometry.setAttribute('uv',uv);
 mesh.name='native-player-hurt-shell';mesh.visible=false;mesh.frustumCulled=false;mesh.matrixAutoUpdate=false;scene.scene.add(mesh);
 const light=createNativeModelLighting(data,mesh,{getPositions:()=>source,baseColor:[255,0,0]}),draw=createNativeModelDrawViews(mesh,data).attach();let disposed=false;
 const position=new THREE.Vector3(),rotation=new THREE.Quaternion(),scale=new THREE.Vector3(),inverse=new THREE.Matrix4();
 return{mesh,draw,light,update(){if(disposed)return;const alpha=Math.round(hero.mesh.material.opacity*255),state=nativePlayerHurtDraw(player,alpha);mesh.visible=hero.mesh.visible&&!!state;if(!mesh.visible)return;
  hero.mesh.updateWorldMatrix(true,false);scene.scene.updateWorldMatrix(true,false);position.setFromMatrixPosition(hero.mesh.matrixWorld);rotation.copy(hero.mesh.quaternion);
  //The native shell remains unit-sized even at the portal's zero body scale.
  //Decomposing that singular body matrix would produce an invalid rotation.
  for(let parent=hero.mesh.parent;parent;parent=parent.parent)rotation.premultiply(parent.quaternion);
  scale.set(1,1,1);
  inverse.copy(scene.scene.matrixWorld).invert();mesh.matrix.compose(position,rotation,scale).premultiply(inverse);mesh.matrixWorldNeedsUpdate=true;mesh.updateWorldMatrix(true,false);scene.camera.updateWorldMatrix(true,false);
  const p=hero.mesh.geometry.getAttribute('position');for(let i=0;i<data.mesh.sourceIndices.length;i++){const n=data.mesh.sourceIndices[i]*3;source[n]=p.getX(i);source[n+1]=p.getY(i);source[n+2]=p.getZ(i);}
  //Expand in the same current camera frame used by original415580, then
  //map back so the normal scene projection handles the shell and clip planes.
  view.multiplyMatrices(scene.camera.matrixWorldInverse,mesh.matrixWorld);toLocal.copy(view).invert();
  for(let i=0;i<source.length;i+=3){position.fromArray(source,i).applyMatrix4(view);transformed[i]=position.x;transformed[i+1]=position.y;transformed[i+2]=position.z;}
  nativePlayerHurtShell(transformed,data.normalFaces,shell);
  for(let i=0;i<data.mesh.sourceIndices.length;i++){position.fromArray(shell,data.mesh.sourceIndices[i]*3).applyMatrix4(toLocal);vertices[i*3]=position.x;vertices[i*3+1]=position.y;vertices[i*3+2]=position.z;}
  geometry.getAttribute('position').needsUpdate=true;geometry.setIndex(hero.mesh.geometry.index);light.update(scene.camera);material.opacity=state.actorAlpha/255;mesh.layers.mask=hero.mesh.layers.mask;draw.setPolicy({actorAlpha:state.actorAlpha,passMask:3}).update();
  for(const entry of draw.views){applyNativeWorldDrawState(entry.material,{...state,side:THREE.DoubleSide});setNativeWorldRenderOrder(entry.mesh,{pass:1,family:'hero',index,subdraw:0,command:entry.group.start});}
 },dispose(){if(disposed)return;disposed=true;draw.dispose();light.dispose();mesh.removeFromParent();geometry.dispose();material.dispose();}};
}
