# Ordinary proxy display producer — prospective correction

This is a source-conformance proposal, recorded before product edits. **The
measured differences below are CPU materializations of local plus owner
geometry, not actual GPU output or a visible pixel defect.** No replacement of
the browser's projection, clipping, aspect adaptation or frame scheduling is
proposed.

## Established source and content

Original `004a9f30` and `004aa480` call the ordinary proxy callback with
`(owner,1)`, then pass the already rounded world buffer at `owner+0x38` to
`00494f00(output, world, view0057d728, count)`. The verified calls at `004aa085`
and `004aa5ad` resolve through ILT `00402932` to `00494f00`. Thus the original
ordinary-proxy display consumes canonical world vertices before applying its
view transform. The combined part-and-view branch inside `00411d70` is not
this caller's path.

The ordinary/deforming test is specifically owner flags at **`+0x34` bit0x10**:
original bytes `f6 46 34 10` at `004aa02d`. Explosion activation uses the
separate mutable `+0x6c` field. Both eligibility conditions must be checked
against current state, including after restore.

The retained PD016 captures call the same ordinary `004ac6e0` with argument2
zero. For the selected nonvehicle branch, argument2 only controls later plane
refresh; it does not alter the world vertices. Reusing those world captures
does not claim that the projected path was executed. The new source review
checks 1,992 retained instructions / 6,253 bytes against the original PE, from
eight relevant functions, without executing them again.

The selected supplied objects are Level3 `tasciag1`, owner575816, and Level8
`kladka_1`, owner283006. Both have source flags `0x11000f`: Normal visibility
enabled, hidden/deforming/vehicle bits clear. Their shipped initialization
scripts start motion0. Four controlled poses use frame0 and quarters0/1. All
232 source vertices are referenced by their actual model command views.

Current `SceneEvents.render` selects the correct integer keys but
`ModelAnimation.poseFrames` still produces local Float32 geometry.
`createNativeModelDrawViews` shares that local position attribute. Three
composes the camera inverse and owner matrix before uploading a float32
model-view matrix, then projects on the GPU. That is a different producer and
operation sequence from the original canonical world buffer.

The diagnostic constructs the current production animation and draw adapters,
then materializes their local-plus-owner geometry at float32 solely for a
world-buffer comparison. It finds 45/35 differing components on the two
conveyor poses, maximum0.00048828125, and 28/15 on the bridge poses,
maximum0.0001220703125. The unchanged `poseNativeProxyWorld` matches all 232
retained original world vertices exactly. Actual fused GPU model-view output,
screen coordinates, clipping and rasterization have not been measured.

## Proposed implementation boundary

Add a dedicated ordinary-proxy display adapter, provisionally
`src/proxy-display.js`, integrated only at proxy registration, final render
preparation and disposal in `src/scene.js`. Keep existing local position
attributes, `ModelAnimation`, mesh matrices and all current CPU consumers
unchanged. Do not source the display buffer from collision's latest cache:
menu/film rendering and render-quarter changes need their own current pose.

For a positively registered original proxy mesh with valid parsed motion/key
data and both vehicle0x2000 and deform0x10 clear, use the existing
`selectNativeProxyPose` and unchanged `poseNativeProxyWorld` with its immutable
authored type6 placement. Map the resulting canonical world coordinates
through the existing `mesh.sourceIndices` into a separate Float32 display
attribute. A material hook on that owner's actual command draw views uses
this attribute as the vertex position with `viewMatrix`, followed by the
existing `projectionMatrix`. This changes which world geometry projection
receives; it does not reproduce `00494f00` screen rounding in a GPU shader.

The exact rendering contract is:

* Keep the ordinary `project_vertex` include token, because native additive
  hooks inject immediately after it. Select the position/matrix inputs before
  that chunk, so its `mvPosition` and `gl_Position` are correct before fog,
  clipping, logarithmic-depth and additive visibility consumers run. A late
  override after additive computation is incorrect. Scoped input aliases
  around the existing chunk are one possible implementation; focused shader
  checks must verify their composition rather than assume it.
