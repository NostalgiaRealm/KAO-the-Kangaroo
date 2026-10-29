# Cork impact children

The final boss's class50 projectile follows00490570. It first moves, checks a radius32 world collision, then tests a radius96 sphere around the hero base plus32Y. Wall impact takes priority. A rejected damage call keeps the projectile alive; a distant projectile expires after age350 without an impact effect.

The browser now creates child effects synchronously through the shared512-slot pool. A wall hit plays nonpositional `engine/xplode` with ranges600/1500 and creates class30. An accepted player hit plays `engine/xplode` at the new cork position plus20 on each **native** axis with ranges2048/3500, creates class7 at the hero center, then class30, removes the cork and starts the260-tick contact gate. Class7's constructor plays `engine/punch`. These audio calls occur at creation, preserving their order relative to other groups.

Both children receive the cork's new bounds±20. Class7 uses its separate hero-center origin, while485960 initializes class30 from the bounds midpoint. Using the hero center for both produces the wrong flash position. The prepared coordinate adapter reflects the sound's20Z offset and preserves directed bounds.

`tools/native/emulate_cork_impacts.py` runs original490570 with controlled collision/damage interfaces and captures sound/child/removal order. Its seven cases cover wall, hero, rejected damage, distant expiry, exact sphere boundary, outside boundary and an offset hero. It separately runs original485960 for every captured flash descriptor. The resulting `evidence/native/cork-impacts-emulated.json` matches the browser in both native and prepared coordinate systems. Child simulation kernels have separate original-instruction fixtures; the producer test does not claim to execute those kernels inside490570.

The integration regression creates real class7/30 managers, checks their slot order, confirms a newly allocated higher slot updates in the same traversal, and verifies the sound sequence and distinct origins. This is controlled component evidence; the final boss has not yet been defeated through normal campaign progression.
