// One-off: the menus' rows and default selections along the route the browser lane drives blind (old builds).
import { runCase } from './driver.mjs';
const rows = (g) => { const t = g.u32(0x55ac40), out = []; for (let i = 0; i < 24; i++) { const r = t + i * 0x34; if (g.u32(r + 0xc) === 10) break; out.push(g.str(g.u32(r), 24)); } return out; };
const sel = (g) => `${rows(g).join(',')} @${g.u32(0x55ac3c)}`;
const r = await runCase({ frameLimit: 60 * 400, script: function* (g) {
  yield* g.waitFor(() => g.menu && rows(g).includes('#StartGame#'), 60 * 150, 'menu'); yield* g.wait(30);
  g.note('main ' + sel(g));
  yield* g.press('Enter', 4, 40); g.note('after Enter ' + sel(g));
  yield* g.press('Enter', 4, 40);
  yield* g.waitFor(() => g.play && !g.menu, 60 * 120, 'level'); g.note('level ' + g.scene + ' frame');
  yield* g.wait(120); yield* g.press('Escape', 4, 40); g.note('pause ' + sel(g));
  yield* g.press('ArrowDown', 4, 12); yield* g.press('Enter', 4, 30);
  yield* g.waitFor(() => g.map && !g.menu, 60 * 90, 'map'); yield* g.wait(30); g.note('map sel ' + g.mapSel);
  yield* g.press('Escape', 4, 40); g.note('map menu ' + sel(g));
  yield* g.press('ArrowDown', 4, 12); g.note('down ' + sel(g)); yield* g.press('Enter', 4, 30); g.note('save menu ' + sel(g));
  yield* g.press('Enter', 4, 60); g.note('after save ' + sel(g) + ' files ' + ['current.sav', 'kao1.sav'].map((n) => n + ':' + (g.vfs.stat(n)?.data?.length || 0)).join(' '));
  yield* g.wait(60); g.note('menu=' + g.menu + ' map=' + g.map);
  yield* g.press('Escape', 4, 40); g.note('esc ' + sel(g) + ' menu=' + g.menu); yield* g.press('Escape', 4, 40); g.note('esc2 menu=' + g.menu + ' map=' + g.map);
  yield* g.press('Escape', 4, 40); g.note('map menu2 ' + sel(g));
  g.done();
} });
console.log(r.status, r.error || '', r.log.filter((l) => !/^\[kao\]/.test(l)).slice(-12).join('\n'));
