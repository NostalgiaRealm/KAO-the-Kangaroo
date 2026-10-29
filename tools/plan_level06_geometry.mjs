/** CPU-only Level6 source geometry and trigger survey; no browser/save writes. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {Matrix4,Quaternion,Vector3} from 'three';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
import {OriginalMotion} from '../src/object-motion.js';
const source=process.argv[2]||'public/assets/scenes/level.06.json',bytes=fs.readFileSync(source),data=JSON.parse(bytes);
const objects=new NativeObjectStates(data),world=new TriangleWorld(data.collisions,256,{objectStates:objects}),transforms=new Map();
for(const item of data.motionObjects){const pose=new OriginalMotion(item.tracks,{playing:false}).sample(0),matrix=new Matrix4().compose(new Vector3(...pose.position),new Quaternion(...pose.quaternion),new Vector3(1,1,1));transforms.set(item.id,{...item,matrix});}world.setMotionTransforms(transforms,2);
function floors(x,z,cap=2200){const out=[];let y=cap;for(let n=0;n<8;n++){const hit=world.floorAt({x,y,z},{above:0,objectMask:9});if(!hit||hit.y<1000)break;out.push({y:hit.y,material:(hit.surfaceFlags&60)>>>2,normal:[hit.normal.x,hit.normal.y,hit.normal.z],owner:hit.object,name:objects.get(hit.object)?.name,surfaceFlags:hit.surfaceFlags});y=hit.y-1;}return out;}
const grid=[];for(let z=1250;z>=-8250;z-=50)for(let x=-3450;x<=1200;x+=50){const f=floors(x,z,2100)[0];if(f)grid.push({x,z,...f});}
const openingLines=[];for(const z of[450,550,650,750,850]){const samples=[];for(let x=-2850;x<=550;x+=25)samples.push({x,z,floors:floors(x,z,2100)});openingLines.push({z,samples});}
const mainCoins=data.bonuses.filter(b=>b.type===0&&b.position[2]<-500&&b.position[2]>-3800).sort((a,b)=>b.position[2]-a.position[2]);
const coinFloor=data.bonuses.map((b,index)=>({...b,index,floors:floors(b.position[0],b.position[2],b.position[1]+20)}));
const end=data.zones.find(z=>z.name==='zone_the_end'),exitProbes=[];for(let x=350;x<=650;x+=50)for(let z=-7250;z>=-7600;z-=50){const floor=floors(x,z,2100)[0];exitProbes.push({x,z,floor,triggerInside:floor&&[x,floor.y+64,z].every((v,i)=>v>=end.min[i]&&v<=end.max[i])});}
const materials={};for(const part of data.collisions)for(const t of part.types){const m=(t&60)>>>2;materials[m]=(materials[m]||0)+1;}
const report={scope:'Read-only authored Level6 geometry/trigger survey with current TriangleWorld. Static geometry plus moving-object track0/frame0 are queried. Animated proxy models (including lethal rolling KULA), scripts, enemy AI, hazards, player capsule movement and historical state are not simulated. Grid and coin paths are survey hints, not safe or earned routes. Trigger membership uses the recovered hero-origin+64 Y convention.',source,sha256:crypto.createHash('sha256').update(bytes).digest('hex'),spawn:data.spawn,config:data.config,materials,zones:data.zones,motionObjects:data.motionObjects,proxies:data.proxies,enemies:data.enemies,damagingObjects:data.objectStates.filter(o=>o.damage),end,grid,openingLines,coinFloor,mainCoins,exitProbes};
fs.writeFileSync('evidence/browser/level06-source-geometry.json',JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify({spawn:data.spawn,materials,moving:data.motionObjects.map(m=>({name:m.name,frames:m.tracks.map(t=>t.frameCount)})),damaging:report.damagingObjects,exitInside:exitProbes.filter(p=>p.triggerInside)},null,2));
