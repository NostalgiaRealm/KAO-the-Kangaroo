/** Bounded middle revision and rock/ramp lines: initialized geometry only, no simulation ticks. */
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {Scene,Object3D,Mesh,BufferGeometry,Float32BufferAttribute,MeshBasicMaterial,Box3} from 'three';
import {ModelAnimation} from '../src/animation.js';
import {NativeProxyCollision} from '../src/proxy-collision.js';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';
import {TriangleWorld,nativeFloorHit} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
import {NativeEnemies} from '../src/game/enemies.js';
import {SceneEvents} from '../src/scene-events.js';
import {nativeVehicleFireAllowed} from '../src/game/zone-types.js';

const bundle='index-C4EJp4cE.js',base=path.resolve(process.argv[2]??'');
assert.equal(process.env.KAO_PLANNING_SOURCE_BUNDLE,bundle,'Use exact C4 frozen source runner');
assert.ok(process.env.KAO_PLANNING_MANIFEST,'Frozen source manifest required');
assert.ok(base.endsWith('/validated-C4EJp4cE-site/assets'),'Exact archived C4 assets required');
const output='evidence/browser/level10-ramp-gate-and-landing-C4EJp4cE.json';
assert.ok(!fs.existsSync(output),'Refusing to overwrite evidence');
const sha=b=>crypto.createHash('sha256').update(b).digest('hex'),sources={},cache=new Map();
const index=JSON.parse(fs.readFileSync('evidence/browser/C4EJp4cE-validation-index.json'));
const runtimeBySuffix=new Map(index.runtime.files.map(row=>[row.archive.split('/assets/')[1],row]));
function read(relative){const file=path.join(base,relative),bytes=fs.readFileSync(file),digest=sha(bytes);assert.equal(digest,runtimeBySuffix.get(relative)?.sha256,`Archived asset changed: ${relative}`);sources[file]=digest;return bytes.toString();}
function json(relative){if(!cache.has(relative))cache.set(relative,JSON.parse(read(relative)));return cache.get(relative);}
const data=json('scenes/level.10.json'),definition=read('text/objects/decha/control.def');
assert.equal(data.motionObjects.length,0);assert.ok(data.enemies.every(a=>!a.enabledWin));
const objects=new NativeObjectStates(data,{difficulty:2}),world=new TriangleWorld(data.collisions,256,{objectStates:objects});
const enemies=new NativeEnemies(data.enemies,{models:new Map(),definitions:new Map(),coordinateZ:-1,difficulty:2});
const scene={id:data.id,data,difficulty:2,scene:new Scene(),proxyActors:new Map(),enemies,objectStates:objects,collisionWorld:world,sky:{object:new Object3D()},props:{...data.config},sea:{active:true,height:0}};
scene.objectBounds=state=>{if(state.kind!=='proxy')return state.bounds;const mesh=scene.proxyActors.get(state.name.toLowerCase())?.mesh;if(!mesh)return null;const box=new Box3().setFromObject(mesh,true);return{min:box.min.toArray(),max:box.max.toArray()};};
objects.getBounds=state=>scene.objectBounds(state);objects.getMeshes=state=>state.kind==='proxy'?[scene.proxyActors.get(state.name.toLowerCase())?.mesh].filter(Boolean):[];
const colliders=[];
for(const placement of data.proxies){
 const model=json(`models/objects/${placement.model.toLowerCase()}/output.bin.json`),geometry=new BufferGeometry();geometry.setAttribute('position',new Float32BufferAttribute(model.mesh.positions,3));
 const mesh=new Mesh(geometry,new MeshBasicMaterial());mesh.position.fromArray(placement.position);mesh.scale.setScalar(placement.scale);applyNativeProxyRotation(mesh,placement.rotationRaw);
 const animation=new ModelAnimation(model,mesh);animation.apply();
 const actor={data:model,mesh,animation,sourceOffset:placement.sourceOffset,flags:placement.flags,frame:0,playing:false,reverse:false,complete:false};scene.proxyActors.set(placement.name.toLowerCase(),actor);scene.scene.add(mesh);colliders.push({actor,placement,collider:new NativeProxyCollision(model,placement)});
}
objects.apply();
scene.updateCollisionWorld=()=>{world.setMotionTransforms(scene.events.transforms,2);scene.scene.updateMatrixWorld(true);for(const {actor,collider} of colliders)world.updateDynamicPart(collider.update(actor.animation.vertices,actor.mesh.matrixWorld));};
const events=new SceneEvents(scene,{deferStart:true});events.random.state=1;
// A detached point holder serves the authored bInside resolver only. No player
// constructor/update, movement, contact side effects or running script executes.
events.player={position:{x:0,y:0,z:0}};
const state=key=>{const s=objects.get(key);return{id:s.id,name:s.name,kind:s.kind,flags:s.flags,nativeFlags:s.nativeFlags,runtimeFlags:s.runtimeFlags,visible:s.visible,zoneHidden:s.zoneHidden,collisionEnabled:objects.collisionEnabled(s),bounds:scene.objectBounds(s)};};
const facesBefore=['x_face1','x_face2'].map(state),savedBefore=objects.capture();
events.start();scene.updateCollisionWorld();
assert.deepEqual([...events.events.unsupported],[]);assert.deepEqual(events.events.diagnostics,[]);assert.equal(events.requests.length,0);
const facesAfter=['x_face1','x_face2'].map(state),savedAfter=objects.capture();
for(let i=0;i<2;i++){assert.equal(facesAfter[i].runtimeFlags,facesBefore[i].runtimeFlags|16);assert.equal(facesAfter[i].visible,facesBefore[i].visible);}
const initializedTrees=[...scene.proxyActors].filter(([,a])=>a.playing).map(([name,a])=>({name,frame:a.frame,sourceOffset:a.sourceOffset}));assert.equal(initializedTrees.length,20);
const end=events.zones.get('zone_the_end'),noJump=events.zones.get('zone_nojump00');
const inside=events.resolve({object:'z_zone_the_end',method:'binside',args:[{reference:'c_denis'}]});
function floorSummary(hit){if(!hit)return null;const s=objects.get(hit.object);return{y:hit.y,owner:hit.object,name:s.name,kind:s.kind,category:hit.category,surfaceFlags:hit.surfaceFlags,material:(hit.surfaceFlags&60)>>>2,ownerFlags:hit.ownerFlags,runtimeFlags:s.runtimeFlags,damage:hit.objectDamage,normal:hit.normal,safeLeaveOwner:!!(hit.ownerFlags&0x4000)};}
const point=v=>({x:v[0],y:v[1],z:v[2]});
const hitList=rows=>rows.map(r=>({owner:r.sourceOffset,name:r.name,kind:r.kind,face:r.faceIndex,type:r.type,material:(r.type&60)>>>2,ownerFlags:objects.get(r.sourceOffset)?.flags,runtimeFlags:objects.get(r.sourceOffset)?.runtimeFlags}));

