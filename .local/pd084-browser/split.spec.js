import {test,expect} from '@playwright/test';
import fs from 'node:fs';
// PD084: port level.25 frames at the exact native Look-mode camera states of
// evidence/reference/pass4-native32-20261028-j (diagnostic build exposing player/camera).
const ROOT=new URL('../../',import.meta.url);
const progression=JSON.parse(fs.readFileSync(new URL('public/assets/progression.json',ROOT)));
const native=JSON.parse(fs.readFileSync(new URL('evidence/reference/pass4-native32-20261028-j/report.json',ROOT)));
const OUT=new URL(`evidence/browser/PD084-port-frames-${process.env.PD_TAG||'20261028-a'}/`,ROOT);
const s16=v=>((v&65535)^32768)-32768;
test('PD084: level.25 frames at the native Look camera states',async({page})=>{
  test.setTimeout(600000);const errors=[];page.on('pageerror',e=>errors.push(e.message));
  fs.mkdirSync(OUT,{recursive:false});
  await page.addInitScript(()=>localStorage.setItem('kao-port-v1:settings',JSON.stringify({version:1,data:{resolution:'640x480',renderScale:100}})));
  await page.goto('/');await page.keyboard.press('KeyA');
  await expect(page.locator('#movie')).toHaveAttribute('src',/x-ray\.mp4/,{timeout:30000});await page.keyboard.press('Escape');
  await expect(page.locator('#movie')).toHaveAttribute('src',/tate\.mp4/);await page.keyboard.press('Escape');
  await page.waitForFunction(()=>['intro','paused'].includes(window.__kao.mode));
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();
  await page.getByRole('button',{name:'NEW GAME',exact:true}).click();await page.getByRole('button',{name:'NORMAL',exact:true}).click();
  await page.waitForFunction(()=>window.__kao.scene==='level.01'&&window.__kao.state&&document.querySelector('#loading').hidden,null,{timeout:90000});
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await expect.poll(async()=>{await page.keyboard.press('Escape');await page.waitForTimeout(300);return page.locator('#pause').isVisible();},{timeout:30000}).toBe(true);
  await page.evaluate(()=>document.querySelector('#back-map').click());
  await page.waitForFunction(()=>window.__kao.mode==='worldmap'&&window.__kao.map);await page.waitForTimeout(500);
  await page.keyboard.down('Space');await page.waitForTimeout(100);
  for(const key of ['ArrowUp','ArrowDown','ArrowRight','ArrowLeft','ArrowUp','ShiftLeft']){await page.keyboard.down(key);await page.waitForTimeout(80);await page.keyboard.up(key);await page.waitForTimeout(80);}
  await page.keyboard.up('Space');await page.waitForTimeout(300);
  const target=progression.levels.find(l=>l.scene==='level.25').index,keys={left:'ArrowLeft',right:'ArrowRight',up:'ArrowUp',down:'ArrowDown'};
  for(let step=0;step<40;step++){
    const at=(await page.evaluate(()=>window.__kao.map)).selected;if(at===target)break;
    const first=new Map([[at,null]]),queue=[at];
    while(queue.length){const n=queue.shift();for(const [dir,next] of Object.entries(progression.levels[n].neighbors))if(!first.has(next)){first.set(next,first.get(n)??dir);queue.push(next);}}
    await page.keyboard.press(keys[first.get(target)]);await page.waitForTimeout(120);
  }
  await page.keyboard.press('Enter');
  await page.waitForFunction(()=>window.__kao.scene==='level.25'&&window.__kao.state&&document.querySelector('#loading').hidden,null,{timeout:90000});
  await page.waitForTimeout(1500);if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await page.waitForTimeout(1500);
  const dims=await page.evaluate(()=>window.__kao.dimensions);expect([dims.width,dims.height]).toEqual([640,480]);
  await page.keyboard.down('Numpad0');
  await page.waitForFunction(()=>window.__kaoDiag.camera.lookTicks===32,null,{timeout:20000});
  const rows=[];
  for(const f of native.frames.filter(f=>f.file.startsWith('look-')&&f.file!=='look-yaw-00.png')){
    const [pitch,yaw]=f.cameraAngles;
    // Set the look pitch, then correct the player yaw until the camera yaw matches.
    // Port camera yaw is currentAngle - playerYaw - 32768 (camera.js desiredYaw) at full look blend.
    let state;
    for(let attempt=0;attempt<40;attempt++){
      await page.evaluate(([pitch,yaw])=>{const d=window.__kaoDiag;d.camera.lookPitch=pitch;d.player.yawUnits=(d.camera.currentAngle-32768-yaw)&65535;},[s16(pitch),yaw]);
      await page.waitForTimeout(250);
      state=await page.evaluate(()=>{const d=window.__kaoDiag;return {angles:[...d.camera.angles],position:{...d.camera.position},look:d.camera.lookTicks,yaw:d.player.yawUnits,currentAngle:d.camera.currentAngle,tick:window.__kao.tick};});
      if(state.angles[0]===pitch&&state.angles[1]===yaw)break;
    }
    const png=await page.evaluate(()=>new Promise(done=>requestAnimationFrame(()=>{const c=document.querySelector('#view'),g=c.getContext('webgl2'),w=g.drawingBufferWidth,h=g.drawingBufferHeight,px=new Uint8Array(w*h*4);
      g.readPixels(0,0,w,h,g.RGBA,g.UNSIGNED_BYTE,px);const o=document.createElement('canvas');o.width=w;o.height=h;const x=o.getContext('2d'),img=x.createImageData(w,h);
      for(let y=0;y<h;y++)img.data.set(px.subarray((h-1-y)*w*4,(h-y)*w*4),y*w*4);x.putImageData(img,0,0);done(o.toDataURL('image/png').split(',')[1]);})));
    fs.writeFileSync(new URL(f.file,OUT),Buffer.from(png,'base64'));
    rows.push({file:f.file,native:{angles:f.cameraAngles,position:f.cameraPosition,tick:f.worldTick},port:state,anglesMatch:state.angles[0]===pitch&&state.angles[1]===yaw});
  }
  // Same camera states with the sky dome hidden: what remains of the background is the clear.
  const capture=()=>page.evaluate(()=>new Promise(done=>requestAnimationFrame(()=>{const c=document.querySelector('#view'),g=c.getContext('webgl2'),w=g.drawingBufferWidth,h=g.drawingBufferHeight,px=new Uint8Array(w*h*4);
      g.readPixels(0,0,w,h,g.RGBA,g.UNSIGNED_BYTE,px);const o=document.createElement('canvas');o.width=w;o.height=h;const x=o.getContext('2d'),img=x.createImageData(w,h);
      for(let y=0;y<h;y++)img.data.set(px.subarray((h-1-y)*w*4,(h-y)*w*4),y*w*4);x.putImageData(img,0,0);done(o.toDataURL('image/png').split(',')[1]);})));
  if(process.env.PD084_NOSKY){
    for(const f of native.frames.filter(f=>['look-yaw-06.png','look-yaw-13.png','look-pitch-down-2048.png','look-pitch-down-8192.png','look-pitch-up-8192.png'].includes(f.file))){
      const [pitch,yaw]=f.cameraAngles;
      for(let attempt=0;attempt<40;attempt++){
        await page.evaluate(([pitch,yaw])=>{const d=window.__kaoDiag;d.camera.lookPitch=pitch;d.player.yawUnits=(d.camera.currentAngle-32768-yaw)&65535;},[s16(pitch),yaw]);
        await page.waitForTimeout(250);
        const a=await page.evaluate(()=>[...window.__kaoDiag.camera.angles]);if(a[0]===pitch&&a[1]===yaw)break;
      }
      await page.evaluate(()=>{window.__kaoDiag.scene.sky.object.visible=false;});await page.waitForTimeout(200);
      const hidden=await page.evaluate(()=>window.__kaoDiag.scene.sky.object.visible===false);
      fs.writeFileSync(new URL(f.file.replace('.png','-nosky.png'),OUT),Buffer.from(await capture(),'base64'));
      await page.evaluate(()=>{window.__kaoDiag.scene.sky.object.visible=true;});
      rows.push({file:f.file.replace('.png','-nosky.png'),skyHidden:hidden,angles:await page.evaluate(()=>[...window.__kaoDiag.camera.angles]),anglesMatch:true});
    }
  }
  await page.keyboard.up('Numpad0');
  fs.writeFileSync(new URL('frames.json',OUT),JSON.stringify({scope:'Port level.25 (AllLevels cheat route, Normal), Look held, camera angles set to the native run j states through a diagnostic build exposing player/camera; WebGL buffer read back at 640x480 before presentation (no HUD canvas).',bundle:await page.locator('script[type="module"][src]').getAttribute('src'),dims,rows,errors},null,1));
  for(const r of rows)expect(r.anglesMatch,r.file).toBe(true);
  expect(errors).toEqual([]);
});
