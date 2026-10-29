# Flying-boss debris47 and shield death plume52

`NativeBossParticles` implements48f1f0/48f380/48f8d0 and4910d0/491230/4914b0.
Descriptors and particles retain native XYZ; renderer conversion uses
coordinateZ. The manager uses the shared RNG/pool, supports descriptor updates,
immediate removal, deferred52 removal, and replay snapshots. Geometry and damage
callbacks receive prepared coordinates at the boundary.

Class47 starts one48-unit `particle/pierun.bmp` sprite. Its initial direction is
normalized from descriptor.min toward max, then horizontal movement receives
random speed8–12 and a constant opposing acceleration. Gravity is1.3079999685.
Odd updates query the floor at particleY+16 with mask1 and above0; a floor bounce
uses velocity−.5 and height floor+32.1. Even updates probe16 ahead atY+40:
collision requires both radius16/mask1 and radius4/mask2, then reverses horizontal
velocity by−.9 and acceleration by−1. PlayerY+32 is tested against radius64;
a successful20-damage callback copies the particle lifetime to its age. The
source removes only when horizontal speed reaches1. Floor misses leave the query
Y unchanged in44d60;47 ignores the return and therefore bounces upward. This
quirk is preserved and has an original-code fixture.

The original initializer leaves the otherwise unused lifetime field undefined;
controlled fixtures and the port initialize it to zero. Its only later use is
the damage-success age assignment; movement, opacity and rotation use other
fields. This scope is explicit rather than a claim about native heap contents.

`nativeFlyingDebrisDescriptor` reconstructs41f1f0 chance and descriptor ordering.
One shared RNG draw occurs before excluded flying phases are rejected. Eligible
emission uses actorY−8+16 (Y+8), not the previous provisional Y+92. Original
normalization/trig/float32 arithmetic and the subsequent variant draw are retained.
`NativeFlyingBoss` invokes owner.spawnParticle synchronously; its descriptive
event must not be dispatched again.

Class52 begins one of640 particles, adding one on every update after the first.
Particles choose random horizontal velocity−8..8, vertical−2..2, upward
acceleration.5, lifetime10..19 and initial size30..60. They expand10 per age and
reset after their lifetimes. A new particle selects ordinary additive smoke in
99% of draws, otherwise alpha-blended dark smoke; later resets retain that choice
and omit its RNG draw. The renderer uses original smoke.bmp and its recovered
whiteRGB/luminance-alpha conversion for mode2. Deferred removal stops particle
resets but continues births until capacity; the group disappears only when every
particle has negative source alpha. Immediate native archive clearing bypasses
this tail.

Original421900 creates52 only for shield boss type4 at death frame10, at emitter0
minus200Y. Later frames use actorX/Z with emitterY−200. NativeBosses accepts
`bossParticles` for this handle lifecycle. Actor+25c (`deathPlumeHandle`) is
initialized absent by40e5f0 (short slots122/123 relative to actor+18).40ef50
preserves it on native checkpoint restoration, unlike spark handles+24c/+250;
updates to an absent pooled group remain no-ops, without a new invented spawn.

Eleven original creator/kernel fixtures cover both dispatchers, collisions,
damage accepted/declined, a missing floor, both smoke modes, and the52 deferred
shutdown. Under measured007f, `boss-particles-comparison.json` has1139 sampled
snapshots and44985 particle records with no arithmetic/RNG mismatch. Original
41f1f0 and421900 fixtures add96 debris and24 plume producer cases. Floor/sphere,
renderer, destructor and damage leaves are controlled: this validates kernel and
callback order, not a complete native boss encounter or rendered pixel parity.
