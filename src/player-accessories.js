import {Matrix4} from 'three';
import {keyQuaternion,nativeSlerp} from './animation.js';

const f=Math.fround,flip=new Matrix4().makeScale(1,1,-1);
function keys(motion,frame,bone){const n=motion.frameCount,wrapped=((frame%n)+n)%n,i=Math.floor(wrapped);return[motion.keys[i][bone],motion.keys[(i+1)%n][bone],f(wrapped-i)];}
/**416de0 returns the original model key matrix followed by its Y/Z exchange.
 * This queries keys directly; eye/head presentation overrides do not enter it. */
export function nativeHeroBoneMatrix(data,source,sourceFrame,target,targetFrame,blend,bone){
 const a=keys(source,sourceFrame,bone),b=keys(target,targetFrame,bone),q=nativeSlerp(nativeSlerp(keyQuaternion(a[0]),keyQuaternion(a[1]),a[2]),nativeSlerp(keyQuaternion(b[0]),keyQuaternion(b[1]),b[2]),blend);
 const [x,y,z,w]=q,sign=a[0][1]&128?-1:1;
 const m00=f(sign*(1-2*(y*y+z*z))),m01=f(sign*2*(x*y+z*w)),m02=f(sign*2*(x*z-y*w));
 const m10=f(sign*2*(x*y-z*w)),m11=f(sign*(1-2*(x*x+z*z))),m12=f(sign*2*(y*z+x*w));
 const m20=f(sign*2*(x*z+y*w)),m21=f(sign*2*(y*z-x*w)),m22=f(sign*(1-2*(x*x+y*y)));
 const p=[5,6,7].map(i=>{const l=f(f(f(a[1][i]-a[0][i])*a[2])+a[0][i]),r=f(f(f(b[1][i]-b[0][i])*b[2])+b[0][i]);return f(f(f(r-l)*blend)+l);});
 return new Matrix4().fromArray([m00,m20,m10,0,m01,m21,m11,0,m02,m22,m12,0,p[0],p[2],p[1],1]);
}
/**46c3b0 chooses accessory motion1 only for SplashAni, independently on each
 * side of the hero crossfade. Helmet normal reference is literal motion2;
 * bottle normal reference is ReadyAni. The source motion selects the reference. */
export function nativePlayerAccessoryState(player,data,kind){
 if(kind!=='cosmos'&&kind!=='bottle')throw new TypeError('Unknown original player accessory');
 const state=player.visualState,find=name=>data.motions.find(m=>m.name.toLowerCase()===String(name).toLowerCase());
 const source=find(state.source),target=find(state.target),splash=String(player.config.SplashAni||'splash').toLowerCase();
 const a=source.name.toLowerCase()===splash,b=target.name.toLowerCase()===splash;
 const reference=a?source:kind==='cosmos'?data.motions[2]:find(player.config.ReadyAni||'enter');
 const boneName=player.config[kind==='cosmos'?'Head':'BottleBone'],bone=data.objects.findIndex(o=>o.name.toLowerCase()===String(boneName).toLowerCase());
 if(bone<0||!reference)throw new Error(`Original ${kind} attachment configuration is incomplete`);
 const ref=nativeHeroBoneMatrix(data,reference,0,reference,0,0,bone),current=nativeHeroBoneMatrix(data,source,state.sourceFrame,target,state.targetFrame,state.blend,bone);
 const relative=new Matrix4().copy(flip).multiply(current).multiply(ref.invert()).multiply(flip);
 return{source:a?1:0,sourceFrame:a?state.sourceFrame:0,target:b?1:0,targetFrame:b?state.targetFrame:0,blend:state.blend,relative,bone};
}

/**46c3b0 space helmet/bottle, loaded only for denis.cosmos scenes. Caller
 * updates after the hero pose and opacity, before scene lighting/model views.
 * Normal owner indices should be supplied so helmet, its mirror, bottle, its
 * mirror all precede idle props. Reflection registration remains the caller. */
export async function createPlayerAccessoryVisuals(scene,player,hero,{signal,enabled=!!Number(scene.props?.['denis.cosmos']),indices={cosmos:2,bottle:3}}={}){
 const objects=new Map(),inverse=new Matrix4();let disposed=false;
 function dispose(){if(disposed)return;disposed=true;for(const object of objects.values()){
  scene.removeModelDraw?.(object.mesh);object.mesh.removeFromParent();
  const ai=scene.animations?.indexOf(object.animation)??-1;if(ai>=0)scene.animations.splice(ai,1);
  const li=scene.lighting?.findIndex(entry=>entry.mesh===object.mesh)??-1;if(li>=0){scene.lighting[li].light.dispose();scene.lighting.splice(li,1);}
  object.mesh.geometry.dispose();scene.resources?.delete(object.mesh.geometry);object.mesh.material.dispose();scene.resources?.delete(object.mesh.material);
 }objects.clear();}
 try{if(enabled)for(const kind of['cosmos','bottle']){
  const object=await scene.model(`charact/denis.win/${kind}/output.bin`,signal);objects.set(kind,object);signal?.throwIfAborted();
  object.mesh.visible=false;object.mesh.matrixAutoUpdate=false;object.mesh.material.map=hero.mesh.material.map;object.mesh.material.alphaTest=0;object.mesh.material.needsUpdate=true;
  scene.worldOwner?.(object.mesh,{kind:'accessory',sourceIndex:indices[kind],subdraw:0});scene.scene.add(object.mesh);scene.lightModel(object);
 }}catch(error){dispose();throw error;}
 return{objects,update(){if(disposed)return;hero.mesh.updateWorldMatrix(true,false);scene.scene.updateWorldMatrix(true,false);inverse.copy(scene.scene.matrixWorld).invert();
  for(const[kind,object]of objects){const mesh=object.mesh;mesh.visible=hero.mesh.visible&&hero.mesh.material.opacity>0;if(!mesh.visible)continue;
   const state=nativePlayerAccessoryState(player,hero.data,kind);object.animation.blend(object.data.motions[state.source].name,state.sourceFrame,object.data.motions[state.target].name,state.targetFrame,state.blend);
   mesh.matrix.multiplyMatrices(inverse,hero.mesh.matrixWorld).multiply(state.relative);mesh.matrixWorldNeedsUpdate=true;mesh.material.opacity=hero.mesh.material.opacity;
   if(mesh.material.map!==hero.mesh.material.map){mesh.material.map=hero.mesh.material.map;mesh.material.needsUpdate=true;}
  }
 },dispose};
}
