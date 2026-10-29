/** Read-only Boss2 observations. No keys, transport, engine setters or stepping.
 * Geometry shares the source implementation already checked against native
 * 40cca0/41c1b0. Eligibility describes an attack resolved NOW, not a promise
 * that a newly pressed key will connect several simulation ticks later. */
import {actorBounds, playerIntersectsActor} from '../src/game/combat.js';

export function boss02Phase(actor, bosses) {
  if (actor.state === 8) return bosses.exited ? 'exit-dispatched' : 'inactive';
  if (actor.state === 0x48) return 'dying';
  if (actor.state === 0x20) {
    if (actor.animationSlot === 4) return 'hit-recovery';
    if (actor.animationSlot === 3) return 'successful-attack-recovery';
    if (actor.animationSlot === 2) return actor.frame < 62 && !bosses.winLock
      ? 'missed-attack-vulnerable' : 'missed-attack-recovery';
  }
  if (actor.state === 4 && actor.animationSlot === 6) return 'attack1';
  if (actor.state === 4 && actor.pendingMotion?.slot === 6) return 'attack1-pending';
  if (actor.state === 2) return 'chase';
  if (actor.state === 1) return actor.cooldown > 0 ? 'patrol-cooldown' : 'patrol';
  return 'unclassified';
}

export function boss02MeleeNow(actor, player, bosses, coordinateZ = player.coordinateZ ?? 1) {
  const relative = Math.fround(Math.atan2(actor.position.x - player.position.x,
    (actor.position.z - player.position.z) * coordinateZ) * 180 / Math.PI
    - (player.yawUnits & 65535) * 360 / 65535);
  const bounds = actorBounds(actor);
  const reach80 = !!bounds && playerIntersectsActor(player, actor, 80, coordinateZ);
  const close12 = !!bounds && playerIntersectsActor(player, actor, 12, coordinateZ);
  const facing = relative > -260 && relative < -110;
  const window = actor.specialType === 1 && actor.state === 0x20
    && actor.animationSlot === 2 && actor.frame < 62 && !bosses.winLock;
  return {window, boundsAvailable: !!bounds, reach80, close12, facing, relative,
    eligible: window && reach80 && (facing || close12)};
}

/** Call with explicit handles captured from the owned scene. The caller must
 * also capture its public scene/mode and pending systems; this tool never
 * searches an inspector or obtains a live scene handle itself. */
export function observeBoss02({tick, scene, mode, player, enemies, bosses,
  pending = [], coordinateZ = player.coordinateZ ?? enemies.coordinateZ ?? 1}) {
  const actors = enemies.actors ?? enemies;
  const matching = actors.filter(actor => actor.specialType === 1);
  if (scene !== 'boss.02' || matching.length !== 1)
    throw new Error('Expected the owned boss.02 scene and exactly one Boss2 actor');
  if (!Number.isInteger(tick)) throw new Error('Missing simulation tick');
  const a = matching[0], motion = a.model?.motions[a.motion];
  const pose = value => value ? {...value} : null;
  return {
    schema: 1, tick, scene, mode, coordinateZ, pending: [...pending],
    player: {position: pose(player.position), yawUnits: player.yawUnits,
      health: player.health, lives: player.lives, grounded: player.grounded,
      fallTicks: player.fallTicks, deathTicks: player.deathTicks,
      enemyContactUntil: player.enemyContactUntil,
      contactTicksRemaining: Math.max(0, (player.enemyContactUntil ?? 0) - tick),
      animation: player.animation, sourceAnimation: player.sourceAnimation,
      sourceFrame: player.sourceFrame, targetFrame: player.targetFrame,
      blendFrames: player.blendFrames, blendProgress: player.blendProgress,
      attackAvailability: pose(player.attackAvailability)},
    boss: {position: pose(a.position), center: pose(a.center), yawDegrees: a.yawDegrees,
      yawIndex: a.yawIndex, state: a.state, animationSlot: a.animationSlot,
      motion: a.motion, motionName: motion?.name, frameCount: motion?.frameCount,
      frame: a.frame, sourceFrame: a.sourceFrame, sourceSlot: a.sourceSlot,
      pendingMotion: pose(a.pendingMotion),
      blendFrames: a.blendFrames, blendProgress: a.blendProgress,
      cooldown: a.cooldown, attackPower: a.attackPower, collisionHeight: a.collisionHeight,
      flags: a.flags, bounds: actorBounds(a)?.slice() ?? null},
    hits: bosses.hits, requiredHits: bosses.requiredHits, winLock: bosses.winLock,
    celebrated: bosses.celebrated, exited: bosses.exited,
    phase: boss02Phase(a, bosses), meleeNow: boss02MeleeNow(a, player, bosses, coordinateZ),
    horizontalDistance: Math.hypot(a.position.x - player.position.x, a.position.z - player.position.z),
    heightDifference: Math.abs(a.position.y - player.position.y),
    // A hit count or celebration is not campaign/save completion.
    fightWon: bosses.hits === bosses.requiredHits && (a.state === 0x48 || bosses.exited),
    campaignCompletionVerified: false,
  };
}
