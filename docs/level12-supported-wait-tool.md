# Level12: bounded support observation

This is tool preparation only. No Level12 runtime, native input, campaign
snapshot, platform boarding or route model was run for this change.

The remaining comparison described in `level12-native-reference-plan.md`
needs an ordinarily acquired boat/lift contact followed by a neutral observation
window on that same object. The native helper already stops if support changes.
Previously a generic browser/CPU route could only request an ordinary wait and
check support at completion. It could not express continuous support on a
specific mover during the wait.

`parseContinuousRoute` now accepts optional `supportOwner` on a `wait` step:

```json
{"kind":"wait","ticks":100,"supportOwner":375092,"pauseAfter":true}
```

This is a syntax example, not an admitted route. Owner375092 is the authored
`szalupa_1` sourceOffset; it must first be confirmed by an actual grounded
observation after ordinary boarding. A native pointer address is not this ID.
Use the freshly observed owner and an independently reviewed duration; do not
start this window from the Level12 entry or an invented platform position.

The opt-in wait is bounded to1..800 ticks. It emits no held keys and requires
`grounded === true` plus the exact `groundObject` at admission, each observation
and the final deadline. Support loss or a different owner terminates the route
with released keys. Existing scene, health, fall, minimumY and observation-gap
guards remain active. The generic planner also applies the support condition
after every modeled tick, so an intervening loss cannot disappear before the
next controller observation. The condition ends when the route advances into
a subsequent movement step. When it is the last movement/support requirement,
the final release-to-pause observation must retain the same owner.

Ordinary waits without `supportOwner` retain their previous behavior. The
shared controller remains serializable for existing ordinary-input drivers.
This addition does not introduce live input or a new runtime attachment tool.
Actual browser enforcement remains limited to the driver's observed cadence;
it is not an atomic record of all125Hz runtime ticks.

Seven focused checks pass (`tests/campaign-supported-wait.test.js`,59.03132ms):
neutral success and final pause ownership; initial/intermediate/deadline loss;
per-step support guards; the actual generic planner loop stopping a one-tick
owner change before cadence5 can observe it; transition back to movement;
invalid owner/duration refusal; and unchanged ordinary waits/serialized
factory behavior. Planner syntax also passes. The fixtures are small detached
objects, not game simulations, native comparisons or earned evidence.

Outstanding Level12 work is unchanged: bind its genuine Level11 completion
receipt and save, capture original32-bit entry on that boundary, verify the
opening and possible push/climb, then obtain a separately observed native
approach and compare actual platform phase, carry and departure. Default
generic pushing still stops on acquisition; experimental push mechanics still
need their first actual snapshot/input comparison. This support guard does
not validate pushing, moving-platform arithmetic or an exit path.

Implementation: `tools/observed_route_controller.mjs` and
`tools/campaign_plan_ordinary.mjs`. The preparation record is
`evidence/browser/level12-supported-wait-tool-preparation-20261026.json`.
