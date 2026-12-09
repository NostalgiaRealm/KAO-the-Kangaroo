// Skipping the startup logos and the films (the 1.x port's PD035, PD100, PD158, PD160; PD167 here).
//
//   What the original has (read: kao.exe 0x44c1e0, 0x4a78f0, 0x44bdd0; docs/startup-menu-loading.md)
//   - The startup runs each of its pieces through the loop runner 0x4a78f0(callback, arg), which calls callback(arg)
//     once per pass of the message loop until it returns non-zero: the Titus splash is the fade waits 0x44bbb0 around
//     the hold 0x44bc40 (more than 120 ticks), then the films x-ray.avi and tate.avi (0x44c120: 0x418810 shows the
//     frame of the time since the film began; past the last frame 0x418740 closes it). Then the in-engine intro
//     (scene movies/intro) runs in the game loop 0x44bdd0(1), and the menus and the game in 0x44bdd0(0).
//   - Splash, fades and films all run on the game's clock (timeGetTime and the timer 0x4a4cb0 read it). No key ends
//     them: the logos cannot be skipped in the original.
//   - Escape ends a film scene: 0x44bdd0 returns 1 for the intro when the key code 0x55a6b0 is 1 (Escape), and the
//     outro (movies/outro) then goes on to the credits. 0x45c520 is non-zero while a film scene runs.
//
//   What this module does
//   - It tells the page which part runs (phase()): LOGOS from the first logo callback until the intro's loop starts,
//     FILM while a film scene runs outside a menu, NONE otherwise.
//   - A skip of the logos (fast()) lets the original code play them to their end, only faster than they can be seen:
//     the browser's clock runs FAST times faster while it lasts and the frames are not paced (recomp/web/worker.js).
//     Nothing of the game's memory is written: the fades end, the splash's hold is over and the films reach their
//     last frame on the game's own clock, and 0x418740 closes each film as when it plays out. The skip ends when the
//     intro's loop starts, before the intro takes its first time.
//   - A film is skipped by the page with the original's own key, Escape (recomp/web/skip.js).
export const PHASE = { NONE: 0, LOGOS: 1, FILM: 2 };

// Callbacks as 0x44c1e0 pushes them: their incremental-linking thunks (JMP rel32 to the function, assembly.tsv of the
// decompile), with the functions themselves for a caller that pushes those.
const LOGO_CALLBACKS = new Set([0x4016ef, 0x44bbb0, 0x4012c6, 0x44bc40, 0x4031d4, 0x44c120]);
const GAME_LOOP = new Set([0x401e92, 0x44bdd0]);
const MENU = 0x557d40;                        // non-zero while a menu is up (main, difficulty, pause)
const FILM_ON = 0x563d18, FILM_OFF = 0x563d28; // 0x45c520: FILM_ON unless FILM_OFF

export function installSkip(m, host) {
  const state = {
    startup: true,          // before the first pass of the game loop 0x44bdd0
    logos: false,           // a logo callback has run in the startup
    requested: () => false, // the page asks for the logos to be skipped (worker.js)
    fast() { return this.startup && this.logos && this.requested(); },
    phase() {
      if (this.startup && this.logos) return PHASE.LOGOS;
      const film = m.u32[FILM_OFF >> 2] === 0 && m.u32[FILM_ON >> 2] !== 0;
      return film && m.u32[MENU >> 2] === 0 ? PHASE.FILM : PHASE.NONE;
    },
  };
  host.skip = state;
  if (!m.meta.hooks || !m.meta.hooks.runloop) return state;   // a module built without the hook: nothing to skip
  m.wrap('runloop', (esp, ecx, edx, eax, next) => {
    const cb = m.u32[(esp + 4) >> 2];
    if (GAME_LOOP.has(cb)) state.startup = false;
    else if (state.startup && LOGO_CALLBACKS.has(cb)) state.logos = true;
    return next(esp, ecx, edx, eax);
  });
  return state;
}
