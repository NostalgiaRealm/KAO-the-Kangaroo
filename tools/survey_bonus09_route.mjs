/** Authored bonus09 route inventory; no simulation or live profile access. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {NativeEvents} from '../src/game/events.js';
import {NativeObjectStates} from '../src/object-state.js';
import {TriangleWorld} from '../src/game/collision.js';

const source = 'public/assets/scenes/bonus.09.json';
const data = JSON.parse(fs.readFileSync(source));
const events = new NativeEvents(data.scripts.prog_ini, data.scripts.prog_run);
if (events.diagnostics.length) throw Error(JSON.stringify(events.diagnostics));
const objects = new NativeObjectStates(data);
const world = new TriangleWorld(data.collisions.filter(p => p.kind === 'static'), 256, {objectStates: objects});
const floor = world.floorAt({x:data.spawn.position[0], y:data.spawn.position[1], z:data.spawn.position[2]}, {above:50, objectMask:9});
const materials = {};
for (const part of data.collisions) for (const flags of part.types) {
  const material = (flags & 60) >> 2;
  materials[material] = (materials[material] || 0) + 1;
}
const inputs = [source, 'src/game/events.js', 'src/game/collision.js', 'src/object-state.js', 'tools/survey_bonus09_route.mjs'];
const report = {
  scope: 'Read-only authored bonus09 geometry, placements and parsed scripts. Initial static floor excludes moving/proxy collision and unexecuted initialization. No CPU traversal, browser/Wine, profile/save writes, earned entry or route-completion claim.',
  sources: Object.fromEntries(inputs.map(p => [p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')])),
  spawn:data.spawn, staticSpawnFloor:floor ? {y:floor.y, normal:floor.normal, owner:floor.object, material:(floor.surfaceFlags & 60) >> 2} : null,
  materials, enemies:data.enemies.length,
  normalCoins:data.bonuses.filter(p => p.type === 0 && (p.difficulty & 2)).length,
  pickups:data.bonuses,
  moving:data.motionObjects.map(m => ({id:m.id, name:m.name, flags:m.flags, position:m.position,
    tracks:m.tracks.map(t => ({frameCount:t.frameCount, frameTicks:t.frameTicks, loop:t.loop, positionKeys:t.positionKeys.map(k => ({frame:k.frame, position:k.position}))}))})),
  zones:data.zones, initialRules:events.initial.rules, runningRules:events.running.rules,
  timeScope:'Authored trap delays expand to10 and30 script frames (40 and120 logical ticks at4 ticks/frame). No global count-start/count-stop timer appears in these programs; finish-zone vNext is the authored return trigger. Source only; departure safety margins remain unmeasured.'
};
const output='evidence/browser/bonus09-source-survey.json';
fs.writeFileSync(output, JSON.stringify(report,null,2)+'\n', {flag:'wx'});
console.log(JSON.stringify({output, spawn:report.spawn.position, floor:report.staticSpawnFloor, materials, enemies:report.enemies, normalCoins:report.normalCoins, moving:report.moving.length, rules:report.runningRules.length},null,2));
