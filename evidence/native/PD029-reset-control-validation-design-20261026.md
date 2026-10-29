# PD029 reset control validation design

The source proposal is the already sealed `player-reset-control-residual-source-review-20261026.json`, independently reviewed by `player-reset-control-residual-independent-review-20261026.json`. Root registered PD029 and preserved the PD027 player before applying the two multiplier literals. This validation design is frozen after that registered edit and before any new test execution.

The product delta is only the constructor/reset multiplier defaults: `[0, 0, 0, 1]` becomes `[.001, 0, 0, 0]`. Initial cached forward/strafe/turn remain zero; root scale remains one. The native reset, configured speed, next local-quarter cache and graph transition ordering are unchanged. No initial cache is populated prematurely.

## Focused checks

1. Use the existing original `-b` receipt and frozen controls, without executing the original again. The Level10 miss prefix (ticks0–155) tests cold construction; the EXTRA miss prefix tests explicit reset. These are the two unique coordinate/control prefixes; their hit duplicates add no information before156. Use unchanged `NativePlayer`, the same finite `TriangleWorld` floor and material effects. No vehicle admission, obstacle, post-death replay or particle scheduling is needed. Compare all156 XYZ rows, live/published keys, phase/draw phase, health, and yaw with the original. No post-initialization field assignment is permitted in these two sequences.
2. Constructor, explicit reset, and actual `restoreNativePlayerArchive` must start with zero cached controls and root scale1. From the reset state, exercise the existing quarter-cache API with held/released forward and other directional flags: forward matches the independently source-derived float32 reset scalar; backward/strafe/turn remain zero. Turn is source-conformance coverage; no new original held-turn replay is claimed.
3. Run the existing two player archive/reset/carry cases and only the existing checkpoint restore lifecycle case. They check that the changed defaults preserve transient-cache clearing, pose/inventory restoration, and checkpoint sequencing. Do not run the lengthy fade/schedule lifecycle cases, general phase/graph suites, broader suites, native probes, browsers or campaign.

New test file: `tests/player-reset-controls.test.js`. Expected first focused invocation covers five new tests plus three directly affected existing tests, using a test-name filter. Retain the exact command, before/after source hashes and immutable test output. A failure stops the attempt for diagnosis; do not expand scope or weaken comparisons.

## Evidence boundaries

The two312-row position comparisons are controlled component checks against previously executed original instructions, not supplied-world or earned-campaign validation. The selected control trace holds forward through148, then backward through155; original reset-forward drift occurs only5–120. Released-control behavior and zero turning are supported by original reset/cache source and API assertions, rather than a new original movement run. Existing failed native setup `-a`, successful `-b`, and pre-correction player traces remain unchanged.
