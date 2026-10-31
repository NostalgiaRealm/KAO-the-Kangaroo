const fs=require('fs');const [a,b]=process.argv.slice(2).map(f=>JSON.parse(fs.readFileSync(f)));
const mb=new Map(b.rows.map(r=>[r.tick,r]));let common=0,diff=null,fields={};
for(const r of a.rows){const o=mb.get(r.tick);if(!o)continue;common++;for(const k of ['p','h','c','a','cam','act']){if(JSON.stringify(r[k])!==JSON.stringify(o[k])){fields[k]=(fields[k]||0)+1;if(!diff)diff={tick:r.tick,k,a:JSON.stringify(r[k]).slice(0,160),b:JSON.stringify(o[k]).slice(0,160)};}}}
console.log('press',a.pressed,b.pressed,'commonTicks',common,'mismatches',JSON.stringify(fields),diff?JSON.stringify(diff):'identical');
