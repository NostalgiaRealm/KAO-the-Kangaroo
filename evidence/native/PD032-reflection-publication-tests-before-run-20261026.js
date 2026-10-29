import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';import * as THREE from'three';
import{createSceneReflections}from'../src/scene-reflections.js';
import{createNativeModelDrawViews,cloneNativeModelDrawViews}from'../src/model-draw.js';
import{NativeObjectExplosionVisuals,nativeProxyExplosionOrder}from'../src/object-explosion.js';
import{prepareNativeWorldRendering}from'../src/world-rendering.js';
import{compareNativeWorldOrders}from'../src/world-render-order.js';
import{TriangleWorld}from'../src/game/collision.js';
import{NativePlayer}from'../src/game/player.js';
import{NativeVehicles}from'../src/game/vehicles.js';
import{NativePickups}from'../src/game/pickups.js';
import{SceneEvents}from'../src/scene-events.js';
const read=p=>fs.readFileSync(new URL(`../${p}`,import.meta.url),'utf8'),json=p=>JSON.parse(read(p));
const data={modelFlags:0,facesRaw:[[0,0,1,0,2,0,0,0]],normalFaces:[[0,1,2]],commands:[{alpha:255,doubleSided:false,vertices:[0,1,2]}],motions:[],mesh:{positions:[0,0,0,8,0,0,0,12,0],sourcePositions:[0,0,0,8,0,0,0,12,0],sourceIndices:[0,1,2],uvs:[0,0,1,0,0,1],indices:[0,1,2]}};
function fixture({proxyData=data}={}){
 const scene={scene:new THREE.Scene(),camera:new THREE.PerspectiveCamera(),difficulty:2,modelDraws:new Map(),enemyRenderers:new Map(),proxyActors:new Map(),sky:{object:{visible:true}},enemies:{random:{next:()=>0}},objectStates:{get:()=>({alpha:255,runtimeFlags:0,flags:15}),capture:()=>({}),restore(){},apply(){}}};scene.scene.background=new THREE.Color(0);scene.camera.position.set(0,150,500);scene.camera.lookAt(0,0,0);scene.scene.add(scene.camera);
 scene.resources=new Set();scene.own=resource=>{scene.resources.add(resource);return resource;};
 const part={kind:'static',sourceOffset:1,positions:[-100,10,100,-100,10,-100,100,10,-100,100,10,100],indices:[0,1,2,0,2,3],faceIndices:[0,0],polygons:[[3,2,1,0]],types:[0x2040,0x2040],typesRaw:[0x2040,0x2040],planes:[[0,1,0,-10],[0,1,0,-10]],bounds:{min:[-100,10,-100],max:[100,10,100]}};
 scene.data={collisions:[part],bonuses:[{position:[0,30,0],type:0,difficulty:15},{position:[2,30,0],type:3,difficulty:15}],zones:[],scripts:{particle:'',prog_ini:'',prog_run:''}};scene.manifest={pickupTextures:{0:{width:32,height:32}}};scene.collisionWorld=new TriangleWorld([part]);
 const sources=[];function model(kind,index,modelData=data){const geometry=new THREE.BufferGeometry();geometry.setAttribute('position',new THREE.Float32BufferAttribute(modelData.mesh.positions,3));geometry.setAttribute('uv',new THREE.Float32BufferAttribute(modelData.mesh.uvs,2));geometry.setIndex(modelData.mesh.indices);const mesh=new THREE.Mesh(geometry,new THREE.MeshBasicMaterial()),draw=createNativeModelDrawViews(mesh,modelData).attach();mesh.userData.nativeWorldOwner={kind,sourceIndex:index};scene.scene.add(mesh);scene.modelDraws.set(mesh,draw);const object={mesh,data:modelData,flags:15,animation:{name:'',set(){},interpolated(){}},frame:0,playing:false,reverse:false,complete:false};sources.push(object);return object;}
 const sprite=new THREE.Mesh(new THREE.PlaneGeometry(),new THREE.MeshBasicMaterial());sprite.userData.pickupBillboard=true;scene.scene.add(sprite);const pickup=model('pickup',1);pickup.mesh.position.fromArray(scene.data.bonuses[1].position);scene.bonusVisuals={objects:[sprite,pickup.mesh]};
 const enemy=model('character',0);enemy.mesh.position.set(0,30,0);scene.enemyRenderers.set(0,enemy);const hero=model('hero',1),idle=model('idle-prop',2),proxy=model('proxy',900,proxyData),checkpoint=model('pickup',2);scene.playerIdleVisuals={objects:new Map([['clock',idle]])};scene.proxyActors.set('ride',proxy);
 const record={sourceOffset:900,name:'RIDE'},player={position:{x:0,y:30,z:0},floorPlane:[0,1,0,-10],surfaceFlags:0x2000,deathAngel:{visualState:{heroAlpha:255}}};scene.vehicles={records:[record],active:null};scene.pickups={items:scene.data.bonuses.map(i=>({...i,active:true,hidden:false})),checkpointGraphic:null};
 const coordinator=scene.reflections=createSceneReflections(scene);coordinator.bindPlayer(player,hero,checkpoint);
 const dispose=()=>{coordinator.dispose();for(const o of sources){scene.modelDraws.get(o.mesh).dispose();o.mesh.geometry.dispose();o.mesh.material.dispose();}sprite.geometry.dispose();sprite.material.dispose();for(const resource of scene.resources)resource.dispose();scene.resources.clear();};
 return{scene,coordinator,player,hero,idle,proxy,checkpoint,pickup,sprite,record,dispose};
}
test('coordinator native-world restore only rewinds checkpoint mirror; replay rewinds all caches and reset reprobesordinaryitems',()=>{
 const f=fixture(),c=f.coordinator;c.snapshotPlayer();c.placeCheckpoint([0,150,0]);c.proxyStates.set(900,{enabled:true,height:12});const replay=c.capture(),native=c.capture({mode:'native-world'});assert.deepEqual(Object.keys(native),['checkpoint']);
 c.pickups.place(0,[1000,30,0]);c.heroState.restore({enabled:true,height:50});c.proxyStates.set(900,{enabled:true,height:25});c.placeCheckpoint([1000,150,0]);c.restore(native,{mode:'native-world'});assert.equal(c.pickups.get(0),null);assert.equal(c.heroState.height,50);assert.equal(c.proxyStates.get(900).height,25);assert.equal(c.capture({mode:'native-world'}).checkpoint.height,10);
 c.restore(native,{mode:'native-world',reset:true});assert.equal(c.pickups.get(0).height,10);assert.equal(c.heroState.height,50);assert.equal(c.proxyStates.get(900).height,25);c.restore(replay);assert.deepEqual(c.capture(),replay);f.dispose();
});
test('logical snapshots retain latest attachedvehicle mirror across between-render detach, fullreset and camera-look hiding',()=>{
 const f=fixture(),c=f.coordinator;f.scene.vehicles.active=f.record;f.hero.mesh.visible=false;f.player.floorPlane=[0,1,0,-12.75];c.snapshotPlayer();assert.deepEqual(c.proxyStates.get(900),{enabled:true,height:12});
 f.player.floorPlane=[0,1,0,-26.5];c.snapshotPlayer();f.scene.vehicles.active=null;f.player.surfaceFlags=0;c.snapshotPlayer();c.restore({checkpoint:null},{mode:'native-world',reset:true});c.update();assert.deepEqual(c.proxyStates.get(900),{enabled:true,height:26});assert.equal(c.heroState.enabled,false);
 const mirror=c.visuals.entries.find(e=>e.kind==='proxy');assert.equal(mirror.mesh.visible,true);assert.equal(mirror.mesh.matrixWorld.elements[13],52);
 const saved=c.heroState.capture();f.player.deathMode=2;f.player.deathAngel.visualState.heroAlpha=0;f.player.surfaceFlags=0x2000;f.player.floorPlane=[0,1,0,-75];c.snapshotPlayer();assert.deepEqual(c.heroState.capture(),saved);f.dispose();
});
test('PD032 coordinator follows972 captured original body-publication decisions for hero and vehicle caches',()=>{
 const reference=json('evidence/native/player-body-publication-original-before-20261026.json'),inputs=json('evidence/native/player-body-publication-player-before-20261026.json');
 const deathFrames=json('public/assets/models/charact/denis.win/output.bin.json').motions.find(m=>m.name==='falldie').frameCount;
 let count=0,rawPositiveAlphaZero=0;
 for(const original of reference.cases){
  const f=fixture(),c=f.coordinator,rows=inputs.cases.find(entry=>entry.name===original.name).rows;
  f.scene.vehicles.active=f.record;let expected={enabled:false,height:0},expectedVehicle;
  try{for(let i=0;i<original.rows.length;i++){
   const n=original.rows[i],r=rows[i],height=Math.fround(i+.25);
   Object.assign(f.player,{position:{...r.position},deathMode:r.deathMode,deathTicks:r.deathTicks,surfaceFlags:0x2000,floorPlane:[0,1,0,-height],deathAngel:{deathFrames,visualState:structuredClone(r.angel)}});
   // The gate is an observed original write decision. Distinct plane heights
   // are controlled adapter inputs, not captured native reflection outputs.
   if(n.originalPublished){expected={enabled:true,height};expectedVehicle={enabled:true,height:Math.trunc(height)};}
   c.snapshotPlayer();assert.deepEqual(c.heroState.capture(),expected,`${original.name}:${n.tick} hero`);assert.deepEqual(c.proxyStates.get(900),expectedVehicle,`${original.name}:${n.tick} vehicle`);
   if(n.publicationDiffers){assert.equal(n.rawBodyFade,1);assert.equal(n.originalAlpha,0);rawPositiveAlphaZero++;}count++;
  }}finally{f.dispose();}
 }
 assert.equal(count,972);assert.equal(rawPositiveAlphaZero,2);
});
test('PD032 coordinator preserves all20 captured original reflection and vehicle-height cases',()=>{
 const reference=json('evidence/native/reflection-render-emulated.json').heroCases,f=fixture(),c=f.coordinator;
 try{for(const [index,r]of reference.entries()){
  c.probe.hasReflectiveFaces=r.mapReflective;c.heroState.restore(r.initial);c.proxyStates.set(900,{enabled:true,height:123});f.scene.vehicles.active=f.record;
  Object.assign(f.player,{position:{x:r.position[0],y:r.position[1],z:r.position[2]},floorPlane:r.floorPlane,surfaceFlags:r.surfaceFlags,deathMode:r.bodyVisible?0:1,deathTicks:0,deathAngel:{visualState:{heroAlpha:r.bodyVisible?255:0}}});
  c.snapshotPlayer();assert.deepEqual(c.heroState.capture(),{enabled:r.native.enabled,height:r.native.height},`original mirror${index}`);assert.deepEqual(c.proxyStates.get(900),{enabled:r.native.vehicleEnabled,height:r.native.vehicleHeight},`original vehicle${index}`);
 }}finally{f.dispose();}assert.equal(reference.length,20);
});
test('PD032 hidden initial and fully faded reflection caches retain state independently of final or retry opacity',()=>{
 const f=fixture(),c=f.coordinator,p=f.player;f.scene.vehicles.active=f.record;
 try{
  Object.assign(p,{deathMode:2,deathTicks:477,floorPlane:[0,1,0,-75.5],deathAngel:{deathFrames:41,visualState:{heroAlpha:255}},retryDraw:{deathAngel:{heroAlpha:255}}});
  c.snapshotPlayer();assert.deepEqual(c.heroState.capture(),{enabled:false,height:0});assert.equal(c.proxyStates.has(900),false,'No first-body fallback is added to reflection publication');
  p.deathMode=0;p.deathAngel.visualState.heroAlpha=0;c.snapshotPlayer();assert.deepEqual(c.heroState.capture(),{enabled:true,height:75.5});assert.deepEqual(c.proxyStates.get(900),{enabled:true,height:75});
  for(const [mode,ticks]of[[1,477],[2,477],[0,480]]){
   p.deathMode=mode;p.deathTicks=ticks;p.floorPlane=[0,1,0,-99];p.deathAngel.visualState.heroAlpha=255;c.snapshotPlayer();assert.deepEqual(c.heroState.capture(),{enabled:true,height:75.5});assert.deepEqual(c.proxyStates.get(900),{enabled:true,height:75});
  }
  delete p.deathMode;delete p.deathTicks;delete p.deathAngel.deathFrames;p.floorPlane=[0,1,0,-80.5];p.deathAngel.visualState.heroAlpha=0;c.snapshotPlayer();assert.deepEqual(c.heroState.capture(),{enabled:true,height:80.5});assert.deepEqual(c.proxyStates.get(900),{enabled:true,height:80});
 }finally{f.dispose();}
});
test('coordinator orders hero mirror before body and ordinary owners before mirror without making frame visibility depend on sourcequad culling',()=>{
 const f=fixture(),c=f.coordinator;c.snapshotPlayer();f.sprite.visible=false;for(const draw of f.scene.modelDraws.values())draw.update();prepareNativeWorldRendering(f.scene);c.update();
 const mirror=c.visuals.entries.find(e=>e.kind==='hero'),normal=f.scene.modelDraws.get(f.hero.mesh).views[0].mesh;assert.equal(compareNativeWorldOrders(mirror.draw.views[0].mesh.userData.nativeWorldOrder,normal.userData.nativeWorldOrder),-1);
 for(const kind of['pickup','character','idle-prop']){const entry=c.visuals.entries.find(e=>e.kind===kind&&!e.sprite),main=f.scene.modelDraws.get(entry.source).views[0].mesh;assert.ok(compareNativeWorldOrders(main.userData.nativeWorldOrder,entry.draw.views[0].mesh.userData.nativeWorldOrder)<0);}
 const sprite=c.visuals.entries.find(e=>e.sprite);assert.equal(sprite.mesh.visible,true);f.scene.pickups.items[0].active=false;c.update();assert.equal(sprite.mesh.visible,false);f.scene.pickups.items[0].active=true;c.update();assert.equal(sprite.mesh.visible,true);f.dispose();
});
test('actual SceneEvents checkpoint roundtrip restores previous graphic and mirror together, retaining native hero/proxy caches',()=>{
 const f=fixture(),s=f.scene,c=f.coordinator,player={position:{x:0,y:30,z:0},yawUnits:0,tick:0,health:100,grounded:true,checkpoints:2,config:{}},pickups=s.pickups=new NativePickups(player,[],{onCheckpointPlaced:p=>c.placeCheckpoint(p)});
 const events=new SceneEvents({...s,proxyActors:new Map()});
 const place=tick=>{player.tick=tick;return pickups.placeCheckpoint({tick,held:new Set(['checkpoint']),groundNormalY:1,sceneId:'level.09'},()=>events.capture({mode:'native-world'}));};
 assert.equal(place(100),true);assert.equal(pickups.checkpoint.world.reflections.checkpoint,null);assert.equal(pickups.checkpoint.world.checkpointGraphic,null);assert.equal(c.capture({mode:'native-world'}).checkpoint.height,10);
 player.position={x:1000,y:50,z:0};assert.equal(place(300),true);assert.equal(c.capture({mode:'native-world'}).checkpoint,null);const archive=pickups.checkpoint.world;c.heroState.restore({enabled:true,height:77});c.proxyStates.set(900,{enabled:true,height:66});events.restore(archive);
 assert.deepEqual(pickups.checkpointGraphic.position,[0,150,0]);assert.equal(c.capture({mode:'native-world'}).checkpoint.height,10);assert.equal(c.heroState.height,77);assert.equal(c.proxyStates.get(900).height,66);f.dispose();
});
test('floor plane reaches afterFloor and both live/dead NativePlayer collision paths, then clears on native reset',()=>{
 const f=fixture(),model=json('public/assets/models/charact/denis.win/output.bin.json'),def=read('decoded/charact/denis.win/anim3.def'),input={held:new Set()};
 for(const dead of[false,true]){const player=new NativePlayer(model,def,{position:{x:0,y:10,z:0},initialAnimation:'stop'});if(dead)player.health=0;let callback;
  player.update(input,{move:(from,to,p,context)=>f.scene.collisionWorld.move(from,to,p,{...context,noCollision:true,afterFloor:(position,surface)=>{callback=surface;context.afterFloor?.(position,surface);}})});
  assert.deepEqual(player.floorPlane,[0,1,0,-10]);assert.equal(player.surfaceFlags,0x2040);assert.deepEqual(callback.plane,player.floorPlane);player.reset({x:0,y:10,z:0},0,'stop');assert.equal(player.floorPlane,null);assert.equal(player.surfaceFlags,0);
 }f.dispose();
});
test('NativeVehicles propagates original unoffset plane for hero reflection while its ground height includes rideoffset',()=>{
 const model=json('public/assets/models/charact/denis.win/output.bin.json'),player=new NativePlayer(model,read('decoded/charact/denis.win/anim3.def'),{initialAnimation:'stop'}),placement=json('public/assets/scenes/level.10.json').proxies,plane=[0,1,0,-10];
 const vehicles=new NativeVehicles(player,placement,{models:{decha:json('public/assets/models/objects/decha/output.bin.json')},definitions:{decha:read('decoded/objects/decha/control.def')},floorAt:()=>({y:10,plane,normal:{x:0,y:1,z:0},surfaceFlags:0x200c}),sphereContacts:()=>[]});vehicles.attach(vehicles.records[0].sourceOffset);vehicles.heightOffset=7;vehicles.update({held:new Set()});assert.equal(player.floorPlane,plane);assert.equal(player.surfaceFlags,0x200c);assert.equal(player.floorHeight,17);
});

