import fs from 'node:fs';
import {isDeepStrictEqual} from 'node:util';
import {NativePlayer} from '../src/game/player.js';
import {NativeVehicles} from '../src/game/vehicles.js';
import {TriangleWorld} from '../src/game/collision.js';
import {floorVehicleCandidate} from '../src/vehicle-visuals.js';
import {applyPlayerFloorBoarding} from '../src/game/player-floor-boarding.js';
const root=new URL('../',import.meta.url),read=p=>fs.readFileSync(new URL(p,root),'utf8'),json=p=>JSON.parse(read(p)),f=Math.fround;
const evidence=json('evidence/native/vehicle-floor-admission-emulated.json'),hero=json('public/assets/models/charact/denis.win/output.bin.json'),board=json('public/assets/models/objects/decha/output.bin.json');
const definition=read('decoded/charact/denis.win/anim3.def'),control=read('decoded/objects/decha/control.def');
export function replayFloorAdmission(c,coordinateZ=1){
 const position={x:1,y:f(c.playerY??100),z:2*coordinateZ},velocity=f(c.velocity??-3);
 const p=new NativePlayer(hero,definition,{position,initialAnimation:'stop',coordinateZ});
 p.phase=c.phase??0;p.verticalVelocity=f(velocity-f(.2));
 const v=new NativeVehicles(p,[{model:'decha',name:'board',sourceOffset:7,flags:0x2000,position:[10,c.placementY??100,20*coordinateZ],rotationRaw:[0,0,0]}],{models:{decha:board},definitions:{decha:control}});
 const queries=[],attachments=[],objects=new Map([[7,{flags:c.ownerFlags??0x2000}]]),world=new TriangleWorld([]);
 world.floorAt=(point,options)=>{
  const first=!queries.length,above=options.above,height=f(first?(c.firstY??100):(c.secondY??99));
  const found=(first?c.firstFound:c.secondFound)!==false&&height<=f(point.y+above),before=[point.x,point.y,point.z*coordinateZ];
  queries.push({mask:options.objectMask,above,before,found,after:found?[before[0],height,before[2]]:before});
  return found?{y:height,normalY:1,normal:{x:0,y:1,z:0},object:first?7:8,category:first?(c.category??1):0,surfaceFlags:(first?(c.firstMaterial??0):(c.secondMaterial??3))<<2}:null;
 };
 const attach=v.attach.bind(v);v.attach=id=>{attachments.push({position:[p.position.x,p.position.y,p.position.z*coordinateZ],velocity:f(p.verticalVelocity),queryCount:queries.length});return attach(id);};
 let selected;
 const result=world.move(position,{...position,y:f(position.y+velocity)},p,{preGravityPosition:position,noCollision:true,beforeFloorTail:(to,surface)=>{
  surface.floorVehicleCandidate=floorVehicleCandidate(p,surface,objects,world);
  applyPlayerFloorBoarding(p,to,surface,{velocity});
 },afterFloor:(to,surface)=>{
  selected=surface;p.recordFloorInput(surface,{preGravityPosition:position,velocity});
  //Ordinary, unmodified non-admission floor handling uses the native+1 snap.
  if(!surface.floorTailResolved&&position.y<=f(surface.floorHeight+1))p.verticalVelocity=0;
 }});
 return {queries,attachments,attached:!!v.active,position:[result.position.x,result.position.y,result.position.z*coordinateZ],velocity:f(p.verticalVelocity),grounded:p.grounded,
  //The collision API represents a miss as-Infinity; native566b64 retains its
  //old value. Exclude this stored global from comparisons on a query miss.
  floorHeight:Number.isFinite(result.floorHeight)?result.floorHeight:null,
  floorOwner:selected.groundObject!==undefined,material:(result.surfaceFlags&0x3c)>>>2};
}
export function compareFloorAdmission(){const rows=[];for(const c of evidence.cases)for(const coordinateZ of[1,-1]){const actual=replayFloorAdmission(c,coordinateZ),expected={...c.native,floorHeight:c.native.queries[0].found?c.native.floorHeight:null};rows.push({name:c.name,coordinateZ,actual,expected,exact:isDeepStrictEqual(actual,expected)});}return {scope:'63 complete original45f4b0/444d60/45f320 calls compared in both Z conventions with actual TriangleWorld admission hooks, NativePlayer ground latches and NativeVehicles attachment. Polygon/owner selection is controlled; no body collision, vehicle displacement or full-scene route claim. Native566b64 is not compared on a query miss because it retains an old value while the port collision API exposes-Infinity; both report fields are null there.',rows,mismatches:rows.filter(r=>!r.exact).length};}
if(process.argv[1]&&import.meta.url===new URL(process.argv[1],'file:').href){const report=compareFloorAdmission();fs.writeFileSync(process.argv[2]??new URL('evidence/native/vehicle-floor-admission-comparison.json',root),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({rows:report.rows.length,mismatches:report.mismatches}));}
