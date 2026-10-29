import fs from 'node:fs';
import {fileURLToPath} from 'node:url';
import {NativeTeleportBParticles} from '../src/game/teleport-b-particles.js';
import {NativeRandom} from '../src/game/pickups.js';
import {NativeParticleScheduler} from '../src/game/particle-scheduler.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/teleport-b-emulated.json',import.meta.url)));
export function compareTeleportB(){
 const errors=[],maxErrors={},counts={groups:0,particles:0,samples:0};
 function compare(a,b,path){
  if(typeof b==='number'){const error=Math.abs(a-b);if(error>0||!Number.isFinite(error)){maxErrors[path]=Math.max(maxErrors[path]||0,error);if(errors.length<20)errors.push({path,expected:b,actual:a});}return;}
  if(b===null||typeof b!=='object'){if(a!==b)errors.push({path,expected:b,actual:a});return;}
  for(const [key,value]of Object.entries(b))compare(a?.[key],value,`${path}.${key}`);
  if(Array.isArray(b)&&a?.length!==b.length)errors.push({path,expectedLength:b.length,actualLength:a?.length});
 }
 for(const c of evidence.cases){
  const random=new NativeRandom(c.seed??1),sounds=[],scheduler=new NativeParticleScheduler();
  const manager=scheduler.register('teleportB',new NativeTeleportBParticles({random,coordinateZ:1,sounds:{play:(sample,tick,options)=>sounds.push({sample,position:options.position,near:options.near,far:options.far}),stop:()=>sounds.push({stop:7})}}));
  manager.spawnEmitter(c.record);let step=0;
  for(const sample of c.native){
   while(step<sample.step){if(c.removeAt===step)manager.remove(0);scheduler.updateSimulation(step*4);step++;}
   counts.samples++;compare(random.state,sample.randomState,'randomState');compare(sounds,sample.sounds,'sounds');
   const groups=[...manager.groups.values()].map(g=>({...g,light:g.light?{...g.light,position:Object.values(g.light.position)}:null}));
   if(groups.length!==sample.groups.length)errors.push({case:c.name,step,expectedGroups:sample.groups.length,actualGroups:groups.length});
   sample.groups.forEach((g,i)=>{counts.groups++;counts.particles+=g.particles.length;compare(groups[i],g,`${c.name}/${step}/groups.${i}`);});
  }
 }
 return {binarySha256:evidence.binarySha256,fpuControlWord:evidence.fpuControlWord,cases:evidence.cases.length,...counts,maxErrors,errors,scope:evidence.method};
}
if(process.argv[1]===fileURLToPath(import.meta.url)){const report=compareTeleportB();fs.writeFileSync(new URL('../evidence/native/teleport-b-comparison.json',import.meta.url),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));if(report.errors.length)process.exitCode=1;}
