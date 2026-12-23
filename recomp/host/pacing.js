// Drawing at the display's rate (PD205): what in the original counts drawn frames.
//
//   The game loop 0x44aad0 advances the world in ticks of 8 ms by the clock (0x4a4cb0) and then draws once: a frame
//   covers as many ticks as have passed, at least one. The world's speed therefore does not depend on the frame rate,
//   and 125 different frames a second is the most the program can make. One thing counts frames instead: the flash of a
//   chosen menu row, 0x55ac30, goes down by one per drawn frame (0x459e40), and the row's action runs at zero. At a
//   higher rate the flash would end sooner. steadyMenu gives a frame's step back until a sixtieth of a second has
//   passed, so it lasts as long as at 60 frames a second, the port's rate until 2.2.0.
export const TICK_MS = 8;
const FLASH = 0x55ac30, FLASH_ROW = 0x55ac6c;

export function installPacing(m, host) {
  const { u32 } = m;
  let was = 0, due = 0;
  /** At a present; ms: the game's time since the last one. */
  host.steadyMenu = (ms) => {
    const now = u32[FLASH >> 2];
    if (!u32[FLASH_ROW >> 2] || now === 0) { was = now; due = 0; return; }
    if (now === was - 1) {
      due += (ms * 60) / 1000;
      if (due < 0.999) u32[FLASH >> 2] = was; else { was = now; due = Math.min(1, due - 1); }
    } else { was = now; due = 0; }
  };
}
