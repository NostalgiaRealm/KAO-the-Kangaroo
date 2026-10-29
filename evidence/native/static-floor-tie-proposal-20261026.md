# Prospective PD024 — static floor tie order

Prepared before product edits. A single original full-static menu query now
confirms that browser grid priority can select a different equal-height source
face. This is a floor-query result discrepancy; no live visual or gameplay
effect has been demonstrated.

`floorAt(position, ...)` calls `nearby(position, 0)`, so ordinary static grid
entries come from one cell and retain source insertion order. The exception
is `TriangleWorld.large`: triangles spanning more than 500 grid cells precede
ordinary cell entries. The original `00444d60`/`00444e90` dispatches owners and
their source faces in stored order and replaces a floor only when its height
is strictly greater. An equal-height later face therefore cannot replace an
earlier source face.

The bounded inventory covered 65 prepared scenes. Only six have large static
entries. Level16's two large triangles are not floor-eligible under the
audited difficulty2/reset mask9. Level22 has one eligible source quad; its
813 controlled centroid/edge/vertex queries found 77 distinct-face ties and
14 cross-owner ties, but no winning-face difference. The menu and three
outro scenes contain 32 source-order differences in the remaining 876
queries. Those wider results are diagnostics, not native captures.

## Confirmed original query

The original dispatcher was run once with all 47 menu static owners and
1,091 source faces, unchanged raw geometry/planes/source order, original
`004a8310` difficulty2 reset and `004a7e80` bounds/XYZ-mask initialization.
The original static callback `004acd50` is the real RET chosen by `004ad5c0`.
The observer was installed before initialization from the outset. No code,
callback return, face eligibility or result was substituted. Other owner
categories and script/zone state are explicitly absent.

The prepared query is `[12828.255859375, 0.5442820191383362,
-26657.697265625]`, above100/mask9. The native coordinates negate Z.
Original selection is owner6088/face0; current browser order selects
owner6088/face6. Both have height `0.5442820191383362`, category0 and normalY1.
All initialized native owner bounds and runtime flags match the port's input.

Actual public `floorAt` fields differ as follows, in prepared coordinates:

| Field | Current port | Original |
| --- | --- | --- |
| plane | `[2.2401044574849038e-8,1,-2.5336134967801627e-8,-0.5452448129653931]` | `[-4.712144345830893e-7,1,5.329551981958502e-7,-0.5240297913551331]` |
| normal | first three current plane values | first three original plane values |
| surfaceFlags | 0 | 64 |

The surface flag difference here is the source quad bit. Do not describe it
as a demonstrated different damage/material effect. Height, owner and
category are unchanged. Character/shadow/reflection/particle consumers do
exist in menu/movie scenes, so this geometry is not declared dormant; an
actual caller at this controlled point has not been established.

## Proposed source scope

Change only `src/game/collision.js`, after registration and independent review:

1. Record a stable source insertion ordinal on constructor-created items
   marked `nativeStaticMapFloor`. The existing producer gate proves that
   original source polygons/planes and source face indices are present.
2. In `floorAt` only, when two accepted hits have exactly equal heights and
   **both** the retained and new candidate are those marked static items,
   retain the smaller source ordinal. Higher-floor ranking stays unchanged.
3. Keep this local ranking metadata out of returned floor state. Preserve
   generic/unmarked tie behavior and marked-versus-unmarked behavior. Do not
   change `nearby`, the grid, the large list, sphere/ray ordering, other owner
   categories, face kernels, bounds, masks, query maximum/below/slope gates,
   or support identities.

Using the original insertion ordinal avoids inferring source order from
labels. Duplicated triangle adapters for a source quad retain the same
source face and plane; their earlier adapter is harmless. This is a
floor-only tie resolution change, not a global candidate sort.

## Focused validation

Replay the retained single original menu query through an ordinary complete
static `TriangleWorld`; compare its actual returned plane, normal, flags,
height, owner and category to the capture. No new native run is required.
Retain the nearby candidate order before/after to show the large list and
shared broadphase remain unchanged. Small caller controls should cover a
higher-floor winner and equal-height unmarked/mixed provenance worlds so
the new ordering cannot escape its producer boundary. No broader floor,
plane, campaign or browser suite is warranted by this edit.

The new probe and comparison passed on their first execution. The earlier
PD023 late-observer issue was prevented in this helper, not repeated. The
design was saved before the native run. Original binary and all captured
source inputs remain unchanged.

Evidence is retained in `static-floor-tie-dispatch-design-20261026.json`,
`static-floor-tie-dispatch-original-20261026.json`, and
`static-floor-tie-dispatch-comparison-20261026.json` under `evidence/native/`.
The broader bounded audit and closure are retained separately. No product
implementation has been made at this proposal stage.
