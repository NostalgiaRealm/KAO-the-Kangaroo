/** Test response only: retain the shipped level and progression and place a
 * fresh player on the original floor within its existing bonus zone. Restore
 * the zone activation normally supplied by the bypassed approach trigger.
 * This is deliberately not an earned route or a campaign-completion fixture. */
export const PORTAL_FIXTURE_SPAWN = Object.freeze([-1440, 6.514678955078125, 3008]);
export const PORTAL_FIXTURE_SETUP = '\nz_zone_z3.vEnableObjects(T)\n';
export const BONUS_RETURN_TARGET = Object.freeze([527.7000122070312, -2323.699951171875]);
export const BONUS_HURT_FIXTURE_SETUP='\nc_Denis.vHurt(65):80\n';
//Keep the existing floor support active while withholding only the portal
//predicate. Delaying support itself makes this isolated spawn fall away.
export const PORTAL_CARRIED_HEALTH_SETUP=PORTAL_FIXTURE_SETUP+'z_zone_bonus.vEnable(F)\nz_zone_bonus.vEnable(T):84\nc_Denis.vHurt(35):80\n';

export function portalEntryFixture(source) {
  if (source.id !== 'level.01') throw new Error('Portal fixture requires the original Level 1 response');
  const data = structuredClone(source);
  data.spawn.position = [...PORTAL_FIXTURE_SPAWN];
  data.scripts.prog_ini += PORTAL_FIXTURE_SETUP;
  return data;
}

export function portalCarriedHealthFixture(source){
  const data=portalEntryFixture(source);
  data.scripts.prog_ini=source.scripts.prog_ini+PORTAL_CARRIED_HEALTH_SETUP;
  return data;
}

/**One queued original script action at tick320, past release-mode startup
 * protection. The hurt return variant remains an isolated test response. */
export function bonusHurtFixture(source){
  if(source.id!=='bonus.01')throw new Error('Hurt return fixture requires bonus01');
  const data=structuredClone(source);data.scripts.prog_ini+=BONUS_HURT_FIXTURE_SETUP;return data;
}

/** Check observed end-of-render states. A slow display can skip intermediate
 * physics states, including the one zero-scale tick; the original x86/CPU
 * fixtures cover those states without requiring a particular display rate. */
export function summarizePortalDeparture(rows, scene, kind) {
  const active = rows.filter(r => r.scene === scene && r.leave?.state === 2 && r.leave.transition?.kind === kind);
  if (!active.length) throw new Error(`No ${kind} departure observed in ${scene}`);
  const violations = [], seen = new Set();
  const f = Math.fround;
  for (const row of active) {
    const l = row.leave;
    if (l.duration !== 124 || l.transition.due - l.transition.start !== 125) violations.push({tick:row.tick,rule:'duration'});
    const scale = f(f(l.duration - l.elapsed) / f(l.duration));
    if (l.renderScale !== scale || !l.meshScale?.every(v => v === scale && Number.isFinite(v))) violations.push({tick:row.tick,rule:'scale'});
    if (row.state.animation !== 'leave') violations.push({tick:row.tick,rule:'animation'});
    // Once elapsed reaches duration the native tail stops overriding ordinary
    // movement. Do not incorrectly constrain any later position to the portal.
    if (l.elapsed < l.duration) {
      const weight = f(f(l.elapsed) / f(l.duration));
      for (const axis of ['x','y','z']) {
        const expected = f(f(f(l.target[axis] - l.origin[axis]) * weight) + l.origin[axis]);
        if (row.state[axis] !== expected) violations.push({tick:row.tick,rule:`position.${axis}`,actual:row.state[axis],expected});
      }
    }
    if (![row.state.x,row.state.y,row.state.z].every(Number.isFinite)) violations.push({tick:row.tick,rule:'finite-position'});
    seen.add(l.elapsed);
  }
  const first = active[0], last = active.at(-1);
  return {
    scene,kind,samples:active.length,elapsedSamples:seen.size,
    firstTick:first.tick,lastTick:last.tick,
    minimumScale:Math.min(...active.map(r=>r.leave.renderScale)),
    origin:first.leave.origin,target:first.leave.target,transition:first.leave.transition,
    violations,
  };
}
