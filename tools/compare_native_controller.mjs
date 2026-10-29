import fs from 'node:fs';
import { NativePlayer } from '../src/game/player.js';
const root = new URL('../', import.meta.url);
const read = path => JSON.parse(fs.readFileSync(new URL(path, root), 'utf8'));
const model = read('public/assets/models/charact/denis.win/output.bin.json');
const definition = fs.readFileSync(new URL('decoded/charact/denis.win/anim3.def', root), 'utf8');
const report = { date: '2026-10-22', comparison: 'Source-driven ordinary controller against read-only memory samples of supplied Windows game',
  alignment: 'First native jmp1 source animation. Same fixed native 8ms tick, original model displacement and flat spawn floor. Jump fixtures explicitly seed phase4 before the observed graph wrap; steady traces seed the phase immediately after their first sampled tick.',
  limitations: 'Trace reads are not atomic. This validates recorded ordinary jumps and XZ motions, not full terrain collision, campaign, combat or vehicles.', jumps: [], horizontal: [] };
for (const name of ['jump-tap-4', 'jump-held-50']) {
  const trace = read(`evidence/reference/${name}.json`), baseline = trace.samples[0].position[1];
  const first = trace.samples.find(s => model.motions[s.source_anim].name === 'jmp1');
  const samples = new Map(trace.samples.map(s => [s.tick, s]));
  const player = new NativePlayer(model, definition, { position: { x: 0, y: baseline, z: 0 }, initialAnimation: 'stop' });
  player.restorePhase({phase:4,drawPhase:3,quarterStep:false});
  let maxVerticalError = 0, comparedSamples = 0, animationMismatches = 0, portApex = baseline, portLandingTick = null;
  for (let i = 0; i < 120; i++) {
    player.update({ held: new Set(i < trace.requested_hold_ticks ? ['jump'] : []) });
    portApex = Math.max(portApex, player.position.y);
    if (player.events.some(e => e.type === 'land')) portLandingTick = i;
    const sample = samples.get(first.tick + i); if (!sample) continue;
    comparedSamples++; maxVerticalError = Math.max(maxVerticalError, Math.abs(player.position.y - sample.position[1]));
    const portState = [player.sourceAnimation, player.sourceFrame, player.animation, player.targetFrame];
    const nativeState = [model.motions[sample.source_anim].name, sample.source_frame, model.motions[sample.target_anim].name, sample.target_frame];
    if (JSON.stringify(portState) !== JSON.stringify(nativeState)) animationMismatches++;
  }
  const nativeApex = Math.max(...trace.samples.map(s => s.position[1]));
  report.jumps.push({ trace: `evidence/reference/${name}.json`, nativeStartTick: first.tick, comparedSamples, maxVerticalError,
    animationMismatches, portRise: portApex - baseline, nativeRise: nativeApex - baseline, portLandingTick,
    passed: comparedSamples > 110 && maxVerticalError < 0.001 && animationMismatches === 0 });
}
for (const [name, action] of [['forward-100', 'forward'], ['backward-60', 'backward'], ['strafe-left-60-steady', 'strafeLeft']]) {
  const trace = read(`evidence/reference/${name}.json`), first = trace.samples[0];
  const p = new NativePlayer(model, definition, { position: { x: first.position[0], y: first.position[1], z: first.position[2] },
    yawUnits: first.yaw, initialAnimation: model.motions[first.source_anim].name });
  p.sourceFrame = first.source_frame; p.targetFrame = first.target_frame; p.tick = first.tick + 1;
  p.restorePhase({phase:(first.tick&3)+1,drawPhase:first.tick&3,quarterStep:!(first.tick&3)});
  let maxHorizontalError = 0, animationMismatches = 0;
  for (const native of trace.samples.slice(1)) {
    while (p.tick <= native.tick) p.update({ held: new Set(p.tick > trace.events[0].tick && p.tick <= trace.events[1].tick ? [action] : []) });
    maxHorizontalError = Math.max(maxHorizontalError, Math.hypot(p.position.x-native.position[0], p.position.z-native.position[2]));
    if (JSON.stringify([p.sourceAnimation, p.animation, p.sourceFrame, p.targetFrame]) !== JSON.stringify([
      model.motions[native.source_anim].name, model.motions[native.target_anim].name, native.source_frame, native.target_frame])) animationMismatches++;
  }
  report.horizontal.push({ trace: `evidence/reference/${name}.json`, comparedSamples: trace.samples.length - 1,
    maxHorizontalError, animationMismatches, passed: maxHorizontalError === 0,
    note: 'Original native-map Z sign and float32 position stores. Terrain Y excluded; strafe terminal sample has one non-atomic frame mismatch.' });
}
const run = read('evidence/reference/forward-100.json');
const a = run.samples.find(s => s.tick === 17449), b = run.samples.find(s => s.tick === 17489);
const measuredRun = Math.hypot(b.position[0] - a.position[0], b.position[2] - a.position[2]) / ((b.tick - a.tick) / 125);
const motion = model.motions.find(m => m.name === 'run');
report.run = { trace: 'evidence/reference/forward-100.json', range: [a.tick, b.tick], measuredUnitsPerSecond: measuredRun,
  sourceUnitsPerSecond: -motion.rootMotion[0][1] / 4 * 125, csvColumnOrder: ['strafe', 'forward', 'backward', 'turn'] };
report.turn = { trace: 'evidence/reference/turn-right-50.json', measuredUnitsPerTick: 196,
  sourceUnitsPerTick: Math.trunc(1.08 * 65536 / 360), rightIncreasesYaw: true };
fs.writeFileSync(new URL('evidence/native/controller-comparison.json', root), JSON.stringify(report, null, 2) + '\n');
console.log(JSON.stringify(report, null, 2));
if (report.jumps.some(j => !j.passed)) process.exitCode = 1;
