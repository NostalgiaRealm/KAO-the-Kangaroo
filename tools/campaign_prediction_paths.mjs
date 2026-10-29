/** Generic prediction identity and exclusive evidence writes. No model or runtime access. */
import fs from 'node:fs';
import path from 'node:path';
import {pathToFileURL} from 'node:url';

export function campaignCadence(value=5) {
 const cadence=Number(value);
 if(!Number.isInteger(cadence)||cadence<1||cadence>16)throw Error('Observation cadence must be an integer1..16');
 return cadence;
}
export function campaignPredictionPath({label,observation,section,bundle,cadence=5}) {
 cadence=campaignCadence(cadence);
 if(!/^earned-[a-zA-Z0-9_-]+$/.test(label??'')||![observation,section].every(value=>/^[a-z0-9-]+$/.test(value??''))||!/^index-[a-zA-Z0-9_-]+\.js$/.test(bundle??''))throw Error('Invalid campaign prediction identity');
 const suffix=cadence===5?'':`-cadence${cadence}`;
 return `evidence/browser/campaign-plan-${label}-${observation}-${section}-${bundle.slice(6,-3)}${suffix}.json`;
}
export function requireFreshCampaignPrediction(root,identity) {
 const output=campaignPredictionPath(identity);
 try {fs.lstatSync(path.resolve(root,output));}catch(error){if(error.code==='ENOENT')return output;throw error;}
 throw Error(`Refusing to overwrite or reuse prediction: ${output}`);
}
export function writeCampaignPrediction(output,report) {
 // The earlier check avoids unnecessary model work; exclusive creation also
 // rejects an evidence file created after that check by another invocation.
 fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
}
export function requireFreshCampaignPredictions(root,identity,cadences=[5,10]) {
 if(!Array.isArray(cadences)||!cadences.length)throw Error('At least one distinct cadence is required');
 cadences=cadences.map(campaignCadence);
 if(new Set(cadences).size!==cadences.length)throw Error('Cadences must be distinct');
 return cadences.map(cadence=>({cadence,path:requireFreshCampaignPrediction(root,{...identity,cadence})}));
}
if(process.argv[1]&&import.meta.url===pathToFileURL(path.resolve(process.argv[1])).href){
 const [snapshotFile,section,cadencesText='5,10']=process.argv.slice(2);
 if(!snapshotFile||!section||!/^\d+(,\d+)*$/.test(cadencesText))throw Error('Usage: campaign_prediction_paths.mjs <snapshot.json> <section> [cadences, default5,10]');
 const snapshot=JSON.parse(fs.readFileSync(snapshotFile));
 const predictions=requireFreshCampaignPredictions(process.cwd(),{label:snapshot.label,observation:snapshot.observation,bundle:snapshot.bundle,section},cadencesText.split(','));
 console.log(JSON.stringify({scope:'Read-only output-freshness preflight only. No model, capability admission or runtime access; no evidence is reused.',snapshotFile,predictions},null,2));
}
