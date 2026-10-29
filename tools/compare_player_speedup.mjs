/** Actual player animation/timer comparison against bounded original code. */
import fs from 'node:fs';
import {pathToFileURL} from 'node:url';
import {NativePlayer,parseAnimationDefinition} from '../src/game/player.js';
import {NativeRandom} from '../src/game/pickups.js';
const model=JSON.parse(fs.readFileSync('public/assets/models/charact/denis.win/output.bin.json'));
const definition=parseAnimationDefinition(fs.readFileSync('public/assets/text/charact/denis.win/anim3.def','utf8'));
const read=p=>JSON.parse(fs.readFileSync(p));
const state=p=>({source:p.sourceAnimation,target:p.animation,sourceFrame:p.sourceFrame,targetFrame:p.targetFrame,
  blend:p.blendFrames,progress:p.blendProgress,counter:p.speedupFrames,rootScale:Math.fround(p.rootScale)});
export function compareSpeedup(fixture=read('evidence/native/player-speedup-emulated.json')){
  const errors=[];let compared=0;
  const check=(name,actual,expected)=>{compared++;if(JSON.stringify(actual)!==JSON.stringify(expected))errors.push({name,actual,expected});};
  for(const c of fixture.cases){
    const rule=c.rule,rules=rule?[{source:rule.source||c.source,target:rule.target||'run',at:rule.at===undefined?'all':String(rule.at),
      targetFrame:rule.frame??0,blend:rule.blend??5,conditions:[],multipliers:[0,0,1,1],rootScale:.7,edgeCatchAllowed:true}]:[];
    const p=new NativePlayer(model,{...definition,rules},{initialAnimation:c.source,random:new NativeRandom(1)});
    Object.assign(p,{sourceAnimation:c.source,animation:c.target||c.source,sourceFrame:c.sourceFrame??0,targetFrame:c.targetFrame??1,
      blendFrames:c.blend??0,blendProgress:c.progress??0,speedupFrames:c.counter??0,rootScale:.625,idleCount:-1});
    for(let i=0;i<c.native.length;i++){
      if(c.counterAtStep)p.speedupFrames=c.counterAtStep[i];
      p.advanceAnimation({held:new Set()});check(`${c.name}/${i}`,state(p),c.native[i]);
    }
  }
  for(const c of fixture.timers){
    const p=new NativePlayer(model,{...definition,rules:[]},{initialAnimation:'stop'}),trace=[];
    p.phase=c.phase;p.speedupFrames=c.counter;
    p.emitAttackWindows=()=>trace.push({consumer:'attack',counter:p.speedupFrames});
    const sample=p.sampleInputs.bind(p);p.sampleInputs=input=>{trace.push({consumer:'input',counter:p.speedupFrames});sample(input);};
    p.update({held:new Set()},{beforeInput(){trace.push({consumer:'pickup',counter:p.speedupFrames});p.speedupFrames+=c.pickupAdd;}});
    check(`timer/${c.phase}/${c.counter}/${c.pickupAdd}`,{counter:p.speedupFrames,trace},
      {counter:c.native.counter,trace:c.native.trace.filter(r=>r.consumer!=='apply-input')});
  }
  return {scope:'Actual NativePlayer animation and update timer paths against complete original464b90 and bounded46a7b0. Shipped counts/aliases, controlled graph rule or no rules; no collision/full-level/native pixel claim.',compared,mismatches:errors.length,errors};
}
if(process.argv[1]&&import.meta.url===pathToFileURL(process.argv[1]).href){
  const result=compareSpeedup();fs.writeFileSync(process.argv[2]||'evidence/native/player-speedup-comparison.json',JSON.stringify(result,null,2)+'\n');
  console.log(JSON.stringify({compared:result.compared,mismatches:result.mismatches,first:result.errors[0]}));if(result.mismatches)process.exitCode=1;
}
