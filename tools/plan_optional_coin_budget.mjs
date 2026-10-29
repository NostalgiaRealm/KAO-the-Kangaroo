/** Read-only collection budget. A source placement is not a reachable route. */
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import {parseNativeSave} from '../src/game/native-save.js';

const [input,output,...extra]=process.argv.slice(2);
if(!input||!output||extra.length)throw Error('Usage: node tools/plan_optional_coin_budget.mjs STORAGE_JSON NEW_REPORT_JSON');
if(path.resolve(input)===path.resolve(output)||fs.existsSync(output))throw Error('Refusing to overwrite existing data');
const sources={},sha=bytes=>crypto.createHash('sha256').update(bytes).digest('hex');
function read(file){const bytes=fs.readFileSync(file);sources[file]=sha(bytes);return JSON.parse(bytes);}
const storage=read(input),raw=storage['kao-port-v1:campaign:0'];
if(typeof raw!=='string')throw Error('No exported current campaign');
const envelope=JSON.parse(raw);
if(envelope.version!==1||envelope.data?.format!=='kao-save-v4'||!Array.isArray(envelope.data.bytes)||!envelope.data.bytes.every(n=>Number.isInteger(n)&&n>=0&&n<=255))throw Error('Invalid exported native save');
const bytes=Uint8Array.from(envelope.data.bytes),metadata=read('public/assets/progression.json');
const campaign=parseNativeSave(bytes,metadata.levels.length);
if(![1,2,4].includes(campaign.difficulty))throw Error('Unknown difficulty');
const bit=(words,i)=>!!((words[i>>>5]??0)&(1<<(i&31)));
function inventory(sceneId,record,prefix){
  const scene=read(`public/assets/scenes/${sceneId}.json`),words=record[`${prefix}Collected`];
  if(record[`${prefix}ItemCount`]&&record[`${prefix}ItemCount`]!==scene.bonuses.length)throw Error(`Item count changed: ${sceneId}`);
  const fixedCoins=[],randomItems=[];
  scene.bonuses.forEach((item,index)=>{
    if(!(item.difficulty&campaign.difficulty)||bit(words,index))return;
    if(item.type===0||item.type===6)fixedCoins.push({index,value:item.type===0?1:10,position:item.position});
    if(item.type===8)randomItems.push({index,position:item.position});
  });
  return {scene:sceneId,fixedValueRemaining:fixedCoins.reduce((n,i)=>n+i.value,0),fixedCoins,randomItems,
    scriptScope:'Authored placements only; visibility/revival scripts, reachable paths, timer limits and return/commit success are not simulated.'};
}
const rows=[];
for(const entry of metadata.levels){
  const record=campaign.levels[entry.index],required=entry.required?.[campaign.difficulty]?.coins;
  if(!record?.unlocked||!record.mainItemCount||!Number.isInteger(required)||required<=record.mainCoins+record.bonusCoins)continue;
  if(entry.bonusScenes.length>1)throw Error(`Separate bitmap attribution required for ${entry.scene}`);
  const main=inventory(entry.scene,record,'main'),bonus=entry.bonusScenes.map(id=>inventory(id,record,'bonus'));
  const shortfall=required-record.mainCoins-record.bonusCoins,bonusValue=bonus.reduce((n,b)=>n+b.fixedValueRemaining,0);
  rows.push({index:entry.index,scene:entry.scene,committedMain:record.mainCoins,committedBonus:record.bonusCoins,required,shortfall,
    bonusFixedValueRemaining:bonusValue,mainFixedValueNeededIfAllBonusCollected:Math.max(0,shortfall-bonusValue),main,bonus});
}
for(const file of ['src/game/native-save.js','src/game/campaign.js','src/game/pickups.js','tools/plan_optional_coin_budget.mjs'])sources[file]=sha(fs.readFileSync(file));
const report={scope:'Read-only source budget for unlocked entries with committed main item records and a coin shortfall. Uses exported current save only; no profile access, save writes, simulation or earned visitation/completion claims. Random pickups contribute no guaranteed value. Assumes fixed bonus coins can be collected and committed; route feasibility remains unverified. Never counts live uncommitted progress.',
  input,nativeSave:{bytes:bytes.length,sha256:sha(bytes)},difficulty:campaign.difficulty,cheated:campaign.cheated,sources,rows,
  summary:{entries:rows.length,shortfall:rows.reduce((n,r)=>n+r.shortfall,0),mainFixedValueNeededIfAllBonusCollected:rows.reduce((n,r)=>n+r.mainFixedValueNeededIfAllBonusCollected,0)}};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({output,nativeSave:report.nativeSave,summary:report.summary,rows:rows.map(({scene,shortfall,bonusFixedValueRemaining,mainFixedValueNeededIfAllBonusCollected})=>({scene,shortfall,bonusFixedValueRemaining,mainFixedValueNeededIfAllBonusCollected}))},null,2));
