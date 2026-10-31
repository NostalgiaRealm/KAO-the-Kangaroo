import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {createHash} from 'node:crypto';
import {BufferGeometry,Float32BufferAttribute,Mesh,MeshBasicMaterial,Scene,ShaderLib,Texture,Matrix4} from 'three';
import {ModelAnimation} from '../src/animation.js';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';
import {createNativeModelDrawViews} from '../src/model-draw.js';
import {applyNativeColorModulation} from '../src/model-lighting.js';
import {NativeProxyDisplay} from '../src/proxy-display.js';
import {poseNativeProxyWorld} from '../src/proxy-world-pose.js';
import {nativeSupportPlacement} from '../src/game/player-support.js';
import {applyNativeFog} from '../src/native-fog.js';
import {applyNativeAdditiveDiffuse} from '../src/native-additive.js';

const native=JSON.parse(fs.readFileSync('evidence/native/proxy-pose-arithmetic-original-20261026.json'));
const attribute='kaoProxyWorldPosition',define='KAO_NATIVE_PROXY_WORLD';
function fixture(c=native.cases[0],placement={...c.placement}){
 const data=JSON.parse(fs.readFileSync(c.modelPath));
 assert.equal(createHash('sha256').update(fs.readFileSync(c.modelPath)).digest('hex'),native.inputs[c.modelPath]);
 const geometry=new BufferGeometry();geometry.setAttribute('position',new Float32BufferAttribute(data.mesh.positions,3));geometry.setIndex(data.mesh.indices);
 const mesh=new Mesh(geometry,applyNativeColorModulation(new MeshBasicMaterial()));mesh.position.fromArray(placement.position);mesh.scale.setScalar(placement.scale);applyNativeProxyRotation(mesh,placement.rotationRaw);
 mesh.userData.nativeWorldOwner={kind:'proxy',sourceOffset:placement.sourceOffset};new Scene().add(mesh);mesh.updateWorldMatrix(true,false);
 const animation=new ModelAnimation(data,mesh);animation.motion=data.motions[c.selected.sourceMotion];animation.poseFrames(c.selected.sourceFrame,c.selected.targetFrame,c.selected.weight);
 const actor={data,mesh,animation,frame:c.frame,playing:!c.paused,reverse:c.reverse,flags:placement.flags|0x100000};
 const draw=createNativeModelDrawViews(mesh,data).attach(),state={activatedTick:-1,exploded:false};
 const display=new NativeProxyDisplay(actor,placement,draw,{getState:()=>state});
 return{c,data,mesh,animation,actor,draw,state,display,
  prepare(tick=c.quarter){draw.update();const active=display.prepare(tick);display.register();return active;}, // PD151: scene.render registers after batching
  dispose(){display.dispose();draw.dispose();mesh.geometry?.dispose();mesh.material.dispose();}};
}
function drawEnabled(object){
 object.material.onBeforeRender(null,null,null,object.geometry,object,null);
 return Object.hasOwn(object.material.defines||{},define);
}
function deindexed(data,world){return data.mesh.sourceIndices.flatMap(i=>world.slice(i*3,i*3+3));}

test('PD025 actual command attributes match all232 retained native vertices without replacing local geometry or placement',()=>{
 let vertices=0;
 for(const c of native.cases.slice(0,4)){
  const x=fixture(c),local=x.mesh.geometry.getAttribute('position'),localBytes=local.array.slice(),matrix=x.mesh.matrixWorld.toArray(),indices=x.mesh.geometry.index.array.slice(),range={...x.mesh.geometry.drawRange};
  assert.equal(x.prepare(),true);
  const world=c.nativeWorldVertices.flatMap(v=>[v[0],v[1],-v[2]]);vertices+=world.length/3;
  assert.deepEqual(Array.from(x.display.attribute.array),deindexed(x.data,world));
  assert.equal(x.mesh.geometry.getAttribute('position'),local);assert.deepEqual(local.array,localBytes);assert.deepEqual(x.mesh.matrixWorld.toArray(),matrix);
  assert.deepEqual(x.mesh.geometry.index.array,indices);assert.deepEqual(x.mesh.geometry.drawRange,range);
  assert.equal(x.mesh.geometry.getAttribute(attribute),x.display.attribute);
  for(const entry of x.draw.views){assert.equal(entry.geometry.getAttribute(attribute),x.display.attribute);assert.equal(entry.geometry.getAttribute('position'),local);assert.equal(drawEnabled(entry.mesh),true);}
  assert.equal(Object.hasOwn(x.mesh.material.defines||{},define),false);x.dispose();
 }
 assert.equal(vertices,232);
});

