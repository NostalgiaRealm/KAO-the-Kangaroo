/** Compare unchanged production sphere queries and canonical integer bounds
 * with the bounded original bridge evidence; no source or assets are changed. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {TriangleWorld} from '../src/game/collision.js';
import {poseNativeProxyWorld} from '../src/proxy-world-pose.js';
import {nativeSupportPlacement} from '../src/game/player-support.js';
import {selectNativeProxyPose} from '../src/proxy-animation.js';
const output=process.argv[2];assert(output&&!fs.existsSync(output));
const sha=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex');
const source='evidence/native/proxy-query-bounds-original-20261026-b.json',native=JSON.parse(fs.readFileSync(source));
const parent=native.sourceCase.report,pose=JSON.parse(fs.readFileSync(parent)).cases[native.sourceCase.case],model=JSON.parse(fs.readFileSync(pose.modelPath));
const nativeToPrepared=b=>({min:[b[0],b[1],-b[5]],max:[b[3],b[4],-b[2]]});
const paths=[source,parent,pose.modelPath,'src/proxy-collision.js','src/proxy-world-pose.js','src/proxy-animation.js','src/game/player-support.js','src/game/collision.js','src/game/native-camera-collision.js','src/proxy-collision-plane.js','tools/analyze_proxy_query_bounds.mjs'];
const before=Object.fromEntries(paths.map(p=>[p,sha(p)]));
const endpointComparisons=[];
for(const row of native.endpointPoses){
 const motion=model.motions[0],selection=selectNativeProxyPose({frame:row.frame,frameCount:motion.frameCount,flags:pose.placement.flags|0x100000,playing:false,tick:0}),out=new Float32Array(row.nativeVertices.length*3);
 poseNativeProxyWorld(model,motion,motion,selection,nativeSupportPlacement(pose.placement),out);
 const vertices=Array.from({length:out.length/3},(_,i)=>[out[i*3],out[i*3+1],-out[i*3+2]]);
 const raw=[0,1,2].map(a=>Math.min(...vertices.map(v=>v[a]))).concat([0,1,2].map(a=>Math.max(...vertices.map(v=>v[a]))));
 const rounded=raw.map((v,i)=>i<3?Math.floor(v):Math.ceil(v));
 endpointComparisons.push({frame:row.frame,vertexCount:vertices.length,verticesExactlyMatchOriginal:JSON.stringify(vertices)===JSON.stringify(row.nativeVertices),rawBoundsMatch:JSON.stringify(raw)===JSON.stringify(row.rawBounds),roundedBoundsMatch:JSON.stringify(rounded)===JSON.stringify(row.shortBounds)});
}
const worlds=new Map();
for(const [name,bounds] of [['currentInstantaneous',native.instantaneousBounds],['candidateNativeOwnerBounds',native.cachedBounds]]){
 const world=new TriangleWorld([]),part={kind:'proxy',name:pose.name,sourceOffset:pose.placement.sourceOffset,flags:pose.placement.flags,positions:new Float32Array(pose.nativeWorldVertices.flatMap(([x,y,z])=>[x,y,-z])),indices:pose.faceIndices.flat(),types:pose.faceTypes,nativeProxyPlane:true,bounds:nativeToPrepared(bounds)};
 world.updateDynamicPart(part);worlds.set(name,world);
}
const queries=native.queries.map(q=>({name:q.name,preparedPosition:[q.nativePosition[0],q.nativePosition[1],-q.nativePosition[2]],radius:q.radius,original:q.results.nativeCached,production:Object.fromEntries([...worlds].map(([name,world])=>{const contacts=world.sphereQuery({x:q.nativePosition[0],y:q.nativePosition[1],z:-q.nativePosition[2]},q.radius);return[name,{contactCount:contacts.length,faces:contacts.map(i=>i.faceIndex)}];}))}));
const matchesNative=mode=>queries.every(q=>q.production[mode].contactCount===q.original.contactCount&&JSON.stringify(q.production[mode].faces)===JSON.stringify(q.original.faces));
const report={schema:1,scope:'Actual production TriangleWorld/nativeSphereQuery on unchanged retained original geometry and planes. Only separately constructed owner bounds differ between the two controlled worlds. Canonical PD016 endpoint helper is compared with two newly captured native endpoint poses.',endpointComparisons,queries,currentMatchesNative:matchesNative('currentInstantaneous'),candidateOwnerBoundsMatchesNative:matchesNative('candidateNativeOwnerBounds'),inputs:before,limitations:['One original Level8 bridge and five controlled sphere queries, not observed player contact.','Candidate bounds are supplied from original evidence; no product bound-cache implementation exists yet.','No floor-query, ray, camera route, visibility, sound, browser, Wine or campaign outcome.']};
assert(endpointComparisons.every(c=>c.verticesExactlyMatchOriginal&&c.rawBoundsMatch&&c.roundedBoundsMatch));
assert.equal(report.currentMatchesNative,false);assert.equal(report.candidateOwnerBoundsMatchesNative,true);
assert.deepEqual(Object.fromEntries(paths.map(p=>[p,sha(p)])),before);
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({output,sha256:sha(output),endpointComparisons,currentMatchesNative:report.currentMatchesNative,candidateOwnerBoundsMatchesNative:report.candidateOwnerBoundsMatchesNative,queries},null,2));
