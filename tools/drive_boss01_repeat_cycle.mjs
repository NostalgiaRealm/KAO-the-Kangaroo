/** Read-only observed boss state plus trusted keyboard input on the owned page.
 * Stops after the first newly accepted punch, death, transition or time limit. */
import fs from 'node:fs/promises';
import crypto from 'node:crypto';
import {ObservedBoss01RepeatController} from './observed_boss01_repeat_controller.mjs';
const label=process.argv[2]||'earned-boss01-course1',targetHit=Number(process.argv[3]||2);if(![2,3].includes(targetHit))throw Error('Expected second or third hit');
if(!/^earned-[a-zA-Z0-9_-]+$/.test(label))throw Error('Invalid owned run label');
const saved=JSON.parse(await fs.readFile(`.local/reference/${label}/scene-scopes.json`)),name=/return\s+([A-Za-z_$][\w$]*)\s*\?\.\s*id/.exec(saved.getter)?.[1],scene=saved.scopes.flatMap(s=>s.vars).find(v=>v.name===name);
if(!scene?.objectId)throw Error('Read-only scene handle missing');
const info=await(await fetch('http://127.0.0.1:9229/json/list')).json(),ws=new WebSocket(info[0].webSocketDebuggerUrl),pending=new Map();let next=1;
await new Promise((resolve,reject)=>{ws.onopen=resolve;ws.onerror=reject;});ws.onmessage=e=>{const m=JSON.parse(e.data);if(pending.has(m.id)){pending.get(m.id)(m);pending.delete(m.id);}};
const evaluate=expression=>new Promise((resolve,reject)=>{const id=next++;pending.set(id,m=>{if(m.error||m.result?.exceptionDetails)reject(Error(JSON.stringify(m)));else resolve(m.result?.result?.value);});ws.send(JSON.stringify({id,method:'Runtime.evaluate',params:{expression,awaitPromise:true,returnByValue:true}}));});
const declaration=`function(){return {tick:__kao.tick,mode:__kao.mode,scene:__kao.scene,state:__kao.state,phase:__kao.playerPhase,camera:__kao.camera,hits:this.bosses.hits,requiredHits:this.bosses.requiredHits,anvilHitLock:this.bosses.anvilHitLock,winLock:this.bosses.winLock,actors:this.enemies.actors.map(a=>({id:a.id,name:a.name,specialType:a.specialType,position:{...a.position},state:a.state,motion:a.model.motions[a.motion]?.name,slot:a.animationSlot,frame:a.frame,attackPower:a.attackPower,cooldown:a.cooldown,alpha:a.alpha,origin:a.anvilOrigin?{...a.anvilOrigin}:null,wait:a.anvilWait,fade:a.anvilFade}))};}`;
const observe=async()=>{const result=await evaluate(`__referenceCDP.send('Runtime.callFunctionOn',${JSON.stringify({objectId:scene.objectId,functionDeclaration:declaration,returnByValue:true})})`);if(result?.exceptionDetails||!result?.result?.value)throw Error(JSON.stringify(result));return result.result.value;};
const keyMap={turnLeft:'ArrowLeft',turnRight:'ArrowRight',forward:'ArrowUp',backward:'ArrowDown',jump:'Space',punch:'ControlLeft'},held=new Set(),actions=[];
async function setKeys(wanted,tick){const want=new Set(wanted.map(k=>keyMap[k]||k)),changes=[];for(const k of Object.values(keyMap))if(held.has(k)!==want.has(k)){const type=want.has(k)?'down':'up';changes.push([k,type]);want.has(k)?held.add(k):held.delete(k);actions.push({tick,key:k,type});}if(changes.length)await evaluate(`(async()=>{for(const [key,type]of ${JSON.stringify(changes)})await __referencePage.keyboard[type](key)})()`);}
const report={scope:'Actual earned Boss1 repeat-cycle attempt on the existing owned browser/profile. Engine fields are read-only; only ordinary Playwright keys and visible Continue/Pause clicks change gameplay. No pose, actor, hit-count, checkpoint or storage writes.',label,actions,samples:[],started:new Date().toISOString()},output=`evidence/browser/${label}-hit${targetHit}-cycle.json`;
let current,lastTick,startTick,startHits,lastSave=0;
try{
 current=await observe();report.before=current;if(current.scene!=='boss.01'||current.state?.health<=0||!['paused','playing'].includes(current.mode))throw Error('Alive owned boss scene required');
 startTick=lastTick=current.tick;startHits=current.hits;
 if(startHits!==targetHit-1)throw Error('Unexpected existing hit count');const controller=new ObservedBoss01RepeatController({targetHits:targetHit});
 if(current.mode==='paused')await evaluate("__referencePage.getByRole('button',{name:'Continue',exact:true}).click()");
 const startWall=Date.now();
 while(Date.now()-startWall<60000){
  current=await observe();const gap=current.tick-lastTick;lastTick=current.tick;
  report.samples.push({...current,wall:Date.now()});
  if(current.scene!=='boss.01'||current.mode!=='playing'){report.reason='scene or mode transition';break;}
  if(current.state.health<=0||current.state.fallTicks>0){report.reason='death or fall';break;}
  if(gap<0||gap>32){report.reason='clock rewind or observation gap';break;}
  if(current.hits>startHits){report.reason='first newly accepted punch';break;}
  if(current.tick-startTick>3000){report.reason='bounded tick duration';break;}
  const steering=controller.update(current);report.samples.at(-1).steering=steering;if(steering.done){report.reason=steering.reason;break;}await setKeys(steering.keys,current.tick);
  if(Date.now()-lastSave>500){lastSave=Date.now();await fs.writeFile(output,JSON.stringify(report,null,2)+'\n');}
  await new Promise(r=>setTimeout(r,32));
 }
 report.reason??='bounded wall duration';
}catch(error){report.error=String(error.stack||error);report.reason='runner error';}
finally{
 await setKeys([],current?.tick);if(current?.mode==='playing')await evaluate("__referencePage.getByRole('button',{name:'Pause',exact:true}).click()");
 report.after=await observe().catch(()=>null);ws.close();
 report.sources=Object.fromEntries(await Promise.all(['tools/drive_boss01_repeat_cycle.mjs','tools/observed_boss01_repeat_controller.mjs'].map(async p=>[p,crypto.createHash('sha256').update(await fs.readFile(p)).digest('hex')])));
 await fs.writeFile(output,JSON.stringify(report,null,2)+'\n');
}
console.log(JSON.stringify({output,reason:report.reason,after:report.after,error:report.error},null,2));if(report.reason!=='first newly accepted punch')process.exitCode=1;
