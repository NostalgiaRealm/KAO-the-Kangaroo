/** Isolated synthetic audio starts; never earned campaign evidence. */
import fs from 'node:fs';import crypto from 'node:crypto';
import {createNativeCampaign,writeNativeSave,parseNativeSave} from '../../src/game/native-save.js';
const selection=JSON.parse(fs.readFileSync('evidence/audio-parity-sample-20261025.json'));
const metadata=JSON.parse(fs.readFileSync('public/assets/progression.json'));
const out='evidence/native/audio-parity-fixtures-20261025';fs.mkdirSync(out,{recursive:false});
const records=[];
for(const scene of [...selection.levels,...selection.bosses]){
 const index=metadata.levels.findIndex(l=>l.scene===scene);if(index<0)throw Error(scene);
 const state=createNativeCampaign(31,2);state.currentLevel=index;state.levels[index].unlocked=1;
 const bytes=writeNativeSave(state);parseNativeSave(bytes);const path=`${out}/${scene}.sav`;fs.writeFileSync(path,bytes,{flag:'wx'});
 records.push({scene,index,path,sha256:crypto.createHash('sha256').update(bytes).digest('hex'),bytes:bytes.length,inventory:{health:100,coins:0,gloves:1,lives:3,checkpoints:1}});
}
fs.writeFileSync(`${out}/manifest.json`,JSON.stringify({scope:'Synthetic native-format Current fixtures for isolated audio sampling; fresh Normal inventory, only selected scene and Level1 unlocked, no prior earned progress claimed.',records},null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify(records,null,2));
