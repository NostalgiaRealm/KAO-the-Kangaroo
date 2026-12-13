// Pointer and touch in the game's menus (PD177, the 1.x port's adaptation): a row under the pointer is selected and
// a click or tap on it activates it.
//
//   What the original does (read: kao.exe 0x4594f0, 0x457bf0, 0x458a90)
//   - A menu page is a table of 0x34-byte rows at *0x55ac40 (+0xc type, 10 ends it; +0x18 non-zero: can be selected;
//     +0x24 a pointer to a non-zero value: greyed out) with the selected row at 0x55ac3c.
//   - 0x4594f0 draws the rows from the top down; each row's texts go through 0x457bf0(text, x, y, sx, sy, ...) at the
//     row's y on the 640x480 layout (the selected row 1.1 or 1.4 times as large).
//   - 0x458a90 moves the selection on a newly pressed Up or Down (DIK 0xc8, 0xd0) to the next row that can be
//     selected, with its sound and the row callbacks (0x45a180), and Enter (DIK 0x1c) activates the row. Keys are
//     read as a state each frame (GetDeviceState); the game finds the presses itself. It reads no mouse in menus.
//
//   The world map (read: 0x4ad790, 0x4aea00): 0x4ad790 keeps each level's picture at 0x645250 + 0x110 i (x, y, width,
//   height in screen pixels; +0x14 unlocked) for 0x6473c0 levels. While the map is up (0x6473cc, no menu), 0x4aea00
//   moves the selection 0x6473c4 on a newly pressed Left, Right, Up or Down to that level's neighbour in the table at
//   0x4dfe44 (4 bytes per level, in that order) when it is unlocked, and Enter starts the selected level.
//
//   What this module does (host.pointer: { moved(), clicked() })
//   It keeps the rows' positions from the last 0x4594f0. A pointer that comes to rest on a row that can be selected
//   presses Up or Down, one row per press, until it is the selected row; a click on it then presses Enter. All of it
//   goes through the original's own handling: the sounds, the callbacks and which rows count are the original's.
//   On the map a click on an unlocked level presses the shortest way there through the neighbour table, then Enter.
const TABLE = 0x55ac40, SELECTED = 0x55ac3c, MENU = 0x557d40;
const UP = 0xc8, DOWN = 0xd0, LEFT = 0xcb, RIGHT = 0xcd, ENTER = 0x1c;
const MAP = 0x645250, MAP_STRIDE = 0x110, MAP_COUNT = 0x6473c0, MAP_SELECTED = 0x6473c4, MAP_MODE = 0x6473cc;
const NEIGHBOURS = 0x4dfe44, MAP_KEYS = [LEFT, RIGHT, UP, DOWN];
const SCREEN_W = 0x632c88, SCREEN_H = 0x628c74;

