/** 44bd30/44bdd0: enabled Kao is the audio listener, at baseY+100 and
 * native hero yaw. Disabled/menu/film uses the authored/current camera pose.
 * Positions at this API boundary already use the caller's prepared axes. */
export function nativeSoundListener(player, {playerEnabled = true, cameraPosition = [0, 0, 0], cameraYawUnits = 0} = {}) {
  const enabled = !['0', 'false', 'f'].includes(String(playerEnabled).trim().toLowerCase());
  // Read-only scene inspection has no hero instance; use its visible camera.
  const position = enabled && player ? player.position : cameraPosition;
  const p = Array.isArray(position) ? position : [position.x, position.y, position.z];
  return {
    position: [Math.fround(p[0]), Math.fround(p[1] + (enabled && player ? 100 : 0)), Math.fround(p[2])],
    yawUnits: (enabled && player ? player.yawUnits : cameraYawUnits) & 65535,
  };
}
