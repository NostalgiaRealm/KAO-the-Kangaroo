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
const output='evidence/browser/level10-finish-geometry-C4EJp4cE.json';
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
const part=data.collisions.find(c=>c.sourceOffset===8330);assert.equal(part.name,'detach3');assert.ok(part.flags&0x4000);
const vertex=i=>part.positions.slice(i*3,i*3+3),mean=(a,b)=>a.map((v,i)=>(v+b[i])/2);
// Cross-section centres derive from actual floor vertices, in increasing Z.
const sections=[
 [[15264.5595703125,272.4033203125,15619.8828125],[15573.28125,272.440185546875,15754.7470703125]],
 [[15209.86328125,272.4033203125,15887.201171875],[15518.5849609375,272.440185546875,16022.064453125]],
 [[15137.3837890625,272.4033203125,16159.318359375],[15446.10546875,272.440185546875,16294.1826171875]],
 [[15044.890625,272.4033203125,16427.361328125],[15353.6123046875,272.440185546875,16562.224609375]],
];
for(const section of sections)for(const v of section)assert.ok(Array.from({length:part.positions.length/3},(_,i)=>vertex(i)).some(actual=>actual.every((n,i)=>n===v[i])),'Section is not authored geometry');
const waypoints=sections.map((v,i)=>({name:`authored-section-${i}`,position:mean(...v),edges:v}));
waypoints.push({name:'teleport-axis-inside-zone',position:[15160,272.421630859375,16572.7],basis:'Authored teleport min X/Z reflected; Y queried from floor, not a proposed live pose.'});
function inspect(position,objectMask){const hit=world.floorAt(point(position),{above:50,objectMask});if(!hit)return{query:position,objectMask,floor:null};const basePoint={x:position[0],y:hit.y,z:position[2]};events.player.position=basePoint;const probe={...basePoint,y:basePoint.y+20};return{query:position,objectMask,floor:floorSummary(hit),boardObstacleProbe:{center:probe,radius:10,mask:21,contacts:hitList(world.sphereQuery(probe,10,{objectMask:21,ignoreOwner:380858}))},ordinaryBodyProbe:{center:{...basePoint,y:basePoint.y+40},radius:25,mask:9,contacts:hitList(world.sphereQuery({...basePoint,y:basePoint.y+40},25,{objectMask:9,ignoreOwner:380858}))},exitPredicate:inside(),exitPoint:[basePoint.x,basePoint.y+64,basePoint.z],vehicleFireAllowed:nativeVehicleFireAllowed(basePoint,events.zones.values())};}
const corridor=[];
for(let leg=0;leg<waypoints.length-1;leg++){
 const a=waypoints[leg].position,b=waypoints[leg+1].position,dx=b[0]-a[0],dz=b[2]-a[2],length=Math.hypot(dx,dz),count=Math.ceil(length/20),side=[-dz/length,dx/length];
 for(let i=leg?1:0;i<=count;i++){const t=i/count;for(const lateral of [-30,0,30]){const p=[a[0]+dx*t+side[0]*lateral,272.5,a[2]+dz*t+side[1]*lateral];corridor.push({leg,step:i,lateral,vehicle:inspect(p,24),ordinary:inspect(p,9)});}}
}
const finalWaypoints=waypoints.map(w=>({...w,vehicle:inspect(w.position,24),ordinary:inspect(w.position,9)}));
// An interior face point is an independent query operand, not a simulated
// arrival. Repeat only this geometry query before/after actual prog_ini.
const face2=data.collisions.find(c=>c.name==='face2'),face2Points=[0,5,6,7].map(i=>{const vertices=face2.indices.slice(i*3,i*3+3).map(j=>face2.positions.slice(j*3,j*3+3));return{triangle:i,position:vertices[0].map((_,j)=>vertices.reduce((s,v)=>s+v[j],0)/3)};});
function gateQueries(){return face2Points.map(row=>({...row,vehicle:inspect(row.position,24),ordinary:inspect(row.position,9),vehicleSphere:hitList(world.sphereQuery(point(row.position),10,{objectMask:21}))}));}
const gateAfter=gateQueries();objects.restore(savedBefore);const gateBefore=gateQueries();objects.restore(savedAfter);
const relevantOwners=[1262,3488,4464,6136,8330,46816,210354].map(state);
const floorTriangles=part.types.map((type,i)=>({triangle:i,face:part.faceIndices[i],type,material:(type&60)>>>2,plane:part.planes[i],vertices:part.indices.slice(i*3,i*3+3).map(vertex)}));
const face2OrdinaryTriangles=face2Points.map(row=>({triangle:row.triangle,vertices:face2.indices.slice(row.triangle*3,row.triangle*3+3).map(j=>face2.positions.slice(j*3,j*3+3))}));
const terrain={floorTriangles,gateTriangles:face2OrdinaryTriangles,nearbyProxies:colliders.map(({actor,placement})=>({name:placement.name,model:placement.model,sourceOffset:placement.sourceOffset,flags:placement.flags,position:placement.position,frame:actor.frame,playing:actor.playing,bounds:scene.objectBounds(objects.get(placement.sourceOffset))})).filter(a=>a.bounds.max[0]>14900&&a.bounds.min[0]<15750&&a.bounds.max[2]>15500&&a.bounds.min[2]<17000)};
const summary={queries:corridor.length,missingVehicleFloor:corridor.filter(r=>!r.vehicle.floor).length,missingOrdinaryFloor:corridor.filter(r=>!r.ordinary.floor).length,vehicleOwners:[...new Set(corridor.map(r=>r.vehicle.floor?.owner))],ordinaryOwners:[...new Set(corridor.map(r=>r.ordinary.floor?.owner))],vehicleMaterials:[...new Set(corridor.map(r=>r.vehicle.floor?.material))],unsafeMaterial0:corridor.filter(r=>r.vehicle.floor?.material===0&&!r.vehicle.floor.safeLeaveOwner).length,boardObstacleRows:corridor.filter(r=>r.vehicle.boardObstacleProbe?.contacts.length).length,ordinaryBodyObstacleRows:corridor.filter(r=>r.ordinary.ordinaryBodyProbe?.contacts.length).length,exitPredicateRows:corridor.filter(r=>r.ordinary.exitPredicate).length};
for(const file of ['tools/plan_level10_finish_geometry.mjs','tools/run_frozen_planner.py','evidence/browser/level10-course-geometry-C4EJp4cE-v2.json','evidence/native/pseudocode/0045f4b0.c','evidence/native/pseudocode/00469380.c','evidence/native/pseudocode/0043dfc0.c','evidence/native/pseudocode/0043e3b0.c'])sources[file]=sha(fs.readFileSync(file==='tools/run_frozen_planner.py'?path.join(path.dirname(fs.realpathSync('evidence')),file):file));
const report={bundle,scope:'Immutable C4 prepared geometry plus actual prog_ini execution at frame0 and archived collision/zone predicates. No player/AI/vehicle physics, control schedule, route simulation, browser, Wine, save, transition dispatch or earned progress. Authored cross-section centres form an unexecuted candidate transect; radius/point samples do not prove continuous body clearance, dynamic arrival, safe dismount animation or finish traversal. Initial proxy poses included; future animated tree poses are not advanced.',manifest:process.env.KAO_PLANNING_MANIFEST,sources,script:data.scripts.prog_ini,runningScript:data.scripts.prog_run,initialization:{facesBefore,facesAfter,initializedTrees,unsupported:[...events.events.unsupported],pendingRequests:events.requests},zones:{end,noJump},nativeRules:{vehicleFloor:{function:'0045f4b0',mask:24,above:50,groundedThreshold:10,retainedMaterials:[2,3],safeLeaveOwnerFlag:0x4000,notes:'Grounded non2/3 floor on owner0x4000 avoids100 damage in ordinary safe-leave branch. Prior-grounded unsafe floor can select earlier fatal branch; owner0x8000 may activate/requery. These are source rules, not emulated here.'},obstacle:{function:'00469380',mask:21,radius:10,centerYOffset:20},collideFO:{function:'0043dfc0',falseSetsRuntimeBit:16,doesNotHide:true,excludedMasks:[24,21],ordinaryMask9Retained:true},zone:{function:'0043e3b0',heroOffsetY:64,inclusive:true,enabledRequired:true},vehicleDefinition:definition},relevantOwners,terrain,waypoints:finalWaypoints,corridor,gateBefore,gateAfter,summary};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({output,summary,waypoints:finalWaypoints.map(w=>({name:w.name,position:w.position,vehicleFloor:w.vehicle.floor,exit:w.ordinary.exitPredicate}))},null,2));
