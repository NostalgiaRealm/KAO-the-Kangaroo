/** Real Chromium WebAudio rendering of shipped short cues. Isolated source
 * fixture, not native listening parity or physical device-rate validation. */
import fs from 'node:fs/promises';
import {createServer} from 'vite';
import {chromium} from '@playwright/test';
const server=await createServer({appType:'custom',server:{host:'127.0.0.1',port:0},plugins:[{name:'audio-presentation-fixture',configureServer(s){s.middlewares.use((req,res,next)=>{if(req.url==='/__audio_fixture'){res.setHeader('Content-Type','text/html');res.end('<!doctype html><title>Audio presentation fixture</title>');}else if(req.url==='/favicon.ico'){res.statusCode=204;res.end();}else next();});}}]});
let browser;
try{
 await server.listen();browser=await chromium.launch({headless:true,executablePath:process.env.CHROMIUM_PATH||'/usr/bin/chromium-browser',args:['--no-sandbox']});
 const page=await browser.newPage(),errors=[];page.on('pageerror',e=>errors.push(e.stack));page.on('console',m=>{if(m.type()==='error')errors.push(m.text());});
 await page.goto(`http://127.0.0.1:${server.httpServer.address().port}/__audio_fixture`);
 const result=await page.evaluate(async()=>{
  const {GameAudio}=await import('/src/audio.js'),{NativeSoundEvents}=await import('/src/game/sound-events.js');
  const manifest=await(await fetch('/assets/manifest.json')).json(),asset=manifest.audio.find(a=>a.source==='waves.win/charact/tick.wav'),bytes=await(await fetch(asset.url)).arrayBuffer(),rows=[];
  const listener={position:[0,0,0],yawUnits:0};
  async function render(rate,batched){
   const context=new OfflineAudioContext(2,rate/4,rate),decoded=await context.decodeAudioData(bytes.slice(0)),audio=new GameAudio({masterVolume:1,effectsVolume:1,musicVolume:1});audio.context=context;audio.buffer=async()=>decoded;
   const sounds=new NativeSoundEvents([asset]);audio.attachSounds(sounds);sounds.play('charact/tick',0);
   for(let i=0;i<5;i++){audio.tickNative(listener);if(!batched)await audio.presentNative();}await audio.presentNative();
   const physical=audio.nativeRuntime.physical.size,output=await context.startRendering(),left=output.getChannelData(0),right=output.getChannelData(1),expected=decoded.getChannelData(0);
   let sourceResidual=0,channelResidual=0,tail=0,energy=0;for(let i=0;i<left.length;i++){sourceResidual=Math.max(sourceResidual,Math.abs(left[i]-(expected[i]??0)));channelResidual=Math.max(channelResidual,Math.abs(left[i]-right[i]));energy+=left[i]*left[i];if(i>=expected.length)tail=Math.max(tail,Math.abs(left[i]));}
   return{samples:Array.from(left),row:{rate,batched,sourceRate:asset.sampleRate,sourceDuration:asset.duration,decodedSamples:decoded.length,decodedRate:decoded.sampleRate,outputRate:output.sampleRate,physical,sourceResidual,channelResidual,tail,energy}};
  }
  for(const rate of[48000,96000]){const sequential=await render(rate,false),batch=await render(rate,true);let scheduleResidual=0;for(let i=0;i<sequential.samples.length;i++)scheduleResidual=Math.max(scheduleResidual,Math.abs(sequential.samples[i]-batch.samples[i]));rows.push({...sequential.row,scheduleResidual},{...batch.row,scheduleResidual});}
  return{rows,asset:{source:asset.source,url:asset.url,sampleRate:asset.sampleRate,duration:asset.duration}};
 });
 result.scope='Isolated Chromium OfflineAudioContext: actual decoded shipped31.84ms cue, full PCM comparison at48kHz and96kHz, per-tick versus completed-in-five-tick-batch delivery. Offline rendering rates are not physical device tests or native waveform parity.';result.errors=errors;result.failures=[];
 for(const row of result.rows){if(row.sourceResidual>1e-6||row.channelResidual>1e-6||row.scheduleResidual>1e-6||row.tail>1e-6||!row.energy||row.physical||row.outputRate!==row.rate)result.failures.push(row);}
 if(errors.length)result.failures.push('Browser errors');await fs.writeFile('evidence/browser/audio-presentation.json',JSON.stringify(result,null,2)+'\n');console.log(JSON.stringify(result));if(result.failures.length)process.exitCode=1;
}finally{await browser?.close();await server.close();}
