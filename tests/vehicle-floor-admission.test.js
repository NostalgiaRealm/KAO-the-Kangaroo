import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativePlayer} from '../src/game/player.js';
import {NativeVehicles} from '../src/game/vehicles.js';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeProxyCollision} from '../src/proxy-collision.js';
import {Matrix4} from 'three';
import {floorVehicleCandidate} from '../src/vehicle-visuals.js';
import {compareFloorAdmission} from '../tools/compare_vehicle_floor_admission.mjs';
const read=p=>fs.readFileSync(new URL(`../${p}`,import.meta.url),'utf8'),json=p=>JSON.parse(read(p)),f=Math.fround;
const evidence=json('evidence/native/vehicle-floor-admission-emulated.json'),hero=json('public/assets/models/charact/denis.win/output.bin.json'),board=json('public/assets/models/objects/decha/output.bin.json');
const definition=read('decoded/charact/denis.win/anim3.def'),control=read('decoded/objects/decha/control.def');
test('126 source floor admission/query/attachment/tail comparisons are exact in both coordinate conventions',()=>{
 assert.equal(evidence.cases.length,63);const result=compareFloorAdmission();assert.equal(result.rows.length,126);
 assert.equal(result.mismatches,0,JSON.stringify(result.rows.filter(r=>!r.exact).slice(0,2)));
 const native=name=>evidence.cases.find(c=>c.name===name).native;
 assert.equal(native('height110-under99').queries[1].before[1],100);
 assert.equal(native('height110.001-under99').queries.length,1);
 assert.equal(native('height100-under140').position[1],140);
 assert.equal(native('material0').attached,false);assert.equal(native('material0').position[1],99);
 assert.equal(evidence.attachedProfileGravity,.75);
 assert.equal(native('placement110-velocity-3').velocity,f(-3-f(.2)),'boarding retains gravity selected before the profile switch');
});
test('real player and TriangleWorld preserve contact material but snap the copied vehicle pose before displacement',()=>{
 const cases=[{height:110,under:99,placement:100,material:3,attached:true,tail:99},
  {height:110.001,under:99,placement:100,material:3,attached:false,tail:f(f(110.001)-3)},
  {height:100,under:99,placement:110,material:3,attached:true,tail:107},
  {height:100,under:140,placement:100,material:3,attached:true,tail:140},
  {height:100,under:99,placement:100,material:0,attached:false,tail:99}];
 for(const coordinateZ of[1,-1])for(const c of cases){
  const p=new NativePlayer(hero,definition,{position:{x:1,y:f(c.height),z:2*coordinateZ},initialAnimation:'stop',coordinateZ});
  p.tick=300;p.rootScale=0;p.verticalVelocity=-3;p.noCollision.add('stop');
  const v=new NativeVehicles(p,[{model:'decha',name:'board',sourceOffset:7,flags:0x2000,position:[10,c.placement,20*coordinateZ],rotationRaw:[0,0,0]}],{models:{decha:board},definitions:{decha:control},sphereContacts:()=>[]});
  //Mask8 on the underlying owner distinguishes the two original queries,
  //allowing the second height to be above the first without a fake hit stub.
  const objects=new Map([[1,{runtimeFlags:8,flags:0}],[7,{runtimeFlags:16,flags:0x2000}]]);
  const quad=(id,y,type)=>({kind:id===7?'proxy':'static',sourceOffset:id,positions:[-100,y,-100,100,y,-100,100,y,100,-100,y,100],indices:[0,2,1,0,3,2],types:[type,type]});
  const world=new TriangleWorld([quad(1,c.under,c.material<<2),quad(7,100,0)],256,{objectStates:objects});let result,tail;
  p.update({},{move:(from,to,player,context)=>result=world.move(from,to,player,{...context,
   beforeFloorTail:(position,surface)=>{surface.floorVehicleCandidate=floorVehicleCandidate(player,surface,objects,world);context.beforeFloorTail(position,surface);},
   afterFloor:(position,surface)=>{tail={...position};context.afterFloor(position,surface);}})});
  assert.equal(!!v.active,c.attached,JSON.stringify(c));assert.equal(tail.y,c.tail);
  assert.equal(p.position.y,c.tail);assert.equal(result.floorHeight,100);assert.equal(result.surfaceFlags,0);
  assert.equal(p.grounded,c.height<=110);assert.equal(p.phase,1);assert.equal(p.health,100);
  if(c.attached){assert.equal(tail.x,10);assert.equal(tail.z,20*coordinateZ);assert.equal(p.position.z,17*coordinateZ);}
  if(c.placement===110)assert.equal(f(p.verticalVelocity),f(-3-f(.2)),'ordinary gravity, not the snowboard profile.12');
 }
});
test('shipped snowboard collision retains native proxy category through the production dynamic-part path',()=>{
 const placement={name:'board',sourceOffset:7,flags:0x2000},collider=new NativeProxyCollision(board,placement),world=new TriangleWorld([]);
 world.updateDynamicPart(collider.update(board.mesh.sourcePositions,new Matrix4()));
 let hit;
 for(let i=0;i<collider.part.positions.length&&!hit;i+=3){const v=collider.part.positions;hit=world.floorAt({x:v[i],y:v[i+1],z:v[i+2]},{above:50,objectMask:9});}
 assert.ok(hit,'actual board has a selected collision floor');assert.equal(hit.object,7);assert.equal(hit.category,1);
});
