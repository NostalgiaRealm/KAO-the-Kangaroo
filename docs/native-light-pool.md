# Native shared dynamic-light pool

PD006 replaces the scene's fixed concatenation of effect-family light arrays with
one source-backed 128-slot ledger. `NativeParticleScheduler` owns this ledger
separately from its 512 particle slots and 1024 render slots. Constructors reserve
light handles at their source allocation boundary; exhaustion returns -1 and does
not prevent the particle group itself from existing. An exhausted owner remains
without a light if another owner later frees a slot.

`00499e10` allocates the first free entry; `00499eb0` shrinks the high-water count
once when its final entry is freed, retaining earlier holes. The implementation
preserves these rules, per-slot order, conditional constructor requests and the
two independent light-owning children of class38. It does not cap the number of
rendered family descriptors after construction.

`00499720` restores baked world color before visiting lights. Its independent
`004a5800` sphere/camera test is now used, including float32 operation order and
strict near/far/side boundaries. Source4:3 plane values pass through unchanged.
The port's existing wide/portrait viewport expansion also expands these planes,
with normalized sphere distances. This viewport adaptation is not original4:3
behavior. The render camera is adapted from prepared coordinates; no claim of
bit-identical native camera construction is made for that adapter.

The original allocator/release implementation has a reproduced defect: freeing
an earlier entry clears allocation but not enable/position/radius, so its old
light continues to affect world vertices. Reusing that entry can also emit stale
white light before an update. Prompt Section8 requires correcting reproducible
original defects. A released port entry therefore has no descriptor, and a new
owner emits only after supplying valid position, color and positive radius.
This is an explicit correction, not a claim that the original already behaved
this way.

New diagnostic replay captures preserve exact light owners, holes, enable flags,
failed handles and high-water count. Native checkpoint loads continue to destroy
all particle groups then reconstruct named effects through their constructors;
full world reset clears the pool. Old diagnostic snapshots without a light
ledger reconstruct currently retained requests in particle-slot order and set
`legacyOrder=true`: historical allocation order cannot be recovered from those
older snapshots. They are not relabeled as exact new-format captures.

The generic character Link-light path (`0043bac0`/`0043cb50`/`0043b820`) remains
unimplemented, but its audited shipped selectors establish no positive use.
All45 supplied definitions were inspected:44 explicitly set Link light0; only
the empty `chmurka` definition omits it. That name has no authored placements
among598 actors in65 scenes, and the boss-cloud constructor explicitly passes0.
The two recovered direct constructor callers and film color/range setters were
reviewed; the latter do not allocate or enable a light. This does not infer a
missing parser default or close arbitrary computed calls, modified content or
external archive state. No actor light activation was fabricated. The source-
bound follow-up is `evidence/native/actor-light-shipped-selection-20261026.json`.
Class11 was a separate pending mismatch at the PD006 boundary:
its distinct original kernel was rejected by the class10 fallback. Subsequent
PD008 implements it; see [native-ring-particles.md](native-ring-particles.md).
Zero authored class11 records does not prove all dynamic callers unreachable.

Validation is limited to the changed subsystem. The unchanged original light
pool and vertex routines demonstrate the allocation rules and stale-light
failure. Original `004a5800` executes16,186 controlled sphere cases using retained
native camera matrices/planes; all port admission decisions match. Focused checks
cover interleaved constructors,128 exhaustion, conditional/nested effects,
release/reuse, descriptor conversion, replay/checkpoint state and world-color
restoration after camera rejection. Existing affected effect kernels and
checkpoint checks remain passing. The first run retained two obsolete fixture
contract failures, corrected by asserting the new handle field and adding the
light-allocation mock. No campaign, Wine runtime or complete-game parity claim
is attached to these checks.

Evidence and exact changed-source hashes are indexed in
`evidence/native/PD006-light-pool-validation-20261026.json`. Source findings are
in `full-game-dynamic-light-pool-review-20261026.json`; unchanged-instruction
execution is in `full-game-dynamic-light-pool-20261026.json` and
`light-visibility-emulated-20261026.json`. The first and corrective focused logs
are retained beside them.
