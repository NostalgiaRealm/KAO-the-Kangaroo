/** PD025 isolated source-module WebGL fixture. This never builds or opens the
 * user's app/profile. Run only after final implementation review/authorization.
 * Usage: node tools/validate_proxy_display_gpu.mjs unique-evidence-tag [port]
 */
import fs from 'node:fs/promises';
import path from 'node:path';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {createServer} from 'vite';
import {chromium} from '@playwright/test';

const[tag,portText='4193']=process.argv.slice(2),port=Number(portText);
assert(/^[a-zA-Z0-9_-]+$/.test(tag??''),'Use a unique plain evidence tag');
assert(Number.isInteger(port)&&port>=1024&&port<=65535,'Invalid local port');
const output=`evidence/browser/${tag}.json`,screenshot=`evidence/browser/${tag}.png`,hash=bytes=>crypto.createHash('sha256').update(bytes).digest('hex');
for(const file of[output,screenshot])try{await fs.access(file);throw new Error('Evidence already exists: '+file);}catch(error){if(error.code!=='ENOENT')throw error;}
async function filesBelow(directory){const entries=await fs.readdir(directory,{withFileTypes:true});return(await Promise.all(entries.map(entry=>entry.isDirectory()?filesBelow(path.join(directory,entry.name)):path.join(directory,entry.name)))).flat().sort();}
const sourcePaths=await filesBelow('src');
const dependencies=['node_modules/three/package.json','node_modules/three/src/renderers/WebGLRenderer.js','node_modules/three/src/renderers/webgl/WebGLPrograms.js','node_modules/three/src/renderers/webgl/WebGLUniforms.js','node_modules/three/src/renderers/shaders/ShaderChunk/project_vertex.glsl.js','node_modules/three/src/renderers/shaders/ShaderLib/meshbasic.glsl.js'];
const referencePath='evidence/native/proxy-pose-arithmetic-original-20261026.json',referenceBytes=await fs.readFile(referencePath),reference=JSON.parse(referenceBytes);
for(const[file,expected]of Object.entries(reference.inputs))assert.equal(hash(await fs.readFile(file)),expected,file);
const fixturePaths=['tools/proxy-display-gpu-fixture.js','tools/validate_proxy_display_gpu.mjs',referencePath,...reference.cases.slice(0,4).map(c=>c.modelPath)];
const captureHashes=async files=>Object.fromEntries(await Promise.all([...new Set(files)].map(async file=>[file,hash(await fs.readFile(file))])));
const before=await captureHashes([...sourcePaths,...dependencies,...fixturePaths]);
const report={schema:1,scope:'Fresh isolated Chromium profile; actual product source modules through a private local Vite server, not a production bundle or game session. Retained original world vertices provide reference geometry; no original projected/pixel correspondence or live gameplay claim. No build, Wine, campaign, user session, scene replacement or save manipulation.',port,sourceBefore:before,reference:{path:referencePath,sha256:hash(referenceBytes),verifiedInputEntries:Object.keys(reference.inputs).length},errors:[],consoleErrors:[],httpFailures:[],requestFailures:[],responses:[],cleanup:{}};
let server,browser,page;
try{
 server=await createServer({configFile:false,appType:'custom',optimizeDeps:{noDiscovery:true,include:[]},server:{host:'127.0.0.1',port,strictPort:true,watch:null},plugins:[{name:'pd025-isolated-fixture',configureServer(s){s.middlewares.use((req,res,next)=>{
  if(req.url==='/__proxy_display_fixture'){res.setHeader('Content-Type','text/html');res.end('<!doctype html><meta charset="utf-8"><title>Proxy display input — isolated comparison</title><link rel="icon" href="data:,"><style>body{font:14px system-ui;background:#20252b;color:#eee;margin:18px}h1{font-size:22px}h2{font-size:15px}.cards{display:grid;grid-template-columns:repeat(3,minmax(320px,1fr));gap:12px}section{background:#303841;padding:12px}.pair{display:flex;gap:8px;align-items:center}canvas{max-width:47%;height:auto;image-rendering:pixelated}p{font-size:12px}#status{white-space:pre-wrap}</style><h1>Proxy world input — isolated GPU comparison</h1><p>Actual product adapter / retained world-reference geometry. Synthetic guard cases are labeled; these are not original-driver screenshots.</p><pre id="status">Preparing component checks…</pre>');}else next();
 });}}]});
 await server.listen();
 browser=await chromium.launch({executablePath:process.env.CHROMIUM_PATH||'/usr/bin/chromium-browser',headless:true,args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
 report.browserVersion=browser.version();page=await browser.newPage({viewport:{width:1160,height:980}});
 page.on('pageerror',e=>report.errors.push(String(e.stack||e)));page.on('console',m=>{if(m.type()==='error')report.consoleErrors.push(m.text());});
 page.on('response',r=>{const row={url:r.url(),status:r.status(),resourceType:r.request().resourceType()};report.responses.push(row);if(row.status>=400)report.httpFailures.push(row);});
 page.on('requestfailed',r=>report.requestFailures.push({url:r.url(),resourceType:r.resourceType(),failure:r.failure()}));
 await page.goto(`http://127.0.0.1:${port}/__proxy_display_fixture`);
 report.storageBefore=await page.evaluate(()=>({...localStorage}));assert.deepEqual(report.storageBefore,{});
 report.result=await page.evaluate(async()=>{try{return await(await import('/tools/proxy-display-gpu-fixture.js')).runProxyDisplayGpuFixture();}catch(error){return{passed:false,failure:String(error.stack||error)};}});
 await page.evaluate(result=>{document.querySelector('#status').textContent=`${result.passed?'PASS':'FAIL'} — ${result.records?.length??0} focused cases${result.failure?'\n'+result.failure:''}`;},report.result);
 await page.screenshot({path:screenshot,fullPage:true});report.screenshot={path:screenshot,sha256:hash(await fs.readFile(screenshot))};
 report.storageAfter=await page.evaluate(()=>({...localStorage}));assert.deepEqual(report.storageAfter,report.storageBefore);
 report.sourceAfter=await captureHashes(Object.keys(before));assert.deepEqual(report.sourceAfter,before,'Source/dependency/evidence changed during fixture');
 report.sourceStable=true;assert.equal(report.result.passed,true,report.result.failure||'A GPU acceptance case failed');
 for(const key of['errors','consoleErrors','httpFailures','requestFailures'])assert.deepEqual(report[key],[],key);
 report.passed=true;
}catch(error){report.passed=false;report.failure=String(error.stack||error);process.exitCode=1;}
finally{
 const failed=(stage,error)=>{report.cleanup[stage+'Error']=String(error.stack||error);report.passed=false;process.exitCode=1;};
 if(browser)try{await browser.close();report.cleanup.browserClosed=!browser.isConnected();}catch(error){failed('browser',error);}
 if(server)try{await server.close();report.cleanup.serverClosed=!server.httpServer?.listening;}catch(error){failed('server',error);}
 report.toolSha256=hash(await fs.readFile(new URL(import.meta.url)));
 await fs.writeFile(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
 console.log(JSON.stringify({output,passed:report.passed,cases:report.result?.records?.length,failedCases:report.result?.records?.filter(r=>!r.passed).map(r=>r.name),failure:report.failure,cleanup:report.cleanup}));
}
