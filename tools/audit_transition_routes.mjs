import fs from 'node:fs';
import {createHash} from 'node:crypto';
import {parseEventProgram} from '../src/game/events.js';
const progression=JSON.parse(fs.readFileSync('public/assets/progression.json'));
const parents=[];
for(const level of progression.levels){
  const path=`public/assets/scenes/${level.scene}.json`,text=fs.readFileSync(path,'utf8'),data=JSON.parse(text),rules=parseEventProgram(data.scripts.prog_run).rules;
  const transitions=rules.flatMap(r=>r.actions.filter(a=>['vbonus','vnext'].includes(a.method)).map(a=>{
    const condition=r.conditions.find(c=>c.object?.startsWith('z_')&&c.method==='binside'&&!c.negate&&c.args[0]?.reference==='c_denis');
    const zone=data.zones.find(z=>z.name.toLowerCase()===condition?.object.slice(2));
    return{kind:a.method,target:a.args[0],line:r.line,delays:a.delays,conditions:r.conditions,zone:zone?{name:zone.name,min:zone.min,max:zone.max}:null};
  }));
  const bonuses=transitions.filter(t=>t.kind==='vbonus');if(!bonuses.length)continue;
  const exits=transitions.filter(t=>t.kind==='vnext'),pairs=[];
  for(const bonus of bonuses)for(const exit of exits){
    if(!bonus.zone||!exit.zone){pairs.push({bonus:bonus.target,exit:exit.target,unresolved:true});continue;}
    const gap=bonus.zone.min.map((v,i)=>Math.max(0,v-exit.zone.max[i],exit.zone.min[i]-bonus.zone.max[i]));
    pairs.push({bonus:bonus.target,exit:exit.target,axisGaps:gap,distance3D:Math.hypot(...gap),distanceXZ:Math.hypot(gap[0],gap[2])});
  }
  parents.push({scene:level.scene,path,sha256:createHash('sha256').update(text).digest('hex'),transitions,pairs});
}
const distances=parents.flatMap(p=>p.pairs).filter(p=>!p.unresolved).map(p=>p.distance3D);
const result={scope:'Read-only shipped running-script/zone inventory. Original44cd20 rejects pending14,16,13 but allows replacement of12; the browser queue rejects all pending. Disjoint direct trigger zones do not prove every delayed or vehicle route impossible. No runtime replacement or complete authored reachability proof is claimed.',sourceFunctions:['0044cd20','0044cf00','0044aad0'],summary:{parents:parents.length,pairs:distances.length,allDirectZonePairsDisjoint:distances.every(d=>d>0),minimum3DGap:Math.min(...distances)},parents};
fs.writeFileSync('evidence/native/transition-route-inventory.json',JSON.stringify(result,null,2)+'\n');
console.log(JSON.stringify(result.summary));
