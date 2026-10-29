import {defineConfig} from '@playwright/test';
import base from '../playwright.config.js';
export default defineConfig({...base,testDir:'./pd084-browser',
 reporter:process.env.PD_DEBUG?'list':[['list'],['json',{outputFile:'../evidence/browser/PD084-browser-results-'+(process.env.PD_TAG||'20261028-a')+'.json'}]],
 use:{...base.use,baseURL:'http://127.0.0.1:4177',launchOptions:{...base.use.launchOptions,executablePath:process.env.CHROMIUM_PATH||base.use.launchOptions.executablePath,args:[...base.use.launchOptions.args,...(process.env.CHROMIUM_EXTRA_ARGS?process.env.CHROMIUM_EXTRA_ARGS.split(' '):[])]}},
 webServer:{command:'npx vite preview --host 127.0.0.1 --port 4177 --strictPort --outDir .local/pd084/dist-diag',cwd:'..',url:'http://127.0.0.1:4177',reuseExistingServer:false,timeout:30000}});
