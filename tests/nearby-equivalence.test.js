import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {Matrix4} from 'three';
import {TriangleWorld} from '../src/game/collision.js';
import {nativeSphereQuery,nativeSegmentIntersection,nativeCameraSafe} from '../src/game/native-camera-collision.js';

// PD109/PD122/PD124/PD144: the indexed queries against the plain scan they replaced.
const scene=JSON.parse(fs.readFileSync(new URL('../public/assets/scenes/level.01.json',import.meta.url)));
function referenceNearby(world,position,radius=26,{ignoreOwner}={}){
 const indices=new Set(world.large),c=world.cellSize;
 for(let x=Math.floor((position.x-radius)/c);x<=Math.floor((position.x+radius)/c);x++)
  for(let z=Math.floor((position.z-radius)/c);z<=Math.floor((position.z+radius)/c);z++)
   for(const i of world.cells.get(x*67108864+z)||[])indices.add(i);
 const overlaps=box=>box.min.x<=position.x+radius&&box.max.x>=position.x-radius&&box.min.z<=position.z+radius&&box.max.z>=position.z-radius;
 world.syncMotions();
 const dynamic=world.dynamic.filter(t=>t.enabled&&overlaps(t.box));
 for(const bucket of world.dynamicParts.values())if(bucket.enabled&&overlaps(bucket.box))for(const item of bucket.items)if(item.enabled&&overlaps(item.box))dynamic.push(item);
 return [...indices].map(i=>world.triangles[i]).concat(dynamic).filter(t=>ignoreOwner===undefined||t.sourceOffset!==ignoreOwner);
}
const referenceWorld=world=>({nearby:(position,radius,options)=>referenceNearby(world,position,radius,options),objectStates:undefined});
function samples(world,count){
 let seed=12345;const random=()=>(seed=(seed*1664525+1013904223)>>>0)/4294967296,out=[];
 for(let i=0;i<count;i++){const t=world.triangles[Math.floor(random()*world.triangles.length)].triangle.a;
  out.push({x:t.x+(random()-.5)*300,y:t.y+(random()-.5)*120,z:t.z+(random()-.5)*300});}
 return out;
}
const identify=item=>item&&`${item.kind}:${item.sourceOffset}:${item.faceIndex}`;
test('indexed floor, sphere, segment and camera queries equal the plain scan on level.01',()=>{
 const world=new TriangleWorld(scene.collisions,256),motions=new Map();
 for(const id of world.motionGroups.keys())motions.set(id,{matrix:new Matrix4().makeTranslation(3,1,-2),flags:2});
 world.setMotionTransforms(motions,2,0);
 const reference=referenceWorld(world),floorAt=TriangleWorld.prototype.floorAt;
 assert.ok(world.triangles.length>1000);
 for(const p of samples(world,1500)){
  for(const options of [{above:50,objectMask:1},{above:0,objectMask:1},{above:16}])assert.deepEqual(world.floorAt(p,options),floorAt.call(reference,p,options));
  for(const radius of [28,60])assert.deepEqual(nativeSphereQuery(world,p,radius).map(identify),nativeSphereQuery(reference,p,radius).map(identify));
  const end={x:p.x+70,y:p.y+40,z:p.z-90},a=nativeSegmentIntersection(world,p,end),b=nativeSegmentIntersection(reference,p,end);
  assert.equal(identify(a?.item),identify(b?.item));assert.equal(a?.fraction,b?.fraction);
  assert.equal(nativeCameraSafe(world,p,end,{radius:28}),nativeCameraSafe(reference,p,end,{radius:28}));
 }
});
