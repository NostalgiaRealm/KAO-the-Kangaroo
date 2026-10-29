/** Read-only actual-snapshot phase screen. No player simulation or live access.
 * Usage: node tools/plan_level11_phase_wait.mjs TAG SOURCE_OWNER TARGET_OWNER ROUTE SECTION [STATIC_Y]
 * Owners are sourceOffset IDs or pal names. For static endpoints supply their
 * numeric owner; static target Y is required, static source Y uses hero Y. */
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import {pathToFileURL} from 'node:url';
import {parseContinuousRoute} from './observed_route_controller.mjs';
import {readReviewedSource,readImmutableInputs} from './campaign_contract.mjs';
const [tag,sourceText,targetText,routeFile,baseSection,staticYText]=process.argv.slice(2);
if(!/^[a-z0-9-]+$/.test(tag??'')||!sourceText||!targetText||!routeFile||!baseSection)throw Error('Usage: TAG SOURCE_OWNER TARGET_OWNER ROUTE SECTION [STATIC_Y]');
const root=process.cwd(),sha=b=>crypto.createHash('sha256').update(b).digest('hex'),inputs={};
function read(file){const bytes=fs.readFileSync(file);inputs[file]=sha(bytes);return bytes.toString();}
const stem=process.env.KAO_LEVEL11_RUN_STEM??'level11-course2-latest';if(!/^level11-[a-zA-Z0-9_-]+$/.test(stem))throw Error('Invalid run stem');
const prefix=`evidence/browser/${stem}-${tag}`,context=JSON.parse(read(prefix+'-context.json')),state=JSON.parse(read(prefix+'-state.json'));
const bundle=process.env.KAO_EXPECT_BUNDLE??context.bundle;
if(context.bundle!==bundle||context.scene!=='level.11'||context.tick!==state.tick||context.before.mode!=='paused'||JSON.stringify(context.before)!==JSON.stringify(context.after))throw Error('Mismatched paused exact-build observation');
const {index,indexPath}=readReviewedSource(root,bundle),immutable=readImmutableInputs(root,bundle,'level.11');read(indexPath);
const moduleRow=index.files.find(f=>f.source==='src/object-motion.js');if(!moduleRow)throw Error('Archived motion source missing');
read(moduleRow.archive);if(inputs[moduleRow.archive]!==moduleRow.sha256)throw Error('Archived motion source changed');
const {OriginalMotion}=await import(pathToFileURL(path.resolve(moduleRow.archive)));
if(!state.playerPhysics?.grounded||state.playerPhysics.floorQueryFound===false)throw Error('Source player must have grounded support');
const data=JSON.parse(read(immutable.scenePath));
function owner(text){const moving=data.motionObjects.find(o=>o.name===text||String(o.id)===text),id=moving?.id??Number(text);if(!Number.isInteger(id)||!data.objectStates.some(o=>o.id===id||o.sourceOffset===id))throw Error('Unknown authored owner '+text);return{id,moving,name:moving?.name??'static'+id};}
const source=owner(sourceText),target=owner(targetText);
if(state.playerPhysics.groundObject!==source.id)throw Error('Actual supporting owner differs from requested source');
const staticY=staticYText===undefined?null:Number(staticYText);if(!target.moving&&!Number.isFinite(staticY))throw Error('Static target requires explicit floor Y');
function forecast(item){if(!item.moving)return null;const saved=context.events.moving.find(([n])=>n===item.name)?.[1];if(!saved||!saved.playing||saved.reverse)throw Error('Unsupported moving clock '+item.name);const m=new OriginalMotion(item.moving.tracks);Object.assign(m,saved);const part=data.collisions.find(p=>p.sourceOffset===item.id),top=part.bounds.max[1],rows=[];for(let t=context.tick;t<=context.tick+900;t++)rows.push({tick:t,frame:m.step(t).frame,top:m.sample(t).position[1]+top});return{saved,rows};}
const a=forecast(source),b=forecast(target),route=JSON.parse(read(routeFile)),base=route.sections[baseSection];parseContinuousRoute(route,baseSection);
const jump=base.find(s=>s.kind==='walk'&&s.jump&&s.land);if(!jump||base.some(s=>s.kind==='keys'))throw Error('Base must be an ordinary grounded-arrival jump section');
const gap=Math.hypot(jump.target[0]-state.state.x,jump.target[1]-state.state.z),limit=target.moving?(source.moving?(gap>210?-70:-50):(gap>210?-40:0)):20;
const screens=Array.from({length:33},(_,i)=>i*20).map(wait=>{const from=a?a.rows[wait+40].top:state.state.y,to=b?b.rows[wait+140].top:staticY;return{waitTicks:wait,sourceTakeoffTop:from,targetArrivalTop:to,rise:to-from};});
const chosen=screens.find(row=>row.rise<=limit);if(!chosen)throw Error('No phase-only candidate satisfies the conservative vertical screen within one cycle');
const waits=[chosen.waitTicks,chosen.waitTicks+40,chosen.waitTicks+80].filter(t=>t<=640),sections={};
const variant=process.env.KAO_LEVEL11_PHASE_VARIANT??'';
if(variant&&!/^[a-z0-9-]+$/.test(variant))throw Error('Invalid phase variant identifier');
for(const ticks of waits){const name=`${source.name}-${target.name}-wait${ticks}${variant?'-'+variant:''}`;sections[name]=[...(ticks?[{kind:'wait',ticks}]:[]),...structuredClone(base)];}
const identity=`${tag}-${source.name}-${target.name}${variant?'-'+variant:''}`,routeOutput=`tools/routes/level11-phase-${identity}.json`,evidenceOutput=`evidence/native/level11-rest/phase-${identity}.json`;
if(fs.existsSync(routeOutput)||fs.existsSync(evidenceOutput))throw Error('Refusing to overwrite phase candidates; retained result already exists');
const scope='UNVERIFIED phase-only candidates from one actual paused exact-build snapshot and its pinned archived motion source. Assumed40ticks to takeoff and140toarrival are an illustrative screen supported by prior jump timing, not a full player simulation. Actual feedback/turning/braking changes timing. Full detached model and expected landing owner remain required. Any intervening controls/load makes waits stale.';
const output={scene:'level.11',scope,driverContract:{...route.driverContract,minimumY:route.driverContract?.minimumY??-510},reviewExpectations:{grounded:true,floorQueryFound:true,groundObject:target.id},sections};
for(const key of Object.keys(sections))if(!parseContinuousRoute(output,key).requiresGrounded)throw Error('Candidate must require grounded observation');
const report={scope,bundle:index.bundle,tick:context.tick,actualTag:tag,inputs,source:{id:source.id,name:source.name,clock:a?.saved??null},target:{id:target.id,name:target.name,clock:b?.saved??null,staticY},position:state.state,landing:jump.target,horizontalGap:gap,selection:{requiredMaximumRise:limit,chosenWaitTicks:chosen.waitTicks,rule:'First20tick-grid wait satisfying vertical screen; no safety/pass claim'},screens,routeOutput,recommendedSection:Object.keys(sections)[0]};
fs.writeFileSync(routeOutput,JSON.stringify(output,null,2)+'\n',{flag:'wx'});fs.writeFileSync(evidenceOutput,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({route:routeOutput,section:report.recommendedSection,evidence:evidenceOutput,tick:context.tick,waitTicks:chosen.waitTicks,screenRise:chosen.rise,horizontalGap:gap,expectedGroundObject:target.id}));