export function installMenuPointer(m, host) {
  const hooks = m.meta.hooks || {};
  if (!host.pointer || !hooks.menudraw || !hooks.menutext) return;
  const u32 = m.u32, i32 = new Int32Array(u32.buffer), f32 = m.f32;
  let drawing = false, ys = [], layout = null, frame = 0, drawnAt = -1;
  m.wrap('menudraw', (esp, ecx, edx, eax, next) => {
    drawing = true; ys = [];
    try { return next(esp, ecx, edx, eax); } finally {
      drawing = false;
      layout = ys; drawnAt = frame;
    }
  });
  m.wrap('menutext', (esp, ecx, edx, eax, next) => {
    if (drawing) {
      const y = i32[(esp + 12) >> 2], s = f32[(esp + 20) >> 2];
      const last = ys[ys.length - 1];
      if (!last || last.y !== y) ys.push({ y, s: Number.isFinite(s) && s > 0 && s < 4 ? s : 1 });
    }
    return next(esp, ecx, edx, eax);
  });

  const rows = () => {
    const t = u32[TABLE >> 2], out = [];
    if (!t) return out;
    for (let i = 0; i < 64; i++) {
      const r = t + i * 0x34;
      if (u32[(r + 0xc) >> 2] === 10) break;
      const grey = u32[(r + 0x24) >> 2];
      out.push({ ok: u32[(r + 0x18) >> 2] !== 0 && (!grey || u32[grey >> 2] === 0) });
    }
    return out;
  };
  // the row at y (640x480), from the drawn positions: each row reaches halfway to its neighbours
  const rowAt = (y) => {
    if (!layout || frame - drawnAt > 2) return -1;
    const list = rows();
    if (list.length !== layout.length) return -1;   // not a page this module knows how to read
    const mid = layout.map((r) => r.y + 24 * r.s);   // a row's texts are 48 units high at scale 1
    for (let i = 0; i < mid.length; i++) {
      const top = i ? (mid[i - 1] + mid[i]) / 2 : mid[i] - 24 * layout[i].s;
      const bottom = i < mid.length - 1 ? (mid[i] + mid[i + 1]) / 2 : mid[i] + 24 * layout[i].s;
      if (y >= top && y < bottom) return list[i].ok ? i : -1;
    }
    return -1;
  };

  // a point of the screen's 480 layout on the menu's own layout: in a tall mode the menus keep their 4:3 shape around
  // the middle (hud-shape.js, PD200)
  const menuY = (y) => {
    const w = u32[SCREEN_W >> 2], h = u32[SCREEN_H >> 2], s = w && h ? (w * 480) / (640 * h) : 1;
    return host.hudShape && s < 0.999 ? 240 + (y - 240) / s : y;
  };
  const mapUp = () => u32[MAP_MODE >> 2] !== 0 && u32[MENU >> 2] === 0;
  const mapCount = () => Math.min(u32[MAP_COUNT >> 2], 31);
  const unlocked = (i) => i < mapCount() && u32[(MAP + i * MAP_STRIDE + 0x14) >> 2] !== 0;
  // the level under a point of the 640x480 layout (the pictures are in screen pixels)
  const levelAt = (p) => {
    const x = (p.x * u32[SCREEN_W >> 2]) / 640, y = (p.y * u32[SCREEN_H >> 2]) / 480;
    for (let i = 0; i < mapCount(); i++) {
      const r = (MAP + i * MAP_STRIDE) >> 2;
      if (x >= u32[r] && x < u32[r] + u32[r + 2] && y >= u32[r + 1] && y < u32[r + 1] + u32[r + 3]) return unlocked(i) ? i : -1;
    }
    return -1;
  };
  // the fewest presses from the selected level to level t, through unlocked neighbours (as 0x4aea00 allows)
  const mapPath = (t) => {
    const from = u32[MAP_SELECTED >> 2], prev = new Map([[from, null]]), todo = [from];
    while (todo.length) {
      const i = todo.shift();
      if (i === t) break;
      for (let d = 0; d < 4; d++) {
        const n = m.u8[NEIGHBOURS + i * 4 + d];
        if (!prev.has(n) && unlocked(n)) { prev.set(n, [i, MAP_KEYS[d]]); todo.push(n); }
      }
    }
    if (!prev.has(t)) return null;
    const keys = [];
    for (let i = t; prev.get(i); i = prev.get(i)[0]) keys.unshift(prev.get(i)[1]);
    return keys;
  };

  // keys pressed for the game: two frames down, then two up
  const queue = [];
  let held = 0, down = 0, gap = 0, target = -1, enter = false, tries = 0, last = -1;
  const dik = host.input.dikDown;
  host.input.dikDown = (k) => (down && k === held) || dik(k);
  host.menuPointerFrame = () => {
    frame++;
    if (down && --down === 0) gap = 2;
    else if (!down && gap) gap--;
    const inMenu = u32[MENU >> 2] !== 0, onMap = mapUp();
    if (!inMenu) { target = -1; enter = false; }
    if (!onMap) queue.length = 0;
    const mv = host.pointer.moved();
    if (mv && inMenu) { const r = rowAt(menuY(mv.y)); if (r >= 0) target = r; }
    const ck = host.pointer.clicked();
    if (ck && inMenu) { const r = rowAt(menuY(ck.y)); if (r >= 0) { target = r; enter = true; } }
    if (ck && onMap && !queue.length) {
      const t = levelAt(ck), path = t >= 0 ? mapPath(t) : null;
      if (path) queue.push(...path, ENTER);
    }
    if (down || gap) return;
    if (queue.length) { held = queue.shift(); down = 2; return; }
    if (target >= 0) {
      const cur = u32[SELECTED >> 2];
      // a press that moved nothing (a row the original will not go to) ends it
      tries = cur === last ? tries + 1 : 0;
      if (cur !== target && tries < 2) {
        last = cur;
        held = target > cur ? DOWN : UP; down = 2;   // one row per press; the original skips rows it cannot select
        return;
      }
      if (cur !== target) enter = false;
      target = -1; tries = 0; last = -1;
    }
    if (enter && target < 0) { enter = false; held = ENTER; down = 2; }
  };
}