function triangleInterval(a,b,triangle){
  const cross=(x,y)=>x[0]*y[1]-x[1]*y[0];
  const sign=Math.sign(cross([triangle[1][0]-triangle[0][0],triangle[1][2]-triangle[0][2]],
    [triangle[2][0]-triangle[0][0],triangle[2][2]-triangle[0][2]]));
  if(!sign)return null;
  let lo=0,hi=1;
  for(let i=0;i<3;i++){
    const u=triangle[i],v=triangle[(i+1)%3],edge=[v[0]-u[0],v[2]-u[2]];
    const c=sign*cross(edge,[a[0]-u[0],a[1]-u[2]]),d=sign*cross(edge,[b[0]-a[0],b[1]-a[1]]);
    if(Math.abs(d)<1e-9){if(c<-1e-7)return null;continue;}
    if(d>0)lo=Math.max(lo,-c/d);else hi=Math.min(hi,-c/d);
    if(lo>hi+1e-10)return null;
  }
  return [Math.max(0,lo),Math.min(1,hi)];
}

const sourceMotion='evidence/browser/level10-authored-first-descent-third-pickup-C4EJp4cE.json';
const sourceMotionReport=JSON.parse(fs.readFileSync(sourceMotion));assert.equal(sourceMotionReport.bundle,bundle);
assert.equal(sourceMotionReport.result.end.tick,4817);assert.equal(sourceMotionReport.result.reason,'route waypoint receding');
const gate=[9712,-19304],coinXZ=[9891.3798828125,-19634.009765625];
const extensionZ=-20200,extensionX=coinXZ[0]+(coinXZ[0]-gate[0])/(coinXZ[1]-gate[1])*(extensionZ-coinXZ[1]);
const cases=[
 {name:'observed-gate-to-coin',start:gate,targets:[coinXZ],lateralOffsets:[-40,0,40],scope:'The original steering target9800/-19250 remains until an independent arrival gate9712/-19304, radius35. This static query begins at the nominal gate centre, not an injected motion state. No new controls or movement are executed.'},
 {name:'postcrest-straight-support-only',start:coinXZ,targets:[[extensionX,extensionZ]],lateralOffsets:[-40,0,40],scope:'Conditional projected continuation of the gate-to-coin heading only, not a movement prediction or recommended input/arrival route. Floor map identifies raised-ramp end and lower support; it cannot prove airborne path, landing or impact safety.'}
];
const proxyBounds=[...scene.proxyActors].map(([name,a])=>({name,sourceOffset:a.sourceOffset,playing:a.playing,frame:a.frame,bounds:scene.objectBounds(objects.get(a.sourceOffset))})).filter(o=>o.bounds&&o.bounds.max[0]>9000&&o.bounds.min[0]<10500&&o.bounds.max[2]>-20500&&o.bounds.min[2]<-19000);
const distanceXZ=(p,b)=>Math.hypot(Math.max(b.min[0]-p.x,0,p.x-b.max[0]),Math.max(b.min[2]-p.z,0,p.z-b.max[2]));
for(const line of cases){
 const vertices=[line.start,...line.targets],samples=[],segments=[];
 for(let segment=0;segment<line.targets.length;segment++){
  const a=vertices[segment],b=vertices[segment+1],dx=b[0]-a[0],dz=b[1]-a[1],length=Math.hypot(dx,dz),intervals=[];
  for(const part of data.collisions)for(let i=0;i<part.types.length;i++){
   if(((part.types[i]&60)>>>2)!==3||part.planes[i][1]<.25)continue;
   const triangle=part.indices.slice(i*3,i*3+3).map(j=>part.positions.slice(j*3,j*3+3));
   const interval=triangleInterval(a,b,triangle);if(interval&&interval[1]-interval[0]>1e-10)intervals.push({interval,owner:part.sourceOffset,face:part.faceIndices[i]});
  }
  intervals.sort((a,b)=>a.interval[0]-b.interval[0]);let covered=0;const gaps=[];
  for(const row of intervals){if(row.interval[0]>covered+1e-8)gaps.push([covered,row.interval[0]]);covered=Math.max(covered,row.interval[1]);}
  if(covered<1-1e-8)gaps.push([covered,1]);
  segments.push({segment,a,b,length,projectedMaterial3Intervals:intervals,gaps});
  const count=Math.ceil(length/20);
  for(let j=0;j<=count;j++)for(const lateral of line.lateralOffsets){
   const t=j/count,x=a[0]+dx*t-dz/length*lateral,z=a[1]+dz*t+dx/length*lateral;
   const floor=world.floorAt({x,y:3500,z},{above:50,below:2000,objectMask:24});
   const center=floor?{x,y:floor.y+20,z}:null;
   const contacts=center?hitList(world.sphereQuery(center,10,{objectMask:21,ignoreOwner:380858})):[];
   const obstacleDistances=proxyBounds.map(o=>({owner:o.sourceOffset,name:o.name,playing:o.playing,frame:o.frame,distanceXZ:distanceXZ({x,z},o.bounds)})).sort((a,b)=>a.distanceXZ-b.distanceXZ);
   samples.push({segment,t,lateral,x,z,floor:floorSummary(floor),contacts,nearestProxyAABB:obstacleDistances[0]});
  }
 }
 const floorSamples=samples.filter(s=>s.floor),centerSamples=floorSamples.filter(s=>s.lateral===0),badSamples=samples.filter(s=>!s.floor||s.floor.material!==3||s.contacts.length);
 line.segments=segments;line.samples=samples;line.summary={segments:segments.length,samples:samples.length,projectedGaps:segments.flatMap(s=>s.gaps.map(g=>({segment:s.segment,interval:g}))),badSamples,
  floorY:[Math.min(...floorSamples.map(s=>s.floor.y)),Math.max(...floorSamples.map(s=>s.floor.y))],minimumNormalY:Math.min(...floorSamples.map(s=>s.floor.normal.y)),minimumCenterNormalY:Math.min(...centerSamples.map(s=>s.floor.normal.y)),minimumProxyAABBDistance:Math.min(...samples.map(s=>s.nearestProxyAABB.distanceXZ)),minimumCenterProxyAABBDistance:Math.min(...centerSamples.map(s=>s.nearestProxyAABB.distanceXZ)),owners:[...new Set(floorSamples.map(s=>s.floor.owner))]};
}
const sections=[];
for(let z=-19700;z>=-20200;z-=100){
 const spans=[];
 for(const part of data.collisions)for(let i=0;i<part.types.length;i++){
  if(((part.types[i]&60)>>>2)!==3||part.planes[i][1]<.25)continue;
  const vertices=part.indices.slice(i*3,i*3+3).map(j=>part.positions.slice(j*3,j*3+3));
  if(vertices.every(v=>v[2]>z)||vertices.every(v=>v[2]<z))continue;
  const hits=[];
  for(let edge=0;edge<3;edge++){
   const a=vertices[edge],b=vertices[(edge+1)%3];
   if(a[2]===b[2]){if(a[2]===z)hits.push([a[0],a[1]],[b[0],b[1]]);continue;}
   const t=(z-a[2])/(b[2]-a[2]);if(t>=0&&t<=1)hits.push([a[0]+t*(b[0]-a[0]),a[1]+t*(b[1]-a[1])]);
  }
  hits.sort((a,b)=>a[0]-b[0]);if(hits.length<2||hits.at(-1)[0]-hits[0][0]<.01)continue;
  spans.push({lo:hits[0][0],hi:hits.at(-1)[0],maxY:Math.max(...hits.map(p=>p[1])),owner:part.sourceOffset,face:part.faceIndices[i]});
 }
 spans.sort((a,b)=>a.lo-b.lo);const groups=[];
 for(const span of spans){
  const prior=groups.at(-1);
  if(prior&&span.lo<=prior.hi+.01){prior.hi=Math.max(prior.hi,span.hi);prior.maxY=Math.max(prior.maxY,span.maxY);prior.spans.push(span);}
  else groups.push({lo:span.lo,hi:span.hi,maxY:span.maxY,spans:[span]});
 }
 sections.push({z,candidates:groups.filter(group=>group.lo<11500&&group.hi>9000).map(group=>{
  const x=(group.lo+group.hi)/2,query={x,y:group.maxY+1,z};
  const hit=world.floorAt(query,{above:50,objectMask:24});
  const center=hit?{x,y:hit.y+20,z}:null;
  return {...group,width:group.hi-group.lo,query,floor:floorSummary(hit),
   boardObstacleProbe:center?{center,radius:10,mask:21,contacts:hitList(world.sphereQuery(center,10,{objectMask:21,ignoreOwner:380858}))}:null};
 })});
}
const ramp=data.collisions.find(o=>o.sourceOffset===310676),coin=data.bonuses[1];
const report={bundle,scope:'Gate-to-coin line plus conditional postcrest support map only. Raw triangle XZ coverage, native board floor and sphere queries, and initialized proxy AABB distances. No player, vehicle or script stepping; no controls, jump, collectible, swept body clearance, future animated pose, native runtime, browser or earned claim.',manifest:process.env.KAO_PLANNING_MANIFEST,sources,sourceMotion,proxyBounds,floorQuery:{y:3500,above:50,below:2000,mask:24},obstacleQuery:{floorOffset:20,radius:10,mask:21,ignoreOwner:380858},ramp:{owner:310676,bounds:ramp.bounds,flags:ramp.flags,coin},landingSections:sections,cases};
sources[sourceMotion]=sha(fs.readFileSync(sourceMotion));sources['tools/plan_level10_ramp_gate_geometry.mjs']=sha(fs.readFileSync('tools/plan_level10_ramp_gate_geometry.mjs'));
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({output,cases:cases.map(({name,summary})=>({name,summary}))},null,2));
