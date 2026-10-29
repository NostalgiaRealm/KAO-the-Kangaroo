# Remaining player presentation from 4695f0 / 46c3b0

The source audit identified two missing draws and two separate bone overrides.
The implemented draws are isolated in `src/player-hurt-visuals.js` and
`src/player-accessories.js`; the parent scene now wires their update,
reflection and disposal hooks.

## Hurt shell

`4695f0` computes the same healthy-player opacity already implemented by
`nativePlayerOpacity`: ordinary `damagePlayer` updates `lastDamageTick`, and
`NativeDeathAngel.afterPlayerTick` updates presentation even while the player
is alive. Over four `NoHurtTime` intervals, the first and final interval ramp
between full opacity and a 70% plateau. For shipped `NoHurtTime=62`, the plateau
body alpha is178. No new damage trigger is required.

`46c3b0` draws an additional body only in world pass1, when the saved body alpha
is1..254 and current health is positive. Its alpha is255−bodyAlpha; it sets
model RGB to red, texture to0 and model flagbit0 (both command lists become
double-sided). It retains the already selected body pose, uses unit world
scale, blend2, pass mask3, ordinary world-pass1 depth testing and no depth
writes. It does not draw a mirrored red shell or apply the effect to props.

The temporary `578e20` flag changes `415580`: after calculating equal-weight
unit face normals, it offsets each vertex by0.4 times the **sum** of adjacent
normals, without normalizing that sum, and reprojects/reclips the vertices.
The renderer therefore needs a separate expanded shell, not a coincident red
copy or a generic polygon offset. Its lighting uses the unexpanded pose with
red base RGB. The implementation calculates expansion in the current camera
frame before mapping back for the normal browser projection.

`createPlayerHurtVisuals(scene,player,hero,{index=1})` returns `mesh`, `draw`,
`light`, `update()` and `dispose()`. Run `update()` after hero pose/opacity and
camera updates, before fog/additive preparation. The helper owns its world
tuples and views; do not add it to `scene.modelDraws` or give it an ordinary
`nativeWorldOwner`. It owns its geometry, colors and materials, and borrows
only hero UV/index attributes. Hidden/healthy/dead transitions restore visible
state on each update, and disposal never disposes the hero or its texture.

## Space helmet and bottle

`45b770` reads `denis.cosmos`, default0. It is1 in shipped `level.20`,
`level.21`, `level.22`, `level.23`, `boss.04` and `bonus.20`. `461220` loads
`charact/denis.win/cosmos/output.bin` and `bottle/output.bin`, then assigns
the main hero texture to both. The two models have motion0 (normal) and
motion1 (71-frame SplashAni). The existing conversion already contains them.

`46c3b0` draws helmet then bottle after the body, in pass0/blend2/mask3 with
the body's alpha and transform scale. Each accessory's main draw is followed
immediately by its reflected draw when the hero snapshot enables reflection.
Its source and target motion independently select1 only when the matching
hero animation is SplashAni; otherwise they select0/frame0. It shares the
hero's ordinary or cross-animation blend weight.

The matrix is the inverse reference bone matrix, then the current animated
bone matrix, then the hero transform (native row-vector convention). The
shipped Head bone is `glowa` and BottleBone is `szyja`. Source animation
SplashAni selects its own frame0 reference. Otherwise the helmet uses literal
hero motion2/frame0, while bottle uses ReadyAni/frame0. The source executes
`416de0` directly on animation keys: blink overrides and underwater head
translation do not alter this attachment query. `nativeHeroBoneMatrix` and
`nativePlayerAccessoryState` expose the calculation in prepared coordinates.

`createPlayerAccessoryVisuals(scene,player,hero,{signal,enabled,indices})`
returns `objects` (Map keyed `cosmos`/`bottle`), `update()` and `dispose()`.
`enabled` defaults to the numeric scene property. Update after the main hero
pose/opacity and before scene lighting/model-view preparation. It uses
`scene.model`, `scene.worldOwner`, `scene.lightModel` and the original hero
texture. Default indices are helmet2/bottle3; idle props must then move to4
and angel to5, preserving glove0/body1. Register each accessory with the
reflection coordinator as kind `accessory`, its matching index and subdraw1,
using the same `heroState`; ordinary main subdraw is0. Disabled scenes load
neither model, and partial async failure disposes completed models.

