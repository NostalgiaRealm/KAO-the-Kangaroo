// Controller vibration (PD206). The Windows game has the texts and the on/off flag of a vibration pack (#UseVibPack#,
// 0x4d8a0c) but no code that drives one; the Dreamcast release does. This module sends that release's effects for the
// same events of the Windows program (evidence/dreamcast-vibration.md: every call, its values and the matching routine).
//
//   The Dreamcast library call is pdVibStart(power, frequency, flags, auto stop, inclination). A new call replaces the
//   effect that waits for the frame, and one goes out per drawn frame. Here a hook around each routine decides, from the
//   state the routine itself uses, whether its event happened; take() gives the effect that waits, once per frame.
//   Nothing of the game's memory is written and no result changes.
const HEALTH = 0x4daad0;                         // the hero's health
const CONTACT = 0x566998;                        // ticks until the hero can be touched again
const ENEMIES = 0x513ca0, ENEMY_SIZE = 0x2e0, ENEMY_COUNT = 0x513c30;   // an enemy's state byte; 5: hit by Kao
const AIRBORNE = 0x5ab2a0, FALL = 0x5ab2a8, LAND_WAIT = 0x5ab2b4;       // the vehicles' shared ground state
const HERO = 0x55b07c, ANIM = 0x566044, STUNNED = 0x565934, STARS = 0x5aaf88, ANIM_LOOPS = 0x566040;

const INHALE = 0x80, EXHALE = 0x08;
/** What the pack does with a call: { strength 0..1, ms, hz }. powers run to 7, frequencies from 15; an inclination
 *  counts only with one of its flags; the stop time is one byte of quarter seconds. */
export function pulse(power, freq, flags, stop, inclination) {
  const p = power & 7, hz = Math.max(15, freq), inc = flags & (INHALE | EXHALE) ? Math.abs(inclination) * p : 1;
  return { strength: Math.min(1, p / 7), hz, ms: Math.round(Math.min((1000 * Math.max(1, inc)) / hz, (stop & 0xff) * 250 + 250)) };
}
/** Kao is hurt; also the answer of the Dreamcast's "Use vibration pack: Yes". */
export const TEST_PULSE = pulse(5, 15, INHALE, 1, 1);

export function installRumble(m, host) {
  let waiting = null;
  const { u32, u8, i32 } = m;
  const start = (event, ...call) => { waiting = { event, ...pulse(...call) }; };
  host.rumble = { take() { const w = waiting; waiting = null; return w; } };
  const hooks = m.meta.hooks || {};
  const health = () => i32[HEALTH >> 2];
  const after = (name, fn) => {
    if (!hooks[name]) return;                    // a module built before PD206
    m.wrap(name, (esp, ecx, edx, eax, next) => {
      const done = fn(u32[(esp + 4) >> 2]);
      const r = next(esp, ecx, edx, eax);
      done();
      return r;
    });
  };
  const hurt = () => { const was = health(); return () => { if (health() < was && health() > 0) start('hurt', 5, 15, INHALE, 1, 1); }; };
  after('hurt', hurt);
  after('hurtpush', hurt);
  after('enemyhit', () => {
    const n = Math.min(64, Math.max(0, i32[ENEMY_COUNT >> 2])), was = [];
    for (let i = 0; i < n; i++) was.push(u8[ENEMIES + i * ENEMY_SIZE]);
    return () => { if (was.some((s, i) => s !== 5 && u8[ENEMIES + i * ENEMY_SIZE] === 5)) start('enemy-hit', 7, 30, 0, 600, 7); };
  });
  after('beam', (e) => {
    const holds = u8[e + 0x64] === 1, alive = health() > 0, free = u32[CONTACT >> 2] === 0;
    return () => {
      if (holds) { if (alive) start('beam-held', 7, 15, 0, 1000, 7); }
      else if (free && u32[CONTACT >> 2] === 0x104) start('beam-touch', 7, 15, 0, 100, 7);
    };
  });
  after('fan', (e) => () => {
    const sprite = u32[(u32[(e + 0x14) >> 2] + 0x54) >> 2], fan = u8[sprite + 0x37];   // the blades' alpha, 48..255
    start('hovercraft', Math.trunc(fan / 50) + 1, Math.trunc(fan / 10) + 20, 0, 10, 0);
  });
  after('watercraft', () => () => (u32[AIRBORNE >> 2] ? start('water-air', 5, 50, 0, 30, 0) : start('water', 2, 40, 0, 100, 0)));
  after('snowride', () => {
    const fell = u32[FALL >> 2] === 2, wait = u32[LAND_WAIT >> 2];
    return () => {
      if (u32[AIRBORNE >> 2]) return;
      if (fell && !wait && u32[LAND_WAIT >> 2]) start('snow-landing', 7, 15, 0, 300, 7);
      else if (!waiting || waiting.event !== 'snow-landing') start('snow', 3, 50, 0, 100, 7);
    };
  });
  // the routine puts the stars (class 0x2d) around a stunned hero once and marks them with 0x5aaf88
  after('stuntick', () => {
    const stars = u32[STARS >> 2];
    return () => { if (!stars && u32[STARS >> 2] && u32[HERO >> 2] && u32[ANIM >> 2] === u32[STUNNED >> 2] && u32[ANIM_LOOPS >> 2] < 8) start('stunned', 15, 25, INHALE, 0, 1); };
  });
}
