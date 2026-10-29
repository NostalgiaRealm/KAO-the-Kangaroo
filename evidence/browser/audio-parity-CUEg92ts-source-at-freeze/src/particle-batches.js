/** Preserve descriptor-array order while batching only adjacent particles
 * with the same texture/blend key. Native496e50 never sorts these by texture. */
export function nativeParticleDescriptorRuns(particles,keyFor){
 const runs=[];
 for(let index=0;index<particles.length;index++){
  const particle=particles[index],key=keyFor(particle);let run=runs.at(-1);
  if(!run||run.key!==key){run={key,first:index,particles:[]};runs.push(run);}
  run.particles.push(particle);
 }
 return runs;
}
