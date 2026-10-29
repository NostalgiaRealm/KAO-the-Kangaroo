import fs from 'node:fs';
import {isDeepStrictEqual} from 'node:util';
import {NativePlayer} from '../src/game/player.js';
import {NativeVehicles,parseVehicleDefinition} from '../src/game/vehicles.js';
const root=new URL('../',import.meta.url),read=p=>fs.readFileSync(new URL(p,root),'utf8'),json=p=>JSON.parse(read(p));
const evidence=json('evidence/native/vehicle-boarding-cache-emulated.json'),hero=json('public/assets/models/charact/denis.win/output.bin.json'),board=json('public/assets/models/objects/decha/output.bin.json');
const definition=read('decoded/charact/denis.win/anim3.def'),control=parseVehicleDefinition(read('decoded/objects/decha/control.def'));
function oldScalars(p,v){const f=p.sampledFlags,m=v.active?[v.active.profile.forw,v.active.profile.back,v.active.profile.strx,v.active.profile.trnx]:p.multipliers,c=v.active?v.control:{forward:f.has('FORW'),backward:f.has('BACK'),right:f.has('TRNR'),left:f.has('TRNL'),strafeRight:f.has('STRR'),strafeLeft:f.has('STRL')};return {forward:p.delayedAnimations.has(p.sourceAnimation)?Math.fround(Math.fround(p.directionDelay.forward*.0625)*Math.fround(Math.fround(2.3)*Math.fround(m[0]))-Math.fround(p.directionDelay.backward*.0625)*Math.fround(Math.fround(2.3)*Math.fround(m[1]))):(c.forward?2.3*m[0]:0)-(c.backward?2.3*m[1]:0),strafe:((c.strafeRight?1:0)-(c.strafeLeft?1:0))*.8*m[2],turn:((c.right?1:0)-(c.left?1:0))*(Math.trunc(1.08*65536/360*m[3])+(v.active?18:0))+(v.active?((c.strafeRight?1:0)-(c.strafeLeft?1:0))*54:0)};}
export function replayBoarding(c,coordinateZ=1){
 const p=new NativePlayer(hero,definition,{initialAnimation:'jmp2',position:{x:0,y:100,z:0},coordinateZ}),placement={model:'decha',name:'board',sourceOffset:7,flags:0x2000,position:[0,100,0],rotationRaw:[0,0,0]};
 const v=new NativeVehicles(p,[placement],{models:{decha:board},definitions:{decha:control},floorAt:()=>({y:-10000,surfaceFlags:12,normal:{x:0,y:1,z:0}}),sphereContacts:()=>[]});
 Object.assign(p,{tick:100,phase:c.phase,sourceFrame:2,targetFrame:3,multipliers:[1,1,1,1],cachedControls:{...c.native.beforeAttach},sampledFlags:new Set(c.flags)});
 p.directionDelay={forward:c.flags.includes('FORW')?16:0,backward:c.flags.includes('BACK')?16:0};
 //Original fixture hooks45d6f0, ordinary graph and floor; retain the actual
 //quarter scheduler, filtered-mask application, counters and vehicle methods.
 p.sampleInputs=()=>new Set(c.flags);p.advanceAnimation=()=>{};p.recordFloorInput=()=>{};
 if(c.boarding==='before')v.attach(7);
 const rows=[];for(let i=0;i<6;i++){
  const used=typeof p.refreshControlCache==='function'?{...p.cachedControls}:oldScalars(p,v),body=c.boarding==='body'&&i===0,floor=c.boarding==='floor'&&i===0;
  p.update({held:new Set()},{move:(_from,to,player,context)=>{
   if(floor){const surface={floorHeight:-Infinity,floorVehicleCandidate:7,surfaceFlags:12};context.beforeFloorTail(to,surface);context.afterFloor(to,surface);}
   return {position:to,floorHeight:-Infinity,bodyCollisionRan:!floor,collisionSucceeded:true,...(body?{vehicleCandidate:7}:{})};
  }});
  if(body&&!v.active)v.attach(7); //Old production ordering, retained only for before-fix evidence.
  rows.push({used,cache:typeof p.refreshControlCache==='function'?{...p.cachedControls}:oldScalars(p,v),phase:p.phase,heroMotion:p.animation,heroFrame:p.targetFrame});
 }
 return rows;
}
export function compareBoarding(){const rows=[];for(const c of evidence.cases)for(const coordinateZ of [1,-1]){const actual=replayBoarding(c,coordinateZ);for(let i=0;i<actual.length;i++){const n=c.native.rows[i],expected={used:n.trace.find(x=>x.call==='root').cache,cache:n.cache,phase:n.phase,heroMotion:n.heroMotion,heroFrame:n.heroFrame};rows.push({name:c.name,coordinateZ,step:i,actual:actual[i],expected,exact:isDeepStrictEqual(actual[i],expected)});}}return {scope:'45 original boarding cases, six updates, both coordinate conventions; real controller/vehicle cache, phase and animation boundaries; controlled floor/input/ordinary graph as in original fixture. No position parity claim.',rows,mismatches:rows.filter(r=>!r.exact).length};}
if(process.argv[1]&&import.meta.url===new URL(process.argv[1],'file:').href){const report=compareBoarding();fs.writeFileSync(process.argv[2]??new URL('evidence/native/vehicle-boarding-cache-comparison.json',root),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({rows:report.rows.length,mismatches:report.mismatches}));}
