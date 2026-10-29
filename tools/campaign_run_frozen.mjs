/** Freeze reviewed product source once per prediction; no browser/Wine access. */
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import {spawnSync} from 'node:child_process';
import {CAMPAIGN_BUNDLES,sha,readReviewedSource} from './campaign_contract.mjs';
import {campaignCadence,requireFreshCampaignPrediction} from './campaign_prediction_paths.mjs';
const [bundle,snapshotFile,routeFile,section,cadenceText='5']=process.argv.slice(2);
if(process.env.KAO_EXPERIMENTAL_PUSH&&!['1'].includes(process.env.KAO_EXPERIMENTAL_PUSH))throw Error('KAO_EXPERIMENTAL_PUSH must be1 when set');
const verifyOnly=snapshotFile==='--verify-only';
if(!CAMPAIGN_BUNDLES.includes(bundle)||(!verifyOnly&&![snapshotFile,routeFile,section].every(Boolean)))throw Error('Usage: campaign_run_frozen.mjs <reviewed-bundle> <snapshot.json> <route.json> <section> [cadence]');
const root=process.cwd(),tag=bundle.slice(6,-3),cadence=campaignCadence(cadenceText);
let predictionPath=null;
if(!verifyOnly){
 const snapshot=JSON.parse(fs.readFileSync(snapshotFile));
 if(snapshot.bundle!==bundle)throw Error('Snapshot and requested frozen bundle differ');
 predictionPath=requireFreshCampaignPrediction(root,{label:snapshot.label,observation:snapshot.observation,section,bundle,cadence});
}
const {indexPath,index}=readReviewedSource(root,bundle);
const identity=`${tag}-campaign-${crypto.randomUUID()}`,work=path.join(root,'.local/reference',identity);fs.mkdirSync(work);
const product=[];
for(const item of index.files){
 if(!item.source.startsWith('src/'))continue;
 const source=path.resolve(root,item.archive),destination=path.resolve(work,item.source);
 if(!source.startsWith(root+'/')||!destination.startsWith(work+'/src/')||fs.lstatSync(source).isSymbolicLink()||sha(fs.readFileSync(source))!==item.sha256)throw Error('Unsafe or modified archived source');
 fs.mkdirSync(path.dirname(destination),{recursive:true});fs.copyFileSync(source,destination);product.push({path:item.source,sha256:item.sha256});
}
if(!product.length)throw Error('Missing archived source');
fs.mkdirSync(path.join(work,'tools'));const toolFiles=[];
for(const name of fs.readdirSync(path.join(root,'tools')).filter(n=>n.endsWith('.mjs'))){
 const source=path.join(root,'tools',name),destination=path.join(work,'tools',name),bytes=fs.readFileSync(source);fs.writeFileSync(destination,bytes);toolFiles.push({path:`tools/${name}`,sha256:sha(bytes)});
}
for(const name of ['public','decoded','evidence','node_modules'])fs.symlinkSync(path.join(root,name),path.join(work,name),'dir');
fs.symlinkSync(path.join(root,'tools/routes'),path.join(work,'tools/routes'),'dir');fs.writeFileSync(path.join(work,'package.json'),'{"type":"module"}\n');
const manifestPath=path.join(root,'evidence/browser',`frozen-${identity}.json`),assetRoot=path.join(root,'.local/reference',`validated-${tag}-site/assets`),command=verifyOnly?null:['tools/campaign_plan_ordinary.mjs',assetRoot,path.resolve(root,snapshotFile),path.resolve(root,routeFile),section,String(cadence)];
const record={scope:'Generic CPU-only ordinary campaign prediction against verified archived product source. No runtime input or state writes.',experimentalPush:process.env.KAO_EXPERIMENTAL_PUSH==='1',bundle,index:indexPath,indexSha256:sha(fs.readFileSync(indexPath)),workspace:work,createdAt:new Date().toISOString(),command,predictionPath,productSources:product,tools:toolFiles};
fs.writeFileSync(manifestPath,JSON.stringify(record,null,2)+'\n',{flag:'wx'});
if(verifyOnly){console.log(JSON.stringify({manifest:manifestPath,workspace:work,verifiedSourceOnly:true}));process.exit(0);}
const result=spawnSync(process.execPath,command,{cwd:work,env:{...process.env,KAO_PLANNING_SOURCE_BUNDLE:bundle,KAO_PLANNING_MANIFEST:manifestPath},stdio:'inherit'});
record.exitCode=result.status;record.error=result.error?.message;record.finishedAt=new Date().toISOString();fs.writeFileSync(manifestPath,JSON.stringify(record,null,2)+'\n');
console.log(JSON.stringify({manifest:manifestPath,exitCode:result.status,error:record.error}));process.exitCode=result.status??1;