## Blink and underwater head overrides

`src/game/player-bone-presentation.js` separately implements these controls.
`NativePlayerBonePresentation(player,heroData,{random})` owns the blink clock
and cached body presentation. `advance(tick)` runs at the existing player
animation boundary (port tick divisible by4), immediately after source/target
animation advancement. The original block is46b498..46b538, reached only when
46a7b0's quarter counter exceeds3. It follows sliding/ledge/death/ordinary
animation selection and precedes465740 control calculations. It runs for
attached vehicles and dead players too; disabled denis.enable bypasses the
entire player update. Vehicle callers must pass the captured pre-update tick
because their controller advances player.tick internally.

When neither animation is flagged NoEyesAnims, the eye frame increments. On
reaching its interval it resets to0 and consumes exactly one shared4991b0 RNG
value: `next % (EyesTimeMax*4-EyesTimeMin*4+1)+EyesTimeMin*4`. Shipped limits
are16..60 animation updates. Either source or target `splash`/`falldie` forces
frame5/interval10 without a draw. Constructor/reset sets both clocks to0, so
the first animation boundary selects an interval.60600 does not draw RNG for
the blink itself (its separate existing idle delay draw remains unchanged).
Its cleared counters are omitted from the26-byte native player archive;
native checkpoint/bonus restore therefore uses reset clocks. Deterministic
replay uses the helper's `capture/restore` and the caller's shared RNG archive.
Reset retains dormant render-snapshot fields, matching60600's write scope.

Call `snapshot({heroAlpha})` after `deathAngel.afterPlayerTick` at4695f0's phase.
Zero body alpha retains the prior snapshot. Visible snapshots activate the eye
override only while frame is below CloseEyes.frameCount−1 and interval is
nonzero. Underwater snapshots activate Head translation only when the rounded
waterHeight−HeadY−playerY is positive. Inactive fields keep their dormant frame
or offset, while their enable flags clear.

`applyPlayerBonePresentation(hero,player,state)` runs immediately after each
ordinary hero pose upload, before hurt-shell geometry, normal lighting and
reflections. It must not run twice on an already modified pose. `4116a0`
replaces **vertex-group shape selection only** for Eye1/Eye2 and descendants;
the current hero rigid matrices still position those shapes. It does not copy
the full eye1 animation's head transform. `415b70` then translates Head and
descendants by the recorded excess. In the shipped model this affects Head,
eyes, ears and its dummy children, excluding torso, arms and hands. Accessory
bone queries continue to read original animation keys without these changes.

The final DWORD of each44-byte T83d subobject header is now retained as
`objects[].parentIndex`. Native40fb60 copies it to runtime subobject+0x28;
4116a0/415b70 walk that hierarchy. `tools/kao_formats.py` preserves it for normal
preparation. `tools/export_model_parents.py` adds it to an already prepared
model without replacing other metadata. The41 shipped hero fields and source
offsets/hash are recorded in `evidence/assets-model-parents.json` and checked
against source bytes by a Python corpus test.

`tools/native/emulate_player_bone_presentation.py` executes96 original blink
updates with the actual LCG, six4695f0 snapshot boundaries, and four full
4112c0→4116a0→415b70→411d70 hero poses using shipped keys, groups and parents.
Timer/RNG and snapshot results match exactly. Full output vertices differ by
at most1.6e−5 under the current JavaScript pose arithmetic. The five focused
tests also verify no RNG use on reset/non-animation ticks, replay restoration,
and exclusion of unrelated body geometry. Runtime integration and browser
verification are tracked separately below; these new bone fixtures do not
add a native/GPU visual-parity claim.

The runtime now owns this helper on both `player.bonePresentation` and
`scene.playerBonePresentation`. All ordinary, dead and attached-vehicle paths
advance it once using the captured pre-update logical tick, then snapshot
after the death controller has resolved body alpha. The render path applies
the override after the base pose and before accessory/hurt-shell/lighting
updates. SceneEvents includes the clocks and cached fields only in replay
archives; native-world archives omit them and the player reset clears the
clocks. The separate shared RNG archive follows the same replay-only rule.
`tests/player-bone-integration.test.js` verifies seven rendering schedules over
2000 logical ticks, the vehicle controller's internal tick increment and
native player archive reset without an extra blink RNG draw. These are CPU
integration checks, not an additional native screenshot comparison.

