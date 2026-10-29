import fs from 'node:fs';import {NativeEnemies} from '../src/game/enemies.js';
const fixture=JSON.parse(fs.readFileSync(process.argv[2]||'evidence/native/enemy-patrol-emulated-24bit.json')),results=[];let maxPosition=0,maxYaw=0,pathMismatches=0;
for(const c of fixture.cases){const raw=c.actor,a={...raw,position:{x:raw.position[0],y:raw.position[1],z:raw.position[2]},path:c.path,pathBlockedTicks:raw.blockedTimer,useGravity:!!c.config.usegravity,useCollisions:false,config:c.config};
 NativeEnemies.prototype.patrol.call({coordinateZ:1,pending:new Set()},a);
 const position=Math.max(...['x','y','z'].map((k,i)=>Math.abs(a.position[k]-c.native.position[i]))),yaw=Math.abs(a.yawDegrees-c.native.yawDegrees),path=a.pathIndex!==c.native.pathIndex||a.pathFraction!==c.native.pathFraction;
 maxPosition=Math.max(maxPosition,position);maxYaw=Math.max(maxYaw,yaw);pathMismatches+=path;results.push({id:c.id,position,yaw,path,actual:{position:a.position,yaw:a.yawDegrees,path:[a.pathIndex,a.pathFraction]},expected:c.native});
}
const report={cases:results.length,maxPosition,maxYaw,pathMismatches,results};fs.writeFileSync('evidence/native/enemy-patrol-comparison.json',JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({...report,results:results.filter(r=>r.position||r.yaw||r.path).slice(0,8)},null,2));
