import {defineConfig} from '@playwright/test';
import base from '../playwright.config.js';
export default defineConfig({...base,testDir:'./touch-browser',
 reporter:process.env.PD_DEBUG?'list':[['list'],['json',{outputFile:'../evidence/browser/touch-controls-results-20261029-turn180.json'}]],
 use:{...base.use,baseURL:'http://127.0.0.1:4176',launchOptions:{...base.use.launchOptions,executablePath:process.env.CHROMIUM_PATH||base.use.launchOptions.executablePath,args:[...base.use.launchOptions.args,...(process.env.CHROMIUM_EXTRA_ARGS?process.env.CHROMIUM_EXTRA_ARGS.split(' '):[])]}},
 webServer:{command:'npm run preview -- --port 4176',url:'http://127.0.0.1:4176',reuseExistingServer:false,timeout:30000}});
