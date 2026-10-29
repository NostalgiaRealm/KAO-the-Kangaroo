# CLASS_RING11

PD008 implements the previously rejected original class11 effect. It is a single
rising `particle/ring/ring.msh` model using the supplied `ring.bmp`, separate from
class10 electricity and class13's eight teleport rings. The old dispatch
inventory's `implemented-kernel` label for11 was premature; the old inventory is
retained unchanged, and this document plus the PD008 evidence supplies its
correction and subsequent implementation validation.

Original `0047ea50` and the inline class11 case in `00477a10` allocate one particle,
initialize through `0047e670`, reserve a light only when descriptor param2 is
nonzero, and retain bounds expanded64 in X/Z. `0047e730` runs on ordinary visible
simulation batches. It first updates any allocated light from the prior particle
position/color/age, then moves the ring upward with initial velocity4 and float32
acceleration0.0004. At the stored ceiling, flags1 removes the group immediately;
other flags reinitialize its particle before drawing.

Size interpolates param3→param4 over the current descriptor height, retaining the
original unsigned32 subtraction and subsequent signed addition, then divides by
128. Alpha uses the original256/height expression and integer conversion. Each
surviving update consumes one shared particle RNG sample for yaw. The light
radius ramps over the prior particle's first ten ages. Source float operation
order, recycle timing, and the prior-position light update are preserved.

`NativeRingParticles` participates in the shared particle/render/light pools,
normal scene dispatch, named activation/removal, capture/replay and checkpoint
reconstruction. The existing ring renderer accepts an optional instance-name
argument; its default class13 API and behavior remain unchanged. Each manager
owns independent mesh/material instances while sharing the original geometry
and texture. Descriptor mask4 forces both faces, with additive ONE/ONE blending
and disabled depth writes.

An equal-height descriptor makes the original divide by zero and produce NaN
scale. This was reproduced in the original instruction fixture. The port retains
the kernel result and suppresses only its invalid draw, preventing NaN transforms
from entering the renderer. This is a documented correction of a reproducible
original defect, not a claimed normal source render. The original unsigned
size-difference behavior is retained and separately tested.

Reachability remains bounded. The exact original constructor is called from
named initial/reset, generic spawn, named activation and checkpoint loading;
internal dispatch has equivalent inline construction. All72 generic creator
call sites are retained for inspection. No CLASS_RING record was found among
1412 authored particle records. All45 enemy and six vehicle control definitions
were checked; their actual class selections do not request11. However, DW2
opcode40 (`00435ff0`) reads a class byte from the recording, and arbitrary indirect
calls are outside this review. The nine shipped recording bodies have not been
fully decoded here. No normal shipped class11 occurrence or runtime
unreachability is claimed. These controlled fixtures establish implementation
completeness for the recovered kernel, not an earned campaign event.

`tools/native/emulate_ring_particles.py` executes the unchanged constructor,
initializer, updater, RNG and integer conversion, with controlled heap/renderer,
light-interface and removal boundaries. Ten cases capture221 states: direct,
primary and internal dispatch, requested/disabled/exhausted light, top crossing,
recycle/removal, fractional height, unsigned descending size and degenerate
height. Every compared field matches; invalid draw suppression is explicitly
separate. Thirteen class11 checks also cover scene dispatch, descriptor rendering,
scheduling visibility/suspension, replay, and actual named scene checkpoint
reconstruction. Five class13, three dispatch and five checkpoint regressions pass.
Only these relevant checks were run.

The first fixture serialization rejected the original NaN as invalid JSON. Its
partial output is retained as a failed serialization artifact; the complete
fixture uses the explicit string `NaN`, without replacing the original value.
The hashes, source files, logs and limits are indexed in
`evidence/native/PD008-ring-validation-20261026.json`. The pre-edit source review
is `PD008-class11-source-review-20261026.json`; original execution is
`ring-particles-emulated-20261026.json`. No browser/GPU, Wine or campaign check is
claimed for this change.
