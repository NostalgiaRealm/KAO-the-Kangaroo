/** Read-only U04 display-producer diagnosis. Reuses four retained original
 * world poses; does not execute original code, a renderer, or a test suite. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {BufferGeometry,Float32BufferAttribute,Mesh,MeshBasicMaterial,Vector3} from 'three';
import {ModelAnimation} from '../src/animation.js';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';
import {createNativeModelDrawViews} from '../src/model-draw.js';
import {poseNativeProxyWorld} from '../src/proxy-world-pose.js';
import {nativeSupportPlacement} from '../src/game/player-support.js';

const output=process.argv[2];assert(output,'Expected a new report path');
const hash=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex');
const input='evidence/native/proxy-pose-arithmetic-original-20261026.json';
const original=JSON.parse(fs.readFileSync(input));
for(const[p,h]of Object.entries(original.inputs))assert.equal(hash(p),h,p);
const product=['src/animation.js','src/proxy-transform.js','src/model-draw.js','src/model-lighting.js','src/native-keyed-texture.js','src/native-texture.js','src/proxy-world-pose.js','src/proxy-animation.js','src/scene-events.js','src/scene.js','src/game/player-support.js','src/projection.js'];
const dependency=['node_modules/three/package.json','node_modules/three/src/renderers/WebGLRenderer.js','node_modules/three/src/renderers/webgl/WebGLUniforms.js','node_modules/three/src/renderers/shaders/ShaderChunk/project_vertex.glsl.js'];
const paths=[input,...product,...dependency,'tools/review_proxy_display_producer.mjs'];
const inputs=Object.fromEntries(paths.map(p=>[p,hash(p)]));
const difference=(a,b)=>{assert.equal(a.length,b.length);const changed=a.flatMap((value,index)=>value===b[index]?[]:[{index,actual:value,original:b[index],absolute:Math.abs(value-b[index])}]);return{differentComponents:changed.length,maxAbsolute:Math.max(0,...changed.map(r=>r.absolute)),first:changed.slice(0,4)};};
const results=[];
for(const c of original.cases.slice(0,4)){
 const scenePath=`public/assets/scenes/${c.scene}.json`,scene=JSON.parse(fs.readFileSync(scenePath));
 const placement=scene.proxies.find(p=>p.sourceOffset===c.placement.sourceOffset);assert(placement);
 for(const k of ['flags','position','rotationRaw','scale','model'])assert.deepEqual(placement[k],c.placement[k]);
 assert.equal(placement.flags&0x2010,0,'This audit selects only ordinary, non-deforming source proxies');
 assert(placement.flags&2);assert.equal(placement.flags&64,0);
 const data=JSON.parse(fs.readFileSync(c.modelPath)),selection=c.selected;
 assert.equal(selection.sourceMotion,selection.targetMotion);
 const geometry=new BufferGeometry();geometry.setAttribute('position',new Float32BufferAttribute(data.mesh.positions,3));geometry.setIndex(data.mesh.indices);
 const mesh=new Mesh(geometry,new MeshBasicMaterial());mesh.position.fromArray(placement.position);mesh.scale.setScalar(placement.scale);applyNativeProxyRotation(mesh,placement.rotationRaw);mesh.updateMatrixWorld(true);
 const animation=new ModelAnimation(data,mesh);animation.motion=data.motions[selection.sourceMotion];animation.poseFrames(selection.sourceFrame,selection.targetFrame,selection.weight);
 const draw=createNativeModelDrawViews(mesh,data);draw.attach();
 const positions=geometry.getAttribute('position'),submitted=new Set();
 for(const view of draw.views){assert.equal(view.geometry.getAttribute('position'),positions);const {start,count}=view.geometry.drawRange;for(let i=start;i<start+count;i++)submitted.add(data.mesh.sourceIndices[view.geometry.index.array[i]]);}
 // This is a diagnostic materialization of the current local+owner geometry,
 // not the GPU's fused model-view/projection arithmetic or a readback.
 const conceptualWorld=[],p=new Vector3();
 for(let i=0;i<animation.vertices.length;i+=3){p.fromArray(animation.vertices,i).applyMatrix4(mesh.matrixWorld);conceptualWorld.push(p.x,p.y,p.z);}
 const materializedWorld=conceptualWorld.map(Math.fround),expected=c.nativeWorldVertices.flatMap(v=>[v[0],v[1],-v[2]]);
 const canonical=new Float32Array(expected.length);assert(poseNativeProxyWorld(data,animation.motion,animation.motion,selection,nativeSupportPlacement(placement),canonical));
 assert.deepEqual(Array.from(canonical),expected);
 for(let i=0;i<data.mesh.sourceIndices.length;i++)for(let j=0;j<3;j++)assert.equal(positions.array[i*3+j],animation.vertices[data.mesh.sourceIndices[i]*3+j]);
 const drawnIndices=[...submitted].sort((a,b)=>a-b).flatMap(i=>[i*3,i*3+1,i*3+2]);
 const renderedDiagnostic=difference(drawnIndices.map(i=>materializedWorld[i]),drawnIndices.map(i=>expected[i]));
 assert(renderedDiagnostic.differentComponents>0);
 results.push({scene:c.scene,name:c.name,sourceOffset:placement.sourceOffset,model:c.modelPath,frame:c.frame,quarter:c.quarter,selection,flags:placement.flags,sourceInitScript:scene.scripts.prog_ini,
  geometry:{sourceVertices:expected.length/3,submittedSourceVertices:submitted.size,commandViews:draw.views.length,submittedIndices:draw.views.reduce((n,v)=>n+v.geometry.drawRange.count,0),displayAttributesShared:true,sourceIndicesMatch:true},
  materializedLocalThenOwnerDiagnostic:difference(materializedWorld,expected),submittedVertexDiagnostic:renderedDiagnostic,
  canonicalWorldDifference:difference(Array.from(canonical),expected),localVertices:Array.from(animation.vertices),ownerMatrix:mesh.matrixWorld.toArray(),nativePreparedWorld:expected,materializedLocalThenOwnerWorld:materializedWorld});
 draw.dispose();geometry.dispose();mesh.material.dispose();inputs[scenePath]=hash(scenePath);inputs[c.modelPath]=hash(c.modelPath);
}
for(const[p,h]of Object.entries(inputs))assert.equal(hash(p),h,p);
const report={schema:1,scope:'Four current production display-pose and command-view constructions compared with retained original callback world vertices. New source-only diagnostic, no original execution, WebGL, browser, build or campaign.',
 status:'A supplied ordinary-proxy display producer retains a different local/owner decomposition. The rounded world materialization differs; actual GPU output and visible effect remain unmeasured.',
 nativeConsumer:'004a9f30 and004aa480 call owner callback(owner,1), then00494f00(owner+3c,owner+38,global0057d728,owner+44) for ordinary non-exploded proxies. Their source projection input is the retained callback world buffer.',
 portConsumer:'SceneEvents.render calls ModelAnimation.poseFrames; native model draw views share its deindexed local position attribute. Three composes camera.matrixWorldInverse*object.matrixWorld on CPU, uploads a float32 modelViewMatrix, and the GPU multiplies local transformed positions then projectionMatrix.',
 counts:{cases:results.length,originalVertices:results.reduce((n,c)=>n+c.geometry.sourceVertices,0)},results,inputs,
 limits:['The local+owner result is materialized at float32 solely to compare with the native world buffer; it is not an observed GPU intermediate.',
 'Three actually composes model-view before its vertex multiply, so existing world-coordinate equality or inequality alone cannot establish final projected coordinates or pixels.',
 'Original494f00 was not executed here or in the retained PD016 world captures. No new camera, clip flags, screen coordinates, visibility, rasterization or pixel parity claim.',
 'Only supplied Level3 conveyor and Level8 bridge frame0 quarters0/1; neither full-scene visibility nor an earned/live timeline is observed.',
 'Full RGB, adapted aspect ratio, projection configuration, shading, alpha and animation scheduling are outside any proposed producer correction.']};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({output,sha256:hash(output),counts:report.counts,results:results.map(r=>({scene:r.scene,name:r.name,quarter:r.quarter,vertices:r.geometry.submittedSourceVertices,difference:r.materializedLocalThenOwnerDiagnostic}))}));
