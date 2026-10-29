import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {createHash} from 'node:crypto';
import {Vector3} from 'three';
import {hasNativeStaticMapFloor,nativeMapFloorHeight} from '../src/map-floor-query.js';
import {TriangleWorld,nativeFloorHit} from '../src/game/collision.js';

const json=p=>JSON.parse(fs.readFileSync(p));
const original=json('evidence/native/map-floor-queries-original-20261026.json');
const prepared=([x,y,z])=>new Vector3(x,y,-z);
const bits=value=>new Uint32Array(new Float32Array([value]).buffer)[0];
const scenes=new Map(['level.01','level.08'].map(id=>[id,json(`public/assets/scenes/${id}.json`)]));
const sourcePart=c=>scenes.get(c.scene).collisions[c.partIndex];
const previousFloorHit=()=>{
  const source=fs.readFileSync('evidence/native/PD021-before-integration-20261026/src/game/collision.js','utf8');
  const start=source.indexOf('export function nativeFloorHit');
  const body=source.slice(start,source.indexOf('\n}\n',start)+2).replace('export ','');
  return Function(`${body};return nativeFloorHit;`)();
};
function assertResult(hit,q,label){
  assert.equal(hit!==null,q.accepted,label);
  if(q.accepted)assert.equal(bits(typeof hit==='number'?hit:hit.y),q.heightBits,label);
}
function fixture(quad=true){
  return {kind:'static',sourceOffset:123,name:'synthetic-source-face',positions:[0,5,0,0,5,-10,10,5,-10,10,5,0],
    indices:quad?[2,1,0,2,0,3]:[2,1,0],polygons:[quad?[3,2,1,0]:[2,1,0]],faceIndices:quad?[0,0]:[0],
    planes:quad?[[0,1,0,-5],[0,1,0,-5]]:[[0,1,0,-5]],types:quad?[0x40,0x40]:[0]};
}

test('static map helper matches300 original queries and223 accepted height bits',()=>{
  for(const[path,hash]of Object.entries(original.inputs))assert.equal(createHash('sha256').update(fs.readFileSync(path)).digest('hex'),hash,path);
  let count=0,accepted=0;
  for(const c of original.cases)for(const q of c.queries){
    const hit=nativeMapFloorHeight(c.nativeCorners.map(prepared).reverse(),prepared(c.nativePlane),c.nativePlane[3],prepared(q.nativePosition),q.maximumY);
    assertResult(hit,q,`${c.scene}/${c.face}/${q.point}`);count++;accepted+=hit!==null;
  }
  assert.equal(count,300);assert.equal(accepted,223);
});

test('static map eligibility requires complete source polygon plane and matching shape metadata',()=>{
  for(const c of original.cases){const part=sourcePart(c);for(let i=0;i<part.faceIndices.length;i++)if(part.faceIndices[i]===c.face)assert.equal(hasNativeStaticMapFloor(part,i),true);}
  const invalid=[
    p=>delete p.kind,p=>p.kind='moving',p=>p.kind='pushable',p=>p.kind='vehicle',p=>p.kind='proxy',p=>p.motionId=7,
    p=>delete p.sourceOffset,p=>p.sourceOffset=-1,p=>delete p.polygons,p=>delete p.faceIndices,p=>p.faceIndices[0]=-1,
    p=>delete p.types,p=>p.types[0]=0,p=>delete p.planes,p=>p.planes[0]=[0,1,0],p=>p.planes[0][0]=NaN,
    p=>p.polygons[0]=[0,1],p=>p.polygons[0][0]=99,p=>p.indices[0]=99,p=>p.positions[0]=NaN,
  ];
  assert.equal(hasNativeStaticMapFloor(fixture(),0),true);
  for(const change of invalid){const part=fixture();change(part);assert.equal(hasNativeStaticMapFloor(part,0),false,String(change));}
});

