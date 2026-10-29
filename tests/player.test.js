import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import { NativePlayer, parseAnimationDefinition, sampleRootMotion } from '../src/game/player.js';
const modelPath = new URL('../public/assets/models/charact/denis.win/output.bin.json', import.meta.url);
const textPath = new URL('../decoded/charact/denis.win/anim3.def', import.meta.url);
const available = fs.existsSync(modelPath) && fs.existsSync(textPath);
const model = available ? JSON.parse(fs.readFileSync(modelPath, 'utf8')) : null;
const text = available ? fs.readFileSync(textPath, 'utf8') : null;
const input = actions => ({ held: new Set(actions), pressed: new Set(), released: new Set() });
// These ready-controller fixtures begin immediately before an established graph wrap.
const create = () => {const p=new NativePlayer(model,text,{initialAnimation:'stop'});p.restorePhase({phase:4,drawPhase:3,quarterStep:false});return p;};

test('original animation graph retains ordered hold-release jump transitions', { skip: !available }, () => {
  const graph = parseAnimationDefinition(text);
  assert.equal(graph.config.ForwardSpeed, 2.3);
  assert.equal(graph.config.GravityDelta, 0.2);
  assert.equal(graph.config.NoHurtTime, 62);
  assert.ok(graph.rules.some(r => r.source === 'jmp2' && r.target === 'jmp3' && r.conditions.includes('!JUMP')));
  assert.equal(graph.config.TurnSpeed, 1.08);
});
test('root motion reads separate original vector block and wraps samples', { skip: !available }, () => {
  const jump = model.motions.find(m => m.name === 'jmp1');
  assert.ok(Math.abs(sampleRootMotion(jump, 0)[2] - 40.503990173339844) < 1e-6);
  assert.deepEqual(sampleRootMotion(jump, jump.frameCount), sampleRootMotion(jump, 0));
  assert.deepEqual(sampleRootMotion(jump, 0.5), jump.rootMotion[0].map((v, i) => (v + jump.rootMotion[1][i]) / 2));
});
test('steady run uses root motion, matching measured native 208.205 units per second', { skip: !available }, () => {
  const player = create();
  for (let i = 0; i < 80; i++) player.update(input(['forward']));
  const before = player.position.z;
  for (let i = 0; i < 125; i++) player.update(input(['forward']));
  // CSV is strafe/forward/backward/turn: run's forward multiplier is zero.
  // Native reference/forward-100.json measured 208.2048 units/second.
  assert.ok(Math.abs(player.position.z - before + 6.662614 / 4 * 125) < 0.001);
});
test('opposite directions cancel without diagonal normalization', { skip: !available }, () => {
  const player = create();
  for (let i = 0; i < 100; i++) player.update(input(['forward', 'backward', 'turnLeft', 'turnRight']));
  assert.equal(player.position.z, 0); assert.equal(player.yawUnits, 0);
});
test('native push acquisition enters PushAni and canceled forward releases with PushNumIFrames', {skip:!available},()=>{
 const p=create();p.pushables={active:{id:5},release(){this.active=null;}};p.pushStarted=true;
 p.advanceAnimation(input(['forward']));assert.equal(p.animation,'pusse');assert.equal(p.blendFrames,7);
 p.advanceAnimation(input(['forward','backward']));assert.equal(p.pushables.active,null);assert.equal(p.animation,'stop');assert.equal(p.blendFrames,7);
});
test('left and right retain native unsigned yaw direction and 196-unit turn step', { skip: !available }, () => {
  const left = create(), right = create();
  left.update(input(['turnLeft'])); right.update(input(['turnRight']));
  assert.equal(left.yawUnits, 0); assert.equal(right.yawUnits, 0);
  left.update(input(['turnLeft'])); right.update(input(['turnRight']));
  assert.equal(left.yawUnits, 65536 - 196); assert.equal(right.yawUnits, 196);
});
test('eligible Look diverts arrows, retains jump, and requires follow camera', { skip: !available }, () => {
  const p = create();
  for (let i = 0; i < 60; i++) p.update(input(['look', 'forward', 'turnRight']));
  assert.deepEqual(p.position, { x: 0, y: 0, z: 0 }); assert.equal(p.yawUnits, 0);
  assert.equal(p.cameraLookActive, true);
  p.update(input(['look', 'jump'])); assert.equal(p.animation, 'jmp1');
  assert.equal(p.lookEligible, false);
  const q = create(); q.cameraFollow = false;
  q.update(input(['look', 'forward'])); assert.equal(q.animation, 'run');
});
test('glove input and release frame require a live target and consume only on launch', { skip: !available }, () => {
  const blocked = create(); blocked.gloves = 2;
  blocked.update(input(['glove'])); assert.equal(blocked.animation, 'stop'); assert.equal(blocked.gloves, 2);
  const p = create(); p.gloves = 2;
  const target = { id: 4 }; p.findGloveTarget = () => target;
  let event;
  for (let i = 0; i < 100; i++) { p.update(input(i < 4 ? ['glove'] : [])); event ||= p.events.find(e => e.attack === 'glove'); }
  assert.equal(event.target, target); assert.equal(event.frame, 15); assert.equal(p.gloves, 1); assert.equal(p.gloveInFlight, true);
  const lost = create(); lost.gloves = 2; lost.findGloveTarget = () => lost.tick < 8 ? target : null;
  for (let i = 0; i < 100; i++) lost.update(input(i < 4 ? ['glove'] : []));
  assert.equal(lost.gloves, 2); assert.equal(lost.gloveInFlight, false);
});
for (const [name, action] of [['forward-100', 'forward'], ['backward-60', 'backward'], ['strafe-left-60-steady', 'strafeLeft']]) {
  const path = new URL(`../evidence/reference/${name}.json`, import.meta.url);
  test(`native-map XZ movement agrees exactly with trace ${name}`, { skip: !available || !fs.existsSync(path) }, () => {
    const trace = JSON.parse(fs.readFileSync(path, 'utf8')), first = trace.samples[0];
    const p = new NativePlayer(model, text, { position: { x: first.position[0], y: first.position[1], z: first.position[2] },
      yawUnits: first.yaw, initialAnimation: model.motions[first.source_anim].name });
    p.sourceFrame = first.source_frame; p.targetFrame = first.target_frame; p.tick = first.tick + 1;
    // Captured steady trace starts after a processed tick; retain its aligned local phase.
    p.restorePhase({phase:(first.tick&3)+1,drawPhase:first.tick&3,quarterStep:!(first.tick&3)});
    let compared = 0;
    for (const native of trace.samples.slice(1)) {
      while (p.tick <= native.tick) p.update(input(p.tick > trace.events[0].tick && p.tick <= trace.events[1].tick ? [action] : []));
      assert.equal(p.position.x, native.position[0], `X at ${native.tick}`);
      assert.equal(p.position.z, native.position[2], `Z at ${native.tick}`);
      compared++;
    }
    assert.ok(compared > 200);
  });
}
test('real jump root motion yields larger held jump than tap and lands', { skip: !available }, () => {
  function jump(heldTicks) {
    const player = create(); let max = 0;
    for (let i = 0; i < 300; i++) {
      player.update(input(i < heldTicks ? ['jump'] : [])); max = Math.max(max, player.position.y);
    }
    assert.equal(player.position.y, 0); return max;
  }
  assert.ok(jump(50) > jump(4) + 50);
});
test('tick replay is identical across render batching, including stalls', { skip: !available }, () => {
  const run = groups => {
    const player = create(); let tick = 0;
    for (const count of groups) for (let i = 0; i < count; i++, tick++) {
      const actions = tick < 200 ? ['forward'] : [];
      if (tick >= 45 && tick < 75) actions.push('jump');
      if (tick >= 160 && tick < 185) actions.push('turnRight');
      player.update(input(actions));
    }
    return [player.position, player.animation, player.sourceFrame, player.yawUnits];
  };
  const reference = run(Array(250).fill(1));
  for (const groups of [Array(50).fill(5), [40, 1, 1, 83, 25, 100], Array(125).fill(2)]) assert.deepEqual(run(groups), reference);
});
for (const name of ['jump-tap-4', 'jump-held-50']) {
  const path = new URL(`../evidence/reference/${name}.json`, import.meta.url);
  test(`all jump positions and animation frames agree with native trace ${name}`, { skip: !available || !fs.existsSync(path) }, () => {
    const trace = JSON.parse(fs.readFileSync(path, 'utf8'));
    const first = trace.samples.find(s => model.motions[s.source_anim].name === 'jmp1');
    const baseline = trace.samples[0].position[1];
    const player = new NativePlayer(model, text, { position: { x: 0, y: baseline, z: 0 }, initialAnimation: 'stop' });
    player.restorePhase({phase:4,drawPhase:3,quarterStep:false}); //First observed jump sample is a graph-wrap update.
    const samples = new Map(trace.samples.map(s => [s.tick, s]));
    let compared = 0;
    for (let i = 0; i < 120; i++) {
      player.update(input(i < trace.requested_hold_ticks ? ['jump'] : []));
      const native = samples.get(first.tick + i); if (!native) continue;
      assert.ok(Math.abs(player.position.y - native.position[1]) < 0.001, `vertical position at jump tick ${i}`);
      assert.deepEqual([player.sourceAnimation, player.sourceFrame, player.animation, player.targetFrame],
        [model.motions[native.source_anim].name, native.source_frame, model.motions[native.target_anim].name, native.target_frame], `animation at jump tick ${i}`);
      compared++;
    }
    assert.ok(compared > 110);
  });
}
