import {defineConfig} from '@playwright/test';
import base from '../playwright.config.js';
export default defineConfig({...base,testDir:'../tests/browser',testMatch:/movie-skip\.spec\.js/,
 reporter:process.env.PD_DEBUG?'list':[['list'],['json',{outputFile:'../evidence/browser/tap-skip-results-20261029-b.json'}]],
 use:{...base.use,baseURL:'http://127.0.0.1:4179',launchOptions:{...base.use.launchOptions,executablePath:process.env.CHROMIUM_PATH||base.use.launchOptions.executablePath,args:[...base.use.launchOptions.args,...(process.env.CHROMIUM_EXTRA_ARGS?process.env.CHROMIUM_EXTRA_ARGS.split(' '):[])]}},
 webServer:{command:'npx vite preview --host 127.0.0.1 --port 4179 --strictPort',cwd:'..',url:'http://127.0.0.1:4179',reuseExistingServer:false,timeout:30000}});
