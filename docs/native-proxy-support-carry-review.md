# Animated proxy support carry — proposed correction

2026-10-26. The proposal below was retained before product edits and then
registered as PD013. Its original comparison describes the pre-fix source.
The implementation and focused verification are appended below. Campaign
traversal remains stopped.

## Original path and current difference

`004554c0` maps every original model vertex to its model part. When all three
vertices of a collision face belong to the same part, it stores that part at
collision face `+0x1a`; otherwise it stores `-1`. `0045f4b0` retains the current
support owner and face, and marks an anchor refresh when the owner or model
part changes.

`00466f50` obtains the support transform. Ordinary moving geometry uses its
owner matrix. An animated model face instead uses its selected part's actual
motion key (`00410960` or `004109f0`), the source Y/Z exchange and owner
placement. Interpolation is admitted by owner flag `0x100000`, playing state
and global quarter tick. This is independent of the visual triangle's vertex
group deformation.

`00467550` stores a local position anchor and a second point 1,000 units along
the current heading. It refreshes them when support changes or the player
moves/turns, and retains the prior support normal. At the beginning of the
next player update, `004671c0` transforms those anchors through the current
support pose. It clears support when the prior/current normal signs conflict,
otherwise applies position and heading when displacement is at most
`MovingObjMaxDelta`. `0046a7b0` calls this **before** saving its previous
position/yaw and computing ordinary motion. It calls `00467550` near the end,
after the movement/floor/contact work.

The current port's `NativeProxyCollision` updates posed world vertices but
provides no per-face part identifier or carry transform. `TriangleWorld`
correctly recognizes these faces as proxy floor contacts, but `floor.motion`
is undefined. Its only carry branch queries `this.motions` with
`player.groundMotion`. Consequently the proxy keeps supporting the player
vertically while its lateral movement and heading change are omitted.

## New bounded original execution

`tools/native/full_game/review_proxy_support_carry.py` executes original
`466f50`, `467550`, `4671c0`, key decoding/interpolation and their matrix helpers
at PC24. It uses unchanged shipped model keys, source triangles and placements:

- Level3 `tasciag1`, owner575816, model `TASCIAG`, part3, face30.
- Level8 `kladka_1`, owner283006, model `OBR_KLAD.SNW`, part1, face11.

Both owners are enabled on Normal and have explicit original `vPlay(0,0)`
initialization. Both selected faces have initial normal Y=1. The packed
20-byte key arrays are found verbatim in the original extracted model files;
parsed objects, motions and faces agree with the prepared inputs. The original
EXE and all inputs are hash-bound in the receipt.

The owner's pose callback is an inert RET because this fixture supplies the
exact original part matrix and transformed face. Support state is an explicit
fixture input. Full native floor acquisition, body resolution, the complete
player update and live traversal are not executed.

`tools/compare_proxy_support_carry.mjs` independently exercises the current
production pose, proxy placement/collider, floor query and carry path. It
confirms the initial floor owner, updates to the next actual pose, and disables
only body response to isolate support carry.

| Source owner and interval | Original X/Z carry | Port X/Z carry | Original yaw | Port yaw |
| --- | --- | --- | --- | --- |
| `tasciag1`, frame0 quarter0→1 | 0.876465 / 0.407227 | 0 / 0 | 8192 | 8192 |
| `tasciag1`, frame0→1 | 3.505371 / 1.630859 | 0 / 0 | 8192 | 8192 |
| `kladka_1`, frame0 quarter0→1 | −0.364960 / −0.995850 | 0 / 0 | 8079 | 8192 |
| `kladka_1`, frame0→1 | −1.523621 / −3.959229 | 0 / 0 | 7743 | 8192 |

Both implementations retain the support owner in all four cases. Small posed
vertex differences remain recorded separately: at most0.00048828125 for the
conveyor and0.0001220703125 for the bridge. These cannot account for the absent
carry branch and are not assigned to an unrelated arithmetic fix here.

Evidence:

- `evidence/native/proxy-support-carry-review-20261026.json`, SHA256
  `acb496716bccd49fe04bd24d0e8ec660fef7e8e63fb6d0d972bb0060edd4a024`.
- `evidence/native/proxy-support-carry-comparison-20261026.json`, SHA256
  `5f2b4b039d1d45e98dc88549294d02ff7bbb76b5d7ea5c49c3ac02d97eb33548`.

## Recommended implementation boundary

1. Preserve source part ownership on proxy collision faces using the original
   same-part rule. Retain a stable support owner/part/face identity and expose
   its current source key transform separately from deformed render vertices.
   Mixed-part faces use the original fallback owner transform, not a guessed
   triangle deformation or barycentric transport rule.
2. Implement the original cached position/heading-anchor lifecycle in a
   dedicated player support component. Apply it at the original early update
   boundary, before ordinary turning/root movement; refresh anchors at the
   original tail. Adding yaw inside `TriangleWorld.move` would happen too late
   for that tick's directional movement.
