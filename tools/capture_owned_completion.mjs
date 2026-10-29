/** Export actual world-map state/storage through the owned harness; no game writes. */
import fs from 'node:fs/promises';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {parseNativeSave} from '../src/game/native-save.js';
import {validateCompletionMap,validateCompletionTraceIndex} from './completion_contract.mjs';
const [owner,label,slotText,stageText,traceFile]=process.argv.slice(2),slot=Number(slotText),stage=Number(stageText);
if(!/^earned-[a-z0-9-]+$/.test(owner||'')||!/^earned-[a-z0-9-]+$/.test(label||'')||!Number.isInteger(slot)||slot<1||slot>9||!Number.isInteger(stage)||stage<1||stage>31)throw Error('Expected owned label, new completion label, slot1..9, completed stage');
const base=`evidence/browser/${label}`;
await assert.rejects(fs.access(base+'-completion-summary.json'));
const digest=bytes=>crypto.createHash('sha256').update(bytes).digest('hex');
let supplementalTrace;
if(traceFile){
 const bytes=await fs.readFile(traceFile),trace=validateCompletionTraceIndex(JSON.parse(bytes),{owner,stage});
 for(const artifact of trace.artifacts){
  const resolved=await fs.realpath(artifact.path),root=await fs.realpath('evidence/browser');
  assert(resolved.startsWith(root+'/'),'Evidence resolves outside browser archive');
  assert.equal(digest(await fs.readFile(artifact.path)),artifact.sha256,`Trace artifact changed: ${artifact.path}`);
 }
 supplementalTrace={...trace,path:traceFile,sha256:digest(bytes)};
}
async function read(config){
 const page=globalThis.__referencePage;
 if(!page||!page.url().startsWith('http://127.0.0.1:4179/')||globalThis.__referenceContinuousRun?.label!==config.owner)throw Error('Owned page/route label mismatch');
 return page.evaluate(()=>{if(__kao.mode!=='worldmap')throw Error('Expected actual completed world map');return{tick:__kao.tick,mode:__kao.mode,map:__kao.map,state:__kao.state,storage:Object.fromEntries(Object.entries(localStorage)),bundles:[...document.scripts].map(s=>s.src),buttons:[...document.querySelectorAll('button')].filter(b=>b.getClientRects().length).map(b=>b.textContent)}});
}
const targets=await(await fetch('http://127.0.0.1:9229/json/list')).json(),ws=new WebSocket(targets[0].webSocketDebuggerUrl);
await new Promise((r,j)=>{ws.onopen=r;ws.onerror=j});
const result=await new Promise((resolve,reject)=>{ws.onerror=reject;ws.onmessage=e=>{const m=JSON.parse(e.data);if(m.id===1)resolve(m)};ws.send(JSON.stringify({id:1,method:'Runtime.evaluate',params:{awaitPromise:true,returnByValue:true,expression:`(${read.toString()})(${JSON.stringify({owner})})`}}));});ws.close();
const data=result.result?.result?.value;if(!data)throw Error(JSON.stringify(result));
const bytesFor=s=>Buffer.from(JSON.parse(data.storage[`kao-port-v1:campaign:${s}`]).data.bytes),current=bytesFor(0),named=bytesFor(slot);
assert.deepEqual(current,named,'Current and named slot differ');
const campaign=parseNativeSave(current);
const completionContract=validateCompletionMap({stage,mode:data.mode,map:data.map,campaign});
if(stage===9){assert.equal(campaign.levels[8].bonusCoins,60);assert.equal(campaign.levels[8].bonusItemCount,60);assert.equal(crypto.createHash('sha256').update(bytesFor(8)).digest('hex'),'9c52ba6ad1e0ec9d17b837079dbf6670f49323ee74b56dab9f87893ad3cd754f');}
await fs.writeFile(base+'-completion-storage.json',JSON.stringify(data.storage,null,2)+'\n',{flag:'wx'});
for(const s of [0,slot])await fs.writeFile(base+`-slot${s}.sav`,bytesFor(s),{flag:'wx'});
const {storage,...observed}=data;
const report={scope:'Actual original-exit world map and ordinary named save; read-only export, no storage/state injection.',owner,...observed,nativeSave:{bytes:current.length,sha256:crypto.createHash('sha256').update(current).digest('hex')},campaign,completedRecord:campaign.levels[stage-1],slot,completionContract,...(supplementalTrace?{supplementalTrace}:{})};
await fs.writeFile(base+'-completion-summary.json',JSON.stringify(report,null,2)+'\n',{flag:'wx'});console.log(JSON.stringify({tick:report.tick,map:report.map,nativeSave:report.nativeSave,completedRecord:report.completedRecord},null,2));
