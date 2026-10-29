import {test} from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {splashOpacity,loadingImage} from '../src/startup-ui.js';

const metadata=JSON.parse(fs.readFileSync(new URL('../public/assets/startup-ui.json',import.meta.url)));
test('Titus fade boundaries preserve native byte alpha and 125Hz duration',()=>{
  const t=metadata.splash;
  for(const [tick,alpha] of [[0,0],[120,127],[240,255],[360,255],[361,255],[481,128],[601,0],[620,0]])
    assert.equal(Math.round(splashOpacity(tick,t)*255),alpha);
  assert.equal((t.fadeInTicks+t.holdTicks+t.fadeOutTicks)/t.ticksPerSecond,4.808);
});
test('native level and shared bonus artwork selection never invents missing URLs',()=>{
  const manifest={records:[{outputs:['images/world/level.01/loading.bmp.png']},{outputs:['images/misc/bonus.bmp.png']}]};
  assert.equal(loadingImage('level.01',manifest,metadata),'images/world/level.01/loading.bmp.png');
  assert.equal(loadingImage('bonus.09',manifest,metadata),'images/misc/bonus.bmp.png');
  assert.equal(loadingImage('menu',manifest,metadata),null);
  assert.equal(loadingImage('movies/intro/intro-1a',manifest,metadata),null);
});