test('PD025 render-quarter cache, pause, reverse and restored pose derive current display independently of collision',()=>{
 const x=fixture();x.prepare(0);const first=x.display.attribute.array.slice(),version=x.display.attribute.version;
 x.prepare(0);assert.equal(x.display.attribute.version,version);
 x.prepare(1);assert.deepEqual(Array.from(x.display.attribute.array),deindexed(x.data,native.cases[1].nativeWorldVertices.flatMap(v=>[v[0],v[1],-v[2]])));
 x.actor.playing=false;x.prepare(3);assert.deepEqual(x.display.attribute.array,first);
 x.actor.frame=1;x.actor.reverse=true;x.actor.playing=true;x.prepare(1);
 const expected=new Float32Array(x.data.mesh.sourcePositions.length);
 poseNativeProxyWorld(x.data,x.animation.motion,x.animation.motion,{sourceFrame:1,targetFrame:0,weight:.25},nativeSupportPlacement(x.c.placement),expected);
 assert.deepEqual(Array.from(x.display.attribute.array),deindexed(x.data,Array.from(expected)));
 x.actor.frame=0;x.actor.reverse=false;x.prepare(0);assert.deepEqual(x.display.attribute.array,first);
 x.dispose();
});

test('PD025 actual draw identity survives copied callbacks and switches a shared material between primary, borrowed and repeat',()=>{
 const x=fixture(),entry=x.draw.views[0],material=entry.material;let previousCalls=0;
 const previous=material.onBeforeRender,copiedCallback=function(...args){previousCalls++;previous.apply(this,args);};
 const borrowed=new Mesh(entry.geometry.clone(),material),repeat=new Mesh(entry.geometry,material);x.draw.object.add(repeat);entry.worldRepeats=[repeat];
 x.prepare();assert.equal(borrowed.geometry.getAttribute(attribute),undefined);
 borrowed.geometry.setAttribute(attribute,x.display.attribute);
 for(let pass=0;pass<2;pass++){
  x.draw.update();material.onBeforeRender=copiedCallback;x.display.prepare(x.c.quarter);x.display.register();const v=material.version;
  assert.equal(drawEnabled(entry.mesh),true);const enabledVersion=material.version;assert(enabledVersion>=v);
  assert.equal(drawEnabled(entry.mesh),true);assert.equal(material.version,enabledVersion);
  assert.equal(drawEnabled(borrowed),false);assert.equal(material.version,enabledVersion+1);
  assert.equal(drawEnabled(repeat),true);assert.equal(material.version,enabledVersion+2);
 }
 assert.equal(previousCalls,8);borrowed.geometry.dispose();repeat.removeFromParent();entry.worldRepeats=[];x.dispose();
});

test('PD025 live activation, source/current flags, generic owner, pose and transform fallbacks clear old override',()=>{
 const x=fixture(),view=x.draw.views[0].mesh;const restore=()=>{x.actor.flags=x.c.placement.flags;x.actor.animation.motion=x.data.motions[0];x.state.activatedTick=-1;x.state.exploded=false;x.mesh.userData.nativeWorldOwner={kind:'proxy',sourceOffset:x.c.placement.sourceOffset};x.mesh.position.fromArray(x.c.placement.position);};
 const controls=[()=>{x.state.activatedTick=0;},()=>{x.state.exploded=true;},()=>{x.actor.flags|=0x2000;},()=>{x.actor.flags|=0x10;},()=>{x.actor.animation.motion=null;},()=>{x.mesh.userData.nativeWorldOwner.kind='hero';},()=>{x.mesh.userData.nativeWorldOwner.exploded=true;},()=>{x.mesh.position.x+=1;}];
 for(const change of controls){restore();x.prepare();assert.equal(drawEnabled(view),true);change();assert.equal(drawEnabled(view),false);assert.equal(x.prepare(),false);restore();assert.equal(x.prepare(),true);assert.equal(drawEnabled(view),true);}
 x.dispose();const sourceVehicle=fixture(native.cases[0],{...native.cases[0].placement,flags:native.cases[0].placement.flags|0x2000});sourceVehicle.actor.flags=native.cases[0].placement.flags;assert.equal(sourceVehicle.prepare(),false);sourceVehicle.dispose();
});

