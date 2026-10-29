import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import { Vector3,Triangle } from 'three';
import { nativePlayerCollision,nativeCollisionSort } from '../src/game/native-player-collision.js';
import { TriangleWorld } from '../src/game/collision.js';
import { NativePlayer } from '../src/game/player.js';

// These results execute the original executable's narrowphase instructions,
// independently of the JavaScript implementation. Only broadphase candidates
// are controlled by the emulation harness; CRT qsort executes original code.
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/player-collision-emulated.json',import.meta.url)));
const vector=a=>new Vector3(...a.map(Math.fround));
const object=a=>({x:a[0],y:a[1],z:a[2]});
const array=p=>[p.x||0,p.y||0,p.z||0];
test('original CRT collision sort preserves unstable ties and large-partition order',()=>{
  for(const fixture of evidence.sortCases)assert.deepEqual(nativeCollisionSort(fixture.sortValues.map((distance,id)=>({distance,id}))).map(r=>r.id),fixture.nativeOrder);
});
for(const fixture of evidence.cases) test(`original x86 player narrowphase: ${fixture.name}`,()=>{
  const items=fixture.faces.map((face,index)=>{
    const polygon=face.vertices.map(vector);
    return {polygon,triangle:new Triangle(...polygon.slice(0,3)),normal:vector(face.plane.slice(0,3)),
      planeDistance:Math.fround(face.plane[3]),type:face.type||0,sourceOffset:index,faceIndex:0};
  });
  const result=nativePlayerCollision({nearby:()=>items},object(fixture.current),object(fixture.previous||fixture.current));
  assert.equal(result.success,fixture.native.success);
  assert.deepEqual(array(result.offset),fixture.native.offset);
  assert.deepEqual(result.contacts.map(c=>({direction:c.direction?array(c.direction):null,mode:c.mode})),
    fixture.native.contacts.map(c=>({...c,direction:c.direction?.map(n=>n||0)??null})));
  if(!result.success)assert.deepEqual(result.position,object(fixture.previous||fixture.current));
});

test('ordinary floor query uses the pre-gravity origin, +50 search and separate +10/+1 thresholds',()=>{
  const part={sourceOffset:5,positions:[-100,0,-100,100,0,-100,100,0,100,-100,0,100],indices:[0,2,1,0,3,2],
    polygons:[[0,3,2,1]],faceIndices:[0,0],types:[0x40,0x40]};
  const world=new TriangleWorld([part]);
  for(const [y,grounded,snap] of [[11,false,false],[10,true,false],[1,true,true]]) {
    const result=world.move({x:0,y:y+2,z:0},{x:0,y:y-.5,z:0},{},{preGravityPosition:{x:0,y,z:0}});
    assert.equal(result.grounded,grounded);assert.equal(result.position.y,snap?0:y-.5);
  }
  assert.equal(world.move({x:0,y:-50,z:0},{x:0,y:-51,z:0},{},{preGravityPosition:{x:0,y:-50,z:0}}).floorHeight||0,0);
  assert.equal(world.move({x:0,y:-51,z:0},{x:0,y:-52,z:0},{},{preGravityPosition:{x:0,y:-51,z:0}}).floorHeight,-Infinity);
  const noGravity=world.move({x:0,y:0,z:0},{x:0,y:0,z:0},{},{noGravity:true});
  assert.equal(noGravity.floorHeight,-Infinity);assert.equal(noGravity.grounded,false);
});

test('ordinary body query uses source object mask9 and excludes noncollision face0x4000',()=>{
  const part={sourceOffset:5,positions:[0,-100,-100,0,200,-100,0,200,100,0,-100,100],indices:[0,1,2,0,2,3],
    polygons:[[0,1,2,3]],faceIndices:[0,0],types:[0x40,0x40]};
  let runtimeFlags=0;
  const world=new TriangleWorld([part],256,{objectStates:{get:()=>({runtimeFlags})}});
  const move=()=>world.move({x:28,y:0,z:0},{x:20,y:0,z:0},{});
  assert.ok(move().position.x>25);
  for(const bit of [1,8,32,64]){runtimeFlags=bit;assert.equal(move().position.x,20);}
  runtimeFlags=0;for(const item of world.triangles)item.type|=0x4000;
  assert.equal(move().position.x,20);
});

test('sphere query preserves native category/face order, cap and ignored vehicle owner',()=>{
  const base={positions:[0,-100,-100,0,200,-100,0,200,100,0,-100,100],indices:[0,1,2,0,2,3],
    polygons:[[0,1,2,3]],faceIndices:[0,0],types:[0x40,0x40]};
  const world=new TriangleWorld([{...base,kind:'static',sourceOffset:12},{...base,kind:'static',sourceOffset:4}]);
  world.setDynamicParts([{...base,kind:'proxy',sourceOffset:8}]);
  const at={x:20,y:60,z:0};
  assert.deepEqual(world.sphereQuery(at,65).map(i=>i.sourceOffset),[4,12,8]);
  assert.deepEqual(world.sphereQuery(at,65,{ignoreOwner:4,limit:1}).map(i=>i.sourceOffset),[12]);
  assert.equal(world.sphereBlocked(at,65,{ignoreOwner:4}),true);
});

const modelFile=new URL('../public/assets/models/charact/denis.win/output.bin.json',import.meta.url);
const definitionFile=new URL('../decoded/charact/denis.win/anim3.def',import.meta.url);
for(const name of ['jump-tap-4','jump-held-50']) test(`native jump replay through recovered collision adapter: ${name}`,
  {skip:!fs.existsSync(modelFile)||!fs.existsSync(definitionFile)},()=>{
    const model=JSON.parse(fs.readFileSync(modelFile)),definition=fs.readFileSync(definitionFile,'utf8');
    const trace=JSON.parse(fs.readFileSync(new URL(`../evidence/reference/${name}.json`,import.meta.url)));
    const first=trace.samples.find(s=>model.motions[s.source_anim].name==='jmp1'),baseline=trace.samples[0].position[1];
    const player=new NativePlayer(model,definition,{position:{x:0,y:baseline,z:0},initialAnimation:'stop'});
    player.restorePhase({phase:4,drawPhase:3,quarterStep:false}); //First captured jump sample is an established graph wrap.
    const world=new TriangleWorld([{sourceOffset:1,positions:[-1000,baseline,-1000,1000,baseline,-1000,1000,baseline,1000,-1000,baseline,1000],
      indices:[0,2,1,0,3,2],polygons:[[0,3,2,1]],faceIndices:[0,0],types:[0x40,0x40]}]);
    const samples=new Map(trace.samples.map(s=>[s.tick,s]));let count=0;
    for(let i=0;i<120;i++) {
      player.update({held:new Set(i<trace.requested_hold_ticks?['jump']:[]),pressed:new Set()},world);
      const native=samples.get(first.tick+i);if(!native)continue;
      assert.ok(Math.abs(player.position.y-native.position[1])<.001,`Y at jump tick ${i}: ${player.position.y} vs ${native.position[1]}`);
      assert.deepEqual([player.sourceAnimation,player.sourceFrame,player.animation,player.targetFrame],
        [model.motions[native.source_anim].name,native.source_frame,model.motions[native.target_anim].name,native.target_frame],`animation at jump tick ${i}`);
      count++;
    }
    assert.ok(count>110);
  });
