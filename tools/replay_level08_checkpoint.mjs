/** Replay already demonstrated Level08 sections through the owned trusted-key
 * driver. No engine or save writes; any observer failure stops the sequence. */
import fs from 'node:fs/promises';
import {spawn} from 'node:child_process';
const [label,tag]=process.argv.slice(2);
if(label!=='earned-level08-course1'||!/^retry[0-9]+$/.test(tag||''))throw Error('Expected the owned Level08 run and a unique retry tag');
const status=JSON.parse(await fs.readFile('.local/reference/'+label+'/status.json'));
if(status.command||status.held.length||status.last.mode!=='paused'||status.last.scene!=='level.08'||status.last.lifecycle.checkpointTick!==2492||Math.hypot(status.last.state.x+662.46,status.last.state.z-2307.61)>8)throw Error('Expected ordinary settled west-bank checkpoint retry');
const sections=[
 ['level08-westchain-candidate','westbank-to-upperbank'],
 ['level08-mainregion-candidate','upperbank-to-eastshore'],
 ['level08-mainregion-candidate','eastshore-to-maingate'],
 ['level08-eastern-candidate','maingate-to-kra27'],
 ['level08-eastern-candidate','kra27-to-kra26'],
 ['level08-lower-floe-candidate','kra26-to-shore'],
 ['level08-mainland-candidate','easternshore-to-gap'],
 ['level08-steps-candidate','gap-to-first-island'],
];
const output='evidence/browser/'+label+'-'+tag+'-replay.json';
try{await fs.access(output);throw Error('Refuse to overwrite prior replay evidence');}catch(e){if(e.code!=='ENOENT')throw e;}
for(const [,section]of sections){try{await fs.access('evidence/browser/'+label+'-'+section+'-'+tag+'-continuous.json');throw Error('Refuse to overwrite prior section evidence');}catch(e){if(e.code!=='ENOENT')throw e;}}
const report={scope:'Ordinary checkpoint retry and trusted-key section reuse on the existing frozen browser. No state, storage or archive injection. All sections stop on their existing health/fall/timing guards.',started:new Date().toISOString(),before:status.last,sections:[],ended:false};
const save=()=>fs.writeFile(output,JSON.stringify(report,null,2)+'\n');await save();
for(const [file,section]of sections){
 const filename='evidence/browser/'+label+'-'+section+'-'+tag+'-continuous.json';
 const log='.local/reference/'+label+'/'+section+'-'+tag+'.log';
 const child=spawn(process.execPath,['tools/drive_continuous_playthrough.mjs',label,'tools/routes/'+file+'.json',section,tag],{stdio:['ignore','pipe','pipe']});
 let text='';child.stdout.on('data',d=>text+=d);child.stderr.on('data',d=>text+=d);
 const code=await new Promise((resolve,reject)=>{child.on('error',reject);child.on('exit',resolve);});await fs.writeFile(log,text);
 const observed=await fs.readFile(filename,'utf8').then(JSON.parse).catch(()=>null);
 const entry={section,filename,code,reason:observed?.reason,after:observed?.after,log};report.sections.push(entry);await save();console.log(JSON.stringify(entry));
 if(code!==0||observed?.reason!=='all observed targets reached'){report.reason='Stopped on observer failure';process.exitCode=1;break;}
}
report.ended=true;report.reason??='Reached the first island; corrected second takeoff remains unplayed';report.finished=new Date().toISOString();await save();
