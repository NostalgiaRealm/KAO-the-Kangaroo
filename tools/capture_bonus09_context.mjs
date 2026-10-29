/** Read-only detached context from an already owned, UI-paused Bonus09 page.
 * Never launches a browser, presses keys, restores runtime state or writes saves.
 */
import fs from 'node:fs/promises';
import crypto from 'node:crypto';
import {readOnlySceneHandle} from './observed_route_controller.mjs';
import {LEVEL09_PLAYER_FIELDS} from './level09_observation.mjs';

const [label,observation]=process.argv.slice(2),bundle=process.env.KAO_EXPECT_BUNDLE??'index-BJtlFwMf.js';
if(!['index-BJtlFwMf.js','index-CRP2wjzP.js'].includes(bundle))throw Error('Unsupported frozen Bonus09 source');
if(!/^earned-level09-[a-zA-Z0-9_-]+$/.test(label??'')||!/^[a-z0-9-]+$/.test(observation??''))
  throw Error('Expected owned earned-level09 label and observation suffix');
const output=`evidence/browser/bonus09-${label.replace(/^earned-/,'')}-${observation}-context.json`;
try{await fs.access(output);throw Error(`Refusing to overwrite ${output}`);}catch(error){if(error.code!=='ENOENT')throw error;}
const saved=JSON.parse(await fs.readFile(`.local/reference/${label}/scene-scopes.json`));
if(saved.label!==label||saved.observation?.scene!=='bonus.09')throw Error('Wrong owned scene handle file');
const objectId=readOnlySceneHandle(saved);
const list=await(await fetch('http://127.0.0.1:9229/json/list')).json();
const target=list.find(t=>String(t.url).endsWith('/tools/interactive_playthrough.mjs'));
if(!target?.webSocketDebuggerUrl)throw Error('Expected owned interactive-playthrough Node inspector');
const ws=new WebSocket(target.webSocketDebuggerUrl);let sequence=0;const pending=new Map();
await new Promise((resolve,reject)=>{ws.onopen=resolve;ws.onerror=reject;});
ws.onmessage=({data})=>{const m=JSON.parse(data),p=pending.get(m.id);if(!p)return;pending.delete(m.id);clearTimeout(p.timer);m.error?p.reject(Error(JSON.stringify(m.error))):p.resolve(m.result);};
const call=(method,params)=>new Promise((resolve,reject)=>{
  const id=++sequence,timer=setTimeout(()=>{pending.delete(id);reject(Error(`Inspector timeout:${method}`));},30000);
  pending.set(id,{resolve,reject,timer});ws.send(JSON.stringify({id,method,params}));
});
async function capture(config){
  const page=globalThis.__referencePage,cdp=globalThis.__referenceCDP;
  if(!page?.url().startsWith('http://127.0.0.1:4179/')||!cdp)throw Error('Fresh owned page/CDP handle required');
  const peek=()=>page.evaluate(()=>({mode:__kao.mode,scene:__kao.scene,tick:__kao.tick,state:__kao.state,
    scripts:[...document.scripts].map(s=>s.src).filter(Boolean)}));
  const before=await peek();
  if(before.mode!=='paused'||before.scene!=='bonus.09'||before.state?.health<=0||
      !before.scripts.some(src=>new URL(src).pathname.endsWith('/'+config.bundle)))
    throw Error('Require alive UI-paused Bonus09 on the exact requested frozen bundle');
  const result=await cdp.send('Runtime.callFunctionOn',{objectId:config.objectId,returnByValue:true,
    functionDeclaration:config.functionSource,arguments:[{value:config.bundle},{value:config.fields}]});
  if(result.exceptionDetails||!result.result?.value)throw Error(`Detached capture failed:${JSON.stringify(result.exceptionDetails)}`);
  const context=result.result.value,after=await peek();
  if(context.scene!==before.scene||after.scene!==before.scene||after.mode!=='paused'||after.tick!==before.tick)
    throw Error('Scene/tick changed during read-only capture');
  return {label:config.label,bundle:config.bundle,before,after,...context};
}
try{
  const config={label,bundle,objectId,fields:LEVEL09_PLAYER_FIELDS,functionSource:observeBonus09PlannerContext.toString()};
  const result=await call('Runtime.evaluate',{expression:`(${capture.toString()})(${JSON.stringify(config)})`,awaitPromise:true,returnByValue:true});
  if(result.exceptionDetails||!result.result?.value)throw Error(`Owned capture failed:${JSON.stringify(result.exceptionDetails)}`);
  const report=result.result.value;report.observationFunctionSha256=crypto.createHash('sha256').update(config.functionSource).digest('hex');report.helperSha256=crypto.createHash('sha256').update(await fs.readFile(new URL(import.meta.url))).digest('hex');
  await fs.writeFile(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
  console.log(JSON.stringify({output,bundle,tick:report.tick,health:report.player.fields.health,playerFields:Object.keys(report.player.fields).length,queuedEvents:report.events.events.queue.length},null,2));
}finally{for(const p of pending.values())clearTimeout(p.timer);ws.close();}

function observeBonus09PlannerContext(bundle, fieldNames) {
  if (this.id !== 'bonus.09') throw Error('Expected the actual Bonus09 scene');
  const player = this.events?.player;
  if (!player || !Array.isArray(fieldNames) || typeof bundle !== 'string')
    throw Error('Missing detached player observation arguments');
  const fields = Object.fromEntries(fieldNames.filter(key => Object.hasOwn(player, key))
    .map(key => [key, structuredClone(player[key])]));
  if (!['turn', 'forward', 'strafe'].every(key => Number.isFinite(fields.cachedControls?.[key])))
    throw Error('Persistent control cache is absent');
  return {
    scope: 'Read-only detached Bonus09 player and SceneEvents component replay context. No state restoration or save/input change. Physical audio and other external/process context are not captured here.',
    scene: this.id,
    tick: player.tick,
    player: {bundle, fields, phase: player.capturePhase(),
      sampledFlags: [...player.sampledFlags], externalFlags: [...player.externalFlags]},
    runtimePickups: {freezeTicks:this.pickups.freezeTicks,pendingCheckpoint:!!this.pickups.pendingCheckpoint},
    runtimeCombat: {gloveInFlight:!!player.gloveInFlight},
    events: this.events.capture(),
  };
}
