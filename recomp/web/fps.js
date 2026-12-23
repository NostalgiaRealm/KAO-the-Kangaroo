// The FPS counter (PD211), off unless the setting is on: pictures the game drew in the last second, measured on the page
// at every drawn frame. Shown while a level, the map, a film or a menu runs; at the left edge between the HUD's rows and
// the touch controls.
export function startFps(root, on) {
  let count = 0, since = performance.now(), shown = '';
  return {
    frame() {
      count++;
      const now = performance.now(), ms = now - since;
      if (ms < 500) return;
      const text = `${Math.round((count * 1000) / ms)} FPS`;
      count = 0; since = now;
      if (on() && text !== shown) root.textContent = shown = text;
    },
    update() { root.hidden = !on(); count = 0; since = performance.now(); },
  };
}
