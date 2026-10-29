# Patrol reset, query phase and blocked facing

The retained C4/browser and32bpp native Boss1 recordings showed opposing
initial patrol directions. Executing the original reset and patrol branches
then established three port omissions; see
[native fixture and limits](native-enemy-patrol-admission.md).

`src/game/enemies.js` now initializes `pathBlockedTicks` to2, forwards the
actor kernel's current subtick to patrol, and admits its collision query only
on subtick0 after the grace reaches0. The grace still decrements on every
patrol call, and the call that decrements1→0 does not query. A blocked result
still advances the path sample, reverses direction and sets300, but preserves
the stored facing until a later permitted movement. Query XYZ is rounded to
the original float argument precision. These are corrections to the port,
not changes to the original game's rules.

The four new tests in `tests/enemy-patrol-admission.test.js` fail before the
patch and pass afterward. They compare44 original patrol cases,12 consecutive
patrol calls,8 reset boundaries, and forwarding of all4 caller phases through
the three patrol states. The existing2048 collision-free patrol fixture and
the3 initialization checks also pass, including the retained unseeded menu
actor comparison. Only these8 affected tests ran; no full suite was repeated.
Before/after and adjacent-check logs use the
`evidence/native/enemy-patrol-admission-*` prefix.

`tools/compare_boss01_patrol_entry.mjs` separately compares archived DZO and
current enemy code on the authored Boss1 world: original polygons,32 posed
proxy colliders, initial scripts, boss callbacks and default private enemy
RNG. This deliberately holds the player at the authored spawn with100health;
it omits player entry physics, particles, audio, camera and process history.
No captured actor fields are injected. The old code exactly reproduces the
retained C4 browser's tick125 actor XYZ, state and animation frame. Its first
boss query occurs before the floor snap,126.09 units above the floor, returns2
and reverses the path. With the correction, the first query occurs at tick4
after the floor snap and returns0.

The raw comparison at numeric145 retains a0.90005-unit boss position residual.
The native sample is after worldTick145 (`gravityTicks146`), whereas browser
`nextTick145` precedes that update. The separately retained, explicit
`nextTick146` comparison reduces the boss XYZ residual to0.00005501635 units
and yaw residual to−0.000213623 degrees. Both actors match yawIndex, state,
frame, clock, pathIndex and pathFraction; the anvil XYZ matches exactly.
`tools/analyze_boss01_patrol_entry.mjs` computes this second comparison solely
from retained observations without rerunning the simulation. The small
remaining boss residual is reported, not rounded into an exact parity claim.

The product build after this single-file correction is `index-CRP2wjzP.js`.
The live earned Level09 session continues on its immutable BJ build; no live
checkpoint or actor snapshot is migrated to the new source.

One focused production Chromium run subsequently passed ordinary Continue/map
entry and the first accepted Boss1 punch. It imports the unchanged earned
Level6 save into an empty ephemeral context and uses the existing radial
controller through ordinary keys.42 idle observations include actual tick146;
its actor XYZ and9 selected scalar fields match the CPU diagnostic exactly.
The native comparison retains the same small boss residual above; the actual
player XYZ/yaw and phase match, and camera XYZ differs by0.0000152588 units.
This is a selected idle-state comparison, not synchronized audiovisual parity.

The accepted hit was observed at1025 and the run paused at1031, with100health,
246coins,2lives and no fall/death.402 fight observations have a maximum5tick
gap. The HUD reports3→2 remaining hits. There are no browser/network errors,
and the isolated browser closed normally. No audio capture, full fight,
earned-session mutation or broad regression accompanied this check. Evidence:
`evidence/browser/boss01-patrol-CRP2wjzP-20261024-a/`, its run log, and
`evidence/native/boss01-patrol-runtime-comparison.json`.

The184-module build took408ms. Bundle SHA256:
`0b0d989207488d53add17832ae2b15f142c66a4cd291a40d7f97131c5231f199`.
The CSS remains `index-D-drXq-v.css` from the preceding HUD build.