test('actual static map adapter matches all300 source-face queries without changing grid or geometry',()=>{
  let count=0,accepted=0;
  for(const c of original.cases){
    const part=sourcePart(c),before=JSON.stringify(part),world=new TriangleWorld([part]);
    const items=world.triangles.filter(item=>item.faceIndex===c.face),cells=[...world.cells].map(([key,ids])=>[key,[...ids]]);
    assert.equal(items.length,c.kind==='quad'?2:1);assert.ok(items.every(item=>item.nativeStaticMapFloor===true));
    // Native evidence isolates one admitted source face. Keep the production
    // floorAt and source items, excluding owner/grid/other-face comparisons.
    world.nearby=()=>items;
    for(const q of c.queries){
      const position=prepared(q.nativePosition),hit=world.floorAt(position,{above:q.maximumY-position.y});
      assertResult(hit,q,`${c.scene}/${c.face}/${q.point}`);count++;accepted+=hit!==null;
      if(hit){assert.equal(hit.object,c.sourceOffset);assert.equal(hit.support,null);}
    }
    assert.equal(JSON.stringify(part),before);assert.deepEqual([...world.cells],cells);
  }
  assert.equal(count,300);assert.equal(accepted,223);
});

test('unmarked incomplete moving pushable vehicle and proxy metadata preserve the prior floor evaluator',()=>{
  const previous=previousFloorHit();
  const variants=[p=>delete p.kind,p=>p.kind='moving',p=>p.kind='pushable',p=>p.kind='vehicle',p=>p.kind='proxy',p=>p.motionId=7,
    p=>delete p.polygons,p=>delete p.faceIndices,p=>delete p.sourceOffset,p=>delete p.planes,p=>p.polygons[0]=[3,2,1],p=>p.types=[0,0]];
  for(const change of variants){
    const part=fixture();change(part);const world=new TriangleWorld([part]);
    for(const item of [...world.triangles,...world.dynamic]){
      assert.equal(Boolean(item.nativeStaticMapFloor),false,String(change));
      for(const point of [{x:2,y:10,z:-3},{x:12,y:10,z:-3}])for(const maximum of [5,6])
        assert.deepEqual(nativeFloorHit(item,point,maximum),previous(item,point,maximum));
    }
  }
});

test('static source caller controls retain triangle inclusive and quad strict maximum plus downward eligibility',()=>{
  const point={x:2,y:10,z:-3};
  for(const quad of [false,true]){
    const part=fixture(quad),item=new TriangleWorld([part]).triangles[0];
    assert.equal(nativeFloorHit(item,point,5)!==null,!quad);assert.equal(nativeFloorHit(item,point,4.9),null);
    assert.equal(nativeFloorHit(item,point,5.1).y,5);assert.equal(nativeFloorHit(item,point,6,1),null);
    assert.equal(nativeFloorHit({...item,type:item.type|0x4000},point,6),null);
    // All retained native map faces are upward. This reversed source polygon
    // checks the two-sided caller contract only, not a new native observation.
    const down={...item,polygon:[...item.polygon].reverse(),normal:item.normal.clone().negate(),planeDistance:5,type:item.type|0x80};
    assert.equal(nativeFloorHit({...down,type:down.type&~0x80},point,6),null);
    const hit=nativeFloorHit(down,point,6);assert.equal(hit.y,5);assert.equal(hit.normalY,1);
    assert.deepEqual(hit.plane,[0,1,0,-5]);
  }
});

test('static source floor ranking below owner masks and support identity remain caller policy',()=>{
  const first=fixture(),second={...fixture(),sourceOffset:124},state={runtimeFlags:0,flags:2};
  const world=new TriangleWorld([first,second],256,{objectStates:{get:()=>state}}),point={x:2,y:10,z:-3};
  const hit=world.floorAt(point,{above:0});assert.equal(hit.y,5);assert.equal(hit.object,123);assert.equal(hit.support,null);
  assert.equal(world.floorAt(point,{above:0,below:1}),null);
  assert.equal(world.floorAt(point,{above:0,ignoreOwner:123}).object,124);
  state.runtimeFlags=1;assert.equal(world.floorAt(point,{above:0}),null);assert.equal(world.floorAt(point,{above:0,objectMask:0}).y,5);
});
