/** Report sampler discrepancies without changing product or blessing parity. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {sampleTrackPosition} from '../evidence/browser/build-D7-wt8RR/src/object-motion.js';
import {proposedSampleTrackPosition} from './proposed_motion_sampler.mjs';
import {sampleTrackPosition as appliedSampleTrackPosition} from '../src/object-motion.js';
const path=process.argv[2]||'evidence/native/level12-motion-sampler.json',fixture=JSON.parse(fs.readFileSync(path));
const output=process.argv[3]||'evidence/native/level12-motion-comparison.json';
const sceneBytes=fs.readFileSync(fixture.scene);
if(crypto.createHash('sha256').update(sceneBytes).digest('hex')!==fixture.sceneSha256)throw new Error('Native fixture scene hash mismatch');
const scene=JSON.parse(sceneBytes),differences=[],proposedDifferences=[],appliedDifferences=[];let maximum=0,roundedMaximum=0,roundedMismatches=0;
for(const c of fixture.cases){
  const track=scene.motionObjects.find(o=>o.name===c.object).tracks[c.track];
  const port=sampleTrackPosition(track,c.frame,c.quarter),error=port.map((v,i)=>v-c.native[i]),roundedError=port.map((v,i)=>Math.fround(v)-c.native[i]);
  maximum=Math.max(maximum,...error.map(Math.abs));roundedMaximum=Math.max(roundedMaximum,...roundedError.map(Math.abs));
  if(roundedError.some(v=>v!==0))roundedMismatches++;
  if(error.some(v=>v!==0))differences.push({...c,port,error,roundedError});
  const proposed=proposedSampleTrackPosition(track,c.frame,c.quarter);
  if(proposed.some((v,i)=>v!==c.native[i]))proposedDifferences.push({...c,proposed});
  const applied=appliedSampleTrackPosition(track,c.frame,c.quarter);
  if(applied.some((v,i)=>v!==c.native[i]))appliedDifferences.push({...c,applied});
}
const sources=Object.fromEntries([path,fixture.scene,'evidence/browser/build-D7-wt8RR/src/object-motion.js','tools/proposed_motion_sampler.mjs','src/object-motion.js'].map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')]));
const result={scope:'Original translation sampler versus archived D7, separate proposal, and current source. Prepared tangent input, not native tangent construction or moving collision/carry. No build/live change.',cases:fixture.cases.length,mismatches:differences.length,maximumAbsoluteError:maximum,roundedMismatches,maximumErrorAfterFloat32Output:roundedMaximum,proposedMismatches:proposedDifferences.length,proposedDifferences,appliedMismatches:appliedDifferences.length,appliedDifferences,sources,differences};
fs.writeFileSync(output,JSON.stringify(result,null,2)+'\n');
console.log(JSON.stringify({...result,sources:undefined,differences:undefined,proposedDifferences:undefined,appliedDifferences:undefined}));
