import*as THREE from'three';
import{createWeatherVisuals}from'./weather-visuals.js';
import{nativeParticleDescriptorRuns}from'./particle-batches.js';
/** Class52 preserves native billboard mode1/additive and mode2/alpha smoke.
 * Only adjacent descriptors share a draw batch;4910d0 interleaves modes. */
export async function createBossParticleVisuals(scene,options={}){
 const visuals=await createWeatherVisuals(scene,{...options,textures:{47:'/assets/images/particle/pierun.bmp.png',520:'/assets/images/particle/smoke.bmp.png',521:'/assets/images/particle/smoke.bmp.alpha.png'}});
 return{entries:visuals.entries,update(manager){const groups=new Map();for(const g of manager?.groups.values()||[]){if(g.record.classId===47){groups.set(`47:${g.id}`,{...g,id:`47:${g.id}`});continue;}for(const run of nativeParticleDescriptorRuns(g.particles,p=>p.mode)){if(run.key!==1&&run.key!==2)continue;const id=`52:${g.id}:${run.first}:${run.key}`;groups.set(id,{...g,id,record:{...g.record,classId:run.key===1?520:521},capacity:run.particles.length,renderDescriptorOffset:run.first,particles:run.particles});}}
   visuals.update({coordinateZ:manager.coordinateZ,groups});for(const[id,e]of visuals.entries){if(id.endsWith(':2')&&id.startsWith('52:')){e.material.blendSrc=THREE.SrcAlphaFactor;e.material.blendDst=THREE.OneMinusSrcAlphaFactor;if(!e.material.fog){e.material.fog=true;e.material.needsUpdate=true;}}}
  },dispose:()=>visuals.dispose()};
}
