import fs from 'node:fs';
import {createHash} from 'node:crypto';
import {fileURLToPath} from 'node:url';
import {NativePlayer} from '../src/game/player.js';
import {NativeVehicles} from '../src/game/vehicles.js';
const root=new URL('../',import.meta.url),read=p=>fs.readFileSync(new URL(p,root),'utf8'),json=p=>JSON.parse(read(p));
export const noJumpEvidence=json('evidence/native/vehicle-nojump-emulated.json');
const hero=json('public/assets/models/charact/denis.win/output.bin.json'),definition=read('decoded/charact/denis.win/anim3.def');
const assets=new Map(Object.keys(noJumpEvidence.tables).map(id=>[id,{model:json(`public/assets/models/objects/${id}/output.bin.json`),definition:read(`decoded/objects/${id}/control.def`)}]));
export function vehicleZoneCase(c,coordinateZ=1){
 const source=assets.get(c.model),p=new NativePlayer(hero,definition,{initialAnimation:'stop',coordinateZ}),placement={model:c.model,name:'fixture',sourceOffset:1,flags:0x2000,position:[0,0,0],rotationRaw:[0,0,0],scale:1};
 const zones=c.zones.map(z=>({...z,min:[z.min[0],z.min[1],coordinateZ===1?z.min[2]:-z.max[2]],max:[z.max[0],z.max[1],coordinateZ===1?z.max[2]:-z.min[2]]}));
 const v=new NativeVehicles(p,[placement],{models:{[c.model]:source.model},definitions:{[c.model]:source.definition},zones:()=>zones});v.attach(1);v.initial=false;
 p.position={x:c.position[0],y:c.position[1],z:c.position[2]*coordinateZ};p.sampledFlags=new Set(c.flags);p.airFrames=c.airFrames;
 for(const [a,slot] of [[v.active.animation,c.objectSlot??3],[v.active.heroAnimation,c.heroSlot??3]])Object.assign(a,{state:slot,sourceSlot:slot,targetSlot:slot,sourceFrame:0,targetFrame:1,blendFrames:0,blendProgress:0,locked:false});
 v.syncPlayerAnimation();v.advanceQuarter({floorHeight:120,material:3});
 return {heroState:v.active.heroAnimation.state,heroSourceFrame:v.active.heroAnimation.sourceFrame,heroTargetFrame:v.active.heroAnimation.targetFrame,
  objectState:v.active.animation.state,objectSourceFrame:v.active.animation.sourceFrame,objectTargetFrame:v.active.animation.targetFrame,
  objectInputs:[{strafeRight:v.control.strafeRight,strafeLeft:v.control.strafeLeft,forward:v.control.forward,backward:v.control.backward,grounded:c.airFrames<4,water:false,fire:v.control.fire}]};
}
export function compareVehicleZones(){const mismatches=[];let comparisons=0;
 for(const c of noJumpEvidence.cases.filter(c=>(c.mode??2)===2))for(const z of [1,-1]){const actual=vehicleZoneCase(c,z),expected=Object.fromEntries(Object.keys(actual).map(k=>[k,c.native[k]]));comparisons++;
  if(JSON.stringify(actual)!==JSON.stringify(expected))mismatches.push({name:c.name,coordinateZ:z,expected,actual});
 }return {binarySha256:noJumpEvidence.binarySha256,scope:'Actual NativeVehicles.advanceQuarter and shipped models, both coordinate conventions; attached mode2 only. Original modes1/3 are recorded separately as bypass evidence.',sources:Object.fromEntries(['src/game/vehicles.js','src/game/zone-types.js','src/scene-events.js','src/vehicle-visuals.js','tools/compare_vehicle_nojump.mjs','evidence/native/vehicle-nojump-emulated.json'].map(path=>[path,createHash('sha256').update(read(path)).digest('hex')])),comparisons,mismatches};
}
if(process.argv[1]===fileURLToPath(import.meta.url)){const report=compareVehicleZones();const output=process.argv[2];if(output)fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({comparisons:report.comparisons,mismatches:report.mismatches.length}));}
