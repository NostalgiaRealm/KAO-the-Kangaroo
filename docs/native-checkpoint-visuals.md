# Checkpoint texture, animation, and placement

Static inspection on 2026-10-25 of the shipped x86 executable, SHA256
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.
No Wine or browser run was performed for this investigation. Original inputs
were read only. The retained pseudocode is generated inspection output, not
original source.

## Shared texture is required

`00419260` loads `bonus/3-avail/texture` once through `00453440` with arguments
`mode=0, format=0, cache=1`. It loads both `bonus/3-avail/output.bin` and
`bonus/3-active/output.bin` with no texture argument, then assigns that same
texture handle to each through `00415af0`. That setter writes model offset
`+0x28`. An absent `3-active/texture.bmp` is intentional; treating it as an
untextured model loses the original explicit assignment.

Format zero selects the BMP reader in `00453440`. The shipped shared BMP is
128 by 64, paletted, with opaque pixels. Its converted PNG has identical RGBA
pixels. The model's texture mode is zero; no color-key threshold should be
invented for this image. The checkpoint HUD icon is a different resource,
`bonus/pictgrms/chkpnt`, loaded with mode/format `1,1`.

The decoded available model has 40 single-sided and four double-sided drawing
commands; the active model has 28 single-sided and four double-sided commands.
All commands have alpha 255. Their materials still need the original command
side flags even though the shared texture is opaque.

## Animation uses all 31 active frames, without interpolation

`00419de0` reads global tick `00557d3c`. Its exact x86 instruction sequence at
`00419eb2–00419f26` computes:

```text
source = (tick >> 2) % frameCount
target = ((tick >> 2) + 1) % frameCount
weight = float(truncate((tick & 3) * 0.25)) = 0
```

The apparently fractional expression really passes through `__ftol` at
`00419ed1` and an integer-to-float conversion before the animation call. The
model advances in discrete steps every four ticks, using the global clock,
without resetting on placement. At 125 ticks per second this is 31.25 frames
per second. The available model has 30 frames and a 120-tick cycle; the active
model has 31 frames and a 124-tick cycle. The existing `nativeBonusModelFrame`
helper implements this calculation.

Active frame 30 is an authored return to the first pose. Its visible objects'
angle keys match frame zero, its deforming `Hexa01` uses vertex group 30 rather
than group zero, and its translations retain small floating-point differences.
Evaluating the decoded assets with the port's `poseModel` helper produces a
maximum coordinate difference of 0.00003814697265625 between frames 0 and 30;
frame 29 differs by 34.568267822265625. This numeric comparison is not a native
render capture. Keep frame 30 in the cycle rather than deduplicating it.

## Placement does not copy the hero's direction

The type-3 and type-11 table entries in `00419260` both specify scale 0.5.
`00419de0` initializes all three outer rotation angles to zero, copies the
world position, and uses transform flags `0x24`. The animated model supplies
its own authored rotations.

`0041b9a0` sets the placed graphic to type 11 and position
`[hero.x, hero.y + 120, hero.z]`; it does not copy hero yaw. The 120 constant
is the double at `004c7430`. `0041a680` draws the active graphic with alpha 255
and the normal pass, then an optional reflected pass. Shadow and reflection
availability have separate state. The current scale, offset, and lack of
outer yaw are therefore consistent with these native paths.

## Two other explicit texture aliases

In the Windows branch of `00461220`, the base hero loads
`charact/denis.win/texture`. Both `charact/denis.win/cosmos/output.bin` and
`charact/denis.win/bottle/output.bin` load without textures, then receive the
base hero texture using the `00415b30` getter and `00415af0` setter:

| Model | Load call | Hero texture getter | Assignment call |
| --- | --- | --- | --- |
| cosmos | `004613d1` | `004613db` | `004613e6` |
| bottle | `004613f9` | `00461403` | `0046140e` |

The Dreamcast branch explicitly loads separate cosmos and bottle textures;
these aliases apply only to `denis.win`. The formatted `%s/texture` load in
`00401aa0` belongs to additional idle-animation props and is not an alternate
texture choice for the Windows cosmos or bottle models.

## Evidence and boundary

- `evidence/native/pseudocode/00419260.c`, `00419de0.c`, `0041b9a0.c`,
  `0041a680.c`, `00415af0.c`, `00415b30.c`, `00453440.c`, and `00461220.c`.
- `evidence/native/checkpoint-visual-and-texture-aliases.asm`: independent
  current disassembly of the loader, timing path, and Windows aliases.
- `evidence/native/checkpoint-visual-constants.json`: executable hash and
  constants decoded directly from its PE sections.
- `evidence/native/checkpoint-decoded-model-inspection.json`: original model
  hashes, frame counts, material counts, and scoped pose comparison.

The texture assignment defect is established statically. Subsequent isolated WebGL and ordinary placement checks on build `index-D7-wt8RR.js` pass; see `texture-integrity.md` for their separate runtime scope.
