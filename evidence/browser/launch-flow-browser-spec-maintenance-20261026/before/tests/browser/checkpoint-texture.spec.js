import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';

async function sceneHandle(cdp){
 const getter=await cdp.send('Runtime.evaluate',{expression:"Object.getOwnPropertyDescriptor(__kao,'scene').get"});
 const name=/return\s+([\w$]+)\s*\?\.\s*id/.exec(getter.result.description)?.[1];expect(name).toBeTruthy();
 const p=await cdp.send('Runtime.getProperties',{objectId:getter.result.objectId});
 const scopes=await cdp.send('Runtime.getProperties',{objectId:p.internalProperties.find(x=>x.name==='[[Scopes]]').value.objectId});
 for(const scope of scopes.result.filter(x=>x.value?.objectId)){
  const vars=await cdp.send('Runtime.getProperties',{objectId:scope.value.objectId});const value=vars.result.find(x=>x.name===name&&x.value?.objectId);if(value)return value.value.objectId;
 }throw Error('Scene read-only handle missing');
}
function readModels(){
 const models=[...this.modelDraws.keys()].map(mesh=>{
  const animation=this.animations.find(a=>a.mesh===mesh),image=mesh.material.map?.image;
  return{source:animation?.data.source??null,visible:mesh.visible,texture:image?.src??null,loaded:!!image?.complete&&image.naturalWidth>0,frame:animation?.lastFrame,position:mesh.position.toArray(),scale:mesh.scale.toArray()};
 });
 return{tick:__kao.tick,mode:__kao.mode,checkpoint:__kao.checkpointDispatch,models};
}
test('ordinary placed checkpoint uses original colored texture and advances its native flag motion',async({page})=>{
 const errors=[],missing=[];page.on('pageerror',e=>errors.push(e.message));page.on('response',r=>{if(r.status()>=400)missing.push(r.url());});
 await page.setViewportSize({width:640,height:480});await page.goto('/');await page.locator('#begin').click();
 await page.waitForFunction(()=>window.__kao.mode==='intro',null,{timeout:45000});await page.keyboard.press('Escape');
 await page.locator('[data-menu=new]').click();await page.locator('[data-difficulty=normal]').click();
 await page.waitForFunction(()=>window.__kao.mode==='playing'&&window.__kao.tick>=300&&document.querySelector('#loading').hidden);
 const cdp=await page.context().newCDPSession(page),objectId=await sceneHandle(cdp);
 const read=async()=>{const r=await cdp.send('Runtime.callFunctionOn',{objectId,functionDeclaration:readModels.toString(),returnByValue:true});if(r.exceptionDetails)throw Error(JSON.stringify(r.exceptionDetails));return r.result.value;};
 await page.keyboard.down('Enter');try{await page.waitForFunction(()=>!!window.__kao.checkpointDispatch);}finally{await page.keyboard.up('Enter');}
 const rows=[];for(let i=0;i<8;i++){rows.push(await read());await page.waitForTimeout(60);}
 await page.screenshot({path:'evidence/browser/checkpoint-placed-gameplay.png'});
 const flags=rows.map(r=>r.models.find(m=>m.source==='bonus/3-active/output.bin'));
 expect(flags.every(f=>f?.visible&&f.loaded&&f.texture.endsWith('/bonus/3-avail/texture.bmp.png'))).toBe(true);
 expect(new Set(flags.map(f=>f.frame)).size).toBeGreaterThan(3);expect(flags.every(f=>Number.isInteger(f.frame)&&f.frame>=0&&f.frame<31)).toBe(true);
 expect(rows.flatMap(r=>r.models).every(m=>m.loaded)).toBe(true);
 await page.locator('#pause-button').click();const paused=await read();await page.waitForTimeout(120);const still=await read();expect(still.tick).toBe(paused.tick);expect(still.models.find(m=>m.source==='bonus/3-active/output.bin').frame).toBe(paused.models.find(m=>m.source==='bonus/3-active/output.bin').frame);
 await fs.writeFile('evidence/browser/checkpoint-texture-integration.json',JSON.stringify({scope:'Fresh isolated Normal game, ordinary Enter checkpoint placement and UI pause. Inspector reads only model texture/animation fields; no game/storage writes. Model coverage is the loaded Level1 scene, not every scene.',bundle:await page.locator('script[type=module]').getAttribute('src'),rows,paused,still,errors,missing},null,2));
 expect(errors).toEqual([]);expect(missing).toEqual([]);
});
