// The earned campaign of one difficulty: node tools/parity/chain.mjs <E|N|H> [--minutes m] [--until scene]
// Level by level in the map's order (progression.json), each entered with Continue from the current.sav the route of
// the level before left (level.01 from a new game), so nothing is unlocked that the game did not unlock itself. The
// route of a level is found by goexplore.mjs, seeded (--from) with a route of that level found before: from AllLevels
// entries (.local/parity/bot/G-<D>-<scene>.json), another difficulty, or the classic trace's path as a guide. A level
// whose route exists in evidence/parity/routes/ and was made from the same save is kept. Stops at the first level it
// cannot finish. After each new route: deathprobe.mjs, then the level's M-EARN case (cases.mjs) into
// .local/parity/results (--nocase skips both).
import { existsSync, readFileSync, writeFileSync, mkdirSync } from 'node:fs';
import { join } from 'node:path';
import { spawnSync } from 'node:child_process';
import { ROOT } from './driver.mjs';
import { PROG } from './cases.mjs';

const argv = process.argv.slice(2);
const opt = (k, d) => { const i = argv.indexOf('--' + k); return i >= 0 ? argv[i + 1] : d; };
const D = argv[0];
const MIN = Number(opt('minutes', 60));
const routes = join(ROOT, 'evidence', 'parity', 'routes'), bot = join(ROOT, '.local', 'parity', 'bot');
mkdirSync(routes, { recursive: true }); mkdirSync(bot, { recursive: true });
const read = (f) => (existsSync(f) ? JSON.parse(readFileSync(f, 'utf8')) : null);
const log = (...a) => console.log(new Date().toISOString().slice(11, 19), D, ...a);

// the level's checkpoint/death/retry keys (unless the route has them), then its case into the job's results
function post(lv, out) {
  if (opt('nocase')) return;
  if (!read(out).death) {
    const dp = spawnSync(process.execPath, ['tools/parity/deathprobe.mjs', out], { cwd: ROOT, encoding: 'utf8', maxBuffer: 1 << 26, timeout: 30 * 60000 });
    log(lv.scene, 'death probe:', ((dp.stdout || '').trim().split('\n').pop() || (dp.stderr || '').trim().split('\n').pop() || '').slice(0, 160));
  }
  const rc = spawnSync(process.execPath, ['tools/parity/run-case.mjs', `M-EARN-${D}-${lv.scene.toUpperCase()}`, join(ROOT, '.local', 'parity', 'results')], { cwd: ROOT, encoding: 'utf8', maxBuffer: 1 << 26 });
  log(lv.scene, 'case:', (rc.stdout || '').trim().slice(0, 200));
}
const results = join(ROOT, '.local', 'parity', 'results');
let prev = null;
for (const lv of PROG.filter((l) => l.scene !== 'extra')) {
  const out = join(routes, `${D}-${lv.scene}.json`);
  const saves = lv.index === 0 ? null : { 'current.sav': prev.endSave };
  const have = read(out);
  if (have && have.outcome === 'done' && JSON.stringify(have.setup.saves || null) === JSON.stringify(saves)) { log(lv.scene, 'kept'); prev = have; if (!existsSync(join(results, `M-EARN-${D}-${lv.scene.toUpperCase()}.json`))) post(lv, out); if (opt('until') === lv.scene) break; continue; }
  const seeds = [`G-${D}-${lv.scene}`, `X-${D}-${lv.scene}`, ...['N', 'E', 'H'].flatMap((d) => [`G-${d}-${lv.scene}`, `X-${d}-${lv.scene}`])]
    .map((n) => join(bot, n + '.json')).filter((f) => { const r = read(f); return r && r.outcome === 'done'; });
  const tmp = join(bot, `C-${D}-${lv.scene}.json`);   // the search writes here; only a finished route goes to evidence
  const args = ['tools/parity/goexplore.mjs', lv.scene, D, '--minutes', String(MIN), '--out', tmp];
  if (saves) { const sf = join(bot, `saves-${D}-${lv.scene}.json`); writeFileSync(sf, JSON.stringify(saves)); args.push('--saves', sf, '--entry', String(lv.index)); }
  if (seeds.length) args.push('--from', seeds[0]);
  log(lv.scene, 'search', seeds.length ? 'from ' + seeds[0].split('/').pop() : 'without a seed route');
  const r = spawnSync(process.execPath, args, { cwd: ROOT, stdio: ['ignore', 'pipe', 'pipe'], encoding: 'utf8', maxBuffer: 1 << 26 });
  writeFileSync(join(bot, `chain-${D}-${lv.scene}.log`), r.stdout + r.stderr);
  const got = read(tmp);
  if (got && got.outcome === 'done' && got.endSave) writeFileSync(out, JSON.stringify(got));
  log(lv.scene, got ? got.outcome : 'no result', got && got.frames ? got.frames + ' frames' : '', (r.stdout.trim().split('\n').pop() || '').slice(0, 160));
  if (!got || got.outcome !== 'done' || !got.endSave) break;
  prev = got;
  post(lv, out);
  if (opt('until') === lv.scene) break;
}
