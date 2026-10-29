/** Detached push geometry/state support. No browser access or product changes.
 * Active pushing requires explicit experimental campaign admission. Passive
 * or previously moved boxes always retain their observed geometry. */
export function captureCampaignPushContext(scene){
 const pushes=scene.pushables,world=scene.collisionWorld;
 if(!pushes||!world?.polyhedra)throw Error('Complete push geometry context required');
 return {format:'kao-push-component-v1',active:structuredClone(pushes.active),
  records:[...pushes.records.values()].map(r=>({id:r.id,offset:[...r.offset],appliedOffset:[...r.appliedOffset],bounds:structuredClone(r.bounds),matrix:r.matrix.toArray(),previousMatrix:r.previousMatrix.toArray()})),
  polyhedronScratch:[...world.polyhedra.scratch]};
}
export function validateCampaignPushContext(data,state){
 const errors=[],ids=data.collisions.filter(p=>p.kind==='pushable').map(p=>p.sourceOffset);
 const vec=(v,n)=>Array.isArray(v)&&v.length===n&&v.every(Number.isFinite);
 if(state?.format!=='kao-push-component-v1'||!Array.isArray(state.records))return ['missing exact push geometry context'];
 const actual=state.records.map(r=>r.id);
 if(actual.length!==ids.length||new Set(actual).size!==actual.length||ids.some(id=>!actual.includes(id)))errors.push('push record identities differ from authored scene');
 for(const r of state.records)if(!vec(r.offset,3)||!vec(r.appliedOffset,3)||!vec(r.bounds?.min,3)||!vec(r.bounds?.max,3)||!vec(r.matrix,16)||!vec(r.previousMatrix,16))errors.push('incomplete push offset/bounds/matrix state');
 if(!Array.isArray(state.polyhedronScratch)||state.polyhedronScratch.length!==1024||!state.polyhedronScratch.every(n=>Number.isInteger(n)&&n>=0&&n<=255))errors.push('missing native push classification scratch bytes');
 if(state.active!==null){const a=state.active;if(!a||!ids.includes(a.id)||!vec(a.origin,3)||!vec(a.direction,3)||!vec(a.baseOffset,3)||!Number.isFinite(a.progress))errors.push('incomplete active push state');}
 return [...new Set(errors)];
}
export function restoreCampaignPushContext(scene,state){
 const errors=validateCampaignPushContext(scene.data,state);if(errors.length)throw Error(errors.join('; '));
 for(const saved of state.records){const r=scene.pushables.records.get(saved.id);
  r.offset=[...saved.offset];r.appliedOffset=[...saved.appliedOffset];r.bounds=structuredClone(saved.bounds);
  r.matrix.fromArray(saved.matrix);r.previousMatrix.fromArray(saved.previousMatrix);
 }
 scene.pushables.active=structuredClone(state.active);scene.collisionWorld.polyhedra.scratch.set(state.polyhedronScratch);
}
/** Same merge/carry boundary as OriginalScene.updateCollisionWorld. A warmup
 * may compose restored collision geometry without consuming previousMatrix. */
export function campaignPushTransforms(moving,pushables,{advancePrevious=true}={}){
 const records=new Map(moving);
 for(const [id,r]of pushables.records){records.set(id,{...r,previousMatrix:r.previousMatrix.clone()});if(advancePrevious)r.previousMatrix.copy(r.matrix);}
 return records;
}
