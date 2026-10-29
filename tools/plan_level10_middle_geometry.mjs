/** Source/initialized geometry only: no player or scene simulation ticks. */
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
const output='evidence/browser/level10-middle-geometry-C4EJp4cE.json';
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

// Slice actual authored material3 triangles at fixed Z. Intersections are
// unexecuted geometry operands, then tested against the initialized world.
const sections=[];
for(let z=-16600;z>=-19800;z-=100){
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
 sections.push({z,candidates:groups.filter(group=>group.lo<12000&&group.hi>7500).map(group=>{
  const x=(group.lo+group.hi)/2,query={x,y:group.maxY+1,z};
  const hit=world.floorAt(query,{above:50,objectMask:24});
  const center=hit?{x,y:hit.y+20,z}:null;
  return {...group,width:group.hi-group.lo,query,floor:floorSummary(hit),
   boardObstacleProbe:center?{center,radius:10,mask:21,contacts:hitList(world.sphereQuery(center,10,{objectMask:21,ignoreOwner:380858}))}:null};
 })});
}
const nearbyProxies=colliders.map(({placement,actor})=>({name:placement.name,model:placement.model,sourceOffset:placement.sourceOffset,flags:placement.flags,position:placement.position,frame:actor.frame,playing:actor.playing,bounds:scene.objectBounds(objects.get(placement.sourceOffset))})).filter(a=>a.bounds.max[0]>7500&&a.bounds.min[0]<12000&&a.bounds.max[2]>-20100&&a.bounds.min[2]<-16500);
sources['tools/plan_level10_middle_geometry.mjs']=sha(fs.readFileSync('tools/plan_level10_middle_geometry.mjs'));
const summary={sections:sections.length,candidates:sections.reduce((n,s)=>n+s.candidates.length,0),noGeometrySections:sections.filter(s=>!s.candidates.length).map(s=>s.z),noFloorCandidates:sections.flatMap(s=>s.candidates.filter(c=>!c.floor).map(c=>({z:s.z,query:c.query}))),obstacleCandidates:sections.flatMap(s=>s.candidates.filter(c=>c.boardObstacleProbe?.contacts.length).map(c=>({z:s.z,query:c.query,contacts:c.boardObstacleProbe.contacts})))};
const report={bundle,scope:'Conditional middle section after a proposed, unvalidated first crossing; no actual or successful model endpoint exists at8600/-16600. Source-only authored cross-sections plus actual prog_ini atframe0 and archived floor/sphere queries. No simulation, vehicle/control input, jump, browser, Wine or earned progression. Candidate centres and sampled radius10 probes do not prove swept clearance or feasibility; future animated proxy poses are not advanced. Separate candidates are not bridges over gaps.',manifest:process.env.KAO_PLANNING_MANIFEST,sources,initialization:{facesBefore,facesAfter,initializedTrees},sections,nearbyProxies,summary};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({output,summary,sections:sections.map(s=>({z:s.z,candidates:s.candidates.map(c=>({x:c.query.x,width:c.width,y:c.floor?.y,material:c.floor?.material,contacts:c.boardObstacleProbe?.contacts.length}))}))},null,2));
