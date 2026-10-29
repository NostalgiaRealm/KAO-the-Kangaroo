import {defineConfig} from '@playwright/test';
import base from '../playwright.config.js';
export default defineConfig({...base,testDir:'./coins-browser',reporter:'list',
 use:{...base.use,storageState:undefined,baseURL:'http://127.0.0.1:4178',launchOptions:{...base.use.launchOptions,executablePath:process.env.CHROMIUM_PATH||base.use.launchOptions.executablePath,args:[...base.use.launchOptions.args,...(process.env.CHROMIUM_EXTRA_ARGS?process.env.CHROMIUM_EXTRA_ARGS.split(' '):[])]}},
 webServer:{command:`npx vite preview --host 127.0.0.1 --port 4178 --strictPort --outDir ${process.env.COIN_DIST||'dist'}`,cwd:'..',url:'http://127.0.0.1:4178',reuseExistingServer:false,timeout:30000}});
