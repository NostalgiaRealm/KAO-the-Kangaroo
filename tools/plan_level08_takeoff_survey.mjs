/** Read-only source geometry and detached recorded velocity comparison.
 * No browser connection, simulation state transfer, or save writes. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
import {delayedForwardDisplacement} from '../src/game/player-direction-delay.js';
const read=p=>JSON.parse(fs.readFileSync(p,'utf8'));
const scenePath='public/assets/scenes/level.08.json',statePath='evidence/browser/level08-course1-gap-state.json';
const scene=read(scenePath),state=read(statePath),objects=new NativeObjectStates(scene);objects.restore(state.objects);
const world=new TriangleWorld(scene.collisions.filter(p=>p.kind==='static'),256,{objectStates:objects});
const floor=[];
for(let z=4300;z<=4380;z+=10)for(let x=6500;x<=6630;x+=5){const h=world.floorAt({x,y:-600,z},{above:0,objectMask:1});floor.push({x,z,y:h?.y??null,owner:h?.object??null});}
const actualPath='evidence/browser/earned-level08-course1-gap-to-step1-top-continuous.json',cpuPath='evidence/browser/level08-continuation-gap-stepclimb-cadence5-0uLME36y.json';
const actual=read(actualPath).samples.filter(q=>q.tick>=12100&&q.tick<=12169).map(q=>({tick:q.tick,yaw:q.state.yawUnits,position:{x:q.state.x,y:q.state.y,z:q.state.z}}));
const cpu=read(cpuPath).results[0].samples.filter(q=>q.tick>=12097&&q.tick<=12161).map(q=>({tick:q.tick,yaw:q.yaw,position:q.position}));
function rates(points){return points.slice(1).flatMap((b,i)=>{const a=points[i];return a.yaw===b.yaw?[{from:a.tick,to:b.tick,yaw:b.yaw,dxPerTick:(b.position.x-a.position.x)/(b.tick-a.tick),dzPerTick:(b.position.z-a.position.z)/(b.tick-a.tick)}]:[];});}
const yaw=49919,sin=Math.sin((yaw&~7)*Math.PI/32768),expected=[16,17].map(forward=>{const speed=delayedForwardDisplacement({forward,backward:0},2.3,2.3);return {forwardCounter:forward,speed,dxBeforePositionRounding:-sin*speed};});
const sources=[scenePath,statePath,actualPath,cpuPath,'src/game/player-direction-delay.js','src/game/collision.js'];
const report={scope:'Static floor samples from original Level08 collision plus detached earned/CPU jump-rate comparison. No body-sweep feasibility or revised-route success is implied. Counter16/17 is inferred from exact observed velocity rates and the source displacement formula; the historical public trace did not directly record the counter.',sourceBundle:process.env.KAO_PLANNING_SOURCE_BUNDLE??null,planningManifest:process.env.KAO_PLANNING_MANIFEST??null,sources:Object.fromEntries(sources.map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')])),floor,expected,actualRates:rates(actual),cpuRates:rates(cpu),conclusion:'The original counter may reach17 because an odd released count below16 is incremented by2 without clamping. At yaw49919, observed position rounding gives CPU2.4375 versus actual2.2939453125 X/tick. The candidate had insufficient landing margin at the slower source-supported speed; no product correction is proposed.'};
fs.writeFileSync('evidence/browser/level08-step1-takeoff-survey.json',JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify({rows:[4300,4320,4330,4340,4360,4380].map(z=>({z,supported:floor.filter(p=>p.z===z&&p.y!==null).map(p=>p.x)})),expected,actualRates:report.actualRates.slice(0,3),cpuRates:report.cpuRates.slice(0,3)},null,2));
