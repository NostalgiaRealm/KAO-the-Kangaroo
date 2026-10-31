import {defineConfig} from '@playwright/test';
import base from '../playwright.config.js';
export default defineConfig({...base,testDir:'./touch-browser',
 reporter:[['list'],['json',{outputFile:'../evidence/browser/mobile-perf-20261031/touch-controls-results.json'}]],
 use:{...base.use,baseURL:'http://127.0.0.1:4176',launchOptions:{...base.use.launchOptions,executablePath:process.env.CHROMIUM_PATH||base.use.launchOptions.executablePath,args:[...(base.use.launchOptions.args||[]),...(process.env.CHROMIUM_EXTRA_ARGS||'').split(' ').filter(Boolean)]}},
 webServer:{command:'true',url:'http://127.0.0.1:4176',reuseExistingServer:true,timeout:30000}});
