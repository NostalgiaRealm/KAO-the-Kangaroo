// Controller vibration (PD206): the pulses of recomp/host/rumble.js on the browser's gamepad.
//
//   The Dreamcast release drives one motor: a strength and a frequency (15 to 50 Hz), evidence/dreamcast-vibration.md. A
//   browser pad has two motors with fixed frequencies, a slow strong one and a fast weak one (Gamepad API dual-rumble),
//   so a pulse goes to the strong motor at its strength, and the higher its frequency the more of it to the weak one:
//   an adaptation, the frequency itself cannot be set.
//   A pulse goes to the pad that plays (gamepad.js: the first one connected). It stops when the game pauses, the page
//   loses the focus or is hidden, the pad is let go or the game ends, and nothing waits to be made up afterwards.
//   Pads or browsers without vibration (Firefox, most desktops' Safari) do nothing.
export const TEST_PULSE = { strength: 5 / 7, hz: 15, ms: 500 };   // the Dreamcast menu's own when switched on

export function startVibration({ enabled, playing }) {
  let pad = null, until = 0, last = null;
  const log = [];                                // for the checks: what was sent
  const active = () => [...(navigator.getGamepads?.() || [])].find((p) => p && p.connected) || null;
  const motors = (r) => ({ strongMagnitude: Math.min(1, r.strength), weakMagnitude: Math.min(1, r.strength * Math.min(1, Math.max(0, (r.hz - 10) / 40))) });
  const note = (e) => { log.push(e); if (log.length > 200) log.shift(); };
  const stop = () => {
    if (!pad) return;
    const p = pad;
    pad = null; until = 0; last = null;
    note({ stop: true, pad: p.index });
    try { p.vibrationActuator?.reset?.()?.catch?.(() => {}); } catch { /* the pad is gone */ }
  };
  const send = (r) => {
    const p = active(), now = performance.now();
    if (!p) { stop(); return; }
    if (pad && pad.index !== p.index) stop();
    if (!p.vibrationActuator?.playEffect) return;
    // an effect that goes on (a beam, the hovercraft) comes every frame: sent again only near its end or when it changes
    if (last && last.event === r.event && Math.abs(last.strength - r.strength) < 0.05 && Math.abs(last.hz - r.hz) < 3 && until - now > 80) return;
    pad = p; last = r; until = now + r.ms;
    note({ event: r.event, pad: p.index, ms: Math.round(r.ms), ...motors(r) });
    try { p.vibrationActuator.playEffect('dual-rumble', { startDelay: 0, duration: Math.min(5000, Math.round(r.ms)), ...motors(r) })?.catch?.(() => {}); } catch { /* not this effect */ }
  };
  const halt = () => stop();
  window.addEventListener('blur', halt);
  window.addEventListener('pagehide', halt);
  document.addEventListener('visibilitychange', () => { if (document.hidden) stop(); });
  window.addEventListener('gamepaddisconnected', (e) => { if (pad && pad.index === e.gamepad.index) { pad = null; until = 0; last = null; } });
  return {
    /** A pulse of the game. */
    play(r) { if (enabled() && playing() && document.hasFocus() && !document.hidden) send(r); },
    /** The setting was switched on. */
    test() { send({ event: 'test', ...TEST_PULSE }); },
    /** Each frame: a pause menu or the end of play ends what still runs. */
    update() { if (pad && performance.now() > until) { pad = null; last = null; } else if (pad && last.event !== 'test' && !playing()) stop(); },
    stop, log,
  };
}
