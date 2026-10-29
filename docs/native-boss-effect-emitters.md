# Additional boss and hazard particle producers

`NativeBossEffectEmitters` preserves synchronous producer order and snapshots
the native center at each call. It does not redispatch diagnostic event arrays.

* 474830 is shared by lasers and flame hazards: eligible live destroyable
  actors enter state5, emit4 then7, and set noRespawn. Native signed state−1
  is represented by255 and is excluded along with state5.
* 421560 runs after each unsuppressed actor pass. Its three shared cooldowns
  decrement per actor call. Implemented animation cues emit46 with the source
  local offsets and parameters; these are ordinary boss animation cues, not
  an unconditional boss-death producer.
* Flying boss41ea20 emits46 at fall start with scale1.5;4200c0 emits46 at impact
  with scale.5. The particle implementation now reads that descriptor scale.
* Flying-boss dive41f1f0 creates rain0 and41fd95 updates its box to follow the
  boss. Native floor misses retain the supplied query height. The updater
  also writes displacement times4 into descriptor velocity; the rain kernel
  does not consume that field. No extra rain drift is inferred from it.

The shared boss cue cooldowns and rain handle survive native checkpoint
restoration; replay rewinds them, and full reset restores initial state.
The rain group itself follows shared-pool clearing and weather snapshot rules.

`particle-producer-gaps-emulated.json` contains96 original hazard gate/order
cases,96 original animation-cue cases, three rain starts, six rain updates,
and eight empty-dispatch cases. Captured creator/floor/collision boundaries
are disclosed in the generator. Additional impact-smoke fixtures exercise the
original scaled update for both boss scale values. These bounded fixtures
verify the producers and effect arithmetic, not a full native boss encounter.
