/** Observe a normal scene transition and pause after its original opening mask.
 * The only writes to the browser are ordinary Continue/Pause button clicks.
 */
import fs from 'node:fs/promises';
const [label, expectedScene, tag, resume] = process.argv.slice(2);
if (!/^earned-[\w-]+$/.test(label ?? '') || !/^(?:level|bonus|boss)\.\d{2}$/.test(expectedScene ?? '') || !/^[\w-]+$/.test(tag ?? '') || (resume && resume !== '--resume'))
  throw Error('Expected owned label, arriving scene, unique tag and optional --resume');
const output = `evidence/browser/${label}-${tag}-transition.json`;
try { await fs.access(output); throw Error(`Refusing to overwrite ${output}`); }
catch (error) { if (error.code !== 'ENOENT') throw error; }
const status = JSON.parse(await fs.readFile(`.local/reference/${label}/status.json`));
if (status.command || status.held.length) throw Error('An owned input command is still active');
const targets = await (await fetch('http://127.0.0.1:9229/json/list')).json();
const target = targets.find(t => String(t.url).endsWith('/tools/interactive_playthrough.mjs'));
if (!target?.webSocketDebuggerUrl) throw Error('Owned inspector missing');
const ws = new WebSocket(target.webSocketDebuggerUrl);
await new Promise((resolve, reject) => { ws.onopen = resolve; ws.onerror = reject; });
async function settle({label, expectedScene, resume, screenshot}) {
  const page = globalThis.__referencePage;
  if (process.argv[3] !== label || !page?.url().startsWith('http://127.0.0.1:4179/')) throw Error('Wrong owned page');
  const peek = () => page.evaluate(() => ({tick: __kao.tick, mode: __kao.mode, scene: __kao.scene,
    loading: !document.querySelector('#loading').hidden,
    state: __kao.state, lifecycle: __kao.lifecycle, leave: __kao.playerLeave,
    transition: __kao.transitionPresentation, returnDispatch: __kao.returnDispatch,
    resources: {...__kao.resources}, audio: __kao.audio, map: __kao.map,
    pending: __kao.pendingSystems, unsupportedEvents: __kao.unsupportedEvents}));
  const report = {scope: 'Ordinary UI resume, read-only scene/mask observation, then ordinary pause. No game or save restoration.', expectedScene, before: await peek(), samples: []};
  if (report.before.mode === 'paused' && report.before.scene !== expectedScene) {
    if (!resume) throw Error('Source is paused; explicit --resume required');
    await page.locator('#resume').click();
  }
  const deadline = Date.now() + 45000;
  let lastKey;
  try {
    while (Date.now() < deadline) {
      const current = await peek(), key = `${current.scene}/${current.mode}/${current.tick}`;
      if (key !== lastKey) { report.samples.push(current); lastKey = key; }
      if (current.state?.health <= 0) throw Error('Player died while observing transition');
      if (current.scene === expectedScene && !current.loading && current.state && !current.lifecycle?.suspended && current.transition?.mask.mode === 0 && current.transition?.fade.mode === 0 && ['playing', 'paused'].includes(current.mode)) {
        if (current.mode === 'playing') {
          await page.screenshot({path: screenshot});
          await page.getByRole('button', {name: 'Pause', exact: true}).click();
        }
        report.after = await peek();
        report.success = report.after.mode === 'paused' && report.after.scene === expectedScene;
        return report;
      }
      await page.waitForTimeout(32);
    }
    throw Error('Expected normal scene arrival timed out');
  } catch (error) {
    report.error = String(error.stack || error);
    const current = await peek();
    if (current.mode === 'playing' && current.state && !current.transition?.mask.mode && !current.transition?.fade.mode)
      await page.getByRole('button', {name: 'Pause', exact: true}).click();
    report.after = await peek(); report.success = false; return report;
  }
}
try {
  const config = {label, expectedScene, resume: !!resume, screenshot: output.replace(/\.json$/, '.png')};
  const result = await new Promise((resolve, reject) => {
    const timer = setTimeout(() => reject(Error('Transition observer transport timed out')), 55000);
    ws.onmessage = ({data}) => { const message = JSON.parse(data); if (message.id === 1) {clearTimeout(timer); resolve(message);} };
    ws.send(JSON.stringify({id: 1, method: 'Runtime.evaluate', params: {expression: `(${settle.toString()})(${JSON.stringify(config)})`, awaitPromise: true, returnByValue: true}}));
  });
  if (result.error || result.result?.exceptionDetails || !result.result?.result?.value) throw Error(JSON.stringify(result));
  const report = result.result.result.value;
  await fs.writeFile(output, JSON.stringify(report, null, 2) + '\n', {flag: 'wx'});
  console.log(JSON.stringify({output, success: report.success, after: report.after, error: report.error}, null, 2));
  if (!report.success) process.exitCode = 1;
} finally { ws.close(); }
