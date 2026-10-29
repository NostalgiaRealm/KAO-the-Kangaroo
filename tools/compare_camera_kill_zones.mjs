import fs from 'node:fs';
import crypto from 'node:crypto';
import {fileURLToPath} from 'node:url';
import {nativePlayerCameraTarget} from '../src/game/camera.js';
const root=new URL('../',import.meta.url),read=p=>fs.readFileSync(new URL(p,root)),point=(a,z)=>({x:a[0],y:a[1],z:a[2]*z});
export function cameraKillFixturePlayer(c,coordinateZ=1){
 const motion=n=>n===7?'fly':'stop';
 return {position:point(c.position??[0,0,0],coordinateZ),enabled:c.enabled??1,health:c.health??100,
  floorQueryFound:!!(c.floorFound??1),cameraKillLatched:!!c.kill,cameraKill2Latched:!!c.kill2,fallTicks:c.fallTicks??0,
  sourceAnimation:motion(c.source??2),animation:motion(c.target??2),config:{FallAni:'fly',HeadY:c.headY??80},
  underwater:!!c.underwater,waterHeight:c.waterHeight??100,
  deathAngel:{active:!!c.angel,cameraPosition:point([100,200,300],coordinateZ)}};
}
export const cameraKillFixtureZones=(zones,z)=>zones.map(zone=>z===1?structuredClone(zone):{...zone,min:[zone.min[0],zone.min[1],-zone.max[2]],max:[zone.max[0],zone.max[1],-zone.min[2]]});
export function compareCameraKillZones(){
 const evidence=JSON.parse(read('evidence/native/camera-kill-zones-emulated.json')),rows=[];
 for(const coordinateZ of[1,-1])for(const c of evidence.cases){
  const player=cameraKillFixturePlayer(c,coordinateZ),result=nativePlayerCameraTarget(player,cameraKillFixtureZones(c.zones??[],coordinateZ),c.targetHeight??60,c.originHeight??200);
  const actual={target:[result.target.x,result.target.y,result.target.z*coordinateZ],originHeight:result.originHeight,allowEndpointSearch:result.allowEndpointSearch,
   kill:Number(player.cameraKillLatched),kill2:Number(player.cameraKill2Latched),floorFound:Number(player.floorQueryFound),health:player.health};
  const expected=Object.fromEntries(Object.keys(actual).map(k=>[k,c.native[k]]));
  rows.push({name:c.name,coordinateZ,actual,expected,exact:JSON.stringify(actual)===JSON.stringify(expected)});
 }
 const paths=['src/game/camera.js','src/game/player.js','src/game/collision.js','src/game/vehicles.js','src/scene-events.js','tools/compare_camera_kill_zones.mjs','evidence/native/camera-kill-zones-emulated.json'];
 return {scope:'56 original complete46d050 endpoint cases in two coordinate conventions; not full camera trajectory, movement, geometry, audio or level parity.',comparisons:rows.length,exact:rows.filter(r=>r.exact).length,rows,
  sourceHashes:Object.fromEntries(paths.map(p=>[p,crypto.createHash('sha256').update(read(p)).digest('hex')]))};
}
if(process.argv[1]===fileURLToPath(import.meta.url)){
 const report=compareCameraKillZones(),destination=new URL('evidence/native/camera-kill-zones-comparison.json',root);
 fs.writeFileSync(destination,JSON.stringify(report,null,2)+'\n');console.log(`${report.exact}/${report.comparisons} original endpoint comparisons exact`);
 if(report.exact!==report.comparisons)process.exitCode=1;
}
