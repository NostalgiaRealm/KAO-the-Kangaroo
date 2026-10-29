import { defineConfig } from '@playwright/test';
// PD097: the port defaults to camera-relative movement. Browser specs compare
// against the original PC game, so they start with its tank controls; specs of
// the camera-relative mode override storageState.
const tankControls = origin => ({ origin, localStorage: [{ name: 'kao-port-v1:settings', value: JSON.stringify({ version: 1, data: { controls: 'tank' } }) }] });
export const ORIGINAL_CONTROLS_STATE = { cookies: [], origins: ['http://127.0.0.1:4173', 'http://127.0.0.1:4176', 'http://127.0.0.1:4177'].map(tankControls) };
export default defineConfig({
  testDir: './tests/browser', timeout: 90000, workers: 1,
  // Original Titus fades/hold occupy 4.808 s before the first video, plus
  // asset decoding. Keep assertions long enough for that real startup stage.
  expect: {timeout: 10000},
  reporter: [['list'], ['json', { outputFile: 'evidence/browser/results.json' }]],
  use: {
    baseURL: 'http://127.0.0.1:4173', viewport: { width: 1280, height: 960 },
    launchOptions: { executablePath: process.env.CHROMIUM_PATH || '/usr/bin/chromium-browser', args: ['--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader'] },
    screenshot: 'only-on-failure', trace: 'retain-on-failure', storageState: ORIGINAL_CONTROLS_STATE,
  },
  webServer: { command: 'npm run preview', url: 'http://127.0.0.1:4173', reuseExistingServer: false, timeout: 30000 },
});
