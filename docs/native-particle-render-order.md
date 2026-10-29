# Native particle draw order

`00496e50` is a separate draw pass after world alpha/sea and before character shadows (`00448d60`). It disables Z writes, then visits the **renderer pool**, ascending slot order. Within each visible live renderer group the order is lines, billboards, indexed meshes, model instances. Each descriptor array is traversed in ascending index order; indexed meshes then traverse their triangle records in order. There is no camera-distance, texture, material or blend sorting.

The renderer pool at `005b4bd8` contains1,024 records of80 bytes. It differs from the512-slot simulation pool at `0058d5a8`. `004969b0` reuses the first freed slot or extends the high-water count. `00496b10` releases a slot without shrinking that count. Every common initializer `004794d0` allocates one renderer group, including zero-capacity controllers41/44 and invisible parent38/sound-only48. The common destructor `004790a0` destroys linked children first and then the parent renderer group.

A second allocation site matters: final-boss initialization `0041d899` reserves a renderer-only group with capacity for five models and inserts the held cork. Its old group is freed at`0041d88c`. Full reset`00443340` first recreates named particle groups at`00475bd0`, then calls enemy/boss initialization`0040e5f0→0041d470`. Quick checkpoint`004922e0` removes simulation-owned groups but does not remove/recreate the held-cork renderer. Scene teardown`00451940→00496d80` clears the complete renderer pool. The unused group-only reset`00496d10` has no direct branch/pointer references in the inspected executable.

A bytewise E8/E9 and absolute-pointer scan across the executable identifies exactly two render-allocation callsites: common`0047952d` and held-cork`0041d899`. This covers direct references and direct jump thunks; it is not a proof excluding arbitrary computed addresses.

## Draw state

| Source primitive | Draw helper | Depth writes |
|---|---|---|
| Lines | `00496e50` inline → `0043b1e0` | Off |
| Billboards, including opaque keyed bombs | `004973e0` → `00439550` | Off |
| Indexed meshes | `00497900` → `00439550` | Off |
| Models | `00497730` → `00415d70` | On only for mode0, or mode2 with diffuse alpha255; restored off afterward |

State5 modes are0 ONE/ZERO,1 ONE/ONE,2 SRCALPHA/INVSRCALPHA and3 ZERO/SRCCOLOR (`rdx6f.dll!10005760`). These are blend factors, not the complete upload color rules: the DLL's mode1 vertex conversion also consumes diffuse alpha, now reproduced by the [additive upload helper](native-additive-upload.md). The original model renderer may additionally draw a secondary texture pass; this ordering helper preserves each model as one draw unit and does not replace that model frontend.

## Integration contract

`NativeParticleScheduler` owns `renderPool: NativeParticleRenderPool`. Its normal `allocate/release` pair reserves/releases independent renderer slots. `syncRenderSlots()` publishes `renderSlot` onto the current group/beam/projectile records immediately before visual adapters run; copied records therefore preserve the source identity. Component snapshots include the renderer ledger. Native archive clearing releases current simulation owners without reconstructing or rewinding the renderer pool. `reset()` on the render pool is only for complete scene teardown, not checkpoint load.

Restoring a component snapshot does not synthesize `group.renderSlot`: this is derived presentation metadata and may be absent when a snapshot was taken before its first render. The next normal render-time synchronization overwrites any retained metadata from the restored ledger, preserving component round trips independently of whether a render has occurred.

Pass `particleRenderPool` to `NativeBosses`; `NativeFinalBoss` handles the held-cork allocation at construction and native full reset. Its `boss-cork` event exposes `renderSlot`. The final boss snapshots do not separately archive that slot; component replay restores it through the pool, and native quickload retains the live allocation.

`setNativeParticleRenderOrder(mesh, renderSlot, primitive, descriptorIndex)` assigns an exact sort key and moves all particles into Three's transparent render list while retaining their original blending/depth/alpha-test/fog settings. An opaque material remains `NoBlending`; `transparent:true` here selects a list, not an alpha equation. The dedicated particle pass uses `compareNativeParticleRenderItems`, which ignores camera depth and Three parent-group ordering. Restore the normal comparator for other passes. `applyNativeParticleRenderState` is an optional explicit source blend/depth adapter.

| Effect | Native primitive |
|---|---|
| rain | line |
| rain splash | lines, then one billboard |
| smoke3, flames21/23, bomb31, most sprite effects | billboard |
| ring13, shield26, electric crosses24, cork50 and held cork | model |
| footprint40 | indexed |
| hovercraft33 | glow billboard, then indexed exhaust |
| motorboat34/crocodile36 | indexed wake |
| snowboard35/42 | spray billboards, then indexed ribbon |
| electricity10/laser37 | indexed |

Initializers call`00496250` for billboards,`00496020` for lines,`00496740` for indexed meshes and`00496610` for models. Specific proofs include`0047ef60`(13),`00484b80`(26),`00483f00`(24),`0048d310`(40),`00486c60`(33),`00487b20`(34/36),`00489800`/`0048c070`(35/42),`0047d430`(10) and`0048b140`(37).

Descriptor index is the index within the **primitive's** array, not necessarily simulation-particle index: rain-splash particle0 is a billboard, while particles1+ occupy the line array. A batch may combine consecutive source descriptors with the same material, preserving internal triangle order. It must not gather all descriptors with a shared texture/blend across intervening descriptors.

In particular, class7 initializer`0047c200` randomly chooses a star texture when appending a billboard; class52 initializer`004910d0` randomly chooses additive or alpha smoke in the same billboard array. The choice and descriptor persist on rebirth. Existing texture-wide7 and blend-wide52 batching requires replacement with descriptor-order batches. Class52 alpha draws make the difference observable even without depth writes.

## Concrete pre-integration mismatches and validation scope

Before this integration, Three placed all opaque bombs/corks ahead of transparent effects, sorted separate flame/cross meshes by camera depth, and grouped cross-family batches according to renderer creation order. The rain adapter created its billboard before its lines. The held cork remained in the world layer. These differ from the explicit native ordering above; this is not a proposal for an aesthetically preferable sort.

`tools/native/emulate_particle_render_order.py` executes original allocators, traversal, descriptor loops, model depth toggles and selected nested constructors at the measured gameplay FPCW007f. Heap/renderer/audio/light boundaries are captured, and culling/projected coordinates are controlled inputs. Fixtures include hole reuse, renderer-only displacement of simulation slots, visible/hidden/freed traversal, mixed texture/blend descriptor order,16 model blend/alpha combinations, water25 child-first creation, teleport38 parent-first creation, and invisible41/44/48 allocations. `tests/particle-render-order.test.js` also exercises the actual installed Three render-list implementation and component/native archive lifetimes. These checks prove the ordering/state contract; they do not constitute native pixel comparison or full campaign validation.
