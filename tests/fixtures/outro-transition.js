import {createNativeCampaign,writeNativeSave} from '../../src/game/native-save.js';

export const OUTRO_FIXTURE_COMMAND='\nvNext("")\n';
export const OUTRO_FIXTURE_SCOPE='Isolated production browser flow with a synthetic native-format Normal save: first30 entries unlocked and required coins satisfied, boss.05 selected, EXTRA locked. Only the boss.05 response appends its original vNext("") action to initialization, bypassing victory. All four outro scene responses and scripts remain original. This validates finishScene/outro/finishOutro, mask producers and final persistence, not an earned final boss victory, full campaign, or matched native pixels.';

export function bossOutroEntryFixture(source){
  if(source.id!=='boss.05'||source.scripts?.prog_run.trim()!=='b_Angle.bValue() -> vNext("")')throw new Error('Outro fixture requires the shipped boss.05 victory command');
  const data=structuredClone(source);data.scripts.prog_ini+=OUTRO_FIXTURE_COMMAND;return data;
}

export function outroCampaignFixture(metadata){
  if(metadata.levels.length!==31||metadata.levels[29].scene!=='boss.05')throw new Error('Outro fixture requires original campaign order');
  const state=createNativeCampaign(31,2);state.currentLevel=29;
  for(let i=0;i<30;i++){
    const required=metadata.levels[i].required[2].coins;
    if(!Number.isInteger(required))throw new Error('Missing Normal coin requirement');
    state.levels[i].unlocked=1;state.levels[i].mainCoins=required;
  }
  return {format:'kao-save-v4',bytes:[...writeNativeSave(state)]};
}
