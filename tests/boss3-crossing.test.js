import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeFlyingBoss,nativeFlyingCrossingGeometry} from '../src/game/boss-flying.js';

const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/boss3-crossing-emulated.json',import.meta.url)));
const offsets=[-96,0,72,96],point=(v,z=1)=>({x:v[0],y:v[1],z:v[2]*z});
// Coordinate reflection may introduce an irrelevant negative zero in queries.
const values=v=>v.map(n=>n===0?0:n);

test('all 632 original Boss3 crossing calls match geometry, ordered transitions and controlled leaves',()=>{
  assert.equal(fixture.cases.length,632);assert.equal(fixture.fpcw,'007f');
  for(const c of fixture.cases)for(const coordinateZ of [1,-1]){
    const a={specialType:3,position:point(c.position,coordinateZ),yawIndex:c.yawIndex,motions:[0,1,2]},queries=[],particles=[];
    const owner={coordinateZ,difficulty:2,enemies:{actors:[a]},player:{position:point(c.player,coordinateZ)},pending:new Set(),
      direct(actor,slot,state){Object.assign(actor,{motion:actor.motions[slot],frame:0,animationSlot:slot,state});},
      emit(){},effects:{impact(){particles.push(46);}}};
    const flying=new NativeFlyingBoss(owner,{fallFloorAt(position){queries.push({position:values([position.x,position.y,position.z*coordinateZ]),objectMask:1,above:0});return c.floor??undefined;}});
    Object.assign(a,{state:1,motion:0,frame:7,animationSlot:0,flyTimer:123,flyFloor:0,attackPower:20,flyCrossTicks:c.crossTicks});flying.crossStage=c.stage;
    const result=flying.crossing(a),actual={result,stage:flying.crossStage,crossTicks:a.flyCrossTicks>>>0,state:a.state,motion:a.motion,frame:a.frame,
      animationSlot:a.animationSlot,flyTimer:a.flyTimer,flyFloor:a.flyFloor,attackPower:a.attackPower,queries,particles};
    const {predicates,...expected}=c.native;
    assert.deepEqual(actual,expected,`${c.name}, coordinateZ=${coordinateZ}`);
    assert.equal(owner.pending.size,0,c.name);
    let stage=c.stage;
    for(const predicate of predicates){
      const geometry=nativeFlyingCrossingGeometry(a.position,owner.player.position,c.yawIndex,offsets[stage],coordinateZ);
      assert.deepEqual({...geometry,origin:values(geometry.origin),local:values(geometry.local)},
        {origin:values(predicate.origin),yawDegrees:predicate.yawDegrees,local:values(predicate.local)},`${c.name}, volume=${stage}, coordinateZ=${coordinateZ}`);
      stage=Math.min(3,stage+1); // The native final volume is tested twice.
    }
  }
});

test('shipped Boss3 path origin rejects the PC24 point just outside the negative X boundary',()=>{
  const c=fixture.cases.find(c=>c.name==='origin1/yaw5734/stage0/local[-48, 0, 0]');assert.ok(c);
  const {local}=nativeFlyingCrossingGeometry(point(c.position),point(c.player),c.yawIndex,-96);
  assert.equal(local[0],-48.000003814697266);assert.ok(local[0]<-48);
  assert.equal(c.native.stage,0);assert.equal(c.native.crossTicks,0);
  // Previous combined subtraction and independent cosine accepted this point.
  const f=Math.fround,angle=((c.yawIndex+4096)&8191)*Math.PI*2/8192,
    x=f(c.player[0]-c.position[0]-f(-96*f(Math.sin(angle)))),z=f(c.player[2]-c.position[2]-f(-96*f(Math.cos(angle)))),
    units=Math.trunc(f((c.yawIndex*8+32768)/65536*360)*65535/360)&65535,q=(units&~7)*Math.PI*2/65536;
  assert.ok(f(x*f(Math.cos(q))+z*f(Math.sin(q)))>=-48);
});