## Evidence and limits

`tools/native/emulate_player_presentation.py` executes the original `46c3b0`
draw traversal and original `416de0`/quaternion/matrix callees with shipped
hero keys, at gameplay FPCW007f and the measured startup trig-table precision.
Final model pose/submission are captured leaves. Fifteen draw cases include
opacity/health boundaries and stop/run/splash crossfades with reflection.
The fixture also executes original `415580` normal/shell expansion on two
synthetic meshes and the shipped hero; only final projection/clipping and the
lighting lookup values are controlled for that geometry check.

`tests/player-presentation.test.js` verifies these calls, matrix/pose selection,
geometry and material ownership, hide/reveal transitions and async cleanup.
Selected bone matrices differ by at most1.2e−7 and composed attachment matrices
by8.9e−6 from original PC24 arithmetic; shell positions are exact for the two
synthetic meshes and within7.7e−6 for the shipped hero. These retained floating
point differences are not a claim of instruction-exact matrix arithmetic.
This source validation does not establish native pixel parity.

## Browser integration

Production `index-CqcRLjOD.js` integrates both adapters, with idle props at
hero-family index4 and the angel at5. The reflection coordinator registers
helmet/bottle mirrors only where the original reflection state permits them.
The healthy-player overlay uses the existing damage opacity producer.

Eight Chromium regressions pass: normal checkpoint/save/Continue and repeated
entry/disposal, plus seeded active entry to all six cosmos scenes. These
seeded entries do not count as earned campaign or bonus progression. The
isolated real-asset `tools/validate_player_presentation.mjs` additionally
checks five alpha/health boundaries, visible shell pixels, accessory pass
order and resource disposal. All five pass with zero browser/WebGL errors;
9 geometries and1 texture return to0/0. The PNG was visually inspected.
Evidence is `evidence/browser/player-presentation.json/.png` and
`player-presentation-integration-tests.txt`.

```sh
re-python tools/native/emulate_player_presentation.py '/path/to/original/kao.exe'
node --test tests/player-presentation.test.js
python3 tools/export_model_parents.py extracted/charact/denis.win/output.bin public/assets/models/charact/denis.win/output.bin.json
re-python tools/native/emulate_player_bone_presentation.py '/path/to/original/kao.exe'
node --test tests/player-bone-presentation.test.js
```

## Integrated WebGL bone checks

The current source fixture `tools/validate_player_presentation.mjs` passes the
five hurt/accessory opacity boundaries plus three real-model blink/underwater
head cases. Each override changes rendered pixels relative to the ordinary
pose; no browser/WebGL errors occur and disposal returns9 geometries/1 texture
to0/0. These isolated renders validate integration, not native pixel equality.

`evidence/reference/boss4-helmet32-entry.json/.png` shows the original helmet
and bottle at an alive boss4 entry, tick500, using640×480×32. Native last
presentation can precede sampled simulation. This is a controlled reference
fixture rather than a completed boss encounter.

## Portal shrink endpoint

The latest isolated WebGL fixture passes14 cases: the five hurt/accessory
boundaries, three bone overrides and six combinations of body scale1/.5/0
with alpha255/178. At scale0, the ordinary hero/accessories draw no pixels,
while the injured red shell still renders at source unit scale. All transforms
and expanded vertices remain finite, no browser/WebGL errors occur, and
disposal returns9geometries/1texture to0/0. The shell now composes rotation
from object/ancestor quaternions instead of decomposing a singular zero-scale
world matrix. A focused parent-transform regression covers this endpoint.

Six added original46c3b0 draw cases independently establish the scaled body
and accessories and unit-scale pass1 shell at elapsed0/62/124. The native
presentation corpus now contains21cases. This evidence is in
`player-presentation-emulated.json` and the current browser
`player-presentation.json`; older production evidence remains in its frozen
build archives. These are controlled fixtures, not a matched whole-scene
native/browser departure.
