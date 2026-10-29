import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {createHash} from 'node:crypto';
import {Object3D,Scene,Color,Matrix4,BufferGeometry,Float32BufferAttribute} from 'three';
import {NativePlayerSupport,nativeSupportKeyMatrix,nativeSupportMultiply,nativeSupportModelExchange} from '../src/game/player-support.js';
import {NativeProxyCollision} from '../src/proxy-collision.js';
import {TriangleWorld} from '../src/game/collision.js';
import {NativePlayer} from '../src/game/player.js';
import {captureNativePlayerArchive,restoreNativePlayerArchive} from '../src/game/player-archive.js';
import {OriginalScene} from '../src/scene.js';
import {SceneEvents} from '../src/scene-events.js';
import {EnemyRandom} from '../src/game/enemies.js';
import {poseModel} from '../src/animation.js';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';

const read=p=>fs.readFileSync(new URL(`../${p}`,import.meta.url),'utf8'),json=p=>JSON.parse(read(p));
const evidence=json('evidence/native/proxy-support-carry-review-20261026.json');
const hero=json('public/assets/models/charact/denis.win/output.bin.json'),definition=read('decoded/charact/denis.win/anim3.def');
const make=options=>new NativePlayer(hero,definition,{initialAnimation:'stop',coordinateZ:-1,...options});
const xyz=a=>({x:a[0],y:a[1],z:a[2]}),array=p=>[p.x,p.y,p.z];
const identity=()=>new Matrix4().toArray();
function source(c){
 const data=json(c.modelPath),mesh=new Object3D();mesh.position.fromArray(c.placement.position);mesh.scale.setScalar(c.placement.scale);applyNativeProxyRotation(mesh,c.placement.rotationRaw);mesh.updateMatrixWorld(true);
 const collider=new NativeProxyCollision(data,c.placement),world=new TriangleWorld([]),vertices=new Float32Array(data.mesh.sourcePositions.length);
 const pose=(frame,quarter)=>{poseModel(data,data.motions[0],frame+quarter*.25,vertices);collider.setSupportPose({motion:data.motions[0],frame,playing:true,tick:quarter});collider.update(vertices,mesh.matrixWorld);world.updateDynamicPart(collider.part);};
 return {data,mesh,collider,world,pose};
}

test('four shipped support keys, local anchors, carried positions and headings match original execution exactly',()=>{
 assert.equal(evidence.fpcw,'007f');assert.equal(evidence.cases.length,4);
 for(const [path,hash]of Object.entries(evidence.inputs).filter(([p])=>p.startsWith('public/assets/')||p.startsWith('extracted/'))){assert.equal(createHash('sha256').update(fs.readFileSync(path)).digest('hex'),hash);}
 for(const c of evidence.cases){
  const {collider,world,pose}=source(c),p=make({position:xyz(c.start),yawUnits:c.startYaw});p.world=world;
  pose(c.oldFrame,c.oldQuarter);assert.deepEqual(collider.supportMatrix(c.bone),c.nativeOldMatrix);
  const floor=world.floorAt(p.position,{above:50,objectMask:9});assert.equal(floor.object,c.placement.sourceOffset);assert.equal(floor.support.part,c.bone);
  p.support.begin(world);p.support.select(floor);p.support.finish();
  assert.deepEqual(p.support.local,c.nativeLocalAnchor);assert.deepEqual(p.support.heading,c.nativeHeadingAnchor);
  pose(c.newFrame,c.newQuarter);assert.deepEqual(collider.supportMatrix(c.bone),c.nativeNewMatrix);
  p.support.begin(world);assert.deepEqual(array(p.position),c.nativeEnd);assert.equal(p.yawUnits,c.nativeYaw);assert.equal(p.support.owner,c.placement.sourceOffset);
 }
});

test('actual NativePlayer carries before current input and body from-position, without a second TriangleWorld carry',()=>{
 const c=evidence.cases.find(c=>c.name==='kladka_1'&&c.newFrame===1),{world,pose}=source(c),p=make({position:xyz(c.start),yawUnits:c.startYaw});p.world=world;
 pose(0,0);p.update({},world);assert.equal(p.support.owner,c.placement.sourceOffset);
 const captured=p.support.capture(),reference=make({position:p.position,yawUnits:p.yawUnits});reference.support.restore(captured);
 pose(1,0);reference.support.begin(world);const carried={...reference.position};
 p.cachedControls={turn:0,forward:2,strafe:0};let observed;
 p.update({}, {move:(from,to,player,context)=>{observed={from:{...from},to:{...to},yaw:player.yawUnits};return world.move(from,to,player,{...context,noCollision:true});}});
 assert.deepEqual(observed.from,carried);assert.deepEqual(p.previousPosition,carried);assert.equal(observed.yaw,reference.yawUnits);
 assert.ok(Math.hypot(observed.to.x-carried.x,observed.to.z-carried.z)>1.99);
 assert.equal(p.position.x,observed.to.x);assert.equal(p.position.z,observed.to.z);assert.equal(p.support.owner,c.placement.sourceOffset);
});