test('shipped glider explosion substitutes one corrected cached mirror, retains reset state and releases only owned reflection resources',()=>{
 const f=fixture({proxyData:json('public/assets/models/objects/lotnia/output.bin.json')}),s=f.scene,c=f.coordinator,source=f.proxy.mesh;
 source.position.set(3,30,7);source.geometry.setAttribute('color',new THREE.Float32BufferAttribute(Array(source.geometry.getAttribute('position').count*3).fill(.4),3));source.material.vertexColors=true;
 const state={id:900,kind:'proxy',activatedTick:100,nativeFlags:0,alpha:255,explosion:{speed:.3,spread:1,gravity:.2,rate:1}};
 s.objectStates.get=id=>id===900?state:{alpha:255};s.objectStates.isVisible=()=>true;s.objectBounds=()=>({min:[-100,-50,-100],max:[100,150,100]});
 s.cloneModelDraw=(a,b)=>{const draw=cloneNativeModelDrawViews(a,b);if(draw)s.modelDraws.set(b,draw);return draw;};
 s.removeModelDraw=mesh=>{s.modelDraws.get(mesh)?.dispose();s.modelDraws.delete(mesh);};
 s.vehicles.active=f.record;c.snapshotPlayer();s.vehicles.active=null;
 const saved=c.capture({mode:'native-world'}),cached=structuredClone(c.proxyStates.get(900)),explosions=new NativeObjectExplosionVisuals(s),part=explosions.register(source,{id:900},{triangleOrder:nativeProxyExplosionOrder(f.proxy.data)});
 const entriesBefore=c.visuals.entries.length,regular=c.visuals.entries.find(e=>e.source===source),pose=source.geometry.getAttribute('position').array.slice();
 const prepare=tick=>{explosions.beforeRender(tick);for(const draw of s.modelDraws.values())draw.update();prepareNativeWorldRendering(s);c.update();};
 prepare(104);const clone=part.clone,entry=c.visuals.entries.find(e=>e.source===clone);
 assert.ok(entry);assert.equal(c.visuals.entries.length,entriesBefore+1);assert.equal(c.registerExplodedProxy(source,clone),entry);assert.equal(c.registerExplodedProxy(f.pickup.mesh,clone),null);
 assert.equal(source.visible,false);assert.equal(regular.mesh.visible,false);assert.equal(entry.mesh.visible,true);assert.equal(entry.lighting,'baked');
 assert.equal(entry.geometry.getAttribute('position'),clone.geometry.getAttribute('position'));assert.equal(entry.geometry.getAttribute('color'),clone.geometry.getAttribute('color'));assert.equal(entry.geometry.index,null);
 assert.deepEqual(source.geometry.getAttribute('position').array,pose);
 const vertex=new THREE.Vector3().fromBufferAttribute(clone.geometry.getAttribute('position'),0),mirrored=vertex.clone().applyMatrix4(entry.mesh.matrixWorld);
 assert.equal(mirrored.y,cached.height*2-vertex.y);assert.equal(mirrored.x,vertex.x);assert.equal(mirrored.z,vertex.z);
 for(const view of entry.draw.views.filter(v=>v.mesh.visible)){assert.equal(view.material.side,THREE.DoubleSide);assert.equal(view.mesh.userData.nativeWorldOrder.index,900);assert.equal(view.mesh.userData.nativeWorldOrder.subdraw,1);}
 assert.equal(c.visuals.entries.filter(e=>e.kind==='proxy'&&e.mesh.visible).length,1);
 explosions.afterRender();state.alpha=128;prepare(108);assert.equal(entry.draw.views.some(v=>v.mesh.visible)||entry.repeats.some(v=>v.visible),false);assert.equal(regular.mesh.visible,false);explosions.afterRender();
 state.activatedTick=-1;state.alpha=255;c.restore(saved,{mode:'native-world',reset:true});prepare(0);assert.deepEqual(c.proxyStates.get(900),cached);assert.equal(clone.visible,false);assert.equal(entry.mesh.visible,false);assert.equal(regular.mesh.visible,true);explosions.afterRender();
 state.activatedTick=200;prepare(204);assert.equal(part.clone,clone);assert.equal(c.visuals.entries.length,entriesBefore+1);assert.equal(entry.mesh.visible,true);assert.equal(regular.mesh.visible,false);explosions.afterRender();
 source.visible=false;prepare(208);assert.equal(clone.visible,false);assert.equal(entry.mesh.visible,false);assert.equal(regular.mesh.visible,false);explosions.afterRender();source.visible=true;
 let cloneGeometryDisposed=0,sourceGeometryDisposed=0,borrowedMaterialDisposed=0,mirrorGeometryDisposed=0;
 clone.geometry.addEventListener('dispose',()=>cloneGeometryDisposed++);source.geometry.addEventListener('dispose',()=>sourceGeometryDisposed++);source.material.addEventListener('dispose',()=>borrowedMaterialDisposed++);entry.geometry.addEventListener('dispose',()=>mirrorGeometryDisposed++);
 c.dispose();c.dispose();assert.equal(mirrorGeometryDisposed,1);assert.equal(cloneGeometryDisposed,0);assert.equal(sourceGeometryDisposed,0);assert.equal(borrowedMaterialDisposed,0);assert.equal(c.visuals.entries.length,0);
 explosions.dispose();assert.equal(cloneGeometryDisposed,1);assert.equal(sourceGeometryDisposed,0);assert.equal(borrowedMaterialDisposed,0);assert.equal(s.modelDraws.has(clone),false);assert.equal(clone.parent,null);f.dispose();
});
