import {defineConfig} from '@playwright/test';
import base from '../playwright.config.js';
export default defineConfig({
  ...base,testDir:'../tests/browser',
  reporter:[['list'],['json',{outputFile:'evidence/browser/launch-flow-results-20261026-d.json'}]],
  use:{...base.use,trace:'off',baseURL:'http://127.0.0.1:4175',
    launchOptions:{...base.use.launchOptions,ignoreDefaultArgs:['--autoplay-policy=no-user-gesture-required'],args:[...base.use.launchOptions.args,'--autoplay-policy=document-user-activation-required']}},
  webServer:{command:'npm run preview -- --port 4175',url:'http://127.0.0.1:4175',reuseExistingServer:false,timeout:30000},
});
