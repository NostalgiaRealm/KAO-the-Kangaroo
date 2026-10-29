/** Local fixture/capture export only. No browser launch, game input or save access. */
import fs from 'node:fs/promises';
import path from 'node:path';
import {fileURLToPath} from 'node:url';
import {createHash} from 'node:crypto';
import {createServer} from 'vite';

const root=fileURLToPath(new URL('../',import.meta.url)),origin='http://127.0.0.1:4173',userOrigin='http://127.0.0.1:5173';
const directory=path.join(root,'evidence/browser/portal-ring-gpu-20261026'),reserved=new Set(),names=['front-before','front-fixed','back-before','back-fixed','back-half-alpha','back-zero-alpha'];
const routes=new Map([
 ['/__portal-ring-evidence',{name:'fixture',origin,limit:1024*1024,pngName:'contact-sheet-corrected.png',jsonName:'result-corrected.json'}],
 ['/__portal-ring-current-before',{name:'before',origin:userOrigin,limit:4*1024*1024,pngName:'user-before.png',jsonName:'user-before.json'}],
 ['/__portal-ring-current-after',{name:'after',origin:userOrigin,limit:4*1024*1024,pngName:'user-after.png',jsonName:'user-after.json'}],
]);
const digest=bytes=>createHash('sha256').update(bytes).digest('hex');
async function evidenceDirectory(){try{await fs.mkdir(directory);}catch(error){if(error.code!=='EEXIST')throw error;const stat=await fs.lstat(directory);if(!stat.isDirectory()||stat.isSymbolicLink())throw Error('Fixed evidence directory is not an ordinary directory');}}
async function writeExclusive(route,png,stored){
 await evidenceDirectory();const pngPath=path.join(directory,route.pngName),jsonPath=path.join(directory,route.jsonName);
 for(const file of[pngPath,jsonPath]){try{await fs.lstat(file);const error=Error('Fixed evidence file already exists');error.code='EEXIST';throw error;}catch(error){if(error.code!=='ENOENT')throw error;}}
 const json=JSON.stringify(stored,null,2)+'\n';await fs.writeFile(pngPath,png,{flag:'wx'});await fs.writeFile(jsonPath,json,{flag:'wx'});
 return{json:jsonPath,png:pngPath,jsonSha256:digest(json),pngSha256:digest(png)};
}
function decodePNG(value,route){
 if(typeof value!=='string')throw Error('Expected PNG base64 string');const base64=value.replace(/^data:image\/png;base64,/,'');if(!/^[A-Za-z0-9+/]+={0,2}$/.test(base64))throw Error('Invalid PNG base64');
 const png=Buffer.from(base64,'base64');if(png.length<33||png.length>route.limit||!png.subarray(0,8).equals(Buffer.from([137,80,78,71,13,10,26,10]))||png.toString('ascii',12,16)!=='IHDR')throw Error('Invalid PNG signature');
 const width=png.readUInt32BE(16),height=png.readUInt32BE(20);if(!width||!height||width>8192||height>8192||(route.name==='fixture'&&(width!==768||height!==584)))throw Error('Invalid PNG dimensions');return{png,width,height};
}
const server=await createServer({root,base:'/',server:{host:'127.0.0.1',port:4173,strictPort:true},plugins:[{name:'portal-ring-fixed-evidence',configureServer(vite){
 vite.middlewares.use((request,response,next)=>{
  const route=routes.get(request.url?.split('?')[0]);if(!route)return next();
  response.setHeader('Content-Type','application/json');const reply=(status,data)=>{response.statusCode=status;response.end(JSON.stringify(data));};
  if(request.headers.origin!==route.origin||request.headers.host!=='127.0.0.1:4173')return reply(403,{error:'Unexpected capture origin'});
  if(route.origin===userOrigin){response.setHeader('Access-Control-Allow-Origin',userOrigin);response.setHeader('Vary','Origin');}
  if(request.method==='OPTIONS'&&route.origin===userOrigin){if(request.headers['access-control-request-method']!=='POST')return reply(405,{error:'Only POST preflight is accepted'});response.setHeader('Access-Control-Allow-Methods','POST');response.setHeader('Access-Control-Allow-Headers','Content-Type');response.statusCode=204;return response.end();}
  if(request.method!=='POST')return reply(405,{error:'Only capture POST is accepted'});
  if(request.headers['content-type']?.split(';')[0]!=='application/json')return reply(415,{error:'Expected application/json'});
  if(reserved.has(route.name))return reply(409,{error:'Fixed evidence destination already reserved'});
  (async()=>{
   let bytes=0;const chunks=[];for await(const chunk of request){bytes+=chunk.length;if(bytes>route.limit)throw Error('Capture body exceeds'+route.limit+'bytes');chunks.push(chunk);}
   const payload=JSON.parse(Buffer.concat(chunks).toString('utf8'));if(!payload||typeof payload!=='object'||Array.isArray(payload))throw Error('Invalid capture payload');
   const expected=route.name==='fixture'?['report','png']:['observation','png'];if(Object.keys(payload).some(key=>!expected.includes(key)))throw Error('Unexpected capture fields');
   const record=route.name==='fixture'?payload.report:payload.observation;if(!record||typeof record!=='object'||Array.isArray(record))throw Error('Expected report/observation object');
   if(route.name==='fixture'&&(!record.scope?.startsWith('Isolated GPU check of current Vite source.')||!Array.isArray(record.rows)||record.rows.length>6||record.rows.some((row,index)=>row.name!==names[index])))throw Error('Unexpected fixture report');
   const {png,width,height}=decodePNG(payload.png,route);if(reserved.has(route.name))return reply(409,{error:'Evidence already reserved'});reserved.add(route.name);
   let stored;if(route.name==='fixture'){
    const sources=['src/scene.js','src/teleport-visuals.js','src/model-draw.js','src/model-lighting.js','src/native-additive.js','src/render-passes.js','src/particle-render-order.js','tools/portal-ring-two-sided-fixture.html','tools/portal-ring-two-sided-fixture.js','tools/serve_portal_ring_fixture.mjs','public/assets/models/particle/ring/ring.msh.json','public/assets/images/particle/ring/ring.bmp.png'],sourceSha256={};for(const name of sources)sourceSha256[name]=digest(await fs.readFile(path.join(root,name)));
    stored={...record,export:{origin:route.origin,sourceSha256,pngSha256:digest(png),scope:'Exclusive local fixture export; current source hashes do not imply frozen bundle runtime validation.'}};
   }else stored={scope:'Root-supplied read-only screenshot and observation of the user tab; this endpoint performs no browser interaction or game/save writes.',phase:route.name,observation:record,export:{origin:route.origin,width,height,pngSha256:digest(png)}};
   const receipt=await writeExclusive(route,png,stored);console.log(JSON.stringify({portalRingEvidence:receipt,phase:route.name,passed:stored.passed}));reply(201,receipt);
  })().catch(error=>reply(error.code==='EEXIST'?409:400,{error:error.message}));
 });
}}]});
await server.listen();console.log(origin+'/tools/portal-ring-two-sided-fixture.html');
for(const signal of['SIGINT','SIGTERM'])process.once(signal,async()=>{await server.close();process.exit(0);});
