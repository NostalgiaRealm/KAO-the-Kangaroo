/** CPU-only source inventory and terrain probes for the next earned course.
 * No browser connection, game-state writes, or claim that a route was played. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
import {PICKUP_NAMES} from '../src/game/pickups.js';

const source=process.argv[2]||'public/assets/scenes/level.05.json';
const bytes=fs.readFileSync(source), data=JSON.parse(bytes);
const world=new TriangleWorld(data.collisions,256,{objectStates:new NativeObjectStates(data)});
const floors=[];
for(let x=-6700;x<=1500;x+=100)for(let z=-11500;z<=-1500;z+=100){
  let ceiling=900;
  for(let n=0;n<8;n++){
    const f=world.floorAt({x,y:ceiling,z},{above:0,minimumNormal:.05});
    if(!f||f.y< -9000)break;
    floors.push({x,y:f.y,z,material:(f.surfaceFlags&0x3c)>>>2,normalY:f.normal.y,owner:f.object});
    ceiling=f.y-1;
  }
}
const report={
  scope:'Read-only source asset inventory and 100-unit static floor probes, Normal difficulty. Current source asset digest recorded; not yet a frozen production snapshot. No enemy, moving-wing, electricity, event timing, capsule clearance or live traversal validation. Disabled enemy path retained as authored data only, not a verified route.',
  source,sourceSha256:crypto.createHash('sha256').update(bytes).digest('hex'),
  earnedInput:{storage:'evidence/browser/earned-level04-completed-storage.json',nativeSaveSha256:'30f4580989e7a85d52337693472389a2082372946785b402dc77837d57ecb69d',coins:190,lives:2,unlocked:5,scene:'level.05'},
  spawn:data.spawn,zones:data.zones,
  mechanisms:data.objectStates.filter(o=>/^(wiatrak|pal[12]|most|[1-6][ab]|skrzydla)$/.test(o.name)),
  pickups:data.bonuses.filter(p=>p.difficulty&2).map(p=>({...p,typeName:PICKUP_NAMES[p.type]})),
  enabledEnemies:data.enemies.filter(e=>e.enabledWin&&(e.difficultyMask&2)).map(({id,enemyname,position,path})=>({id,enemyname,position,path})),
  disabledPath:data.enemies.find(e=>e.enemyname==='ENEMY0'),
  scripts:{initial:'decoded/world/level.05/prog_ini.def',runtime:'decoded/world/level.05/prog_run.def'},
  mechanismNotes:[
    'x_wiatrak.bExplode turns off electra1..4 and Prad and disables zone_death. Punch feasibility and safe approach remain unplayed.',
    'zone_most starts b_most after10 source frames; bridge sections explode after2,6,10,14,18,22 frames and deck after26. Exact live timing still needs source event clock and observed trigger.',
    '264 authored collision triangles carry material5, selecting the source sliding mode; steering must use observed independent player phase on the forthcoming build.',
    'zone_the_end calls vNext("pieczara.15b") after5 source frames; expected campaign transition must be observed, not inferred from this string.',
  ],floors,
};
fs.writeFileSync('evidence/browser/level05-route-planning.json',JSON.stringify(report,null,2)+'\n');
console.log({sourceSha256:report.sourceSha256,floors:floors.length,pickups:report.pickups.length,mechanisms:report.mechanisms.length});