* Install the hook on registered draw materials, preserving previous shader
  callbacks and cache keys. Do not install it on the shared control material
  or enable it merely because a copied attribute or userData field exists.
  Validate the actual draw-object identity and its current eligible owner
  before each draw; an unregistered object borrowing the same hooked material
  must still use the ordinary path. Use correctly invalidated cached shader
  variants or another demonstrated per-draw mechanism, rather than assuming
  arbitrary custom uniforms on a standard material upload every draw.
  Texture RGB/keyed alpha, baked colors, owner alpha, blending/depth/culling,
  draw order and source triangle commands remain unchanged.
* Synchronize after normal draw-view/world-pass setup has created or copied
  any materials, before the final fog/additive preparation and draw. Eligible
  primary command views and any eligible repeated world-pass views use the
  same buffer. Current ordinary nondeformed proxy commands have one accepted
  owner pass each; a copied material must still be explicitly rebound if a
  repeated view is encountered. Generic cloned models, explosion substitutes,
  reflections and vehicle views do not inherit eligibility.
* Absent/invalid motion data, vehicle/deform flags, active explosion state,
  unregistered/generic
  geometry or unsupported view features retain the current local/model-view
  path. If an already registered actor ceases to be eligible, disable its
  override immediately; never leave an old world buffer active. Preserve the
  standard local path for fallback without writing synthetic world vertices.
  Limit the hook to the current ordinary Basic material path without envMap,
  skinning, morph, instancing, batching, shadow or transmission features that
  would consume a separately reconstructed world position or another input.
  Unsupported feature states must fall back explicitly.
* Preserve local geometry and owner matrices for dynamic lights,
  `objectBounds`, procedural owner admission, zones, attacks/hazards, recovery,
  explosions and other CPU consumers. Their different inputs are not certified
  by this proposal. A dynamic-light world-coordinate correction would need a
  separate source-backed proposal. Ordinary proxies currently have no
  environment-UV or character-shadow registration; vehicle-only reflection
  registration is excluded here.

## Lifetime and focused acceptance

The display adapter owns only its extra attribute/buffer and per-material hook
state. Cache by effective motion identity, selected source/target frame and
weight, eligibility and geometry identity; authored placement stays private
and immutable. Derive state at final rendering from current actor values and
`events.poseTick`, not elapsed wall time or a separate animation increment.
Repeated draws of the same pose should not upload again. Geometry replacement
must rebind attributes. Source replay/native-world restore and pause/resume
need no saved display state: the next render derives the restored current
pose, and a new scene has a fresh adapter. Disposal releases owned buffers and
references together with the scene's existing draw materials, without touching
borrowed model data or collision/support caches.

Only directly affected validation is proposed:

1. The four retained native poses must match the additional command attribute
   exactly, while original local positions, source indices, mesh matrices,
   flags, bounds-facing inputs and draw ranges stay unchanged. No original
   callback rerun is needed.
2. Focused component checks cover cached repeated render, changed quarter,
   reversed/paused pose selection, restored pose, geometry replacement,
   eligibility loss/reentry, disposal, and vehicle/generic/clone/explosion
   fallbacks, including a draw that borrows an eligible view's material and
   copied attribute. Reuse existing selected-key evidence rather than rerunning all
   PD014–016 suites.
3. A single isolated WebGL fixture must compile the actual material/draw-view
   path with texture/key/alpha/fog/additive hooks and read back the same
   canonical-world reference geometry. It must distinguish the original
   object's nonidentity owner transform from a second application of that
   transform. Confirm view/projection and wide/portrait settings remain the
   existing ones. This establishes integration, not original native pixels.

No native projected probe, browser run, build, campaign traversal or product
edit has been performed for this proposal. The four-case source diagnostic
completed without a failed attempt. Original projected precision, near-plane
clipping and complete raster equivalence remain open boundaries.

Evidence: `proxy-display-producer-comparison-20261026.json`,
`proxy-display-consumer-source-review-20261026.json`, and the immutable
`proxy-display-producer-before-20261026/src/` snapshots. The original PD016
receipts remain unchanged.
