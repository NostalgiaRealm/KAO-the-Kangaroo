/** Prepare source-authored Bonus11 route hypotheses; no runtime access. */
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
const [assetRoot,observationFile,output]=process.argv.slice(2);
const bundle=process.env.KAO_PLANNING_SOURCE_BUNDLE;
if(!['index-D7-wt8RR.js','index-CcNev4b6.js'].includes(bundle)||!process.env.KAO_PLANNING_MANIFEST||!assetRoot?.endsWith(`/validated-${bundle.slice(6,-3)}-site/assets`))throw Error('Use matching admitted frozen Bonus11 assets and runner');
if(!output||fs.existsSync(output))throw Error('New output path required');
const source=path.join(assetRoot,'scenes/bonus.11.json'),bytes=fs.readFileSync(source),data=JSON.parse(bytes),observed=JSON.parse(fs.readFileSync(observationFile));
const authored=data.enemies.find(e=>e.enemyname==='ENEMY1');
if(!authored||authored.enabledWin||authored.path.length!==49)throw Error('Unexpected source route');
const points=[[observed.state.x,observed.state.z],...authored.path.map(p=>[p[0],p[2]])];
const finish=data.zones.find(z=>z.name==='zone_the_end');
points.push(finish.min.map((v,i)=>(v+finish.max[i])/2).filter((v,i)=>i!==1));
const command={kind:'slide',path:points,lookahead:300,predictTicks:0,threshold:500,maxCrossTrack:240,maxSampleGap:32,maxTicks:30000,maxWallMs:300000,finishBox:{min:finish.min,max:finish.max},pauseAfter:true};
const result={scene:'bonus.11',scope:'Authored disabled ENEMY1 path as a steering hypothesis, with observed start and authored exit center. Requires bounded detached and earned validation.',source:{scene:source,sha256:crypto.createHash('sha256').update(bytes).digest('hex'),observationFile,bundle:process.env.KAO_PLANNING_SOURCE_BUNDLE},sections:{opening:[{kind:'ui',name:'CONTINUE'},{...command,stopAtIndex:8}],course:[{kind:'ui',name:'CONTINUE'},command]}};
fs.writeFileSync(output,JSON.stringify(result,null,2)+'\n',{flag:'wx'});console.log(JSON.stringify({output,points:points.length,openingStopAtIndex:8}));
