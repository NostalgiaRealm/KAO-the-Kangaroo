/** Isolated one-case production outro check. No rebuild or earned browser. */
import {defineConfig} from '@playwright/test';
import path from 'node:path';
import fs from 'node:fs';
const root=process.cwd(),tag=process.env.OUTRO_TEST_TAG;
if(!tag||!/^[A-Za-z0-9_-]+$/.test(tag))throw Error('Set a unique safe OUTRO_TEST_TAG');
if(process.env.TEST_WORKER_INDEX===undefined)for(const file of [path.join(root,'evidence/browser',tag),path.join(root,'evidence/browser',`${tag}-results.json`),path.join(root,'.local/test-results',tag)])if(fs.existsSync(file))throw Error('Refusing existing outro output: '+file);
if(!process.env.OUTRO_EXPECTED_BUNDLE)throw Error('Set the approved frozen OUTRO_EXPECTED_BUNDLE');
export default defineConfig({
 testDir:path.join(root,'tests/browser'),testMatch:'outro.spec.js',workers:1,retries:0,
 timeout:210000,expect:{timeout:10000},
 outputDir:path.join(root,'.local/test-results',tag),
 reporter:[['list'],['json',{outputFile:path.join(root,'evidence/browser',`${tag}-results.json`)}]],
 use:{baseURL:'http://127.0.0.1:4185',viewport:{width:640,height:480},
  launchOptions:{executablePath:'/usr/bin/chromium-browser',args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']},
  screenshot:'only-on-failure',trace:'retain-on-failure'},
 webServer:{command:'python3 -m http.server 4185 --bind 127.0.0.1 --directory dist',cwd:root,url:'http://127.0.0.1:4185',reuseExistingServer:false,timeout:30000},
});
