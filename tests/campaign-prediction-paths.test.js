import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import {campaignCadence,campaignPredictionPath,requireFreshCampaignPrediction,requireFreshCampaignPredictions,writeCampaignPrediction} from '../tools/campaign_prediction_paths.mjs';

const identity={label:'earned-level12-course1-latest',observation:'entry',section:'entry-coins',bundle:'index-BVhGgTMA.js'};
test('default5 keeps historical names; every other valid cadence has a distinct deterministic suffix',()=>{
 const original='evidence/browser/campaign-plan-earned-level12-course1-latest-entry-entry-coins-BVhGgTMA.json';
 assert.equal(campaignPredictionPath(identity),original);assert.equal(campaignPredictionPath({...identity,cadence:'5'}),original);
 assert.equal(campaignPredictionPath({...identity,cadence:10}),original.replace('.json','-cadence10.json'));
 assert.equal(new Set(Array.from({length:16},(_,i)=>campaignPredictionPath({...identity,cadence:i+1}))).size,16);
});
test('invalid cadence and filename identity fail before prediction',()=>{
 for(const cadence of [0,17,1.5,NaN,'bad',''])assert.throws(()=>campaignCadence(cadence));
 for(const changed of [{label:'../earned-x'},{observation:'../entry'},{section:'bad/name'},{bundle:'../index-BVhGgTMA.js'}])assert.throws(()=>campaignPredictionPath({...identity,...changed}));
 assert.equal(campaignCadence('10'),10);
 for(const cadences of [[],[5,5],[5,'05'],[0,10]])assert.throws(()=>requireFreshCampaignPredictions('.',identity,cadences));
});
test('separate cadence preflight never reuses older evidence and final creation is exclusive',()=>{
 const root=fs.mkdtempSync(path.join(os.tmpdir(),'kao-cadence-path-'));
 try{
  fs.mkdirSync(path.join(root,'evidence/browser'),{recursive:true});
  assert.deepEqual(requireFreshCampaignPredictions(root,identity).map(p=>p.cadence),[5,10]);
  const defaultPath=path.join(root,requireFreshCampaignPrediction(root,identity));writeCampaignPrediction(defaultPath,{cadence:5,old:true});
  assert.throws(()=>requireFreshCampaignPrediction(root,identity),/overwrite or reuse/);
  assert.throws(()=>requireFreshCampaignPredictions(root,identity),/overwrite or reuse/);
  const other={...identity,cadence:10},otherPath=path.join(root,requireFreshCampaignPrediction(root,other));
  assert.notEqual(defaultPath,otherPath);writeCampaignPrediction(otherPath,{cadence:10,new:true});
  assert.throws(()=>requireFreshCampaignPrediction(root,other),/overwrite or reuse/);
  assert.throws(()=>writeCampaignPrediction(otherPath,{cadence:10,overwrite:true}),{code:'EEXIST'});
  assert.deepEqual(JSON.parse(fs.readFileSync(defaultPath)),{cadence:5,old:true});assert.deepEqual(JSON.parse(fs.readFileSync(otherPath)),{cadence:10,new:true});
  const fresh={...identity,observation:'fresh'},oldTen=path.join(root,campaignPredictionPath({...fresh,cadence:10}));writeCampaignPrediction(oldTen,{cadence:10,old:true});
  assert.throws(()=>requireFreshCampaignPredictions(root,fresh),/overwrite or reuse/);assert.equal(fs.existsSync(path.join(root,campaignPredictionPath(fresh))),false);
  const dangling={...identity,cadence:1};fs.symlinkSync('missing.json',path.join(root,campaignPredictionPath(dangling)));
  assert.throws(()=>requireFreshCampaignPrediction(root,dangling),/overwrite or reuse/);
 }finally{fs.rmSync(root,{recursive:true,force:true});}
});
