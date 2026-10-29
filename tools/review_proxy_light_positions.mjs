/** Bounded source-only PD025-independent lighting input comparison. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {BufferGeometry,Float32BufferAttribute,Mesh,MeshBasicMaterial} from 'three';
import {ModelAnimation} from '../src/animation.js';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';
import {NativeDynamicLights,nativePointLightColor} from '../src/dynamic-lights.js';
import {NativeFlameHazards} from '../src/game/flame-hazards.js';
import {parseParticleEmitters} from '../src/game/particle-emitters.js';
const output=process.argv[2];assert(output);
const sha=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex');
const designPath='evidence/native/proxy-light-position-probe-design-20261026.json',design=JSON.parse(fs.readFileSync(designPath));
for(const {path,sha256}of design.files)assert.equal(sha(path),sha256,path);
const input='evidence/native/proxy-pose-arithmetic-original-20261026.json',original=JSON.parse(fs.readFileSync(input));
const inputs=Object.fromEntries(design.files.map(r=>[r.path,r.sha256]));inputs[designPath]=sha(designPath);inputs['tools/review_proxy_light_positions.mjs']=sha('tools/review_proxy_light_positions.mjs');
const counts={poses:0,sourceVertices:0,ownerLightPhasePairs:0,vertexLightPairs:0,differentWorldComponents:0,nativeContributingVertexPairs:0,productionContributingVertexPairs:0,differentRGBVertexPairs:0,differentRGBComponents:0},results=[],differences=[];
const flame=new NativeFlameHazards({coordinateZ:-1});
for(const [caseIndex,c]of original.cases.entries()){
 const scenePath=`public/assets/scenes/${c.scene}.json`,scene=JSON.parse(fs.readFileSync(scenePath));
 const placement=scene.proxies.find(p=>p.sourceOffset===c.placement.sourceOffset),data=JSON.parse(fs.readFileSync(c.modelPath));assert(placement);
 for(const k of ['flags','position','rotationRaw','scale','model'])assert.deepEqual(placement[k],c.placement[k]);
 const emitters=parseParticleEmitters(scene.scripts.particle).filter(r=>r.classId===21&&r.param4>0&&r.param3===0&&(r.skill&2)===2);
 const geometry=new BufferGeometry();geometry.setAttribute('position',new Float32BufferAttribute(data.mesh.positions,3));geometry.setIndex(data.mesh.indices);
 const sourceRGB=c.nativeWorldVertices.map((_,i)=>placement.colorsBGRA?.length?placement.colorsBGRA.slice(i*4,i*4+3).reverse():[255,255,255]);
 geometry.setAttribute('color',new Float32BufferAttribute(data.mesh.sourceIndices.flatMap(i=>sourceRGB[i].map(n=>n/255)),3));
 const mesh=new Mesh(geometry,new MeshBasicMaterial());mesh.position.fromArray(placement.position);mesh.scale.setScalar(placement.scale);applyNativeProxyRotation(mesh,placement.rotationRaw);mesh.updateMatrixWorld(true);
 const animation=new ModelAnimation(data,mesh),s=c.selected;assert.equal(s.sourceMotion,s.targetMotion);animation.motion=data.motions[s.sourceMotion];animation.poseFrames(s.sourceFrame,s.targetFrame,s.weight);
 const lights=new NativeDynamicLights(),record=lights.register(mesh,{flags:placement.flags});assert(record,'fixture should not select flag80');
 const sourceFirst=new Map();data.mesh.sourceIndices.forEach((s,i)=>{if(!sourceFirst.has(s))sourceFirst.set(s,i);});assert.equal(sourceFirst.size,c.nativeWorldVertices.length);
 let worldCompared=false;const local={caseIndex,scene:c.scene,name:c.name,sourceOffset:placement.sourceOffset,frame:c.frame,quarter:c.quarter,reverse:c.reverse,paused:c.paused,selection:s,vertices:c.nativeWorldVertices.length,lightEmitters:emitters.map(r=>({name:r.name,initialActive:r.active,record:r})),pairs:0,nativeContributing:0,productionContributing:0,differences:0,worldDifferences:0};
 for(const emitter of emitters)for(let age=0;age<=254;age+=2){
  const group={record:emitter,age};flame.updateLight(group);const light=group.light;assert(light);lights.update([light]);
  const color=geometry.getAttribute('color');counts.ownerLightPhasePairs++;local.pairs++;
  for(const [i,displayIndex]of sourceFirst){
   const n=c.nativeWorldVertices[i],position={x:n[0],y:n[1],z:-n[2]},base=sourceRGB[i],expected=nativePointLightColor(base,position,[light]),actual=[0,1,2].map(j=>Math.round(color.array[displayIndex*3+j]*255));
   const currentWorld=Array.from(record.world.slice(displayIndex*3,displayIndex*3+3));
   if(!worldCompared)for(let j=0;j<3;j++)if(currentWorld[j]!==[n[0],n[1],-n[2]][j]){counts.differentWorldComponents++;local.worldDifferences++;}
   counts.vertexLightPairs++;
   if(expected.some((v,k)=>v!==base[k])){counts.nativeContributingVertexPairs++;local.nativeContributing++;}
   if(actual.some((v,k)=>v!==base[k])){counts.productionContributingVertexPairs++;local.productionContributing++;}
   if(actual.some((v,k)=>v!==expected[k])){
    counts.differentRGBVertexPairs++;local.differences++;counts.differentRGBComponents+=actual.filter((v,k)=>v!==expected[k]).length;
    if(differences.length<32)differences.push({caseIndex,scene:c.scene,name:c.name,sourceOffset:placement.sourceOffset,vertex:i,displayIndex,frame:c.frame,quarter:c.quarter,emitter:emitter.name,emitterInitiallyActive:emitter.active,age,light,baseRGB:base,nativePreparedPosition:[n[0],n[1],-n[2]],productionPosition:currentWorld,expectedFromRetainedNativePosition:expected,productionRGB:actual,productionGeometricBounds:{min:record.bounds.min.toArray(),max:record.bounds.max.toArray()}});
   }
  }worldCompared=true;
 }
 counts.poses++;counts.sourceVertices+=c.nativeWorldVertices.length;results.push(local);lights.dispose();geometry.dispose();mesh.material.dispose();
}
for(const[p,h]of Object.entries(inputs))assert.equal(sha(p),h,p);
const report={schema:1,status:counts.differentRGBVertexPairs?'Controlled source-only RGB differences found; original light-generation/kernel confirmation and admission review required before proposal.':'No RGB difference in bounded controlled source-only comparison; source buffer/timing differences remain scoped unknown.',scope:design.stage1,counts,results,differences,inputs,limits:['nativePointLightColor is the production kernel already covered by retained original fixtures; no new original instructions were executed here.','The original499720 uses a retained owner+38 buffer before its render callback. Retained pose inputs here are explicit buffer states, not synchronized live timing.','Torch ages0..254 are controlled independent updater states. Same-scene source records do not establish actual concurrent RNG ages, camera visibility, all owner admission, pool order or live rendered color.','Individual original-input colors bypass owner/camera admission for diagnosis; current result is actual NativeDynamicLights with its geometric owner bound gate. Any differing pair needs separate admission review.','Source vertices are compared after deindexed production lighting; per-draw display/rasterization, texture modulation, fog and framebuffer output are outside scope.']};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});console.log(JSON.stringify({output,sha256:sha(output),counts,first:differences.slice(0,2)}));
