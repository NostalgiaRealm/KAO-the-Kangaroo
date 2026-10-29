/** Bounded CPU diagnostic for the observed Boss1 idle-entry divergence.
 * No browser, Wine, controls, saves or sampled actor-state injection. */
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import {pathToFileURL} from 'node:url';
import {Scene,Object3D,Color,Mesh,BufferGeometry,Float32BufferAttribute,MeshBasicMaterial} from 'three';
import {ModelAnimation} from '../src/animation.js';
import {NativeProxyCollision} from '../src/proxy-collision.js';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
import {NativeBosses} from '../src/game/bosses.js';
import {nativeEnemyGeometry} from '../src/game/enemy-geometry.js';
import {SceneEvents} from '../src/scene-events.js';

const inputs=new Set(),read=p=>{inputs.add(p);return fs.readFileSync(p);},json=p=>JSON.parse(read(p));
const output=process.argv[2]||'evidence/native/boss01-patrol-entry-comparison.json';
if(fs.existsSync(output))throw Error('Refusing to overwrite retained diagnostic '+output);
const data=json('public/assets/scenes/boss.01.json'),models={},definitions={},proxyModels={};
for(const e of data.enemies)if(!models[e.id]){
  models[e.id]=json(`public/assets/models/charact/${e.id}/output.bin.json`);
  definitions[e.id]=read(`public/assets/text/charact/${e.id}/enemy.def`).toString();
}
for(const p of data.proxies)proxyModels[p.model]??=json(`public/assets/models/objects/${p.model.toLowerCase()}/output.bin.json`);
const native=json('evidence/reference/boss01-radial32-20261024.json').baseline;
const prior=json('evidence/browser/boss01-browser-radial-C4-20261024-b/capture.json').before;
const baselinePath='evidence/browser/build-DZOuRK_h/src/game/enemies.js';
const versions=[['before',baselinePath],['after','src/game/enemies.js']];
const fields=['yawDegrees','yawIndex','state','frame','clock','pathIndex','pathFraction','pathDirection','pathBlockedTicks'];
const results=[];
for(const [version,modulePath] of versions){
  read(modulePath);const {NativeEnemies}=await import(pathToFileURL(path.resolve(modulePath)));
  const objects=new NativeObjectStates(data),world=new TriangleWorld(data.collisions,256,{objectStates:objects});
  const enemies=new NativeEnemies(data.enemies,{models,definitions,coordinateZ:-1,difficulty:2});
  const p={position:{x:data.spawn.position[0],y:data.spawn.position[1],z:data.spawn.position[2]},yawUnits:data.spawn.rotationRaw[1],health:100,tick:0,config:{}};
  const scene={data,difficulty:2,scene:new Scene(),proxyActors:new Map(),enemies,objectStates:objects,collisionWorld:world,sky:{object:new Object3D()},props:{...data.config},sea:{active:false}};
  scene.scene.background=new Color(0);const colliders=[];
  for(const placement of data.proxies){
    const d=proxyModels[placement.model],geometry=new BufferGeometry();geometry.setAttribute('position',new Float32BufferAttribute(d.mesh.positions,3));
    const mesh=new Mesh(geometry,new MeshBasicMaterial());mesh.position.fromArray(placement.position);mesh.scale.setScalar(placement.scale);applyNativeProxyRotation(mesh,placement.rotationRaw);mesh.visible=Boolean(placement.flags&2)&&!(placement.flags&64);
    const animation=new ModelAnimation(d,mesh);animation.apply();const actor={data:d,mesh,animation,sourceOffset:placement.sourceOffset,flags:placement.flags,frame:0,playing:false,reverse:false,complete:false};
    scene.proxyActors.set(placement.name.toLowerCase(),actor);scene.scene.add(mesh);colliders.push({actor,collider:new NativeProxyCollision(d,placement)});
  }
  const events=new SceneEvents(scene,{deferStart:true});scene.events=events;events.player=p;
  const updateWorld=()=>{world.setMotionTransforms(events.transforms,2);scene.scene.updateMatrixWorld(true);for(const {actor,collider}of colliders)world.updateDynamicPart(collider.update(actor.animation.vertices,actor.mesh.matrixWorld));};
  enemies.floorAt=(point,a)=>world.floorAt(point,{above:a.enemyType===1?0:16})?.y;
  Object.assign(enemies,nativeEnemyGeometry(world,p));
  const query=enemies.patrolBlocked,queries=[];let phase='initialize';
  enemies.patrolBlocked=(point,a)=>{const result=query(point,a);queries.push({phase,tick:p.tick,actor:a.index,point:{...point},actorY:a.position.y,result});return result;};
  const bosses=new NativeBosses(enemies,p,{floorAt:point=>world.floorAt(point,{above:0,objectMask:0})?.y});scene.bosses=bosses;
  const capture=nextTick=>({nextTick,health:p.health,hits:bosses.hits,actors:enemies.actors.map(a=>({index:a.index,id:a.id,position:{...a.position},...Object.fromEntries(fields.map(k=>[k,a[k]]))}))});
  updateWorld();const reset=capture(0);enemies.initialize(p);const initialized=capture(0);events.start();updateWorld();phase='normal';const samples=[];
  for(let tick=0;tick<150;tick++){
    p.tick=tick;events.update(tick,p);updateWorld();
    enemies.update(p,{tick,culling:!!Number(scene.props['fog.enable']),farClip:Number(scene.props['fog.max']??2048)});
    if([125,145,146,150].includes(tick+1))samples.push(capture(tick+1));
  }
  results.push({version,modulePath,reset,initialized,samples,queries,pending:[...enemies.pending,...bosses.pending],scriptUnsupported:events.unsupported?[...events.unsupported]:null});
  for(const {actor}of colliders){actor.mesh.geometry.dispose();actor.mesh.material.dispose();}
}
const comparisons=[];
for(const r of results){
  for(const [label,nextTick,reference]of [['retained-browser',125,prior.actors],['native',145,native.actors]]){
    const sample=r.samples.find(s=>s.nextTick===nextTick);
    comparisons.push({version:r.version,label,nextTick,actors:sample.actors.map((a,i)=>{
      const ref=reference[i],position=label==='native'?{x:ref.position[0],y:ref.position[1],z:-ref.position[2]}:ref.position;
      return {index:i,position:a.position,referencePosition:position,xyzResidual:Math.hypot(a.position.x-position.x,a.position.y-position.y,a.position.z-position.z),
        fields:Object.fromEntries(fields.filter(k=>Object.hasOwn(ref,k)).map(k=>[k,{actual:a[k],reference:ref[k],equal:a[k]===ref[k]}]))};
    })});
  }
}
for(const p of ['tools/compare_boss01_patrol_entry.mjs','src/game/bosses.js','src/game/enemy-geometry.js','src/game/enemy-floor.js','src/game/collision.js','src/scene-events.js','src/proxy-collision.js','src/animation.js'])read(p);
const report={scope:'Unseeded authored enemy reset and150 idle updates with default private enemy RNG, original static polygons,32 animated proxy colliders, initial script poses and source geometry/boss callbacks. Player held at authored spawn/health100; omits player entry animation/physics, particles, audio, camera, live input and global process history. No captured actor fields are injected. Compares nextTick125 to retained old browser entry and nextTick145 to native worldTick145; native player gravityTicks146 documents its separate dispatcher phase. Exact selected matches do not establish whole-scene parity.',
  versions,results,comparisons,sources:Object.fromEntries([...inputs].map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')]))};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({output,comparisons,pending:results.map(r=>({version:r.version,pending:r.pending,scriptUnsupported:r.scriptUnsupported}))},null,2));