test('99/100/101 cutoff and flipped or flat face retain or detach exactly at native boundaries',()=>{
 const fixture=json('evidence/native/level12-platform-carry-bounded.json');
 for(const c of fixture.cases.filter(c=>c.kind==='synthetic-cutoff-control')){
  const p=make({position:{x:0,y:0,z:0}});let matrix=identity(),normalY=1;const world={supportPose:()=>({matrix,normalY})};
  p.support.begin(world);p.support.select({support:{owner:7,part:-1,face:0}});p.support.finish();matrix[12]=c.syntheticDisplacement;p.support.begin(world);
  assert.equal(p.position.x,c.nativePosition[0]-c.start[0]);assert.equal(p.support.owner,7);
  for(const normal of[-1,0]){p.support.owner=7;p.support.normalY=1;normalY=normal;p.support.begin(world);assert.equal(p.support.owner,null);}
 }
});

test('cached map-owner carry preserves the original Level12 boat quarter position without double carry',()=>{
 const fixture=json('evidence/native/level12-platform-carry-bounded.json'),c=fixture.cases.find(c=>c.kind==='authored-quarter'&&c.object==='szalupa_end2'&&c.frame===44),data=json('public/assets/scenes/level.12.json');
 const owner=data.motionObjects.find(o=>o.name===c.object),part=data.collisions.find(p=>p.motionId===owner.id),world=new TriangleWorld([part]),p=make({position:xyz(c.start),yawUnits:49152});p.world=world;
 const pose=translation=>world.setMotionTransforms(new Map([[owner.id,{flags:owner.flags,matrix:new Matrix4().makeTranslation(...translation),previousMatrix:new Matrix4().makeTranslation(...c.previousTranslation)}]]));
 pose(c.previousTranslation);p.support.begin(world);p.support.select(world.floorAt(p.position,{above:50,objectMask:9}));p.support.finish();assert.equal(p.support.owner,owner.id);
 pose(c.translation);p.support.begin(world);assert.deepEqual(array(p.position),c.nativePosition);const result=world.move(p.position,p.position,p,{noCollision:true});assert.equal(result.position.x,c.nativePosition[0]);assert.equal(result.position.z,c.nativePosition[2]);
});

test('unchanged support caches its anchor, heading-only turns refresh only heading, and part changes refresh both',()=>{
 const p=make({position:{x:10,y:0,z:20}}),matrix=identity(),world={supportPose:()=>({matrix,normalY:1})},hit=part=>({support:{owner:7,part,face:2}});
 p.support.begin(world);p.support.select(hit(0));p.support.finish();const old=p.support.capture();
 matrix[12]=3;p.support.begin(world);p.support.select(hit(0));p.support.finish();assert.deepEqual(p.support.local,old.local);assert.deepEqual(p.support.heading,old.heading);
 p.support.begin(world);p.support.select(hit(0));p.yawUnits=1000;p.support.finish();assert.deepEqual(p.support.local,old.local);assert.notDeepEqual(p.support.heading,old.heading);
 p.support.begin(world);p.support.select(hit(1));p.position.x+=2;p.support.finish();assert.equal(p.support.part,1);assert.notDeepEqual(p.support.local,old.local);
});

test('same-part faces use their key; mixed and static faces use owner placement',()=>{
 const key=[0,0,0,0,0,0,0,0],data={objects:[{vertexCount:2},{vertexCount:1}],motions:[{frameCount:1,keys:[[key,key]]}],mesh:{sourcePositions:Array(9).fill(0)},facesRaw:[[0,0,1,0,2,0,0]]};
 const c=new NativeProxyCollision(data,{sourceOffset:7,position:[12,13,14],flags:2});c.setSupportPose({motion:data.motions[0]});
 assert.deepEqual(c.part.supportParts,[-1]);assert.equal(c.supportMatrix(-1),c.ownerMatrix);
 const staticCollider=new NativeProxyCollision({...data,motions:[]},{sourceOffset:8,flags:2});assert.deepEqual(staticCollider.part.supportParts,[-1]);
});

