/** Offline candidates only; never writes a browser or native game state. */
import fs from'node:fs';import{TriangleWorld}from'../src/game/collision.js';import{NativeObjectStates}from'../src/object-state.js';import{NativePlayer}from'../src/game/player.js';import{NativePlayerLedge}from'../src/game/ledge.js';
const data=JSON.parse(fs.readFileSync('.local/reference/earned-level04-site/assets/scenes/level.04.json')),hero=JSON.parse(fs.readFileSync('.local/reference/earned-level04-site/assets/models/charact/denis.win/output.bin.json')),def=fs.readFileSync('decoded/charact/denis.win/anim3.def','utf8'),states=new NativeObjectStates(data),world=new TriangleWorld(data.collisions,256,{objectStates:states}),runs=[];
for(const x of[-2574,-2550,-2540,-2530,-2525])for(const z of[-10,20,80,100]){
 const f=world.floorAt({x,y:1700,z},{above:0});if(!f)continue;
 const p=new NativePlayer(hero,def,{position:{x,y:f.y,z},yawUnits:49152,coordinateZ:-1,initialAnimation:'stop'});new NativePlayerLedge(p,{world});let samples=[];
 for(let t=0;t<200;t++){p.update({held:new Set(t<160?['forward','jump']:[])},world);samples.push({tick:t,...p.position,ani:p.animation,yaw:p.yawUnits,floor:p.floorHeight,grounded:p.grounded});if(p.position.y<1500)break;}
 runs.push({x,z,end:samples.at(-1),samples});
}
fs.writeFileSync('evidence/browser/level04-gap-planning.json',JSON.stringify({scope:'Offline source controller, frozen static geometry/difficulty states. Omits proxy collision, scripted effects, moving surfaces and browser input timing; not proof of gameplay.',runs},null,2));console.log(runs.map(({x,z,end})=>({x,z,end})));
