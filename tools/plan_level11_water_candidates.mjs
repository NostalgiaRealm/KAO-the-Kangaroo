/** Read-only detached D7 floor/phase survey, not player movement validation. */
import fs from 'node:fs';
import {Matrix4} from 'three';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
import {OriginalMotion} from '../src/object-motion.js';
const [assets,prefix,output]=process.argv.slice(2);
if(process.env.KAO_PLANNING_SOURCE_BUNDLE!=='index-D7-wt8RR.js'||!process.env.KAO_PLANNING_MANIFEST)throw Error('Frozen D7 invocation required');
if(fs.existsSync(output))throw Error('Fresh output required');
const data=JSON.parse(fs.readFileSync(assets+'/scenes/level.11.json')),state=JSON.parse(fs.readFileSync(prefix+'-state.json')),context=JSON.parse(fs.readFileSync(prefix+'-context.json'));
if(state.tick!==context.tick||context.bundle!=='index-D7-wt8RR.js')throw Error('Snapshot mismatch');
const objects=new NativeObjectStates(data);objects.restore(state.objects);
const world=new TriangleWorld(data.collisions,256,{objectStates:objects});
world.setMotionTransforms(new Map(state.moving.map(m=>[m.id,{...m,matrix:new Matrix4().fromArray(m.matrix),previousMatrix:new Matrix4().fromArray(m.previousMatrix)}])),2);world.setDynamicParts(state.dynamicParts);
const support=([x,z])=>{const f=world.floorAt({x,y:600,z},{above:0,objectMask:9});return{point:[x,z],floor:f?{y:f.y,normalY:f.normalY,id:f.object,material:(f.surfaceFlags&60)>>2}:null};};
const guide=[[8000,-1800],[8060,-1900],[8120,-2020],[8170,-2140],[8230,-2250],[8330,-2320],[8460,-2320],[8610,-2320],[8770,-2316],[8865.23,-2316.18]];
const lines=[];for(let i=0;i<guide.length-1;i++){const a=guide[i],b=guide[i+1],n=Math.ceil(Math.hypot(b[0]-a[0],b[1]-a[1])/20);for(let j=0;j<=n;j++)lines.push(support(a.map((v,k)=>v+(b[k]-v)*j/n)));}
const grid=[];for(let x=8060;x<=8860;x+=100)for(let z=-2440;z<=-1840;z+=100)grid.push(support([x,z]));
const tracks={};for(let n=4;n<=8;n++){const name='pal'+n,item=data.motionObjects.find(m=>m.name===name),saved=context.events.moving.find(([k])=>k===name)[1],motion=new OriginalMotion(item.tracks);Object.assign(motion,saved);const localTop=data.collisions.find(p=>p.sourceOffset===item.id).bounds.max[1],rows=[];
 for(let t=context.tick;t<context.tick+1920;t++){const pose=motion.step(t);rows.push({tick:t,frame:motion.frame,quarter:t&3,top:pose.position[1]+localTop});}
 tracks[name]={saved,rows,highTicks:rows.filter(r=>r.frame===0&&r.quarter===0).map(r=>r.tick),lowTicks:rows.filter(r=>r.frame===80&&r.quarter===0).map(r=>r.tick)};
}
const windows=[];for(let n=4;n<8;n++)for(const flight of[80,100,120]){const from='pal'+n,to='pal'+(n+1),accepted=tracks[from].rows.slice(0,640).filter((r,i)=>tracks[to].rows[i+flight].top-r.top<=20).map(r=>r.tick),ranges=[];for(const t of accepted){const last=ranges.at(-1);if(last&&last[1]+1===t)last[1]=t;else ranges.push([t,t]);}windows.push({from,to,assumedFlightTicks:flight,ranges,criterion:'destination top <= departure top +20; screen only, no player flight validation'});}
const hazards={actors:state.enemies.actors.filter(a=>a.position.x>=7900&&a.position.x<10600).map(a=>({id:a.id,name:a.name,flags:a.flags,position:a.position,health:a.health,state:a.state,range:a.range,attackPower:a.attackPower})),proxies:data.proxies.filter(p=>p.position[0]>7900&&p.position[0]<10600).map(p=>({name:p.name,model:p.model,position:p.position,flags:p.flags})),bonuses:state.pickups.filter(p=>p.position?.[0]>7900&&p.position?.[0]<10600)};
const report={scope:'Frozen-D7 point support and restored motion forecast; no player continuation or safe route claim. Forecast assumes uninterrupted normal simulation after captured tick; checkpoint loads or suspension invalidate it.',bundle:context.bundle,tick:state.tick,sourceManifest:process.env.KAO_PLANNING_MANIFEST,contextFile:prefix+'-context.json',guide,lines,grid,tracks,windows,hazards};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});console.log(JSON.stringify({output,guide:guide.map(support),highTicks:Object.fromEntries(Object.entries(tracks).map(([k,v])=>[k,v.highTicks])),hazards},null,2));
