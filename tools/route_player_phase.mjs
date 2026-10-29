/** Offline adapter only. The frozen CY6 run used world-clock player phases.
 * New observations carry the independently captured native player phase. */
export function restoreRoutePlayerPhase(player, snapshot) {
  if (snapshot?.playerPhase) {
    player.restorePhase(snapshot.playerPhase);
    return 'observed-independent-player-phase';
  }
  const tick = player.tick >>> 0;
  player.restorePhase({phase:(tick & 3) || 4,drawPhase:tick & 3,quarterStep:false});
  return 'frozen-CY6-world-clock-adapter';
}
