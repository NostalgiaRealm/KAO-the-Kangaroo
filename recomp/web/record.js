// Input routes for the functional parity job (?record on the page, docs/functional-parity.md "Routes").
//
// A route is a game played in the browser that the headless driver (tools/parity/driver.mjs) replays frame for frame.
// For that the recording game runs as the driver does: its clock moves 1/60 s per presented frame and nothing else
// (kao.exe reads its time with timeGetTime, QueryPerformanceCounter and rdtsc, win32.js VirtualClock), the date the C
// runtime seeds rand from is the driver's, and the input the game reads during a frame is the state latched at the end
// of the previous one. The page's wide modes, the pointer on the menus and the skip of the logos are off; they change
// what the game computes (projection, menu rows, the logos' clock). What the route stores: kao.ini, the host options,
// the saves the game started with, every change of the latched input with its frame, and every 60 frames a check
// (scene, the hero's position 0x56602c, lives 0x56600c, health 0x55a8fc) that the replay must meet.
import { IN, CTRL } from './shared.js';

export const ROUTE_FORMAT = 'kao-route-1';
export const FIXED_DATE = Date.UTC(2000, 9, 9, 12);   // tools/parity/driver.mjs
export const DEADZONE_INDEX = IN.SIZE;                  // the route's index for the Options' dead zone (CTRL.DEADZONE)

const b64 = (u8) => { let s = ''; for (let i = 0; i < u8.length; i += 0x8000) s += String.fromCharCode(...u8.subarray(i, i + 0x8000)); return btoa(s); };

/** The state check the route keeps every 60 frames and the replay compares (also tools/parity/route.mjs). */
export function routeCheck(m, frame) {
  const u32 = m.u32, f32 = m.f32;
  return [frame, u32[0x55a888 >> 2] >>> 0, u32[0x55a88c >> 2] >>> 0, u32[0x55b07c >> 2] ? 1 : 0, u32[0x6473cc >> 2] ? 1 : 0, u32[0x557d40 >> 2] ? 1 : 0,
    Math.round(f32[0x56602c >> 2] * 10), Math.round(f32[0x566030 >> 2] * 10), Math.round(f32[0x566034 >> 2] * 10), u32[0x56600c >> 2] >>> 0, u32[0x55a8fc >> 2] >>> 0];
}

/** Sets up a recording game in the worker: changes host (before new Game), returns { input, clockSetup, frame }. */
export function startRecording(host, { ctrl, input, ini, saves, module, language, post }) {
  const latch = new Int32Array(IN.SIZE + 1);
  const events = [], checks = [];
  let frame = 0, lastPost = 0;
  // Sleep moves the game's clock as in the driver (kao-win32.js) instead of the thread's real time
  Object.assign(host, { wideMode: null, responsive: false, pointer: null, sleep: null, fixedDate: FIXED_DATE, screen: { width: 640, height: 480, bits: 32 } });
  host.input = {
    keyDown: (vk) => latch[IN.VK + (vk & 0xFF)] !== 0,
    dikDown: (k) => latch[IN.DIK + (k & 0xFF)] !== 0,
    joyAxis: (k) => latch[k ? IN.JOY_Y : IN.JOY_X],
    joyButton: (k) => latch[IN.JOY_BUTTONS + k] !== 0,
    deadzone: () => latch[DEADZONE_INDEX],
    mouseX: 320, mouseY: 240, mouseButtons: 0, takeMouseDelta: () => null, setMouse() {},
  };
  const savesB64 = {};
  for (const [n, bytes] of Object.entries(saves || {})) savesB64[n] = b64(new Uint8Array(bytes));
  const route = () => ({ format: ROUTE_FORMAT, module, language, created: new Date().toISOString(), ini,
    host: { textures32: !!host.textures32, hudShape: !!host.hudShape, fullRateEffects: !!host.fullRateEffects },
    saves: savesB64, frames: frame, events: events.slice(), checks: checks.slice() });
  return {
    /** End of a presented frame (worker.js waitFrame): the game's 1/60 s, then the input for the next frame. */
    frame(game) {
      frame++;
      game.clock.advance(1 / 60);
      if (host.runThreads) host.runThreads();
      for (let i = 0; i <= IN.SIZE; i++) {
        if (i === IN.SEQ) continue;
        let v = i === DEADZONE_INDEX ? Atomics.load(ctrl, CTRL.DEADZONE) : Atomics.load(input, i);
        if (i < IN.SEQ || i >= IN.JOY_BUTTONS && i < IN.SIZE) v = v ? 1 : 0;   // keys and buttons: down or up, not who holds them
        if (latch[i] !== v) { latch[i] = v; events.push([frame, i, v]); }
      }
      if (frame % 60 === 0) checks.push(routeCheck(game.m, frame));
      // the page asks for the route (its Save button), and every 30 s it gets one in case the tab goes
      const asked = Atomics.exchange(ctrl, CTRL.REC, 0) !== 0;
      if (asked || frame - lastPost >= 1800) { lastPost = frame; post({ t: 'route', route: route(), asked }); }
      Atomics.store(ctrl, CTRL.RECFRAME, frame);
    },
  };
}
