# Character camera-depth fade

`004485b0` calls `0043cb50(subtick)` after `0040c800` on **every logical tick**,
unless checkpoint selective suspension is active. The fade state executes
before `0043cb50` tests `subtick==0` for attachments, lights and audio. It has no
render-frame or quarter-tick dependency. Enemy pickup-freeze and actor
visibility flags do not remove the character instance from this loop; only
the character record's removed byte skips its fade update.

The depth comes from `0043d090`: original native position transformed by the
current native camera view matrix, taking its Z component. It is not a radial
distance or the absolute depth. `0045b770` reads
`enemies.mesh.blend.min/max`, defaults1024/2048, and swaps reversed limits.
Level1 uses1900/2000; menu uses30000/30000.

The separate character-instance state has four phases:

| State | Original behavior |
| --- | --- |
| 0 | Initialize factor to0 if depth>max, otherwise1; enter1. |
| 1 | If factor is0, depth<min starts2; otherwise depth>max starts3. Equality stays. |
| 2 | Add float32(0.01) each tick until factor>=1, clamp to1 and enter1. |
| 3 | Subtract float32(0.01) each tick until factor<=0, clamp to0 and enter1. |

Depth changes do not reverse a fade already in progress. Under measured PC24
rounding, zero-to-one takes101 increments, plus the earlier transition tick.
`0043c040` computes effective alpha as a truncated byte from float32(actor
alpha-byte × factor). That byte selects opaque255, translucent1–254 or hidden0
for the character draw. Preserve the actor's stored alpha; the fade is
separate state.

`src/game/character-distance-fade.js` provides `NativeCharacterDistanceFade`:

- Construct with `{min,max,coordinateZ:-1}` and register an ID per enemy
  character instance. Boss3's `chmurka` is an additional character instance,
  allocated by `0040e5f0` through `0043bac0`; it also needs a record. Hero,
  shield particles and held/projectile corks do not use this character loop.
- After enemy/cloud transforms update each unsuspended logical tick, call
  `step(id,preparedPosition,nativeViewMatrix)`. The matrix is the original
  native XYZ view matrix, such as `nativeParticleViewMatrix` returns; do not
  pass Three's reflected view matrix without converting it.
- Render with `alpha(id,baseAlpha)/255`, deriving visibility/transparency from
  that effective byte. Cloud baseAlpha comes from its source phase.
- `capture/restore` is for explicit deterministic replay. Native checkpoint
  and full death reset retain these existing character-instance fields:
  `0040ef50` archives actor records, while `0043d1a0` resets attachment/audio
  bookkeeping and does not touch fade. A newly loaded scene constructs fresh
  factor0/state0 records. Ordinary actor resets must not reset fade state.

`re-python tools/native/emulate_character_fade.py <original kao.exe>` captures
182 full original fade-function cases across all four subticks, 482 sequential
ticks and35 original render alpha products. Model, floor and audio leaves
are controlled where needed; no executable bytes are changed. The fixture
retains its SHA256 and tested call boundaries in
`evidence/native/character-fade-emulated.json`. Four focused tests pass.
