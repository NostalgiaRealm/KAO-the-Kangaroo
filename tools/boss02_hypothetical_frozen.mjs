/** Explicitly hypothetical Boss2 study on archived D7 code. Never earned data. */
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import {spawnSync} from 'node:child_process';
const [mode='prepare', label='default', seedText='1',ticksText='500'] = process.argv.slice(2);
if (!['prepare','arena','fight'].includes(mode) || !/^[a-z0-9-]+$/.test(label))
  throw Error('Usage: boss02_hypothetical_frozen.mjs prepare|arena|fight label [seed] [ticks<=14000]');
const seed=Number(seedText);
if(!Number.isInteger(seed)||seed<0||seed>0xffffffff)throw Error('Invalid explicit RNG seed');
const maxTicks=Number(ticksText);
if(!Number.isInteger(maxTicks)||maxTicks<1||maxTicks>14000)throw Error('Invalid bounded tick budget');
const root=process.cwd(),bundle='index-D7-wt8RR.js',tag='D7-wt8RR';
const sha=bytes=>crypto.createHash('sha256').update(bytes).digest('hex');
const indexPath=path.join(root,`evidence/browser/${tag}-validation-index.json`);
const index=JSON.parse(fs.readFileSync(indexPath));
if(index.bundle!==bundle||index.sourceCoverage?.startsWith('Built runtime only'))throw Error('Archived source missing');
const identity=`hypothetical-boss02-${label}-${crypto.randomUUID()}`;
const workspace=path.join(root,'.local/reference',identity);fs.mkdirSync(workspace);
const productSources=[];
for(const row of index.files){
  if(!row.source.startsWith('src/'))continue;
  const source=path.resolve(root,row.archive),destination=path.resolve(workspace,row.source);
  if(!source.startsWith(root+'/')||!destination.startsWith(workspace+'/src/')||fs.lstatSync(source).isSymbolicLink())throw Error('Unsafe archive path');
  const bytes=fs.readFileSync(source);if(sha(bytes)!==row.sha256)throw Error('Archived source hash mismatch');
  fs.mkdirSync(path.dirname(destination),{recursive:true});fs.writeFileSync(destination,bytes);
  productSources.push({path:row.source,sha256:row.sha256});
}
if(!productSources.length)throw Error('No archived product source');
fs.mkdirSync(path.join(workspace,'tools'));
const toolSources=[];
for(const name of ['boss02_hypothetical.mjs','observed_boss02_candidate.mjs','observe_boss02.mjs']){
  const bytes=fs.readFileSync(path.join(root,'tools',name));
  fs.writeFileSync(path.join(workspace,'tools',name),bytes);toolSources.push({path:`tools/${name}`,sha256:sha(bytes)});
}
fs.symlinkSync(path.join(root,'node_modules'),path.join(workspace,'node_modules'),'dir');
fs.writeFileSync(path.join(workspace,'package.json'),'{"type":"module"}\n');
const assetRoot=path.join(root,`.local/reference/validated-${tag}-site/assets`);
const bundleRow=index.files.find(row=>row.source===`dist/assets/${bundle}`);
if(!bundleRow||sha(fs.readFileSync(path.join(assetRoot,bundle)))!==bundleRow.sha256)throw Error('Runtime bundle mismatch');
const manifest={scope:'Seeded authored-entry hypothetical Boss2 study. No observed or earned state. No browser, Wine, save writes or campaign completion claims.',
  workspace,bundle,seed,maxTicks,assetRoot,mode,productSources,toolSources,indexSha256:sha(fs.readFileSync(indexPath)),output:path.join(workspace,'result.json')};
const manifestPath=path.join(workspace,'manifest.json');fs.writeFileSync(manifestPath,JSON.stringify(manifest,null,2)+'\n');
if(mode==='prepare')console.log(JSON.stringify({manifest:manifestPath,workspace,executed:false}));
else{
  const result=spawnSync(process.execPath,['tools/boss02_hypothetical.mjs',manifestPath],{cwd:workspace,stdio:'inherit'});
  console.log(JSON.stringify({manifest:manifestPath,result:manifest.output,exitCode:result.status}));process.exitCode=result.status??1;
}
