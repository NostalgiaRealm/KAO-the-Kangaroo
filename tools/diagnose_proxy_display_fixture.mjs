/** Read-only, CPU-only explanation of the retained PD025 GPU fixture b.
 * Reuses recorded local/world arrays; no animation kernel, native code,
 * renderer, browser or product edit is executed here. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {Object3D,Scene,Vector3,Box3,PerspectiveCamera} from 'three';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';
import {applyNativeProjection} from '../src/projection.js';
import {nativeWorldModelPasses} from '../src/world-render-order.js';
import {nativeModelCommandGroups,nativeModelCommandState} from '../src/model-draw.js';

const output=process.argv[2];assert(output,'Expected exclusive new output path');
const sha=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex');
const originalPath='evidence/native/proxy-pose-arithmetic-original-20261026.json',diagnosticPath='evidence/native/proxy-display-producer-comparison-20261026.json';
const original=JSON.parse(fs.readFileSync(originalPath)),diagnostic=JSON.parse(fs.readFileSync(diagnosticPath));
const c=original.cases[0],stored=diagnostic.results[0];
assert.equal(c.name,stored.name);assert.equal(c.frame,stored.frame);assert.equal(c.quarter,stored.quarter);
const world=c.nativeWorldVertices.flatMap(v=>[v[0],v[1],-v[2]]);assert.deepEqual(world,stored.nativePreparedWorld);
const model=JSON.parse(fs.readFileSync(c.modelPath));
function placed(){const m=new Object3D();m.position.fromArray(c.placement.position);m.scale.setScalar(c.placement.scale);applyNativeProxyRotation(m,c.placement.rotationRaw);return m;}
const owner=placed();owner.updateMatrixWorld(true);const before=owner.matrixWorld.toArray();new Scene().add(owner);owner.updateWorldMatrix(true,false);const after=owner.matrixWorld.toArray();
const encode=n=>({value:n,negativeZero:Object.is(n,-0)});
const matrixDifferences=before.flatMap((value,index)=>Object.is(value,after[index])?[]:[{index,before:encode(value),after:encode(after[index]),numericallyEqual:value===after[index]}]);
assert(matrixDifferences.length>0&&matrixDifferences.every(row=>row.numericallyEqual));
const groups=nativeModelCommandGroups(model);
const passes=alpha=>nativeWorldModelPasses('proxy',alpha,{hasAlpha:groups.some(group=>group.alpha<255)}).map(pass=>({...pass,acceptedGroups:groups.filter(group=>nativeModelCommandState(group,pass.actorAlpha,{passMask:pass.passMask}).visible).length}));
const owner255=passes(255),owner128=passes(128);assert(owner255.reduce((n,p)=>n+p.acceptedGroups,0)>0);assert.equal(owner128.reduce((n,p)=>n+p.acceptedGroups,0),0);
const box=new Box3().setFromArray(world),center=box.getCenter(new Vector3()),radius=box.getSize(new Vector3()).length()/2;
const camera=new PerspectiveCamera(50,4/3,.1,20000);camera.position.copy(center).add(new Vector3(.25,.65,1).normalize().multiplyScalar(radius*3.5));camera.lookAt(center);camera.updateMatrixWorld(true);applyNativeProjection(camera,0,4/3);
const borrower=placed();borrower.position.x+=box.getSize(new Vector3()).length()*.65;borrower.updateMatrixWorld(true);
function projected(values){const rows=[];for(let i=0;i<values.length;i+=3)rows.push(new Vector3(...values.slice(i,i+3)).applyMatrix4(borrower.matrixWorld).project(camera).toArray());return{vertices:rows.length,insideClipVertices:rows.filter(p=>p.every(n=>Math.abs(n)<=1)).length,min:[0,1,2].map(a=>Math.min(...rows.map(p=>p[a]))),max:[0,1,2].map(a=>Math.max(...rows.map(p=>p[a])))};}
const correctBorrower=projected(stored.localVertices),oldReferenceBorrower=projected(world);
assert(correctBorrower.insideClipVertices>0);assert.notDeepEqual(correctBorrower,oldReferenceBorrower);
const files=[originalPath,diagnosticPath,c.modelPath,'tools/diagnose_proxy_display_fixture.mjs','evidence/native/PD025-gpu-fixture-before-repair-20261026/tools/proxy-display-gpu-fixture.js','evidence/native/PD025-gpu-fixture-before-repair-20261026/tools/validate_proxy_display_gpu.mjs','evidence/browser/PD025-PD026-proxy-display-webgl-20261026-b.json','src/proxy-transform.js','src/projection.js','src/world-render-order.js','src/model-draw.js'];
const report={schema:1,scope:'CPU-only fixture diagnosis using retained arrays and source-defined pass selection. Not a new GPU test, original execution or animation-model comparison.',matrixBaseline:{beforeParent:before.map(encode),afterIdentitySceneParent:after.map(encode),differences:matrixDifferences,conclusion:'Only signed zeros differ after the first parent matrix multiplication. Capture strict baseline after scene insertion/update; do not loosen Object.is.'},additiveSetup:{groups,owner255,owner128,conclusion:'Synthetic material alpha128 was incorrectly also used as native proxy owner alpha. Its pass1/mask2 intentionally rejects these opaque groups before additive styling. Keep source owner255, then apply controlled additive opacity128 after pass selection.'},borrowerSetup:{correctBorrower,oldReferenceBorrower,sourceCause:'addBorrowed(ctx,{reference=false}={}) restores ctx.localBefore only if options.reference is true. Calling addBorrowed(reference) passes the reference context as ctx but leaves the independent option false. Thus reference borrower receives canonical world positions plus authored owner transform again.',conclusion:'Pass addBorrowed(reference,{reference:true}); retain image equality and borrower-removal visibility witness. No culling/visibility override.',limit:'The CPU bounds differ but both sets have vertices inside normalized clip space. The failed GPU run shows zero reference borrower-removal pixel difference; this diagnostic does not identify clipping versus culling/occlusion as its raster cause. The incorrect coordinate input is independently established by the call-site default.'},inputs:Object.fromEntries(files.map(p=>[p,sha(p)]))};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({output,sha256:sha(output),signedZeroDifferences:matrixDifferences.length,owner255Groups:owner255.reduce((n,p)=>n+p.acceptedGroups,0),owner128Groups:owner128.reduce((n,p)=>n+p.acceptedGroups,0),correctInside:correctBorrower.insideClipVertices,oldReferenceInside:oldReferenceBorrower.insideClipVertices}));
