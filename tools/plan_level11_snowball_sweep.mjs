/** Read-only geometry diagnostic; never predicts player contact from bounds alone. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {Mesh,BufferGeometry,Float32BufferAttribute,MeshBasicMaterial} from 'three';
import {ModelAnimation} from '../src/animation.js';
import {NativeProxyCollision} from '../src/proxy-collision.js';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';

const [assetRoot,stateFile,contextFile,output]=process.argv.slice(2);
if(!assetRoot?.endsWith('/validated-D7-wt8RR-site/assets')||process.env.KAO_PLANNING_SOURCE_BUNDLE!=='index-D7-wt8RR.js'||!process.env.KAO_PLANNING_MANIFEST)throw Error('Exact frozen D7 required');
if(!output||fs.existsSync(output))throw Error('Fresh diagnostic output required');
const sources={};
function json(file){const bytes=fs.readFileSync(file);sources[file]=crypto.createHash('sha256').update(bytes).digest('hex');return JSON.parse(bytes);}
const scene=json(assetRoot+'/scenes/level.11.json'),state=json(stateFile),context=json(contextFile);
if(state.tick!==context.tick||context.bundle!=='index-D7-wt8RR.js')throw Error('Observation mismatch');
const actors=new Map(context.events.actors),results=[];
for(const placement of scene.proxies.filter(p=>/^kula[1-4]$/.test(p.name))){
  const data=json(`${assetRoot}/models/objects/${placement.model.toLowerCase()}/output.bin.json`);
  const geometry=new BufferGeometry();geometry.setAttribute('position',new Float32BufferAttribute(data.mesh.positions,3));
  const mesh=new Mesh(geometry,new MeshBasicMaterial());mesh.position.fromArray(placement.position);mesh.scale.setScalar(placement.scale);
  applyNativeProxyRotation(mesh,placement.rotationRaw);mesh.updateMatrixWorld(true);
  const animation=new ModelAnimation(data,mesh),collider=new NativeProxyCollision(data,placement);
  const captured=state.dynamicParts.find(p=>p.sourceOffset===placement.sourceOffset),actor=actors.get(placement.name);
  if(!captured||!actor)throw Error('Missing captured proxy');
  animation.set(actor.motion);
  const frames=animation.motion.frameCount,samples=[],union={min:[Infinity,Infinity,Infinity],max:[-Infinity,-Infinity,-Infinity]};
  let closest={maxError:Infinity};const matchingFrames=[];
  for(let q=0;q<frames*4;q++){
    animation.apply(q/4);const bounds=structuredClone(collider.update(animation.vertices,mesh.matrixWorld).bounds);
    const maxError=Math.max(...['min','max'].flatMap(key=>bounds[key].map((v,i)=>Math.abs(v-captured.bounds[key][i]))));
    if(maxError<closest.maxError)closest={frame:q/4,maxError};
    if(maxError<=0.001)matchingFrames.push(q/4);
    for(let i=0;i<3;i++){union.min[i]=Math.min(union.min[i],bounds.min[i]);union.max[i]=Math.max(union.max[i],bounds.max[i]);}
    samples.push({frame:q/4,bounds});
  }
  if(closest.maxError>0.001)throw Error(`Captured collision geometry cannot be reproduced: ${placement.name} ${closest.maxError}`);
  // A paused observation's tick is the next simulation tick. The last collision
  // update used tick-1; identical poses elsewhere in the cycle are ambiguous.
  const lastSimulationFrame=(actor.frame+(actor.playing?((state.tick-1)&3)/4:0))%frames;
  if(!matchingFrames.includes(lastSimulationFrame))throw Error(`Captured actor and geometry phase disagree: ${placement.name}`);
  results.push({name:placement.name,sourceOffset:placement.sourceOffset,damage:placement.damage,flags:placement.flags,placement:placement.position,
    actor,frameCount:frames,ordinaryUnsuspendedPeriodTicks:frames*4,capturedBounds:captured.bounds,capturedGeometryMatch:{...closest,matchingFrames,lastSimulationFrame},sweptBounds:union,
    ...(placement.name==='kula4'?{quarterFrameSamples:samples}:{})});
  geometry.dispose();mesh.material.dispose();
}
fs.writeFileSync(output,JSON.stringify({scope:'Bounded static quarter-frame collision-geometry sweep. Exact archived D7 source and prepared original model. Reproduces captured bounds; AABBs alone do not establish any historical player contact, live timing equivalence, or a native runtime comparison.',bundle:context.bundle,tick:state.tick,sourceManifest:process.env.KAO_PLANNING_MANIFEST,sources,results},null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({output,results:results.map(({quarterFrameSamples,...summary})=>summary)}));
