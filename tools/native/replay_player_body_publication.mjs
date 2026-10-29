/** Focused pre-edit publication witness. Synthetic finite lava floor; ordinary
 * player, damage, death and collision methods. Never assigns later pose/clock. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {NativePlayer} from '../../src/game/player.js';
import {NativeDeathAngel} from '../../src/game/death-angel.js';
import {NativePlayerEffects} from '../../src/game/player-effects.js';
import {TriangleWorld} from '../../src/game/collision.js';

const sha=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex');
const json=p=>JSON.parse(fs.readFileSync(p,'utf8'));
const helper='tools/native/replay_player_body_publication.mjs';
const output='evidence/native/player-body-publication-player-before-20261026.json';
const helperCopy='evidence/native/player-body-publication-player-helper-before-20261026.mjs';
for(const p of [output,helperCopy])assert.ok(!fs.existsSync(p),`Existing immutable output: ${p}`);
const inputs=Object.fromEntries([helper,'src/game/player.js','src/game/death-angel.js','src/game/player-effects.js','src/game/pickups.js','src/game/collision.js',
 'public/assets/models/charact/denis.win/output.bin.json','public/assets/models/charact/angel/output.bin.json','public/assets/text/charact/denis.win/anim3.def'].map(p=>[p,sha(p)]));
fs.writeFileSync(helperCopy,fs.readFileSync(helper),{flag:'wx'});
const hero=json('public/assets/models/charact/denis.win/output.bin.json'),angel=json('public/assets/models/charact/angel/output.bin.json');
const definition=fs.readFileSync('public/assets/text/charact/denis.win/anim3.def','utf8');
const select=p=>({sourceAnimation:p.sourceAnimation,animation:p.animation,sourceFrame:p.sourceFrame,targetFrame:p.targetFrame,blendFrames:p.blendFrames,blendProgress:p.blendProgress});
const report={schema:1,scope:'Actual unchanged player on a finite synthetic hazardous floor; subsequent original presentation comparison is matched-input component replay, not native level traversal.',inputs,
 initialization:'Initial tick300, phase0, enter0/1, position0, coordinateZ+1; reset before updates. One ordinary vKill-equivalent hurt100 after first update. All later damage comes from the unchanged floor integration. No subsequent state assignment.',
 bound:{cases:2,updatesPerCase:486,automaticRetries:0},cases:[],failures:[]};
for(const hazard of [false,true]){
 const c={name:hazard?'recurrent-lava-death':'healthy-control',rows:[],damage:[],failure:null};report.cases.push(c);
 try{
  const flags=hazard?36:0,part={sourceOffset:1,name:'finite synthetic floor',kind:'static',positions:[-2048,0,-2048,2048,0,-2048,2048,0,2048,-2048,0,2048],indices:[0,2,1,0,3,2],types:[flags,flags],planes:[[0,1,0,0],[0,1,0,0]]};
  const world=new TriangleWorld([part]),p=new NativePlayer(hero,definition,{position:{x:0,y:0,z:0},coordinateZ:1,yawUnits:0});
  p.world=world;p.deathAngel=new NativeDeathAngel(p,angel);p.reset(p.position,0,'enter');p.tick=300;
  const effects=new NativePlayerEffects(p,{difficulty:2});
  c.floor=part;c.initial={tick:p.tick,phase:p.phase,health:p.health,live:select(p)};
  for(let i=0;i<486;i++){
   const tick=p.tick,oldPosition=p.completedDraw?.position;let surfaceRecord=null;
   effects.events=[];
   p.update({held:new Set()}, {move:(from,to,actor,context)=>world.move(from,to,actor,{...context,beforeFloorTail:(position,surface)=>{
    surfaceRecord={position:{...position},floorHeight:surface.floorHeight,surfaceFlags:surface.surfaceFlags,grounded:surface.grounded};
    effects.applySurface({...surface,position});context.beforeFloorTail?.(position,surface);
   }})});
   const row={tick,phase:p.drawPhase,health:p.health,deathTicks:p.deathTicks,deathMode:p.deathMode,lastDamageTick:p.lastDamageTick,noHurtTime:p.config.NoHurtTime,
    live:select(p),position:{...p.position},yaw:p.yawUnits,pitch:p.pitchUnits,roll:p.rollUnits,completedDraw:structuredClone(p.completedDraw),
    bodyPublished:p.completedDraw.position!==oldPosition,angel:structuredClone(p.deathAngel.visualState),surface:surfaceRecord,damage:structuredClone(effects.events)};
   c.rows.push(row);c.damage.push(...row.damage);
   assert.ok([p.position.x,p.position.y,p.position.z].every(Number.isFinite));
   assert.ok(Math.abs(p.position.x)<2048&&Math.abs(p.position.z)<2048,'Left finite floor');
   if(i===0&&hazard){assert.equal(effects.hurt(100,{tick:p.tick}),true);c.initialFatalDamage=structuredClone(effects.events.at(-1));}
  }
  c.status='complete';
 }catch(e){c.failure={name:e.name,message:e.message,stack:e.stack};c.status='failed';report.failures.push({case:c.name,...c.failure});}
}
report.inputsUnchanged=Object.entries(inputs).every(([p,h])=>sha(p)===h);
report.status=!report.failures.length&&report.inputsUnchanged?'complete':'failed';
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({status:report.status,output,sha256:sha(output),cases:report.cases.map(c=>({name:c.name,rows:c.rows.length,failure:c.failure,damageEvents:c.damage.length,late:c.rows.filter(r=>r.deathTicks>=475&&r.deathTicks<=480).map(r=>({tick:r.tick,deathTicks:r.deathTicks,lastDamageTick:r.lastDamageTick,alpha:r.angel.heroAlpha,published:r.bodyPublished}))}))}));
if(report.status!=='complete')process.exitCode=1;
