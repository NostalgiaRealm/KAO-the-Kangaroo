/** Offline comparison of saved observations only; no browser/device/process.
 * Reports sample identity/mix ranges, not waveform equality or earned play. */
import fs from 'node:fs/promises';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
const [nativePath,browserPath,output]=process.argv.slice(2);
assert(nativePath&&browserPath&&output,'Usage: node tools/compare_audio_parity_metadata.mjs native-report browser-report unique-output.json');
const sha=b=>crypto.createHash('sha256').update(b).digest('hex');
const [nb,bb]=await Promise.all([fs.readFile(nativePath),fs.readFile(browserPath)]);
// Python's original memory observer can emit nonfinite float tokens. Preserve
// source bytes/hash; map only unquoted tokens to null and count them explicitly.
let nativeNonfiniteTokens=0;
const nativeText=nb.toString().replace(/"(?:[^"\\]|\\.)*"|\bNaN\b|-?\bInfinity\b/g,token=>{
 if(token.startsWith('"'))return token;nativeNonfiniteTokens++;return 'null';
});
const native=JSON.parse(nativeText),browser=JSON.parse(bb);
assert.equal(native.scene,browser.target,'Reports must describe the same scene');
const inventoryPath='evidence/audio-parity-inventory-20261025.json',inventoryBytes=await fs.readFile(inventoryPath),inventory=JSON.parse(inventoryBytes),sceneInventory=inventory.scenes.find(s=>s.scene===native.scene);
const names=new Map([['stationary-baseline','baseline-music1-effects1'],['menu-baseline-1-1','baseline-music1-effects1'],['stationary-effects-only','effects-only-stationary'],['after-jump','effects-only-after-jump'],['after-punch','effects-only-after-punch'],['sfx-preview-full','sound-preview-1'],['sfx-preview-half','sound-preview-half']]);
for(const gain of ['full','half'])for(let i=0;i<4;i++)names.set(`sfx-navigation-${gain}-${i}`,`navigation-${gain==='full'?'1':'half'}-${i}`);
const normalized=name=>String(name).replaceAll('\\','/').replace(/^waves\.win\//i,'').replace(/\.wav$/i,'').toLowerCase();
const stats=values=>{values=values.filter(Number.isFinite).sort((a,b)=>a-b);return values.length?{count:values.length,min:values[0],median:values[Math.floor(values.length/2)],max:values.at(-1)}:null;};
const floatBits=value=>{const b=new ArrayBuffer(4),v=new DataView(b);v.setUint32(0,value,true);return v.getFloat32(0,true);};
function summarize(rows,kind){
 const samples=new Map();let coherent=0;
 for(const row of rows){
  if(kind==='native'&&row.mixerSameTick)coherent++;
  const lookup=new Map((row.mixer?.samples??[]).map(s=>[s.id,normalized(s.name)]));
  const voices=kind==='native'?row.mixer?.physical??[]:row.voices??[];
  const emitters=kind==='native'?row.mixer?.emitters??[]:row.logicalEmitters??[];
  const inRow=new Set();
  const record=name=>{if(!samples.has(name))samples.set(name,{name,nativeSampleIds:new Set(),physicalObservations:0,observedRows:0,raw:[],pan:[],pitch:[],poolPitch:[],paused:0,playing:0,outputs:0,near:[],far:[],emitterObservations:0});return samples.get(name);};
  for(const v of voices){const name=kind==='native'?lookup.get(v.sampleId)??`unresolved-native-id:${v.sampleId}`:normalized(v.sample),r=record(name);if(kind==='native')r.nativeSampleIds.add(v.sampleId);r.physicalObservations++;inRow.add(name);r.raw.push(v.rawVolume);r.pan.push(v.pan);r.pitch.push(kind==='native'?v.frequencyRatio:v.rate);r.poolPitch.push(kind==='native'?v.frequencyRatio:v.poolPitch);if(v.playing)r.playing++;if(v.output)r.outputs++;if(v.paused)r.paused++;}
  for(const name of inRow)record(name).observedRows++;
  for(const e of emitters){const name=kind==='native'?lookup.get(e.sampleId)??`unresolved-native-id:${e.sampleId}`:normalized(e.sample),r=record(name);r.emitterObservations++;if(kind==='native')r.nativeSampleIds.add(e.sampleId);r.near.push(kind==='native'?floatBits(e.near):e.near);r.far.push(kind==='native'?floatBits(e.far):e.far);}
 }
 return {observationCount:rows.length,coherentMixerTickCount:kind==='native'?coherent:undefined,
  samples:[...samples.values()].sort((a,b)=>a.name.localeCompare(b.name)).map(r=>({name:r.name,nativeSampleIds:[...r.nativeSampleIds],physicalObservations:r.physicalObservations,observedRows:r.observedRows,observedFraction:rows.length?r.observedRows/rows.length:0,rawVolume:stats(r.raw),pan:stats(r.pan),recordedPitchOrAcceptedRate:stats(r.pitch),requestedPoolPitch:stats(r.poolPitch),nativePlayingObservations:kind==='native'?r.playing:undefined,browserOutputVoiceObservations:kind==='browser'?r.outputs:undefined,pausedPhysicalObservations:r.paused,emitterObservations:r.emitterObservations,emitterNear:stats(r.near),emitterFar:stats(r.far)})),
  musicSlider:stats(rows.map(r=>kind==='native'?r.mixer?.musicVolume:r.settings?.musicVolume)),effectsSlider:stats(rows.map(r=>kind==='native'?r.mixer?.effectsVolume:r.settings?.effectsVolume)),
  musicGain:stats(rows.map(r=>kind==='native'?r.mixer?.musicGainHundredthsDb:r.music?.elementVolume)),musicGainUnits:kind==='native'?'DirectSound hundredthdB':'HTMLMediaElement linear volume',
  positionSamples:rows.length?[rows[0],rows.at(-1)].map(r=>kind==='native'?{position:r.position,yaw:r.yaw,listener:r.mixer?.listener}:{position:r.state&&[r.state.x,r.state.y,r.state.z],yaw:r.state?.yawUnits,listener:r.listener}):[]};
}
const prepared=p=>Array.isArray(p)&&p.length===3?[p[0],p[1],-p[2]]:null;
const listener=(r,k)=>k==='native'?prepared(r.mixer?.listener):r.listener?.position;
const distance=(a,b)=>a&&b?Math.hypot(...a.map((v,i)=>v-b[i])):Infinity;
const cueFamily=name=>/^charact\/jump\d*$/.test(name)?'charact/jump variants':/^charact\/attack\d*$/.test(name)?'charact/attack variants':null;
function ambientObservations(rows,kind){
 return (sceneInventory?.ambientZones??[]).filter(z=>z.nativeAutoPlay).map(z=>{
  const inside=rows.filter(r=>{const p=listener(r,kind);return p&&p.every((v,i)=>v>=z.min[i]&&v<=z.max[i]);});
  const summary=summarize(inside,kind).samples.find(s=>s.name===normalized(z.sample));
  return {zone:z.object,name:normalized(z.sample),authoredBounds:{min:z.min,max:z.max},nominalSpawnVolume:z.nominalSpawnVolume,
   authoredSpawnInside:z.spawnListenerDistanceToBounds===0,insideListenerRows:inside.length,phaseRows:rows.length,
   expectedInsideRawVolume:1,insideObservedRows:summary?.observedRows??0,insideObservedRawVolume:summary?.rawVolume??null,
   qualification:'Raw volume1 is the unscaled spatial target inside bounds. Fade, user volume, capacity and overlapping same-name zones still require inspection. Physical observations are allocated buffers, not proof of audible output. Outside-zone nominal spawn volume assumes fresh range residue.'};
 });
}
// Only compare exact sample names with paired listener/emitter geometry. This
// deliberately excludes zone union-position storage and orphaned voices.
function geometryPairs(nrows,brows){
 const take=rows=>rows.length<=8?rows:Array.from({length:8},(_,i)=>rows[Math.round(i*(rows.length-1)/7)]);
 const paired=new Map();
 for(const n of take(nrows.filter(r=>r.mixerSameTick)))for(const b of take(brows)){
  const separation=distance(listener(n,'native'),listener(b,'browser'));
  const ny=n.mixer.listenerYaw,by=b.listener?.yawUnits,yawDelta=Number.isFinite(by)?Math.abs(((ny-by+32768)&65535)-32768):Infinity;
  if(separation>1||yawDelta>8)continue;
  const names=new Map(n.mixer.samples.map(s=>[s.id,normalized(s.name)]));
  for(const ne of n.mixer.emitters.filter(e=>(e.flags&4)&&e.physicalSlot>=0)){
   const name=names.get(ne.sampleId),nv=n.mixer.physical.find(v=>v.slot===ne.physicalSlot&&v.sampleId===ne.sampleId);if(!name||!nv)continue;
   for(const be of b.logicalEmitters.filter(e=>(e.flags&4)&&normalized(e.sample)===name&&e.physicalSlot>=0)){
    const ep=distance(prepared(ne.position),be.position);if(ep>1)continue;
    const bv=b.voices.find(v=>v.slot===be.physicalSlot&&normalized(v.sample)===name);if(!bv)continue;
    const score=separation+ep+yawDelta/65536,prior=paired.get(name);if(prior&&prior.score<=score)continue;
    paired.set(name,{name,score,listenerDistance:separation,emitterDistance:ep,yawDelta,nativeTick:n.worldTick,browserTick:b.tick,
     native:{allocatedSameSampleCopies:n.mixer.physical.filter(v=>v.sampleId===ne.sampleId).length,rawVolume:nv.rawVolume,pan:nv.pan,requestedPitch:nv.frequencyRatio,near:floatBits(ne.near),far:floatBits(ne.far),fade:ne.fade,userVolume:ne.userVolume,playing:nv.playing},
     browser:{playheadSeconds:bv.phase,allocatedSameSampleCopies:b.voices.filter(v=>normalized(v.sample)===name).length,rawVolume:bv.rawVolume,pan:bv.pan,requestedPitch:bv.poolPitch,acceptedRate:bv.rate,near:be.near,far:be.far,fade:be.fade,userVolume:be.userVolume,output:bv.output}});
   }
  }
 }
 return {sampling:'At most8 evenly spaced rows each side; native coherent mixer snapshots only. One closest pair per exact filename. Listener and positional emitter distances<=1 world unit, yaw<=8 native units. No matching pair means no geometric comparison, not failure. Matching geometry alone does not establish matching fade/user volume/copy-count update phase or device output. A new voice starts atvolume0 so its own copy-count attenuation can differ on the first update; inspect browserplayheadSeconds and later observations.',pairs:[...paired.values()]};
}
function browserRangeAudit(rows){
 const groups=new Map();
 for(const row of rows)for(const e of row.logicalEmitters??[]){
  const role=/\/animation:enemy:/.test(e.id)?'character':/\/animation:a_/.test(e.id)?'animated-map-object':null;if(!role)continue;
  const expected=role==='character'?[256,1200]:[360,1200],key=[role,e.id,e.sample,e.near,e.far].join('|');
  if(!groups.has(key))groups.set(key,{role,id:e.id,name:normalized(e.sample),near:e.near,far:e.far,expectedNear:expected[0],expectedFar:expected[1],matches:e.near===expected[0]&&e.far===expected[1],observations:0,firstTick:row.tick,lastTick:row.tick});
  const item=groups.get(key);item.observations++;item.lastTick=row.tick;
 }
 return {source:'43bac0 character256/1200;4564b0 animated map object360/1200. Classification uses actual dispatch IDs, not sample filename. No observed row means this path was not exercised.',groups:[...groups.values()]};
}
const phases=[],unpaired=[];
for(const np of native.audioPhases??[]){
 const expected=names.get(np.name)??np.name,bp=browser.phases?.find(p=>p.name===expected);
 if(!bp){unpaired.push({nativePhase:np.name,expectedBrowserPhase:expected});continue;}
 const nr=native.samples.filter(s=>s.wall>=np.start.wall&&s.wall<=np.end.wall),br=browser.samples.filter(s=>s.wallMs>=bp.start.wallMs&&s.wallMs<=bp.end.wallMs);
 const n=summarize(nr,'native'),b=summarize(br,'browser'),ns=new Set(n.samples.filter(s=>s.physicalObservations).map(s=>s.name)),bs=new Set(b.samples.filter(s=>s.physicalObservations).map(s=>s.name));
 phases.push({nativePhase:np.name,browserPhase:bp.name,nativeTicks:[np.start.worldTick,np.end.worldTick],browserTicks:[bp.start.tick,bp.end.tick],nativeHealth:stats(nr.map(r=>r.health)),browserHealth:stats(br.map(r=>r.state?.health)),nativeDuration:np.end.wall-np.start.wall,browserDuration:(bp.end.wallMs-bp.start.wallMs)/1000,native:n,browser:b,ambient:{native:ambientObservations(nr,'native'),browser:ambientObservations(br,'browser')},pairedGeometry:geometryPairs(nr,br),cueVariantFamilies:[...new Set([...ns,...bs].map(cueFamily).filter(Boolean))].map(family=>({family,native:[...ns].filter(x=>cueFamily(x)===family),browser:[...bs].filter(x=>cueFamily(x)===family),classification:'Names retained exactly. Non-equivalent animation/trajectory/RNG histories; family membership does not prove interchangeability or a defect.'})),observedPhysicalOnlyNative:[...ns].filter(x=>!bs.has(x)),observedPhysicalOnlyBrowser:[...bs].filter(x=>!ns.has(x))});
}
const report={scope:'Offline metadata inventory from saved reports only. Sample IDs are local to the native process and are joined through captured filenames, not compared numerically with browser slots. Name normalization removes waves.win/ and.wav and lowercases. No waveform/audio output analysis; absence of a short cue in sampled metadata is not proof of silence. No identical tick/pose/RNG/process-history assumption.',inventory:{path:inventoryPath,sha256:sha(inventoryBytes)},native:{path:nativePath,sha256:sha(nb),completed:native.completed,scene:native.scene,nonfiniteTokensMappedToNull:nativeNonfiniteTokens},browser:{path:browserPath,sha256:sha(bb),captureSucceeded:browser.captureSucceeded,bundle:browser.bundle,bundleSha256:browser.bundleSha256},coordinateNote:'Native XYZ versus browser prepared XYZ: reflect Z once before geometric comparisons. Emitter near/far integers in native report are raw float32 bits decoded here. Native frequencyRatio is the recorded field; browser rate is accepted playback ratio. Gain units differ intentionally.',comparisonLimit:'Native mixer cadence is outer-render callback; browser normalized8ms tick. Boss2 browser phases are8s versus native10s to avoid natural death during observation overhead. Phase lengths and cumulative world ticks are not equivalent. Later phases may have different NPC phases/pose, and native/browser menu navigation occurs on differing pages. Inspect captured positions/settings and recordings before attributing mix differences to a defect.',browserRangeAudit:browserRangeAudit(browser.samples),captureStatus:{nativeCompleted:native.completed===true,browserSucceeded:browser.captureSucceeded===true,browserErrors:browser.errors??[],browserHttpFailures:browser.httpFailures??[],browserRequestFailures:browser.requestFailures??[],qualification:'Metadata inventories may be useful even from failed capture; they never upgrade a failed capture to completed verification.'},phases,unpairedNativePhases:unpaired};
await fs.writeFile(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});console.log(JSON.stringify({output,target:native.scene,paired:phases.length,unpaired:unpaired.length}));
