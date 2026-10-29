# Boss remaining-hit icons

The retained native Boss1 radial capture shows three bear heads before the
accepted hit and two afterward. The matching C4 browser capture has none.
This is a missing presentation element, separate from the already implemented
boss hit counter and from the ordinary inventory HUD.

## Original initializer and draw contract

`0041d470` sets the shared required-hit total at `004cf1a0` to2,3,4 for
difficulty1,2,4, then iterates the ordinary actor array at `00513c48`, stride
`0x2e0`. Its special-type field is at actor offset`0x208`.

| Special type | Original texture request | Prepared image |
| --- | --- | --- |
| 6 (Boss1) | `misc/bosses/1`, mode2 | `images/misc/bosses/1.tga.png` |
| 1 (Boss2) | `misc/bosses/2`, mode2 | `images/misc/bosses/2.tga.png` |
| 3 (Boss3) | `misc/bosses/3`, mode2 | `images/misc/bosses/3.tga.png` |
| 4 (Boss4) | `misc/bosses/4`, mode2 | `images/misc/bosses/4.tga.png` |

Each matching actor overwrites the shared handle at `004cd5bc`. Therefore the
last matching actor selects the texture. Type5 (the anvil) and type7 (the final
boss actors) do not load one. The scene enemy loader `0040e460` first clears
the handle to−1; the final boss consequently has no such icons on a fresh load.
The initializer resets the shared successful-hit counter `00523860` to0.
The mode2 texture request resolves the shipped TGA, including its alpha.

`0040f2e0` draws only when that texture handle is not−1. A device handle0 is
valid at this gate. It submits `max(requiredHits−hits,0)` sprites with:

- X=`320−30*requiredHits+60*i`, for remaining icon index`i`;
- Y16, width48, height48;
- diffuse`0xffffffff` and complete UV rectangle`[0,0,1,1]`.

The first icon remains at the original total's left edge after a hit. The
remaining group is not recentered. There is no partial-icon clipping,
animation, tick, health, player-enable, actor-state or scene-name predicate in
this draw routine. It reads the current shared counters on every render call.
The hit producer itself is outside this HUD fixture.

Before drawing, the routine requests device states
`(2,8),(1,0),(5,2),(4,1),(16,1)`; afterward it requests`(5,0),(16,0)`.
State5 mode2 selects ordinary alpha blending. These are original state calls,
not a pixel or device-backend comparison.

The caller `00448d60` invokes the routine in its `006473cc<1` world-render
branch, after `00493e20` and before inventory `0041ab90`. Unlike the adjacent
health and inventory calls, this boss draw is outside the `0055b07c`
hero-enabled guard. That caller condition is established from the retained
original disassembly/decompilation; the bounded fixture executes the complete
HUD draw endpoint, not the complete world renderer.

## Bounded execution method

`tools/native/emulate_boss_hud.py` executes original `0041d470` and
`0040f2e0` using the readonly original-disc executable with SHA256
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.
It uses measured gameplay FPCW`007f`; no trigonometric initialization is needed
by these endpoints. The original arithmetic, loop and integer-conversion
instructions execute. Texture loading returns controlled handles101–104;
sound/model/held-cork allocation leaves are intercepted. Device state calls
and the final `004938b0` sprite submission are recorded.

Authored-shape actor inputs cover no boss, anvil only and Boss1–5 at all three
difficulties. Two additional mixed-type arrays prove overwrite order; those
are synthetic boundary inputs, not claimed shipped scenes. Draw cases cover
all four textures, totals2/3/4, zero through excess hits, disabled-hero inputs,
different ticks and handle−1/0. The report records image dimensions and
hashes, original asset metadata, native rectangles/UV/state calls, initializer
loads and controlled leaves.

The capture completed successfully in
`evidence/native/boss-hud-emulated.json`, with the returned execution log at
`evidence/native/boss-hud-emulated.log`:23 initialization cases and66 direct
draw cases produced42 and87 sprite submissions respectively. All captured
draw rectangles, colors, UVs and counts match the contract above. The two
synthetic actor orders`[6,3]` and`[3,6]` select handles103 and101 respectively.
All draw calls leave the required/hit/texture state unchanged. Each of the
four converted images is64×64; the submitted destination remains48×48.
The report preserves both original TGA and converted PNG hashes from the
asset manifest. No broad tests or native runtime session were used.

The companion provenance file
`evidence/native/boss-hud-preparation-manifest.json` hashes this document,
the tool/helper, capture/log, retained source endpoints and four images.
The parent's separate Canvas adapter tests and browser validation are not
part of the native capture counts reported here.

This establishes source-level HUD selection and sprite submission. It does
not execute a whole fight, prove a physical device renderer, or establish a
native/browser pixel match. The original center is literal320 in the640-wide
HUD coordinate system. Centering the same row at half the available logical
viewport width is the browser's responsive framing adaptation, not another
original-resolution formula.