test('PD025 missing/replaced geometry requires original topology and rebinds the new owned attribute',()=>{
 const x=fixture();x.prepare();const old=x.mesh.geometry,copy=old.clone();x.mesh.geometry=copy;
 const v=x.display.attribute.version;x.prepare();assert.equal(x.display.attribute.version,v+1);
 for(const entry of x.draw.views)assert.equal(entry.geometry.getAttribute(attribute),x.display.attribute);
 const originalIndex=copy.index.array[0];copy.index.array[0]=(originalIndex+1)%copy.getAttribute('position').count;copy.index.needsUpdate=true;
 assert.equal(x.prepare(),false);assert.equal(drawEnabled(x.draw.views[0].mesh),false);
 copy.index.array[0]=originalIndex;copy.index.needsUpdate=true;assert.equal(x.prepare(),true);
 x.mesh.geometry=null;assert.equal(x.display.prepare(0),false);x.mesh.geometry=copy;assert.equal(x.prepare(),true);
 old.dispose();x.dispose();
});

test('PD025 unsupported view features and explicit child matrices fall back without erasing transforms',()=>{
 const x=fixture();x.prepare();const view=x.draw.views[0].mesh,texture=new Texture();
 for(const [object,key,value]of [[view.material,'envMap',texture],[view,'isInstancedMesh',true],[view,'isSkinnedMesh',true],[view,'isBatchedMesh',true],[view,'castShadow',true],[view,'receiveShadow',true],[view.material,'transmission',1]]){
  const before=object[key];object[key]=value;assert.equal(drawEnabled(view),false,key);object[key]=before;assert.equal(drawEnabled(view),true,key);
 }
 view.geometry.morphAttributes.position=[view.geometry.getAttribute('position')];assert.equal(drawEnabled(view),false);delete view.geometry.morphAttributes.position;
 view.matrixAutoUpdate=false;view.matrix.makeTranslation(10,20,30);const explicit=view.matrix.clone();assert.equal(drawEnabled(view),false);assert.deepEqual(view.matrix,explicit);
 view.matrix.identity();assert.equal(drawEnabled(view),true);x.draw.object.matrixAutoUpdate=false;x.draw.object.matrix.makeScale(2,2,2);assert.equal(drawEnabled(view),false);assert.deepEqual(x.draw.object.matrix,new Matrix4().makeScale(2,2,2));
 texture.dispose();x.dispose();
});

test('PD025 project chunk and material cache compose before additive/fog depth without editing projection',()=>{
 const x=fixture();x.prepare();const material=x.draw.views[0].material;
 applyNativeFog(material);applyNativeAdditiveDiffuse(material);
 const shader={vertexShader:ShaderLib.basic.vertexShader,fragmentShader:ShaderLib.basic.fragmentShader,uniforms:{}};material.onBeforeCompile(shader,null);
 const source=shader.vertexShader,alias=source.indexOf('kaoProxyProjectedMatrix=viewMatrix'),project=source.indexOf('#include <project_vertex>'),additive=source.indexOf('vKaoAdditiveRGB=kaoAdditiveConvert'),fog=source.indexOf('vKaoFogAmount=kaoFogAmount');
 assert(alias>=0&&alias<project&&project<additive&&additive<fog);assert.equal(source.match(/#include <project_vertex>/g).length,1);
 assert(source.includes('#undef modelViewMatrix'));assert(source.includes('#include <clipping_planes_vertex>'));
 const key=material.customProgramCacheKey();assert(key.includes('kao-proxy-world-display-v1')&&key.includes('kao-vertex-fog-v1')&&key.includes('kao-additive-byte-diffuse-v1'));
 x.prepare();assert.equal(material.customProgramCacheKey(),key);assert.equal(drawEnabled(x.draw.views[0].mesh),true);x.dispose();
});

test('PD025 disposal unregisters borrowed draws while retaining geometry attributes until GPU owner cleanup',()=>{
 const x=fixture();x.prepare();const view=x.draw.views[0].mesh,owned=x.display.attribute;assert.equal(drawEnabled(view),true);
 let presentAtDispose=false;view.geometry.addEventListener('dispose',()=>{presentAtDispose=view.geometry.getAttribute(attribute)===owned;});
 x.display.dispose();assert.equal(x.display.active,false);assert.equal(x.display.attribute,null);assert.equal(x.display.prepare(0),false);assert.equal(drawEnabled(view),false);
 assert.equal(view.geometry.getAttribute(attribute),owned);x.draw.dispose();assert.equal(presentAtDispose,true);
 x.mesh.geometry.dispose();x.mesh.material.dispose();
});
