import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';

test('all eight in-engine intro scenes play through on the native125Hz clock',async({page})=>{
  test.setTimeout(120000);
  const errors=[],missing=[];page.on('pageerror',e=>errors.push(e.message));page.on('console',m=>{if(m.type()==='error')errors.push(m.text());});page.on('response',r=>{if(r.status()>=400)missing.push({url:r.url(),status:r.status()});});
  const manifest=JSON.parse(await fs.readFile('public/assets/manifest.json','utf8'));
  const expected=await Promise.all(manifest.intro.map(async item=>{
    const data=JSON.parse(await fs.readFile(`public/assets/scenes/${item.scene}.json`,'utf8'));
    return {scene:item.scene,ticks:(data.camera.tracks[0].frameCount-1)*8};
  }));
  await page.goto('/');await page.locator('#begin').click();
  await expect(page.locator('#movie')).toHaveAttribute('src',/x-ray\.mp4/);await page.keyboard.press('Escape');
  await expect(page.locator('#movie')).toHaveAttribute('src',/tate\.mp4/);await page.keyboard.press('Escape');
  await page.waitForFunction(()=>window.__kao.mode==='intro');
  const samples=await page.evaluate(()=>new Promise((resolve,reject)=>{
    const rows=[],frames=[],started=performance.now();
    const sample=()=>{
      const state=window.__kao;
      if(state.mode==='menu'){resolve({rows,frames,bundle:document.querySelector('script[type="module"][src]')?.getAttribute('src'),wallMilliseconds:performance.now()-started,audio:state.audio});return;}
      if(state.mode==='paused'||state.mode==='gate'){reject(new Error(`Intro stopped: ${state.mode} ${document.querySelector('#status').textContent}`));return;}
      if(state.scene&&state.mode==='intro'&&document.querySelector('#loading').hidden){
        let row=rows.at(-1);if(row?.scene!==state.scene){row={scene:state.scene,firstTick:state.tick,lastTick:state.tick,wallStart:performance.now()-started,music:state.music};rows.push(row);}row.lastTick=state.tick;
        frames.push({scene:state.scene,tick:state.tick,presentation:state.transitionPresentation});
      }
      if(performance.now()-started>85000){reject(new Error('Intro did not finish within85seconds'));return;}
      requestAnimationFrame(sample);
    };sample();
  }));
  await fs.writeFile('evidence/browser/intro-playthrough.json',JSON.stringify({scope:'Unskipped browser in-engine intro after natural startup videos. Detached presentation observations verify the final-only original124-tick closing mask and absence of intermediate/first-intro openings. No audible synchronization or native pixel comparison claim.',expected,...samples,errors,missing},null,2));
  expect(samples.rows.map(r=>r.scene)).toEqual(expected.map(r=>r.scene));
  // Only the first native film scene loads the soundtrack. Later cuts have
  // no sound_track property and must retain the original track80 playback.
  expect(samples.rows[0].music.track).toMatch(/80/);
  for(const [i,row] of samples.rows.entries()){
    expect(row.music.track).toBe(samples.rows[0].music.track);
    if(i)expect(row.music.time).toBeGreaterThan(samples.rows[i-1].music.time);
  }
  for(const [i,row] of samples.rows.entries()){
    expect(row.lastTick).toBeLessThanOrEqual(expected[i].ticks);
    // Observed once per displayed frame; last frame may advance directly into
    // the following load. Allow up to250ms visibility gap, never alter sim time.
    expect(row.lastTick).toBeGreaterThanOrEqual(expected[i].ticks-32);
  }
  const closing=samples.frames.filter(r=>r.presentation.mask.mode===2);
  expect(closing.length).toBeGreaterThan(5);
  for(const row of closing){
    expect(row.scene).toBe(expected.at(-1).scene);
    expect(row.presentation.mask).toEqual({mode:2,start:expected.at(-1).ticks-124,duration:124,model:0});
    expect(row.presentation.frame.mask.progress).toBe(124-(row.presentation.lastTick-row.presentation.mask.start));
  }
  expect(samples.frames.filter(r=>r.presentation.mask.mode===1)).toEqual([]);
  expect(samples.audio.state).toBe('running');expect(errors).toEqual([]);expect(missing).toEqual([]);
});
