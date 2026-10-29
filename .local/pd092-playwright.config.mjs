import {defineConfig} from '@playwright/test';
import base from '../playwright.config.js';
const port=process.env.TRACE_PORT||'4178',dir=process.env.TRACE_DIR||'dist';
export default defineConfig({...base,testDir:'./pd092-browser',reporter:'list',
 use:{...base.use,baseURL:`http://127.0.0.1:${port}`,launchOptions:{...base.use.launchOptions,executablePath:process.env.CHROMIUM_PATH||base.use.launchOptions.executablePath,args:[...base.use.launchOptions.args,...(process.env.CHROMIUM_EXTRA_ARGS?process.env.CHROMIUM_EXTRA_ARGS.split(' '):[])]}},
 webServer:{command:`npx vite preview --host 127.0.0.1 --port ${port} --strictPort --outDir ${dir}`,cwd:'..',url:`http://127.0.0.1:${port}`,reuseExistingServer:false,timeout:30000}});