3. Preserve normal-sign detachment, the inclusive configured displacement
   limit, owner/part changes and the0.001 movement threshold. Preserve map
   support and pushable behavior without applying both old and new carry.
   Quarter interpolation must follow the source owner flag and pause state.
4. Keep reset, checkpoint/bonus archives and detached replay coherent with the
   existing player/world lifecycle. Inspect original reset/archive references
   before deciding which support fields survive each boundary. Do not put
   JavaScript object pointers into serialized snapshots.
5. Verify these four original cases, a mixed-part fallback, owner/part changes,
   no-movement anchor retention, heading-only motion, upside-down detachment
   and the existing99/100/101 displacement boundary. A focused actual-player
   component check should establish early yaw application and absence of double
   carry. No full suite or campaign restart is needed for this correction.

The all-scene map-track scan found only one authored changing rotation track,
Level5 `skrzydla` (the windmill). The confirmed defect above concerns animated
model supports, not a claimed inventory of rotating map platforms. Generic
cached-anchor behavior for other support kinds remains subject to the same
source comparison; this document does not turn that uncertainty into an
unbounded collision rewrite.

## PD013 implementation and lifecycle

`src/game/player-support.js` now owns the original numeric owner/part/face,
cached local position and heading, prior normal, and refresh state. It runs
before ordinary input/root movement and saves the post-carry previous pose;
the tail refresh follows movement, floor, leave and push handling. A managed
player skips the legacy `TriangleWorld.move` carry, preventing a second
translation. Isolated adapters without the support interface retain their
existing legacy path.

`NativeProxyCollision` records the source same-part index and constructs the
separate support matrix from raw keys or one native SLERP, Y/Z exchange and
type6 placement. The source quarter comes from the actual rendered simulation
pose (`SceneEvents.poseTick`), not the script scheduler, which advances only
every fourth tick. Mixed-part and static faces use the owner matrix. The
current floor face supplies the normal; a retained owner carries before this
tick's runtime-mask floor rejection, matching `4671c0` before `45f4b0`.

Original `460600` explicitly clears the support pointers, anchors, prior normal
and refresh flag. The 26-byte `46d2f0` hero archive excludes them; native
checkpoint/bonus restoration calls the reset routine and reacquires support
through a normal floor query. The port follows that boundary. Detached replay
captures numeric identities and anchor arrays only, including the pose quarter;
native-world snapshots exclude this replay state. No JavaScript object
references are serialized.

The exact original angle constants are `double[4c7630]=65536` and
`double[4c7640]=-0.15915493866300567`; substituting a fresh mathematical 2π
changes a bridge result by one yaw unit. The implementation retains the source
constants and PC24 arithmetic. Four supplied native cases now match every
matrix component, both cached anchors, carried position and yaw exactly.

The key-format audit covers 2,001 supplied scene proxy placements, 85 unique
models, 79 animated models and 75,415 keys. Every complete packed 20-byte key
range occurs verbatim in the source T83d v12 model. Original `40fb60` reads
`parts * frames * 20` bytes into model+44, then `40fb40` explicitly clears
model+48. The alternative `410ae0/410b60` translation-only path is retained
native code, but is outside this supplied loader path; no speculative support
for replacement models is claimed. Receipt:
`evidence/native/PD013-proxy-key-format-20261026.json`, SHA256
`d09a8120d48446417c57e683b5ae927b622920d513dc60e86dfba313faec798d`.

Focused checks are retained in
`evidence/native/PD013-focused-tests-20261026.txt`: ten new support cases and
five existing carry/archive cases passed. They cover source matrix equivalence,
the actual player update, existing map-boat carry, the inclusive 99/100/101
boundary, normal inversion/zero, cached anchors, owner-part changes, mixed-part
fallback, paused/reverse/loop selection, scene quarter wiring and reset/replay.
They are source/component checks, not a full native player execution or earned
campaign result.

`tools/validate_built_proxy_support.mjs` is the bounded final-build diagnostic.
It uses a fresh browser/profile and a test-only Level1 response containing the
unchanged Level8 rotating bridge, source owner and a floor-centroid spawn. The
normal production update must carry an idle player laterally and rotate the
heading while retaining its local anchor. The original movie holds are used.
The tool does not attach to an earned campaign or rerun the cutoff controls.
Its actual final-build receipt, when run, is separate from these source checks.

The independently found visual proxy selector correction proposed as PD015 is
a separate change: support keys and posed collision vertices must agree on
reverse/loop/quarter selection. The detached campaign adapter has its own
collision setup and is not admitted for this source; campaign traversal and
future adapter admission remain stopped and outside PD013 validation.

PD015's shared selector is now integrated. Only the four directly affected
support checks were repeated; all passed in158.042307ms. Their actual output is
`evidence/native/PD013-PD015-support-integration-20261026.txt`. This preserves
the four exact original support results, actual player ordering, selector
boundaries and scene quarter wiring after the shared dependency changed.
