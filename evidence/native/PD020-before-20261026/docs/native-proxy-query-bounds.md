# Ordinary proxy collision-query bounds — prospective correction

This proposal was recorded on 2026-10-26 before product edits. Different box
numbers alone do not warrant a correction. Here, a bounded original sphere
query establishes a contact-admission difference on the supplied Level8
`kladka_1` bridge. This is a controlled component result, not observed player
contact, a camera route, or campaign evidence.

## Native fields, callers and lifetime

For an ordinary map proxy, owner `+04/+08/+0c` and `+10/+14/+18` hold world
minimum and maximum XYZ. Owner `+24` points to one cache pointer per motion;
each frame occupies six signed shorts (12 bytes). `004ad250` poses each
integer key through callback `+20`, calls `004a7cf0` to bound its actual world
vertices, and writes floor(minimum)/ceil(maximum) into that cache. The loader
checks the supported signed-short coordinate range.

`004aa890` restores the current integer key's cached box. With interpolation
bit `0x100000`, a nonzero quarter tick, and pause field `+10c == 0`, it unions
the current and selected adjacent boxes. Reverse `+8c` and loop bit
`0x200000` choose that endpoint. It does not interpolate the bounds or replace
them with instantaneous fractional vertices. Vehicle state `+19c` takes a
separate branch and is outside this proposal.

Dispatcher `004485b0` advances frame/sound state and scripts, then calls
`004aab00` before player `0046a7b0`. `004aab00` refreshes proxies through
`004aa890` on every quarter, including suspended world processing. Ordinary
callback `004ac6e0` updates vertices/planes but does not replace these bounds;
its vehicle branch does call `004a7cf0`.

Floor owner query `00444e90` first checks inclusive XZ against this owner box,
then invokes callback `+20` at `00444f0c` before triangle evaluation. Sphere
query `00425240` sets the sphere bounds and invokes `004253d0`, which requires
strict overlap in all three axes before calling `+20` at `00425481` and then
`00425820`. The latter accepts plane distance equal to the radius when the
projected point is inside the face. Ray owner reader `004222c0` also passes
owner `+04` to its box test. This proposal does not establish ray equivalence.

Initialization/reset is distinct: `004a7e80` poses the initial owner and writes
raw vertex bounds, while `004a85b0` resets state and calls that initializer.
Only a later `004aab00` changes them to the rounded cached selection. Retain
this boundary. The audio subsystem consumes its previous cached box before
the current refresh; its ordering is separate from collision.

## Demonstrated query difference

The original executable SHA256 is
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.
The probe reuses retained original Level8 bridge world vertices and planes
at motion0/frame0/quarter1. It executes original `004ac6e0` and `004a7cf0`
for only integer endpoints0 and1 (20 vertices each), prepares the two cache
records using explicit host floor/ceil as specified by `004ad250`, and runs
original `004aa890`. The original CRT floor/ceil routines and full loader are
not executed. The first endpoint also exactly matches the earlier retained
native frame0 capture.

The selected native box is `[-600,-850,-1676] .. [-293,-682,-1365]`.
Its instantaneous counterpart is
`[-597.4796752929688,-849.0966186523438,-1674.70947265625] ..
[-293.22344970703125,-682.1394653320312,-1366.666748046875]`.
Native sphere center `[-358.1233215332031,-666.1394653320312,-1486.4134521484375]`
and radius16 touch top face11. The last coordinate changes sign in prepared
port coordinates. Results from the unmodified original query instructions:

| Controlled sphere Y | Native cached box | Only box replaced by instantaneous bounds |
| --- | --- | --- |
| Tangency minus1 | Face11 | Face11 |
| Tangency minus one float ULP | Face11 | Face11 |
| Exact tangency | Face11 | No contact |
| Tangency plus one float ULP | No contact | No contact |
| Tangency plus1 | No contact | No contact |

The zero-contact tangent counterfactual is rejected before the pose callback.
With native bounds the original callback runs and returns through its valid
already-current pose cache. Vertex and plane bytes remain identical for every
query. No original instruction or function result is replaced.

The unchanged production `TriangleWorld` and `nativeSphereQuery`, supplied
the same original posed geometry, reproduce that single tangent miss. A
separate diagnostic world differing only in supplied owner bounds agrees with
all five original contacts and face identities. The canonical PD016 helper
matches all40 new native endpoint vertices, raw bounds and rounded bounds
exactly. This supports using that arithmetic for a collision cache; it does
not validate the older audio-only `poseModel` plus owner-matrix arithmetic.

Evidence: `evidence/native/proxy-query-bounds-original-20261026-b.json` and
`evidence/native/proxy-query-bounds-comparison-20261026.json`. Initial attempt
`proxy-query-bounds-original-20261026.json` retains the same contacts but its
callback counts are unusable: its observation hook was installed after pose
code had already been translated. Attempt b installs the hook before any
execution. The earlier helper is preserved separately as
`proxy-query-bounds-helper-attempt-a-20261026.py` in the same directory.

## Proposed implementation boundary

Introduce a separate collision-query owner box for valid ordinary animated
proxies. Keep instantaneous posed bounds available separately. Use canonical
`poseNativeProxyWorld` at integer keys with the immutable source placement,
outward rounding and a per-owner/motion/frame cache. An on-demand cache may
avoid precomputing every frame if it reproduces the original pure endpoint
values; it must not read the currently displayed fractional buffer.

Refresh selected query bounds at the actual post-script world-bounds stage,
including suspension. Select current versus adjacent union from native flags,
pause, direction, quarter and wrapping. Updating a display pose or merely
restoring an archive must not silently advance that bounds stage. Initial
query bounds and a native reset use raw initial-frame bounds. Replay captures
must preserve the selected query-bound state; a native-world restore that
does not reset should preserve its existing bounds until the next refresh.
Reset invalidation and archive semantics require focused checks before this
change can be called complete.

Supply the selected box to `TriangleWorld`'s ordinary-proxy owner admission
and `item.ownerBox`, preserving face boxes, plane arithmetic, shape geometry,
contact ordering and face masks. Existing `nearby` remains a browser candidate
filter; its per-face XZ checks are not proven equivalent for all rounded
edge cases by this experiment. Do not expand this correction into a full
ray/camera collision rewrite. Static proxies (no motion table), vehicles,
moving map owners and malformed/missing pose fallback remain on their current
separate paths unless new original evidence establishes a correction there.

Do not reuse or change `NativeProxySoundBounds`: its current consumer set,
previous-box timing and approximation were validated under different audio
evidence. Do not alter renderer projection/culling, object-zone bounds, audio
positions, support matrices, frame clocks or prepared assets as part of this
proposal. No source defect in the original has been demonstrated by the
tangent result; the original strict box and inclusive plane tests are simply
different stages of its contact policy.

Focused acceptance should cover the two native endpoint boxes and five sphere
queries, quarter0/current versus fractional union, reverse/clamp/wrap and pause
selection, initial/reset versus runtime refresh, replay persistence, and
static/vehicle fallback. Reuse retained inputs; do not repeat the arithmetic
suites, full native game, campaign, or broad tests. No product implementation
has occurred in this investigation. Root owns proposal registration before
any implementation.
