/** Bounded CPU candidates. This never connects to a browser or changes saves. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {Scene,Object3D,Color,Mesh,BufferGeometry,Float32BufferAttribute,MeshBasicMaterial} from 'three';
import {ModelAnimation} from '../src/animation.js';
import {NativeProxyCollision} from '../src/proxy-collision.js';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
import {NativePlayer} from '../src/game/player.js';
import {NativePlayerSliding} from '../src/game/sliding.js';
import {NativePlayerLedge} from '../src/game/ledge.js';
import {NativePlayerContacts} from '../src/game/player-contacts.js';
import {NativePlayerEffects} from '../src/game/player-effects.js';
import {NativeEnemies} from '../src/game/enemies.js';
import {nativeEnemyGeometry} from '../src/game/enemy-geometry.js';
import {NativeCombat,findWorldMeleeTargets} from '../src/game/combat.js';
import {NativePickups} from '../src/game/pickups.js';
import {SceneEvents} from '../src/scene-events.js';
import {NativeCamera} from '../src/game/camera.js';
import {nativeSegmentIntersection} from '../src/game/native-camera-collision.js';

const read=p=>fs.readFileSync(p,'utf8'),json=p=>JSON.parse(read(p)),base=(process.argv[2]||'public/assets/').replace(/\/?$/,'/');

const route='survey';
const data=json(base+'scenes/level.08.json'),model=json(base+'models/charact/denis.win/output.bin.json'),definition=read(base+'text/charact/denis.win/anim3.def');
const models=new Map(),definitions=new Map();
for(const e of data.enemies)if(e.enabledWin&&!models.has(e.id)){
  models.set(e.id,json(base+`models/charact/${e.id}/output.bin.json`));definitions.set(e.id,read(base+`text/charact/${e.id}/enemy.def`));
}
const results=[];
for(const run of [0]){
  const objects=new NativeObjectStates(data),world=new TriangleWorld(data.collisions,256,{objectStates:objects});
  const enemies=new NativeEnemies(data.enemies,{models,definitions,coordinateZ:-1,difficulty:2});
  const scene={data,difficulty:2,scene:new Scene(),proxyActors:new Map(),enemies,objectStates:objects,collisionWorld:world,sky:{object:new Object3D()},props:{...data.config},sea:{active:false}};
  scene.scene.background=new Color(0);
  const colliders=[];
  for(const placement of data.proxies){const d=json(base+`models/objects/${placement.model.toLowerCase()}/output.bin.json`),geometry=new BufferGeometry();geometry.setAttribute('position',new Float32BufferAttribute(d.mesh.positions,3));
    const mesh=new Mesh(geometry,new MeshBasicMaterial());mesh.position.fromArray(placement.position);mesh.scale.setScalar(placement.scale);applyNativeProxyRotation(mesh,placement.rotationRaw);mesh.visible=Boolean(placement.flags&2)&&!(placement.flags&64);
    const animation=new ModelAnimation(d,mesh);animation.apply();const actor={data:d,mesh,animation,sourceOffset:placement.sourceOffset,flags:placement.flags,frame:0,playing:false,reverse:false,complete:false};scene.proxyActors.set(placement.name.toLowerCase(),actor);scene.scene.add(mesh);colliders.push({actor,collider:new NativeProxyCollision(d,placement)});
  }
  scene.updateCollisionWorld=()=>{world.setMotionTransforms(scene.events.transforms,2);scene.scene.updateMatrixWorld(true);for(const {actor,collider} of colliders)world.updateDynamicPart(collider.update(actor.animation.vertices,actor.mesh.matrixWorld));};
  const events=new SceneEvents(scene,{deferStart:true});
  const p=new NativePlayer(model,definition,{position:{x:data.spawn.position[0],y:data.spawn.position[1],z:data.spawn.position[2]},yawUnits:data.spawn.rotationRaw[1],coordinateZ:-1,random:events.random});
  events.player=p;const camera=new NativeCamera(p,data.config,{coordinateZ:-1,authoredState:data.authoredCamera,paths:data.scripts.cmapaths,zones:data.zones,intersectSegment:(a,b,o)=>nativeSegmentIntersection(world,a,b,o),isSafe:(a,b,r)=>world.cameraSafe(a,b,r,p.position)});scene.followCamera=camera;p.coins=190;p.lives=2;p.gloves=0;
  const sliding=new NativePlayerSliding(p);new NativePlayerLedge(p,{world,objects});
  const effects=new NativePlayerEffects(p,{difficulty:2});scene.playerEffects=effects;
  const contacts=new NativePlayerContacts(p,{objects,activate:(id,o)=>objects.activate(id,o),hurt:(n,o)=>effects.hurt(n,o)});
  enemies.floorAt=(position,a)=>world.floorAt(position,{above:a.enemyType===1?0:16})?.y;Object.assign(enemies,nativeEnemyGeometry(world,p));
  const combat=new NativeCombat(p,enemies,{coordinateZ:-1,onWorldAttack:()=>{
    for(const o of findWorldMeleeTargets(p,[...objects.records.values()],{extraRadius:p.attackExplodeRange})){
      if(!(o.runtimeFlags&1))objects.activate(o,{flags:0x200,tick:p.tick});o.heroHit=true;
    }
  }});
  const pickups=new NativePickups(p,data.bonuses,{difficulty:2,random:events.random,campaign:{coins:190,lives:2,gloves:0}});
  enemies.initialize(p);events.start();events.render(0);scene.updateCollisionWorld();
  const floor=(x,z,y=500)=>{const q=world.floorAt({x,y,z},{above:0,objectMask:1});return {x,z,queryY:y,y:q?.y??null,material:q?((q.surfaceFlags&60)>>2):null,object:q?.object??null,sourceOffset:q?.sourceOffset??null,normal:q?.normal??null};};
  const openingGrid=[];for(let z=-1000;z<=800;z+=50)for(let x=-600;x<=600;x+=50)openingGrid.push(floor(x,z,-500));
  const moving=[...events.moving].map(([name,a])=>({name,id:a.id,flags:a.flags,frame:a.motion.frame,playing:a.motion.playing,position:a.motion.sample(0).position,frameCount:a.motion.tracks[0].frameCount,loop:a.motion.tracks[0].loop,bounds:objects.get(a.id)?.bounds}));
  const relevantZones=data.zones.filter(q=>!q.name.startsWith('zone_amb')).map(q=>({...q,centerFloor:floor((q.min[0]+q.max[0])/2,(q.min[2]+q.max[2])/2,q.max[1])}));
  const proxyMetadata=data.proxies.map(q=>({name:q.name,model:q.model,position:q.position,flags:q.flags,damage:q.damage,sourceOffset:q.sourceOffset}));
  const materialCounts={};for(const part of data.collisions)for(const type of part.types)materialCounts[(type&60)>>2]=(materialCounts[(type&60)>>2]||0)+1;
  results.push({progression:json(base+'progression.json').levels.find(q=>q.scene==='level.08'),spawn:data.spawn,sea:{enabled:true,height:-780},config:data.config,openingGrid,moving,relevantZones,proxies:proxyMetadata,enemies:enemies.snapshot(),pickups:data.bonuses.map((q,index)=>({...q,index})),materialCounts,scripts:data.scripts,initialVariables:[...events.events.variables],unsupported:[...events.events.unsupported]});
}
const files=[base+'scenes/level.08.json',base+'progression.json','src/game/collision.js','src/scene-events.js','src/object-motion.js','tools/survey_level08_route.mjs'];
const report={scope:'Read-only authored Level08 survey in a separate CPU process. Original scene programs initialize object visibility/motion; posed proxies and moving geometry contribute initial floor queries. Grid support is not a body-sweep, jump, enemy or timed-platform traversal. No browser, Wine, saved-profile change or earned-progress claim.',sources:Object.fromEntries(files.map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')])),results};
fs.writeFileSync('evidence/browser/level08-source-survey.json',JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({spawn:results[0].spawn,moving:results[0].moving,materials:results[0].materialCounts,unsupported:results[0].unsupported},null,2));
