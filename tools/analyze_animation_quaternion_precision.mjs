import fs from 'node:fs';
import crypto from 'node:crypto';
const [input, output] = process.argv.slice(2);
if (!input || !output) throw new Error('Expected input and exclusive output paths');
const sha = path => crypto.createHash('sha256').update(fs.readFileSync(path)).digest('hex');
const data = JSON.parse(fs.readFileSync(input)), f = Math.fround;
for (const file of data.inputs) if (sha(file.path) !== file.sha256) throw new Error(`Input changed: ${file.path}`);
const sineBytes = fs.readFileSync('evidence/reference/native-sine-table.bin');
const sine = Array.from({length:10240}, (_,i)=>sineBytes.readFloatLE(i*4));
const sineMismatches = sine.flatMap((v,i)=>{
  const expected = i%2048===0?[0,1,0,-1][i/2048%4]:f(Math.sin((i%8192)*.0007669904152862728));
  return v === expected ? [] : [i];
});
function packed(key) {
  const ix=((-key[2])&65535)>>>4,iy=key[3]>>>4,iz=((-key[4])&65535)>>>4;
  const sx=sine[ix],cx=sine[ix+2048],sy=sine[iy],cy=sine[iy+2048],sz=sine[iz],cz=sine[iz+2048];
  const cc=f(cx*cz),sc=f(sx*cz),cs=f(cx*sz),ss=f(sx*sz);
  return [f(f(cy*sc)-f(sy*cs)),-f(f(sy*cc)+f(cy*ss)),f(f(cy*cs)-f(sy*sc)),f(f(cy*cc)+f(sy*ss))];
}
function slerp(a,b,t) {
  t=f(t);
  //49840e..428: X product, Z product, then Y, then W. Every ordinary
  //x87 arithmetic instruction rounds at PC24; FSIN/FPATAN retain precision.
  let dot=f(f(f(f(a[0]*b[0])+f(a[2]*b[2]))+f(a[1]*b[1]))+f(a[3]*b[3]));
  const negative=dot<0;if(negative)dot=-dot;
  let left=f(1-t),right=t;
  if(f(1-dot)>.00001){
    const angle=Math.atan2(f(Math.sqrt(f(f(1-dot)*f(1+dot)))),dot),divisor=Math.sin(angle);
    left=f(Math.sin(f(f(1-t)*angle))/divisor);right=f(Math.sin(f(t*angle))/divisor);
  }
  if(negative)right=-right;
  const q=a.map((v,i)=>f(f(v*left)+f(b[i]*right)));
  //4984f4..512: Y²+Z², then W², then X². Multiply by one rounded
  //reciprocal; per-component division is not the original instruction path.
  const norm=f(Math.sqrt(f(f(f(f(q[1]*q[1])+f(q[2]*q[2]))+f(q[3]*q[3]))+f(q[0]*q[0]))));
  if(norm>0){const reciprocal=f(1/norm);return q.map(v=>f(v*reciprocal));}
  return q;
}
const compare=(rows,fn)=>({cases:rows.length,mismatches:rows.flatMap((r,i)=>{const candidate=fn(r);return candidate.every((v,j)=>v===r.native[j])?[]:[{index:i,candidate,native:r.native}];})});
const report={schema:1,scope:'Diagnostic source-operation formulas only. No product edit, complete pose/camera validation or visible-impact claim.',inputs:[{path:input,sha256:sha(input)},{path:'tools/analyze_animation_quaternion_precision.mjs',sha256:sha('tools/analyze_animation_quaternion_precision.mjs')},{path:'evidence/reference/native-sine-table.bin',sha256:sha('evidence/reference/native-sine-table.bin')}],sine:{entries:10240,mismatches:sineMismatches},packedKeys:compare(data.keyCases,r=>packed(r.key)),slerp:compare(data.slerpCases,r=>slerp(r.a,r.b,r.t)),proposedScope:['Round the remaining packed-key products before the final sum/subtraction in keyQuaternion.','Preserve native dot and squared-norm accumulation order, PC24 arithmetic, CRT acos product/sqrt/atan2, rounded weights, and one rounded reciprocal normalization in nativeSlerp.','Keep sine table construction, packed angle quantization, pose/frame selection, translation/group interpolation, quaternion-to-matrix construction, per-part overrides, geometry and camera untouched.'],limits:['Equal-input components are exact only for the reported samples; no claim about all JavaScript engines or every transcendental input.','Whole-model pose still has other arithmetic boundaries outside this scope.','Observed current differences are small numerical differences; no rendered pixel or gameplay outcome change has been established.']};
if(sineMismatches.length||report.packedKeys.mismatches.length||report.slerp.mismatches.length)throw new Error('Diagnostic formula mismatch');
fs.writeFileSync(output,`${JSON.stringify(report,null,2)}\n`,{flag:'wx'});
console.log(JSON.stringify({output,sineEntries:10240,packedKeys:report.packedKeys,slerp:report.slerp}));
