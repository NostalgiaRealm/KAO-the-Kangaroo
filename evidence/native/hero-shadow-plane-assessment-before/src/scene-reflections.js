import {NativeReflectionProbe,NativePickupReflectionCache,NativeHeroReflectionState,nativeCharacterReflection} from './game/reflections.js';
import {createNativeReflectionVisuals} from './reflection-visuals.js';
import {nativePlayerBodyFade} from './game/death-angel.js';

/**Connect only the original owners with reflection calls. Cached proxy/hero
 * values survive native world reset/load; checkpoint visual state is archived
 * independently of the latest respawn archive. */
export function createSceneReflections(scene){
 const probe=new NativeReflectionProbe(scene.data.collisions),pickups=new NativePickupReflectionCache(probe,scene.data.bonuses),heroState=new NativeHeroReflectionState(),proxyStates=new Map();
 const visuals=probe.hasReflectiveFaces?createNativeReflectionVisuals(scene):null,proxyOwners=new WeakMap(),explodedEntries=new WeakMap();let player,hero,checkpointState=null,disposed=false;
 if(visuals){
  for(const [index,mesh]of scene.bonusVisuals.objects.entries()){
   if(!mesh)continue;const item=scene.data.bonuses[index],descriptor=scene.manifest.pickupTextures[item.type];
   const getState=()=>pickups.get(index);
   if(mesh.userData.pickupBillboard)visuals.registerSprite(mesh,{index,width:descriptor.width,height:descriptor.height,getState,getPosition:()=>item.position,
    getVisible:()=>{const state=scene.pickups?.items[index]??item;return state.active!==false&&!state.hidden;}});
   else{const draw=scene.modelDraws.get(mesh);visuals.registerModel(mesh,draw.data,{kind:'pickup',index,getState});}
  }
  for(const [index,object]of scene.enemyRenderers)visuals.registerModel(object.mesh,object.data,{kind:'character',index,
   getState:()=>nativeCharacterReflection((position,options)=>scene.collisionWorld.floorAt(position,options),object.mesh.position)});
 }
 return{probe,pickups,heroState,proxyStates,visuals,
  bindPlayer(nextPlayer,model,checkpoint){
   player=nextPlayer;hero=model;
   if(!visuals)return;
   model.mesh.userData.nativeWorldOwner.subdraw=1;
   visuals.registerModel(model.mesh,model.data,{kind:'hero',index:1,subdraw:0,getState:()=>heroState});
   for(const object of scene.playerAccessoryVisuals?.objects.values()??[])visuals.registerModel(object.mesh,object.data,{kind:'accessory',index:object.mesh.userData.nativeWorldOwner.sourceIndex,subdraw:1,getState:()=>heroState});
   for(const object of scene.playerIdleVisuals.objects.values())visuals.registerModel(object.mesh,object.data,{kind:'idle-prop',index:4,subdraw:1,getState:()=>heroState});
   for(const record of scene.vehicles.records){
    const source=scene.proxyActors.get(record.name.toLowerCase());if(!source)continue;
    proxyOwners.set(source.mesh,{data:source.data,id:record.sourceOffset});
    visuals.registerModel(source.mesh,source.data,{kind:'proxy',index:record.sourceOffset,getState:()=>{
     const state=proxyStates.get(record.sourceOffset);return state?{...state,alpha:scene.objectStates.get(record.sourceOffset)?.alpha??255,activated:!!source.mesh.userData.nativeWorldOwner?.exploded}:null;
    }});
   }
   visuals.registerModel(checkpoint.mesh,checkpoint.data,{kind:'pickup',index:scene.data.bonuses.length,getState:()=>checkpointState});
  },
  /**Explosion geometry is a temporary render substitute for this same owner.
   * Only source vehicles registered above may inherit its retained mirror
   * cache; arbitrary exploded map/proxy objects do not gain reflections. */
  registerExplodedProxy(source,clone){
   const owner=proxyOwners.get(source);if(disposed||!visuals||!owner)return null;
   if(explodedEntries.has(clone))return explodedEntries.get(clone);
   const entry=visuals.registerModel(clone,owner.data,{kind:'proxy',index:owner.id,lighting:'baked',getState:()=>{
    const state=proxyStates.get(owner.id);return state?{...state,alpha:scene.objectStates.get(owner.id)?.alpha??255,activated:true}:null;
   }});explodedEntries.set(clone,entry);return entry;
  },
  placeCheckpoint(position){checkpointState=probe.probe(position);},
  snapshotPlayer(){
   if(!visuals)return;
   if(player&&hero){
    //4695f0 snapshots during the logical player tick. Camera-look hiding is
    //only a draw gate; a vehicle may detach before the next browser render.
    const bodyVisible=!player.deathMode&&(!player.deathTicks||nativePlayerBodyFade({
     deathTicks:player.deathTicks,deathFrames:player.deathAngel?.deathFrames??player.motions.get(String(player.config.DeathAni).toLowerCase()).frameCount,
    })>0);
    heroState.update({position:player.position,floorPlane:player.floorPlane,surfaceFlags:player.surfaceFlags,mapReflective:probe.hasReflectiveFaces,bodyVisible});
    if(bodyVisible&&scene.vehicles.active)proxyStates.set(scene.vehicles.active.sourceOffset,heroState.vehicle);
   }
  },
  update(){
   if(!visuals)return;
   visuals.update();
  },
  capture({mode='replay'}={}){return mode==='native-world'?{checkpoint:structuredClone(checkpointState)}:{checkpoint:structuredClone(checkpointState),pickups:pickups.capture(),hero:heroState.capture(),proxies:structuredClone([...proxyStates])};},
  restore(snapshot,{mode='replay',reset=false}={}){
   if(reset)pickups.reset(scene.data.bonuses);
   if(!snapshot)return;
   checkpointState=structuredClone(snapshot.checkpoint);
   if(mode!=='native-world'){
    pickups.restore(snapshot.pickups);heroState.restore(snapshot.hero);proxyStates.clear();for(const[id,state]of snapshot.proxies)proxyStates.set(id,structuredClone(state));
   }
  },
  dispose(){disposed=true;visuals?.dispose();},
 };
}
