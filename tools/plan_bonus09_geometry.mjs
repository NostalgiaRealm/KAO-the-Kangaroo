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
const output='evidence/browser/bonus09-initialized-geometry-C4EJp4cE.json';
assert.ok(!fs.existsSync(output),'Refusing to overwrite evidence');
const sha=b=>crypto.createHash('sha256').update(b).digest('hex'),sources={},cache=new Map();
const index=JSON.parse(fs.readFileSync('evidence/browser/C4EJp4cE-validation-index.json'));
const runtimeBySuffix=new Map(index.runtime.files.map(row=>[row.archive.split('/assets/')[1],row]));
function read(relative){const file=path.join(base,relative),bytes=fs.readFileSync(file),digest=sha(bytes);assert.equal(digest,runtimeBySuffix.get(relative)?.sha256,`Archived asset changed: ${relative}`);sources[file]=digest;return bytes.toString();}
function json(relative){if(!cache.has(relative))cache.set(relative,JSON.parse(read(relative)));return cache.get(relative);}
const data=json('scenes/bonus.09.json');
assert.equal(data.motionObjects.length,9);assert.ok(data.enemies.every(a=>!a.enabledWin));
const objects=new NativeObjectStates(data,{difficulty:2}),world=new TriangleWorld(data.collisions,256,{objectStates:objects});
const enemies=new NativeEnemies(data.enemies,{models:new Map(),definitions:new Map(),coordinateZ:-1,difficulty:2});
const scene={id:data.id,data,difficulty:2,scene:new Scene(),proxyActors:new Map(),enemies,objectStates:objects,collisionWorld:world,sky:{object:new Object3D()},props:{...data.config},sea:{active:true,height:0}};
scene.objectBounds=state=>{if(state.kind!=='proxy'){if(!state.local)return state.bounds;const box=new Box3();box.min.fromArray(state.bounds.min);box.max.fromArray(state.bounds.max);box.applyMatrix4(scene.events.transforms.get(state.id).matrix);return {min:box.min.toArray(),max:box.max.toArray()};}const mesh=scene.proxyActors.get(state.name.toLowerCase())?.mesh;if(!mesh)return null;const box=new Box3().setFromObject(mesh,true);return{min:box.min.toArray(),max:box.max.toArray()};};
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
events.start();scene.updateCollisionWorld();
assert.deepEqual([...events.events.unsupported],[]);assert.deepEqual(events.events.diagnostics,[]);
const point=v=>({x:v[0],y:v[1],z:v[2]});
function floor(position){const hit=world.floorAt(point(position),{above:50,objectMask:9});if(!hit)return null;
 const state=objects.get(hit.object);return {y:hit.y,owner:hit.object,name:state.name,kind:state.kind,normal:hit.normal,material:(hit.surfaceFlags&60)>>>2,type:hit.surfaceFlags,flags:state.flags,runtimeFlags:state.runtimeFlags};}
const pickups=data.bonuses.map((b,index)=>({index,...b,floor:floor(b.position)}));
const moving=[...events.moving].map(([name,r])=>({name,id:r.id,frame:r.motion.frame,playing:r.motion.playing,position:r.motion.sample(0).position,bounds:scene.objectBounds(objects.get(r.id)),tracks:r.tracks}));
const staticStands=data.collisions.filter(p=>p.kind==='static'&&p.name.startsWith('stand')).map(p=>({name:p.name,id:p.sourceOffset,bounds:p.bounds,flags:p.flags}));
const grid=[];for(let z=-1050;z<=1800;z+=40)for(let x=-4750;x<=-2150;x+=40)grid.push({x,z,floor:floor([x,100,z])});
const finish=events.zones.get('zone_finish'),exitPredicate=events.resolve({object:'z_zone_finish',method:'binside',args:[{reference:'c_denis'}]});
const exitCenter=finish.min.map((v,i)=>(v+finish.max[i])/2),exitFloor=floor([exitCenter[0],100,exitCenter[2]]);
events.player.position=point([exitCenter[0],exitFloor?.y??0,exitCenter[2]]);
const loadedScene=path.join(base,'scenes/bonus.09.json'),bjScene=loadedScene.replace('validated-C4EJp4cE-site','validated-BJtlFwMf-site');
const assetCompatibility={C4:sha(fs.readFileSync(loadedScene)),BJ:sha(fs.readFileSync(bjScene))};assert.equal(assetCompatibility.C4,assetCompatibility.BJ);
sources['tools/plan_bonus09_geometry.mjs']=sha(fs.readFileSync('tools/plan_bonus09_geometry.mjs'));
const report={bundle,scope:'Authored bonus09 geometry after actual prog_ini, frame0, with all47 posed proxies and9 paused original moving tracks. Source parser plus floor queries only; no player/AI/physics update, stand-trigger dispatch, collapse/explosion, collection, deadline, bonus return, save or earned traversal. Grid points and pickup-centre floor hits do not prove body clearance or reachable jumps. C4/BJ scene hashes match but this is not a BJ runtime-state replay.',manifest:process.env.KAO_PLANNING_MANIFEST,sources,assetCompatibility,
 spawn:data.spawn,spawnFloor:floor(data.spawn.position),config:data.config,pickups,moving,staticStands,
 initializedProxies:[...scene.proxyActors].map(([name,a])=>({name,position:a.mesh.position.toArray(),frame:a.frame,playing:a.playing})),
 initialRules:events.events.initial.rules,runningRules:events.events.running.rules,zones:[...events.zones.values()],
 exit:{center:exitCenter,floor:exitFloor,base:events.player.position,predicate:exitPredicate()},grid,
 summary:{coinItems:pickups.length,fixedCoinValue:pickups.filter(p=>p.type===0).length,initialMovingFloorCoins:pickups.filter(p=>p.floor?.kind==='moving').length,initialStaticFloorCoins:pickups.filter(p=>p.floor?.kind==='static').length,initialNoFloorCoins:pickups.filter(p=>!p.floor).length,gridSamples:grid.length,unsupported:[...events.events.unsupported]}};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({output,summary:report.summary,moving:moving.map(({name,id,frame,playing,position,bounds})=>({name,id,frame,playing,position,bounds})),exit:report.exit},null,2));
