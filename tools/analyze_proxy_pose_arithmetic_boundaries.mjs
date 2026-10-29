/** Diagnostic only: compare local and composed pose stages with captured original instructions. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {Object3D} from 'three';
import {poseBlendedModel,keyQuaternion,nativeSlerp,vertexGroupIndex} from '../src/animation.js';
import {nativeSupportMultiply,nativeSupportPlacement,nativeSupportModelExchange} from '../src/game/player-support.js';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';
import {NativeProxyCollision} from '../src/proxy-collision.js';
const [input,output]=process.argv.slice(2);if(!input||!output)throw Error('Expected input and exclusive output paths');
const hash=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex'),r=JSON.parse(fs.readFileSync(input)),f=Math.fround,mul=(a,b)=>f(a*b),lerp=(a,b,t)=>f(f(f(b-a)*t)+a);
for(const[p,h]of Object.entries(r.inputs))assert.equal(hash(p),h,p);
const indices=[0,1,2,4,5,6,8,9,10,12,13,14];
function quatMatrix([x,y,z,w]){const xx=f(x+x),yy=f(y+y),zz=f(z+z),xxx=mul(xx,x),yyy=mul(yy,y),zzz=mul(zz,z),xy=mul(yy,x),zw=mul(zz,w),yw=mul(yy,w),xz=mul(zz,x),yz=mul(zz,y),xw=mul(xx,w);return[f(1-f(zzz+yyy)),f(xy-zw),f(yw+xz),0,f(zw+xy),f(1-f(zzz+xxx)),f(yz-xw),0,f(xz-yw),f(xw+yz),f(1-f(yyy+xxx)),0,0,0,0,1];}
function currentQuatMatrix([x,y,z,w]){return [1-2*(y*y+z*z),2*(x*y-z*w),2*(x*z+y*w),0,2*(x*y+z*w),1-2*(x*x+z*z),2*(y*z-x*w),0,2*(x*z-y*w),2*(y*z+x*w),1-2*(x*x+y*y),0,0,0,0,1].map(f);}
//494e60's actual instruction order is X,Y,Z for outputX and Z,Y,X for Y/Z.
const point=(m,p)=>[0,1,2].map(c=>f(f(f(mul(m[c],p[0])+mul(m[4+c],p[1]))+mul(m[8+c],p[2]))+m[12+c]));
const exactPoint=(m,p)=>[point(m,p)[0],...[1,2].map(c=>f(f(f(mul(m[8+c],p[2])+mul(m[4+c],p[1]))+mul(m[c],p[0]))+m[12+c]))];
const diff=(a,b)=>{const ds=a.flat(Infinity).map((v,i)=>Math.abs(v-b.flat(Infinity)[i]));return{different:ds.filter(Boolean).length,max:Math.max(0,...ds)};};
let objects=0,matrixComponents=0,vertices=0;const results=[];
for(const c of r.cases){
 const data=JSON.parse(fs.readFileSync(c.modelPath));if(c.controlledInput?.sourceReversalToggle)data.motions[c.motion].keys[c.frame][0][1]^=128;const sel=c.selected,source=data.motions[sel.sourceMotion],target=data.motions[sel.targetMotion],a=source.keys[sel.sourceFrame],b=source.keys[(sel.sourceFrame+1)%source.frameCount],d=target.keys[sel.targetFrame],e=target.keys[(sel.targetFrame+1)%target.frameCount];
 const qTrace=c.arithmeticTrace.filter(t=>t.function==='004980a0'),tTrace=c.arithmeticTrace.filter(t=>t.function==='0042cef0'),vTrace=c.arithmeticTrace.filter(t=>t.function==='00494e60'),matTrace=c.arithmeticTrace.filter(t=>t.function==='0042cbd0'),owner=nativeSupportPlacement(c.placement),global=nativeSupportMultiply(nativeSupportModelExchange,owner);
 assert.equal(diff(indices.map(i=>global[i]),indices.map(i=>matTrace[0].output[i])).different,0,'owner composition');
 let ti=-1,currentMatrixErrors=[],translationErrors=[],shapeErrors=[],qErrors=[],localCorrected=[],combined=[];
 for(let oi=0;oi<data.objects.length;oi++){
  const obj=data.objects[oi];if(!obj.vertexCount)continue;ti++;objects++;
  const q=nativeSlerp(nativeSlerp(keyQuaternion(a[oi]),keyQuaternion(b[oi]),0),nativeSlerp(keyQuaternion(d[oi]),keyQuaternion(e[oi]),0),sel.weight),m=quatMatrix(q);
  qErrors.push(...q.map((v,j)=>v-qTrace[ti].quaternion[j]));
  const cm=currentQuatMatrix(q);currentMatrixErrors.push(...indices.slice(0,9).map(i=>cm[i]-qTrace[ti].output[i]));
  assert.equal(diff(indices.map(i=>m[i]),indices.map(i=>qTrace[ti].output[i])).different,0,'4980a0');matrixComponents+=12;
  if(a[oi][1]&128)for(const i of indices.slice(0,9))m[i]=-m[i];
  for(let j=0;j<3;j++){const n=lerp(lerp(a[oi][j+5],b[oi][j+5],0),lerp(d[oi][j+5],e[oi][j+5],0),sel.weight);m[j+12]=n;translationErrors.push((a[oi][j+5]+(d[oi][j+5]-a[oi][j+5])*sel.weight)-tTrace[ti].translation[j]);}
  assert.equal(diff(m.slice(12,15),tTrace[ti].translation).different,0,'411d70 translation');
  const world=nativeSupportMultiply(m,global);assert.equal(diff(indices.map(i=>world[i]),indices.map(i=>vTrace[ti].matrix[i])).different,0,'42cbd0');
  const ga=obj.groups[vertexGroupIndex(a[oi])],gc=obj.groups[vertexGroupIndex(d[oi])];
  for(let vi=0;vi<obj.vertexCount;vi++){
   const shape=ga[vi].map((n,j)=>lerp(n,gc[vi][j],sel.weight));shapeErrors.push(...shape.map((n,j)=>n-vTrace[ti].inputVertices[vi][j]));
   const local=exactPoint(m,shape),final=exactPoint(world,shape),actualOriginal=vTrace[ti].output.slice(vi*4,vi*4+3);assert.equal(diff(final,actualOriginal).different,0,'494e60');
   localCorrected.push(local[0],local[2],-local[1]);combined.push(final[0],final[1],-final[2]);vertices++;
  }
 }
 assert.equal(qErrors.filter(Boolean).length,0,'PD014 quaternion');assert.equal(shapeErrors.filter(Boolean).length,0,'source shape');
 const p=c.placement,obj=new Object3D();obj.position.fromArray(p.position);obj.scale.setScalar(p.scale);applyNativeProxyRotation(obj,p.rotationRaw);obj.updateMatrixWorld(true);const collision=new NativeProxyCollision(data,p),current=new Float32Array(data.mesh.sourcePositions.length);poseBlendedModel(data,source,sel.sourceFrame,target,sel.targetFrame,sel.weight,current);
 const native=c.nativeWorldVertices.flatMap(v=>[v[0],v[1],-v[2]]);collision.update(current,obj.matrixWorld);const baseline=diff(Array.from(collision.part.positions),native);collision.update(localCorrected,obj.matrixWorld);const localOnly=diff(Array.from(collision.part.positions),native);
 const localDelta=diff(Array.from(current),localCorrected),stageOnly=[];for(let ti=0;ti<vTrace.length;ti++){const m=tTrace[ti].output,global=matTrace[0].output;for(const shape of vTrace[ti].inputVertices){const l=exactPoint(m,shape),w=exactPoint(global,l);stageOnly.push(w[0],w[1],-w[2]);}}
 results.push({scene:c.scene,name:c.name,frame:c.frame,quarter:c.quarter,reverse:c.reverse,paused:c.paused,currentMatrix:{different:currentMatrixErrors.filter(Boolean).length,max:Math.max(0,...currentMatrixErrors.map(Math.abs))},currentTranslation:{different:translationErrors.filter(Boolean).length,max:Math.max(0,...translationErrors.map(Math.abs))},localOutputDelta:localDelta,currentWorld:baseline,correctLocalThenExistingWorld:localOnly,exactLocalThenExactWorldSeparately:diff(stageOnly,native),composedExactWorld:diff(combined,native)});
}
const paths=[input,'tools/analyze_proxy_pose_arithmetic_boundaries.mjs','src/animation.js','src/proxy-transform.js','src/proxy-collision.js','src/game/player-support.js'];
const report={schema:1,scope:'PD016 read-only arithmetic diagnosis. Native callback input/call/return captures supply independent expected matrices/shape/vertices; candidate arithmetic lives only in this tool.',counts:{cases:r.cases.length,objects,matrixComponents,vertices},verified:{existingQuaternionMatches:true,correctedQuaternionMatrixMatches:true,correctedTranslationMatches:true,shapeMatches:true,ownerAndWorldCompositionMatches:true,correctedComposedWorldMatches:true},results,files:Object.fromEntries(paths.map(p=>[p,hash(p)])),limitations:['Original samples use integer selected source/target frames; arbitrary fractional film/hero paths are not validated here.','Candidate complete world pose uses original type6 placement and combines owner matrix before vertex application; merely rounding local pose does not remove all world residuals.','No camera, projected rendering, GPU pixels, vehicle poses or live gameplay checked.','No product source edited.','Supplemental controlled flag/source-reversal cases are distinguished from unmodified shipped states. Source and target motion are taken from the original capture, including flag-clear target motion0.']};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});console.log(JSON.stringify({output,counts:report.counts,results}));
