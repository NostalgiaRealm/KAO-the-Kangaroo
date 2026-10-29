import test from 'node:test';
import assert from 'node:assert/strict';
import {validateCampaignProxyAudioContext} from '../tools/campaign_proxy_audio_context.mjs';

const rows=()=>[['water',{min:[1,2,3],max:[4,5,6]}],['flag',{min:[7,8,9],max:[10,11,12]}]];
const events={proxySoundBounds:{capture:rows}};
test('latest replay requires exact, finite proxy sound owner bounds',()=>{
  const snapshot={proxySoundBounds:rows().reverse()},before=structuredClone(snapshot);
  validateCampaignProxyAudioContext(events,snapshot);
  assert.deepEqual(snapshot,before,'validation must not mutate the actual observation');
  assert.throws(()=>validateCampaignProxyAudioContext(events,{}),/Fresh captured/);
  assert.throws(()=>validateCampaignProxyAudioContext(events,{proxySoundBounds:rows().slice(0,1)}),/inventory differs/);
  assert.throws(()=>validateCampaignProxyAudioContext(events,{proxySoundBounds:[rows()[0],rows()[0]]}),/inventory differs/);
  const invalid=rows();invalid[0][1].max[0]=Infinity;
  assert.throws(()=>validateCampaignProxyAudioContext(events,{proxySoundBounds:invalid}),/Invalid captured/);
});
test('historical source retains its absent-component contract',()=>{
  validateCampaignProxyAudioContext({},{});
  validateCampaignProxyAudioContext({proxySoundBounds:{capture:()=>[]}},{proxySoundBounds:[]});
});
