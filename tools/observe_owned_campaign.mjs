/** Read-only campaign/resource observation on the existing owned browser.
 * No browser launch, inputs, storage writes, forced GC or game state changes.
 */
import fs from 'node:fs/promises';
import crypto from 'node:crypto';

const [label, tag] = process.argv.slice(2);
if (!/^earned-[\w-]+$/.test(label ?? '') || !/^[\w-]+$/.test(tag ?? ''))
  throw Error('Expected owned campaign label and unique observation tag');
const output = `evidence/browser/${label}-${tag}-observation.json`;
try { await fs.access(output); throw Error(`Refusing to overwrite ${output}`); }
catch (error) { if (error.code !== 'ENOENT') throw error; }
const targets = await (await fetch('http://127.0.0.1:9229/json/list')).json();
const target = targets.find(t => String(t.url).endsWith('/tools/interactive_playthrough.mjs'));
if (!target?.webSocketDebuggerUrl) throw Error('Owned harness inspector not found');
const ws = new WebSocket(target.webSocketDebuggerUrl);
await new Promise((resolve, reject) => { ws.onopen = resolve; ws.onerror = reject; });
async function observe(label) {
  const page = globalThis.__referencePage;
  if (process.argv[3] !== label || !page?.url().startsWith('http://127.0.0.1:4179/'))
    throw Error('Wrong owned harness or page');
  return page.evaluate(() => ({
    scope: 'Read-only live campaign and naturally retained resource counts. No forced collection; counts alone do not establish a leak.',
    timestamp: new Date().toISOString(), url: location.href,
    bundles: [...document.scripts].map(s => s.src).filter(Boolean),
    userAgent: navigator.userAgent, tick: __kao.tick, mode: __kao.mode,
    scene: __kao.scene, state: __kao.state, map: __kao.map,
    lifecycle: __kao.lifecycle, playerLeave: __kao.playerLeave,
    returnDispatch: __kao.returnDispatch, entryDispatch: __kao.entryDispatch,
    resources: {...__kao.resources}, audio: __kao.audio,
    dimensions: __kao.dimensions, pending: __kao.pendingSystems,
    unsupportedEvents: __kao.unsupportedEvents, missingModels: __kao.missingModels,
    heap: performance.memory ? {
      usedJSHeapSize: performance.memory.usedJSHeapSize,
      totalJSHeapSize: performance.memory.totalJSHeapSize,
      jsHeapSizeLimit: performance.memory.jsHeapSizeLimit,
    } : null,
    saves: Object.fromEntries(Object.entries(localStorage).filter(([key]) => /^kao-port-v1:campaign:\d+$/.test(key))),
  }));
}
try {
  const result = await new Promise((resolve, reject) => {
    const timer = setTimeout(() => reject(Error('Read-only observation timed out')), 15000);
    ws.onmessage = ({data}) => {
      const message = JSON.parse(data);
      if (message.id !== 1) return;
      clearTimeout(timer); resolve(message);
    };
    ws.send(JSON.stringify({id: 1, method: 'Runtime.evaluate', params: {
      expression: `(${observe.toString()})(${JSON.stringify(label)})`,
      awaitPromise: true, returnByValue: true,
    }}));
  });
  if (result.error || result.result?.exceptionDetails || !result.result?.result?.value)
    throw Error(JSON.stringify(result));
  const report = result.result.result.value;
  report.label = label;
  report.saves = Object.fromEntries(Object.entries(report.saves).map(([key, value]) => {
    const bytes = Uint8Array.from(JSON.parse(value).data.bytes);
    return [key, {bytes: bytes.length, sha256: crypto.createHash('sha256').update(bytes).digest('hex')}];
  }));
  await fs.writeFile(output, JSON.stringify(report, null, 2) + '\n', {flag: 'wx'});
  console.log(JSON.stringify({output, tick: report.tick, scene: report.scene, mode: report.mode,
    resources: report.resources, audio: report.audio, pending: report.pending, saves: report.saves}, null, 2));
} finally { ws.close(); }
