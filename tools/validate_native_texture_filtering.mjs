import fs from 'node:fs/promises';
import {createHash} from 'node:crypto';
import {createServer} from 'vite';
import {chromium} from '@playwright/test';
const label=process.argv[2]||'PD004-PD005-texture-webgl-20261026';
if(!/^[a-zA-Z0-9_-]+$/.test(label))throw new Error('Use a plain evidence label');
const output=`evidence/browser/${label}`,hash=bytes=>createHash('sha256').update(bytes).digest('hex');
for(const extension of['json','png'])try{await fs.access(`${output}.${extension}`);throw new Error(`Evidence already exists: ${output}.${extension}`);}catch(error){if(error.code!=='ENOENT')throw error;}
const files=['src/native-texture.js','src/model-lighting.js','src/scene.js','src/sky.js','src/moon-sky.js','src/sea-visuals.js','src/procedural-texture.js','src/bonus-visuals.js','tools/native-texture-gpu-fixture.js'];
const hashes=async()=>Object.fromEntries(await Promise.all(files.map(async path=>[path,hash(await fs.readFile(path))]))),before=await hashes();
const server=await createServer({appType:'custom',server:{host:'127.0.0.1',port:0},plugins:[{name:'native-texture-fixture',configureServer(s){s.middlewares.use((req,res,next)=>{
 if(req.url==='/__native_texture_fixture'){res.setHeader('Content-Type','text/html');res.end('<!doctype html><meta charset="utf-8"><title>Native texture component sampling</title><style>body{background:#20242b;color:#eee;font:14px sans-serif;margin:20px}.cards{display:grid;grid-template-columns:repeat(4,240px);gap:12px}.card{background:#303741;padding:12px;min-height:150px}.card canvas{width:96px;height:96px;image-rendering:pixelated;display:block;margin:8px 0}h1{font-size:22px}</style><h1>Single-level texture sampling — controlled GPU probes</h1>');}else if(req.url==='/favicon.ico'){res.statusCode=204;res.end();}else next();});}}]});
let browser;
try{
 await server.listen();browser=await chromium.launch({headless:true,executablePath:process.env.CHROMIUM_PATH||'/usr/bin/chromium-browser',args:['--no-sandbox','--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
 const page=await browser.newPage({viewport:{width:1060,height:1120}}),errors=[];page.on('pageerror',error=>errors.push(error.message));page.on('console',m=>{if(m.type()==='error')errors.push(m.text());});
 await page.goto(`http://127.0.0.1:${server.httpServer.address().port}/__native_texture_fixture`);
 const result=await page.evaluate(async()=>{try{return await(await import('/tools/native-texture-gpu-fixture.js')).runNativeTextureFixture();}catch(error){return{passed:false,failure:error.stack};}});
 result.errors=errors;result.sourceBefore=before;result.sourceAfter=await hashes();result.sourceStable=Object.keys(before).every(p=>before[p]===result.sourceAfter[p]);
 result.originalArtSha256=hash(await fs.readFile('public/assets/images/particle/ring/texture.bmp.png'));
 await page.screenshot({path:`${output}.png`,fullPage:true});await fs.writeFile(`${output}.json`,JSON.stringify(result,null,2)+'\n',{flag:'wx'});
 console.log(JSON.stringify({output,passed:result.passed,records:result.records?.length,errors,sourceStable:result.sourceStable,failure:result.failure,failedCases:result.records?.filter(r=>!r.passed)},null,2));
 if(!result.passed||errors.length||!result.sourceStable)process.exitCode=1;
}finally{await browser?.close();await server.close();}
