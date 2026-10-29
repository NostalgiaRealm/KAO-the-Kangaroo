/** CPU comparison of reset phase timing against independently executed original code. */
import fs from 'node:fs';
import {NativePlayer} from '../src/game/player.js';
const read=p=>JSON.parse(fs.readFileSync(p));
const native=read('evidence/native/player-phase-emulated.json');
const model=read('public/assets/models/charact/denis.win/output.bin.json');
const definition=fs.readFileSync('decoded/charact/denis.win/anim3.def','utf8');
const cases=[];
for(const c of native.cases.filter(c=>c.reset==='archive')){
 const p=new NativePlayer(model,definition);p.reset({x:0,y:100,z:0});p.tick=c.globalTick;
 const samples=[];let graph=false;const advance=p.advanceAnimation.bind(p);
 p.advanceAnimation=(...args)=>{graph=true;return advance(...args);};
 for(const expected of c.native.steps){
  graph=false;p.update({held:new Set(),pressed:new Set(),released:new Set()},{move:(from,to)=>({position:to,grounded:true,floorHeight:100})});
  const actual={graph,source:p.sourceAnimation,sourceFrame:p.sourceFrame,renderBlend:p.visualState.blend,nextTick:p.tick};
  samples.push({expected,actual,graphMatches:graph===expected.sampleInputAndGraph,renderPhaseMatches:actual.renderBlend===expected.renderPhase/4});
 }
 cases.push({name:c.name,samples});
}
const samples=cases.flatMap(c=>c.samples);
const output={scope:'NativePlayer CPU reset-phase comparison only. Original phase fixture executes reset and phase slices; original movement/animation bodies are not compared here. A mismatch is evidence to investigate, not an accepted tolerance.',cases,summary:{samples:samples.length,graphMismatches:samples.filter(s=>!s.graphMatches).length,renderPhaseMismatches:samples.filter(s=>!s.renderPhaseMatches).length}};
fs.writeFileSync('evidence/native/player-phase-comparison.json',JSON.stringify(output,null,2)+'\n');console.log(output.summary);
