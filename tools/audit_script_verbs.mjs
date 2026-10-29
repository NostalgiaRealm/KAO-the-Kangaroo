/** Read-only shipped Windows script/registry audit; does not execute handlers. */
import fs from'node:fs';import{NativeEvents}from'../src/game/events.js';
const registry=JSON.parse(fs.readFileSync('evidence/native/script-functions.json')),rows=new Map(),references=[],diagnostics=[],unknown=[],files=[];
function* worlds(base='decoded/world',name=''){for(const entry of fs.readdirSync(base,{withFileTypes:true})){if(!entry.isDirectory())continue;const path=`${base}/${entry.name}`,world=name?`${name}/${entry.name}`:entry.name;yield{base:path,world};yield*worlds(path,world);}}
for(const{world,base}of worlds()){
 const read=name=>{const file=`${base}/${name}`;if(!fs.existsSync(file))return'';files.push(file);return fs.readFileSync(file,'utf8');};
 const events=new NativeEvents(read('prog_ini.def'),read('prog_run.def'));diagnostics.push(...events.diagnostics.map(d=>({world,...d})));
 for(const program of[events.initial,events.running])for(const rule of program.rules)for(const[kind,commands]of[['conditions',rule.conditions],['actions',rule.actions],['actions',rule.otherwise]])for(const command of commands){
  const prefix=command.object?.slice(0,2)||'s_',key=`${prefix}.${command.method}`,native=registry[kind].find(r=>r.targetPrefix===prefix&&r.name.toLowerCase()===command.method);
  const call={world,source:rule.source,line:rule.line,mask:rule.mask,...command};if(!native)unknown.push({kind,...call});
  if(!rows.has(key))rows.set(key,{prefix,method:command.method,kind,count:0,nativeHandler:native?'0x'+native.handler.toString(16):null,nativeArgumentTypes:native?.arguments,calls:[]});const row=rows.get(key);row.count++;row.calls.push(call);
  for(const[argIndex,arg]of command.args.entries())if(arg?.reference)references.push({...call,argIndex,reference:arg.reference,nativeType:native?.arguments[argIndex]});
 }
}
const verbs=[...rows.values()].sort((a,b)=>(a.prefix+a.method).localeCompare(b.prefix+b.method));
const booleanRegistry=[...registry.conditions,...registry.actions].filter(r=>r.targetType===4||r.arguments.includes(4)).map(r=>({prefix:r.targetPrefix,method:r.name,address:'0x'+r.handler.toString(16),argumentTypes:r.arguments,calls:rows.get(`${r.targetPrefix}.${r.name.toLowerCase()}`)?.count||0}));
const output={scope:'All decoded world prog_ini/prog_run programs parsed together per world with macros, Windows suffix filtering and all difficulty masks. Registry membership and typed-reference inventory only; no claim that every resolved scene object or handler behavior is verified.',files:files.length,nonemptyPrograms:files.filter(p=>fs.readFileSync(p,'utf8').trim()).length,verbs,booleanRegistry,references,diagnostics,unknown};
fs.writeFileSync('evidence/native/shipped-script-verb-audit.json',JSON.stringify(output,null,2)+'\n');console.log(JSON.stringify({files:output.files,nonemptyPrograms:output.nonemptyPrograms,verbs:verbs.length,booleanRegistry,referenceCount:references.length,diagnostics,unknown},null,2));
