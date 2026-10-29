import fs from 'node:fs';
import {fileURLToPath} from 'node:url';
import {NativeVehicleWaterParticles} from '../src/game/vehicle-water-particles.js';
import {NativeRandom} from '../src/game/pickups.js';
export function compareVehicleWater(data){let comparisons=0,coordinateError=0;const errors=[];
 const compare=(a,b,path)=>{comparisons++;if(typeof a==='number'&&typeof b==='number'&&a===b)return;if(JSON.stringify(a)===JSON.stringify(b))return;
  if(a&&b&&typeof a==='object'&&typeof b==='object'){for(const k of Object.keys(b))compare(a[k],b[k],`${path}.${k}`);}else if(errors.length<100)errors.push({path,actual:a,expected:b});};
 for(const c of data.cases){let current=c.inputs[0],queries=[];const random=new NativeRandom(c.seed),player=()=>({position:current.player,yawUnits:current.yaw}),m=new NativeVehicleWaterParticles({random,coordinateZ:1,getPlayer:player,getVehicle:()=>({position:current.player}),getSpeed:()=>Math.fround(current.speed),vendor:c.vendor,device:c.device,isSoundActive:()=>false,floorAt:(p,o)=>{queries.push({position:[p.x,p.y,p.z],mask:o.objectMask,above:o.above});return current.floorY===null?null:{y:current.floorY,surfaceFlags:current.water};}});
  if(c.secondLoop)m.shared.secondLoopSound='existing';const id=m.spawnEmitter({classId:c.classId,position:current.emitter,min:[1,2,3],max:[4,5,6]});
  for(const n of c.native.samples){if(n.step>=0){current=c.inputs[n.step];m.updateEmitter(id,{classId:c.classId,position:current.emitter,min:[1,2,3],max:[4,5,6]});m.stepGroup(id,n.step,player());}
   const g=m.groups.get(id),p=g.particles[0],prefix=`${c.name}.${n.step}`;for(const key of['age','counter'])compare(g[key],n[key],`${prefix}.${key}`);compare(random.state,n.randomState,`${prefix}.randomState`);compare(m.shared.ground,n.ground,`${prefix}.ground`);compare(m.shared.pan,n.pan,`${prefix}.pan`);compare(m.shared.engineAirBoost,n.engineAirBoost,`${prefix}.engineAirBoost`);compare(m.audio,n.sounds,`${prefix}.sounds`);compare(queries,n.queries,`${prefix}.queries`);
   if(n.step>=0){for(let i=0;i<p.vertices.length;i++)for(let j=0;j<3;j++)coordinateError=Math.max(coordinateError,Math.abs(p.vertices[i][j]-n.vertices[i][j]));compare(p.vertices,n.vertices,`${prefix}.vertices`);compare(p.rgba,n.rgba,`${prefix}.rgba`);compare(p.triangles,n.triangles,`${prefix}.triangles`);}m.audio.length=queries.length=0;
  }m.remove(id);compare(m.audio,c.native.removeSounds,`${c.name}.removed`);
 }return {sequences:data.cases.length,comparisons,coordinateError,errors};
}
if(process.argv[1]&&fileURLToPath(import.meta.url)===fs.realpathSync(process.argv[1])){const report=compareVehicleWater(JSON.parse(fs.readFileSync('evidence/native/vehicle-water-emulated.json')));fs.writeFileSync('evidence/native/vehicle-water-comparison.json',JSON.stringify(report,null,2)+'\n');console.log(report);if(report.errors.length)process.exitCode=1;}
