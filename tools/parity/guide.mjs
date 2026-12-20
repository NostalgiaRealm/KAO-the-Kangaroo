// A guide from a trace of the classic (1.x) port: node tools/parity/guide.mjs <trace.json> [--out file]
// The trace's samples (evidence/browser/earned-*.json, fresh-*.json: {mode, scene, state: {x, y, z, animation}}) of its
// level, z mirrored to the game axes (the classic scenes store -z), one point every 45 units with flags: 1 where the hero
// was in a jump (jmp*, edgeup, fly), 2 where it attacked (fire*, kick). A death sends the hero back to a checkpoint: the guide is cut back to the
// point nearest the respawn, so what it keeps is the way the trace got through. goexplore.mjs and bot.mjs read
// tools/parity/guides/<scene>.json.
import { readFileSync, writeFileSync } from 'node:fs';
import { dirname, join, relative } from 'node:path';
import { fileURLToPath } from 'node:url';

const here = dirname(fileURLToPath(import.meta.url));
const [file] = process.argv.slice(2);
const opt = (k, d) => { const i = process.argv.indexOf('--' + k); return i >= 0 ? process.argv[i + 1] : d; };
const trace = JSON.parse(readFileSync(file, 'utf8'));
const samples = trace.samples.filter((s) => s.mode === 'playing' && s.state);
const scene = samples[0].scene;
const pts = [];
let last = null;
for (const s of samples) {
  if (s.scene !== scene) break;
  const { x, y, z, animation = '' } = s.state, p = [Math.round(x * 10) / 10, Math.round(y * 10) / 10, Math.round(-z * 10) / 10, (/^(jmp|edgeup|fly)/.test(animation) ? 1 : 0) | (/^(fire|kick|punch|tail)/.test(animation) ? 2 : 0)];
  if (last && Math.hypot(p[0] - last[0], p[1] - last[1], p[2] - last[2]) > 400) {
    // a respawn: back to the nearest point the guide already has
    let bi = 0, bd = Infinity; pts.forEach((q, i) => { const d = Math.hypot(q[0] - p[0], q[1] - p[1], q[2] - p[2]); if (d < bd) { bd = d; bi = i; } });
    pts.length = bi + 1; last = pts[bi];
  }
  if (!last || Math.hypot(p[0] - last[0], p[2] - last[2]) >= 45 || Math.abs(p[1] - last[1]) >= 60) { pts.push(p); last = p; }
  else last[3] |= p[3];
}
const out = opt('out', join(here, 'guides', scene + '.json'));
writeFileSync(out, JSON.stringify({ scene, source: relative(join(here, '..', '..'), file) + ' (1.x classic engine): z mirrored to the game axes, cut back at each respawn', points: pts }));
console.log(scene, pts.length, 'points', pts.filter((p) => p[3] & 1).length, 'jumps', pts.filter((p) => p[3] & 2).length, 'attacks ->', out);
