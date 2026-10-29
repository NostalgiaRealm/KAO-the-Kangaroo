# Pushable mesh overlap

`src/game/native-polyhedron-collision.js` reconstructs `0x424840`, `0x424a00` and `0x424bb0`. `TriangleWorld.pushableBlocked` now invokes this query with the pushable's actual original mesh. The former triangle-versus-shrunken-AABB approximation has been removed.

The original visits static, moving and pushable owners in their source order. It skips the query owner and owners whose runtime flags overlap `objectMask | 0x60`. Model proxies are absent from this query. Owner bounds must overlap strictly. A candidate face must intersect the query bounding sphere's plane slab and must not lie wholly outside any query-bound axis. The vertices of each mesh must then straddle the other face's plane. Triangle and quad faces retain their original topology. This is the executable's plane-crossing algorithm; containment without intersecting surfaces and coplanar contact can return no obstruction.

Two executable details are preserved. Query vertices less than `0.01` from a candidate plane leave their classification byte unchanged in the persistent scratch buffer. Also, a query face with flag `0x4000` skips the pointer increment at `0x42501f`; later loop iterations inspect that same face. The port therefore ends that inner face scan at its first disabled face. Candidate disabled faces are simply skipped.

The world adapter preserves source vertex indices and reverses prepared polygon winding back to native order. `0x4acfd0` translation is evaluated with the observed gameplay x87 precision, rounding each arithmetic operation to float32. It regenerates the plane from translated vertices rather than translating an old plane constant. The existing push controller probes this geometry, temporarily excludes a successfully pushed owner during body resolution, then commits or rolls the translation back according to `0x466de0`.

Validation:

- `tools/native/emulate_push_overlap.py` executes the original three query functions unchanged in Unicorn with FPCW `0x007f`. Its fixture callbacks return immediately because the controlled vertices already have world coordinates. All 223 cases match the selected owner, boolean result and persistent classification bytes exactly.
- Eight additional shipped-mesh cases execute original `0x4acfd0`, including its bounding-box helper. Translated vertices and regenerated planes match exactly, including reflected signed zero.
- `tests/push-overlap-native.test.js` exercises the browser world adapter, proxy exclusion, owner flags and blocked-movement rollback. The focused overlap, dynamic-collision and player-contact tests pass.
- `evidence/native/push-overlap-comparison.json` records the comparison and binary digest. Regenerate with `node tools/compare_push_overlap.mjs`.

These are controlled function comparisons and integration checks. They do not establish completed push puzzles or live moving-object contact parity. Moving-object matrix construction continues to use the existing recovered animation pipeline; its lazy native world-coordinate callback was not part of these query fixtures.
