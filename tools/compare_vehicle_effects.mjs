import fs from 'node:fs';
import {fileURLToPath} from 'node:url';
import {NativeVehicleEffectEmitters} from '../src/game/vehicle-effect-emitters.js';
import {NativeGliderParticles} from '../src/game/glider-particles.js';
export function compareVehicleEffects(data){
const errors=[];let comparisons=0;
const compare=(a,b,path)=>{comparisons++;if(typeof a==='number'&&typeof b==='number'&&a===b)return;if(JSON.stringify(a)!==JSON.stringify(b)){if(a&&b&&typeof a==='object'&&typeof b==='object'){for(const k of Object.keys(b))compare(a[k],b[k],`${path}.${k}`);}else if(errors.length<50)errors.push({path,actual:a,expected:b});}};
for(const [ci,c]of data.selectors.entries()){
 const events=[],samples=[],v={sourceOffset:1,name:'fixture',model:{facesRaw:c.vertices.map(()=>[0,0,0,0,0,0,2])},definition:{'particle.class':'CLASS_GLIDER','particle.anims':'normal.gnd','particle.param1':1,'particle.param2':2,'particle.param3':3,'particle.param4':4,'particle.color':0x90ccff,'particle.min':'1.25,-4.5,8.75','particle.max':'-3.5,5.25,-10.75'},animation:{state:3,sourceSlot:2,sourceFrame:17,table:[{},{},{motion:42}]}},object={};let nextId=10;
 const manager=new NativeVehicleEffectEmitters({records:[v]},{getObjectState:()=>object,sampleEmitter:(v,i,m,frame)=>{samples.push({sourceMotion:m,sourceFrame:frame,count:3,emitter:i});return c.vertices[i];},spawn:d=>{const id=nextId++;delete d.name;events.push({kind:'spawn',id,descriptor:d,arg2:0,arg3:1});return id;},update:(id,d)=>{delete d.name;events.push({kind:'update',id,descriptor:d});},remove:(id,cl,immediate)=>events.push({kind:'remove',id,immediate:+immediate,archive:1})});
 for(const [step,n]of c.native.entries()){v.animation.state=n.input.enabled?3:0;object.visible=!!n.input.visible;object.activatedTick=n.input.activation;manager.update(step*4);compare(events,n.events,`selector${ci}.${step}.events`);compare(samples,n.samples,`selector${ci}.${step}.samples`);events.length=samples.length=0;}
}
for(const c of data.glider){let current=c.inputs[0],queries=[];const player=()=>({position:current.position,yawUnits:current.yaw||0}),manager=new NativeGliderParticles({coordinateZ:1,getPlayer:player,getVehicle:()=>current.vehicle?{position:current.vehicle}:null,getSpeed:()=>Math.fround(current.speed),floorAt:(p,o)=>{queries.push({position:[p.x,p.y,p.z],mask:o.objectMask,above:o.above});return current.floorY===null||current.floorY===undefined?null:{y:current.floorY,surfaceFlags:current.surfaceFlags};}});
 if(c.existingLoop)manager.shared.loopSound='existing';const id=manager.spawnEmitter({classId:48,position:[1,2,3],min:[4,5,6],max:[7,8,9]});
 for(const n of c.native){if(typeof n.step==='number'&&n.step>=0){current=c.inputs[n.step];manager.stepGroup(id,n.step*4,player());}else if(n.step==='removed')manager.remove(id);
  compare(manager.audio,n.sounds,`${c.name}.${n.step}.sounds`);compare(queries,n.queries,`${c.name}.${n.step}.queries`);compare(manager.shared.ground,n.ground,`${c.name}.${n.step}.ground`);compare(manager.shared.loopSound!==null,n.loopPresent,`${c.name}.${n.step}.loop`);manager.audio.length=queries.length=0;
 }
}
return {comparisons,selectors:data.selectors.length,glider:data.glider.length,errors};
}
if(process.argv[1]&&fileURLToPath(import.meta.url)===fs.realpathSync(process.argv[1])){
const report=compareVehicleEffects(JSON.parse(fs.readFileSync('evidence/native/vehicle-effects-emulated.json')));fs.writeFileSync('evidence/native/vehicle-effects-comparison.json',JSON.stringify(report,null,2)+'\n');console.log(report);if(report.errors.length)process.exitCode=1;
}
