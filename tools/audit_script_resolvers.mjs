/** Resolve every shipped command through production handlers without running
 * its actions, physics or rendering. Scene/model metadata comes from prepared
 * assets; no missing verb is replaced by a successful fallback. */
import fs from 'node:fs';
import {pathToFileURL} from 'node:url';
import {SceneEvents} from '../src/scene-events.js';
import {NativeEvents} from '../src/game/events.js';
import {NativeObjectStates} from '../src/object-state.js';
import {NativeEnemies} from '../src/game/enemies.js';
import {NativePlayerEffects} from '../src/game/player-effects.js';
import {NativeVehicles} from '../src/game/vehicles.js';
import {NativeCamera} from '../src/game/camera.js';
import {NativeSoundEvents} from '../src/game/sound-events.js';
import {NativeParticleEmitters,parseParticleEmitters} from '../src/game/particle-emitters.js';
import {OriginalMotion} from '../src/object-motion.js';
import {ModelAnimation} from '../src/animation.js';

const json=path=>JSON.parse(fs.readFileSync(path,'utf8'));
export function auditScriptResolvers(){
 const manifest=json('public/assets/manifest.json'),registry=json('evidence/native/script-functions.json');
 const models=new Map(),definitions=new Map(),scenes=[],unresolved=[],references=[],invalidReferences=[],invalidArguments=[],missingAssets=[],verbs=new Set();
 let commands=0;
 function model(path){
  if(!models.has(path)){
   const descriptor=manifest.models[path];if(!descriptor)throw Error(`Unprepared model ${path}`);
   const data=json(`public${descriptor.url}`);
   // Retain original metadata needed for resolver state, not huge vertex/key
   // arrays. No animation pose or simulation is executed by this audit.
   models.set(path,{motions:data.motions.map(m=>({name:m.name,frameCount:m.frameCount})),objects:data.objects.map(o=>({vertexCount:o.vertexCount}))});
  }return models.get(path);
 }
 for(const descriptor of manifest.scenes){
  const data=json(`public${descriptor.url}`),world=data.id,difficulty=2;
  const player={position:{x:data.spawn?.position?.[0]??0,y:data.spawn?.position?.[1]??0,z:data.spawn?.position?.[2]??0},yawUnits:data.spawn?.yawUnits??0,coordinateZ:-1,health:100,tick:0,motions:new Map()};
  const enemyModels=new Map(),enemyDefinitions=new Map();
  for(const e of data.enemies||[]){if(e.enabledWin===false||e.id==='none'||((e.flags||0)&255)||/\$dc$/i.test(e.enemyname||''))continue;
   try{enemyModels.set(e.id,model(`charact/${e.id}/output.bin`));if(!definitions.has(e.id))definitions.set(e.id,fs.readFileSync(`public/assets/text/charact/${e.id}/enemy.def`,'utf8'));enemyDefinitions.set(e.id,definitions.get(e.id));}catch(error){missingAssets.push({world,object:`c_${e.enemyname}`,error:error.message});}
  }
  const scene={data,difficulty,enemies:new NativeEnemies(data.enemies||[],{models:enemyModels,definitions:enemyDefinitions,coordinateZ:-1,difficulty}),objectStates:new NativeObjectStates(data,{difficulty}),sounds:new NativeSoundEvents(manifest.audio,{difficulty}),playerEffects:new NativePlayerEffects(player),vehicles:new NativeVehicles(player,[]),followCamera:new NativeCamera(player,data.config,{coordinateZ:-1,zones:data.zones,paths:data.scripts.cmapaths}),proxyActors:new Map()};
  scene.sounds.setScene(data);
  for(const p of data.proxies||[]){try{const data=model(`objects/${p.model.toLowerCase()}/output.bin`);scene.proxyActors.set(p.name.toLowerCase(),{data,animation:new ModelAnimation(data),flags:p.flags,frame:0,playing:false,reverse:false,complete:false,mesh:{visible:!(p.flags&64)}});}catch(error){missingAssets.push({world,object:`a_${p.name}`,error:error.message});}}
  // Production resolver chain without the constructor's particle spawning or
  // rendering. Every resolver below is the actual class implementation.
  const adapter=Object.create(SceneEvents.prototype);Object.assign(adapter,{scene,player,actors:scene.proxyActors,moving:new Map((data.motionObjects||[]).map(o=>[o.name.toLowerCase(),{...o,motion:new OriginalMotion(o.tracks,{playing:false})}])),zones:new Map(data.zones.map(z=>[z.name.toLowerCase(),{...z,enabled:true}]))});
  adapter.particles=Object.create(NativeParticleEmitters.prototype);adapter.particles.records=new Map(parseParticleEmitters(data.scripts.particle).map(r=>[r.name,r]));
  adapter.events=new NativeEvents(data.scripts.prog_ini,data.scripts.prog_run,{resolve:c=>adapter.resolve(c)});
  const record={world,commands:0,diagnostics:adapter.events.diagnostics,unresolved:[],invalidReferences:[],invalidArguments:[]};scenes.push(record);
  for(const program of[adapter.events.initial,adapter.events.running])for(const rule of program.rules)for(const[kind,list]of[['conditions',rule.conditions],['actions',rule.actions],['actions',rule.otherwise]])for(const command of list){
   const prefix=command.object?.slice(0,2)||'s_',verb=`${prefix}.${command.method}`,call={world,source:rule.source,line:rule.line,mask:rule.mask,kind,...command};commands++;record.commands++;verbs.add(verb);
   const native=registry[kind].find(r=>r.targetPrefix===prefix&&r.name.toLowerCase()===command.method);
   try{if(typeof adapter.events.handler(command)!=='function'){unresolved.push(call);record.unresolved.push(call);}}catch(error){const item={...call,error:error.message};unresolved.push(item);record.unresolved.push(item);}
   if(!native||native.arguments.length!==command.args.length){const item={...call,reason:!native?'absent native registry entry':'argument count',expected:native?.arguments.length};invalidArguments.push(item);record.invalidArguments.push(item);}
   for(const[index,arg]of command.args.entries())if(arg?.reference){
    const ref=arg.reference,type=native?.arguments[index],exists=ref==='c_denis'||ref.startsWith('b_')||(ref.startsWith('z_')?adapter.zones.has(ref.slice(2)):ref.startsWith('c_')?scene.enemies.actors.some(a=>a.name.toLowerCase()===ref.slice(2)):ref.startsWith('p_')?adapter.particles.records.has(ref.slice(2)):!!scene.objectStates.get(ref));
    const expectedPrefix=registry.types.find(t=>t.id===type)?.prefix,typeMatches=ref.startsWith(expectedPrefix||'!');
    const item={...call,index,reference:ref,nativeType:type,expectedPrefix,typeMatches,exists};references.push(item);if(!exists||!typeMatches){invalidReferences.push(item);record.invalidReferences.push(item);}
   }
   // Explicitly check numeric animation and named path arguments that a mere
   // successful handler lookup cannot validate.
   if(command.method==='vplay'){
    const tracks=prefix==='a_'?adapter.actors.get(command.object.slice(2))?.data.motions:adapter.moving.get(command.object.slice(2))?.motion.tracks;
    if(tracks?.length&&!tracks[command.args[0]]){const item={...call,reason:'missing animation/track index',count:tracks.length};invalidArguments.push(item);record.invalidArguments.push(item);}
   }
   if(command.method==='vcameraattachpath1'&&!scene.followCamera.scripted.paths.some(p=>p.name===String(command.args[0]).toLowerCase())){const item={...call,reason:'missing named camera path'};invalidArguments.push(item);record.invalidArguments.push(item);}
  }
 }
 return{scope:'Production resolver lookup for every command on all difficulty branches in all prepared scene programs. Real asset names, models, tracks, enemy definitions, sound descriptors, named particles, zones and camera paths; no gameplay actions, rendering or campaign execution. Successful lookup alone does not prove handler behavior.',sceneCount:scenes.length,commands,verbs:[...verbs].sort(),scenes,unresolved,references,invalidReferences,invalidArguments,missingAssets};
}
if(process.argv[1]&&import.meta.url===pathToFileURL(process.argv[1]).href){const output=auditScriptResolvers();fs.writeFileSync('evidence/native/shipped-script-resolver-audit.json',JSON.stringify(output,null,2)+'\n');console.log(JSON.stringify({scenes:output.sceneCount,commands:output.commands,verbs:output.verbs.length,unresolved:output.unresolved,invalidReferences:output.invalidReferences,invalidArguments:output.invalidArguments,missingAssets:output.missingAssets},null,2));}