test('support quarter selects reverse and loop/clamped next keys, and stops interpolating when paused or flag is absent',()=>{
 const keys=[0,10,30].map(x=>[[0,0,0,0,0,x,0,0]]),motion={frameCount:3,keys},data={objects:[{vertexCount:3}],motions:[motion],mesh:{sourcePositions:Array(9).fill(0)},facesRaw:[[0,0,1,0,2,0,0]]};
 const c=new NativeProxyCollision(data,{sourceOffset:7,flags:2}),flags=0x100002;
 for(const [frame,reverse,loop,next]of[[1,true,false,0],[0,true,false,0],[0,true,true,2],[2,false,false,2],[2,false,true,0]]){
  c.setSupportPose({motion,frame,reverse,playing:true,tick:1,flags:flags|(loop?0x200000:0)});
  const expected=nativeSupportMultiply(nativeSupportMultiply(nativeSupportKeyMatrix(keys[frame][0],keys[next][0],.25),nativeSupportModelExchange),c.ownerMatrix);assert.deepEqual(c.supportMatrix(0),expected);
 }
 for(const options of[{playing:false,flags},{playing:true,flags:2}]){c.setSupportPose({motion,frame:1,tick:3,...options});assert.deepEqual(c.supportMatrix(0),nativeSupportMultiply(nativeSupportMultiply(nativeSupportKeyMatrix(keys[1][0]),nativeSupportModelExchange),c.ownerMatrix));}
});

test('actual SceneEvents quarter reaches OriginalScene collision adapter independently of script tick',()=>{
 const c=evidence.cases[0],{data,mesh,collider}=source(c),world=new TriangleWorld([]);
 mesh.geometry=new BufferGeometry();mesh.geometry.setAttribute('position',new Float32BufferAttribute([0,0,0],3));
 const actor={mesh,data,frame:0,playing:true,reverse:false,flags:c.placement.flags,animation:{motion:data.motions[0],vertices:new Float32Array(data.mesh.sourcePositions),poseFrames(){}}};
 const scene={difficulty:2,scene:new Scene(),proxyColliders:new Map([[1,{actor,collider,version:-1,matrix:new Matrix4()}]])};scene.scene.add(mesh);
 scene.events={events:{tick:0},actors:new Map([[c.name,actor]]),moving:new Map(),transforms:new Map(),scene};SceneEvents.prototype.render.call(scene.events,1);
 OriginalScene.prototype.updateCollisionWorld.call(scene,world);assert.equal(scene.events.poseTick,1);assert.equal(scene.events.events.tick,0);assert.deepEqual(collider.supportMatrix(c.bone),c.nativeNewMatrix);
});

test('replay restores numeric support anchors; native world and 26-byte hero archives exclude them; reset reacquires normally',()=>{
 const p=make(),scene={difficulty:2,data:{zones:[],scripts:{particle:'',prog_ini:'',prog_run:''}},scene:new Scene(),proxyActors:new Map(),enemies:{random:new EnemyRandom()},sky:{object:new Object3D()}};
 scene.scene.background=new Color(0);const events=new SceneEvents(scene);events.player=p;
 const state={owner:7,part:3,face:2,local:[1,2,3],heading:[20,2,8],normalY:1,changed:false};p.support.restore(state);events.render(3);
 const replay=structuredClone(events.capture()),native=structuredClone(events.capture({mode:'native-world'})),heroArchive=captureNativePlayerArchive(p);
 assert.deepEqual(replay.playerSupport,state);assert.equal(Object.hasOwn(native,'playerSupport'),false);assert.equal(Object.hasOwn(heroArchive,'playerSupport'),false);
 p.support.reset();events.restore(replay);assert.deepEqual(p.support.capture(),state);assert.equal(events.poseTick,3);assert.equal(Object.hasOwn(native,'poseTick'),false);
 p.support.reset();native.playerSupport=state;events.restore(native);assert.equal(p.support.owner,null);
 p.support.restore(state);restoreNativePlayerArchive(p,heroArchive);assert.equal(p.support.owner,null);assert.equal(p.groundObject,undefined);assert.equal(p.groundMotion,undefined);
 const c=evidence.cases[0],{world,pose}=source(c);pose(0,0);p.reset(xyz(c.start),c.startYaw,'stop');p.world=world;p.update({},world);assert.equal(p.support.owner,c.placement.sourceOffset);
});

test('retained support carries before newly hidden floor is rejected; no-gravity keeps owner without refreshing anchor',()=>{
 const c=evidence.cases[0],{world,pose}=source(c),p=make({position:xyz(c.start),yawUnits:c.startYaw});p.world=world;pose(0,0);p.update({},world);
 world.objectStates={get:()=>({runtimeFlags:1})};pose(0,1);p.support.begin(world);assert.equal(p.support.owner,c.placement.sourceOffset);assert.ok(p.position.x>c.start[0]);
 world.move(p.position,p.position,p,{noCollision:true});assert.equal(p.support.owner,null);
 world.objectStates=null;p.support.select({support:{owner:c.placement.sourceOffset,part:c.bone,face:c.faceIndex}});p.support.finish();
 world.move(p.position,p.position,p,{noGravity:true,noCollision:true});assert.equal(p.support.owner,c.placement.sourceOffset);assert.equal(p.support.changed,false);
});
