# Original character color and texture settings

`RandomColor` is used by `0040d160` and `0040e5f0`. After the per-actor clock
draw, an enabled value consumes another draw from the separate enemy RNG with
range6. The multiplier at `004c7150` is exactly6/65536. The six reachable RGB
tints are `ff8080`, `8080ff`, `80ff80`, `ff80ff`, `ffff80`, and `80ffff`. The
decompiler also shows an unreachable default tint; it does not establish a
seventh selectable color. Disabled actors retain the `ffffffff` sentinel and
consume no color draw. `rybki` enables this setting in the shipped definitions.

`src/game/enemy-color.js` returns the packed native RGB value. The lighting
adapter's mutable `baseColor` channels receive that value before the original
per-byte normal-shading truncation. `tools/native/emulate_enemy_color.py`
executes the full original reset with controlled model/path/output leaves;
144 actor clock/color pairs cover all six tints, mixed enabled values and exact
stream state. Initial AI dispatch is a separately tested boundary.

`AlphaTexture=1` on `motyl1` and `motyl2` passes through `0043b950` and `0040fb60`
to the color-key parameter of `00453440`. The converter now preserves each raw
BMP PNG and adds `.bmp.keyed.png`, setting RGB black pixels to alpha0. Each
64×64 original butterfly texture contains1901 keyed pixels. The model JSON
and manifest use the keyed URL and retain `nativeTextureMode=1`, the RGB key,
and source callsite metadata. The ordinary preparation command reproduces
these outputs, including its partial `--only images` mode.

The original `rdx6f.dll` color packer confirms exact RGB-black classification:
`10007070..100070a7` tests mode1 and all three source channels for zero before
pixel-format packing. A channel value of1 is already non-keyed. The bounded
original-code fixture `tools/native/emulate_texture_key.py` captures21 cases
in `evidence/native/texture-key-emulated.json`. This validates the key test;
the browser does not reproduce the DLL's legacy packed color-depth limits.

The textual `Blending` key occurs in several definitions, including a nonzero
value for `swietlik`, but `0040d160` does not read it. No behavior is inferred
from that unused configuration text alone. The source character-distance
fade state in `0043cb50` is a separate presentation path that still needs a
focused runtime integration audit.
