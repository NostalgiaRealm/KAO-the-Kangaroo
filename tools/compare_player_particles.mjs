import fs from 'node:fs';import {fileURLToPath}from'node:url';
import {NativePlayerParticles}from'../src/game/player-particles.js';import {NativeParticleScheduler}from'../src/game/particle-scheduler.js';import{NativeRandom}from'../src/game/pickups.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/player-particles-emulated.json',import.meta.url)));
const model=JSON.parse(fs.readFileSync(new URL('../public/assets/models/charact/denis.win/output.bin.json',import.meta.url))),motions=new Map(model.motions.map(m=>[m.name,m]));
export function comparePlayerParticles(){
 const errors=[],maxErrors={},counts={samples:0,groups:0,particles:0};
 const compare=(a,b,path)=>{if(typeof b==='number'){const err=Math.abs(a-b);if(err||!Number.isFinite(err)){maxErrors[path]=err;if(errors.length<20)errors.push({path,expected:b,actual:a});}return;}
 if(b===null||typeof b!=='object'){if(a!==b)errors.push({path,expected:b,actual:a});return;}
 for(const[k,v]of Object.entries(b))compare(a?.[k],v,`${path}.${k}`);if(Array.isArray(b)&&a?.length!==b.length)errors.push({path,expectedLength:b.length,actualLength:a?.length});};
 for(const c of evidence.cases){const random=new NativeRandom(c.seed??1),queries=[],scheduler=new NativeParticleScheduler(),player={motions,config:{RunAni:'run',RStrafeAni:'strr',LStrafeAni:'strl',BackAni:'back',ReadyAni:'stop'},coordinateZ:1,yawUnits:c.yaw??0,position:{x:c.position?.[0]??250,y:c.position?.[1]??4,z:c.position?.[2]??-750}};
 const input=step=>{const a=c.inputs||[{source:2,sourceFrame:0,target:2,targetFrame:1}],s=a[Math.min(step,a.length-1)];Object.assign(player,{sourceAnimation:s.source,sourceFrame:s.sourceFrame,animation:s.target,targetFrame:s.targetFrame});};input(0);
 const manager=scheduler.register('player',new NativePlayerParticles({random,player,coordinateZ:1,floorAt(p,o){queries.push({position:Object.values(p),mask:o.objectMask,above:o.above});return c.floorMiss?null:{y:Math.fround((c.floorY??4)+(c.slopeX??0)*p.x+(c.slopeZ??0)*p.z),type:c.floorType??0,sourceOffset:1,ownerEnabled:c.ownerVisible!==0};}}));manager.spawnEmitter(c.record);let step=0;
 for(const sample of c.native){while(step<sample.step){input(step);scheduler.updateSimulation(step*4);step++;}counts.samples++;
  compare(random.state,sample.randomState,`${c.name}/${step}/randomState`);compare(manager.previousAnimation,sample.previousAnimation,`${c.name}/${step}/previousAnimation`);compare(manager.previousFootFrame,sample.previousFootFrame,`${c.name}/${step}/previousFootFrame`);compare(queries,sample.queries,`${c.name}/${step}/queries`);queries.length=0;
  const groups=[...manager.groups.values()].sort((a,b)=>a.slot-b.slot);if(groups.length!==sample.groups.length)errors.push({case:c.name,step,expectedGroups:sample.groups.length,actualGroups:groups.length});
  sample.groups.forEach((g,i)=>{counts.groups++;counts.particles+=g.particles.length;const keys=['slot','age','counter','capacity','particles','handles'];if(g.classId===40)keys.push('life','fadeIn','yaw');if(g.classId===43)keys.push('position','velocity');const expected=Object.fromEntries(keys.map(k=>[k,g[k]]));compare(groups[i],expected,`${c.name}/${step}/groups.${i}`);});
 }
 }
 return{binarySha256:evidence.binarySha256,fpuControlWord:evidence.fpuControlWord,cases:evidence.cases.length,...counts,errors,maxErrors,scope:evidence.scope};
}
if(process.argv[1]===fileURLToPath(import.meta.url)){const report=comparePlayerParticles();fs.writeFileSync(new URL('../evidence/native/player-particles-comparison.json',import.meta.url),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({...report,maxErrors:Object.fromEntries(Object.entries(report.maxErrors).slice(0,30))},null,2));if(report.errors.length)process.exitCode=1;}
