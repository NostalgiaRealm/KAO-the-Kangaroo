# Ring teleport class 13

Source constructor `0047f400`, initializer `0047ef60` and update `0047f040` create eight instances of the original `particle/ring/ring.msh`. `src/game/teleport-particles.js` and `src/teleport-visuals.js` retain their random initial phase, oscillating vertical position and scale, random yaw, additive color and group light. `engine/teleport` uses near/far 128/1024 and the native fade-volume expression. Persistent emitters retain their counter; finite emitters fade and remove themselves after the source duration.

This effect uses both random generators. Growth, phase and yaw consume the ordinary particle stream. Color selection calls `00409730`, whose range-dependent state is shared with enemy AI at `004cd5b8`. The scene manager therefore supplies the existing enemy RNG rather than an independently seeded color RNG. Checkpoint restoration retains both existing streams and active group state.

`tools/native/emulate_teleport.py` executes the original functions, both RNGs and CRT under measured `0x007f`. Allocation and render/light/audio/removal boundaries alone are captured. Three cases cover a persistent emitter, finite lifetime and a longer light pulse. Sampled particle fields, colors, both RNG states, light, volume and lifetime match exactly. A further test covers checkpoint replay, original mesh selection, reflected coordinates and material disposal. Native/browser pixel matching and audible synchronization remain unverified.

## Particle-owner culling override, 2026-10-26

The original class13 initializer sets renderer descriptor mask4 as well as its
visible bit, producing `drawFlags=5`. Model-particle renderer `00497730` passes
mask4 to `00415c80`, which sets model offset`+a0` bit0. `00415d70` uses that bit
to select renderer state4=1 and to bypass the software winding rejection in
`004142f0`. The original DLL's state4 jump-table entry reaches `10005899` and
forwards the value to D3D `CULLMODE`; value1 disables culling. This particle
owner override applies even when the mesh's authored commands are single-sided.

The archived `Ct-EOBnV` portal lost that override: its control material was
double-sided, but cloned model command views chose `FrontSide` from the ring's
single-sided command metadata. The focused source correction adds an optional
`forceDoubleSided` draw policy and sets it from each particle's mask4 before
command synchronization. Ordinary model defaults are unchanged. The views keep
`forceSinglePass` so transparent double-sided materials do not add a second
front/back draw pass. Focused adapter checks cover the actual ring command
views, both face directions, clearing/restoring the mask, and unchanged blend,
depth and alpha-test settings. This establishes the corrected culling contract,
not full portal screenshot parity.

Aligned disassembly, original executable/DLL hashes and the archived faulty
source hashes are retained in
`evidence/native/portal-ring-material-audit-20261026.json`. No new Wine capture
or particle-kernel rerun was needed for this finding. Mask4 is a culling
override, not a normal-lighting switch: `00415d70` independently fills every
projected vertex with the particle's packed diffuse color.

The same audit found no new channel/alpha defect. The original palette uses
AARRGGBB, and existing mode1 upload handling consumes diffuse alpha before
ONE/ONE blending, as detailed in `native-additive-upload.md`. The original ring
draw inherits texture filter state; its active filtering and wrapper overrides
are not established by these calls. Texture filtering, native screenshots and
audible synchronization remain separate verification boundaries.

## Portal texture/transparency follow-up, 2026-10-26

Final build `index-Dz42124S.js` includes the source-proven two-sided override.
The original texture pixels and mesh UVs are unchanged and match the supplied
files exactly. Four affected source checks pass. Six isolated original-asset GPU
readbacks on AMD WebGL2 confirm unchanged front pixels, restored back visibility,
one nonempty draw, and preserved half/zero-alpha behavior. The first fixture
counted a zero-index control call as a second ring pass; its failed record is
retained, and direct indexed-submission measurement resolves the fixture error.
The corrected contact sheet is
`evidence/browser/portal-ring-gpu-20261026/contact-sheet-corrected.png`.

The previously observed user Level1 browser tab was no longer available during
final inspection, so no live patch, reload or game-state change was performed.
These isolated source renderings do not establish whole-scene native pixel
identity. See `evidence/browser/portal-ring-Dz42124S-validation-20261026.json`.
Full campaign validation is stopped; the next phase is whole-game decompilation
and source comparison, with proposed corrections recorded before edits in
`post-decompilation-changes.md`.
