import {defineConfig} from '@playwright/test';
import base from '../playwright.config.js';
export default defineConfig({...base,testDir:'../tests/browser',
 reporter:[['list'],['json',{outputFile:'../evidence/browser/PD035-browser-results-20261027-a.json'}]],
 use:{...base.use,baseURL:'http://127.0.0.1:4175'},
 webServer:{command:'npm run preview -- --port 4175',url:'http://127.0.0.1:4175',reuseExistingServer:false,timeout:30000}});
