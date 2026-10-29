# Native32 Boss1 first-cycle attempt: damage abort

The bounded attempt in `boss01-first-cycle32-20261024.json` stopped on the first
damage observation, at tick722: health100→80, accepted hits0. This is a failed
external route, not a completed native cycle. The earlier1699-tick idle setup
observation is separate and did not execute this controller.

The machine-readable diagnosis is
`evidence/reference/boss01-first-cycle32-20261024-diagnosis.json`. It identifies
and hashes both input traces, retains selected raw sequence numbers, and states
which observations were compared. XYZ below is **native XYZ**, including browser
poses reflected back from their prepared Z convention.

## Observed divergence

Both attempts start from player `[186.796646,-350.089478,-91.057526]`, yaw20752.
The native baseline at147 has the boss at `[-193.350571,-350.089478,403.381927]`;
the successful browser baseline at138 has it at
`[-24.052937,-350.089478,422.849457]`. Their XZ separation is170.413244 units.
The reason for that initial patrol difference is not established by this
capture. The external controller consequently requests forward+right initially
in native, versus right alone in the browser.

| First observed native tick | Observation | Boss-to-anvil XZ distance |
| --- | --- | ---: |
| 330 | Anvil armed, state0x40/wait148; boss still walking, state1 | 360.940969 |
| 376 | Boss starts chase, state2/slot1. Controller selects opposite dodge | 359.559706 |
| 480 | Anvil descending, Y−49.75 | 299.307777 |
| 522 | Anvil on floor, Y−350.079468; fade147. Boss not stunned | 247.590916 |
| 672 | Anvil resets to state8; controller leaves dodge | 60.829682 |
| 676 | Controller returns to trap target and starts turning right | 55.836537 |
| 718 | Last safe observation, health100 | 4.460481 |
| 722 | Health80, boss state0x43, contact cooldown44; capture aborts | 3.143488 |

Native dodge steering required a large turn: from376 to514,138ticks pass before
forward is requested again. The anvil therefore lands while the boss remains far
away. After the reset, the player stays at
`[33.276611,-350.089478,14.870379]` while turning toward the anvil trap target
`[-55.466301,74.161598]` nativeXZ. During676→718 the boss-to-player XZ distance
closes162.436892→109.936707. Last safe yaw is63944; the control request is right.

The failed trace contains no boss stun/state0x41, no accepted hit and no punch
key request. At damage the boss still has power20, switches to state0x43, and
the player contact counter is258. Together with the20HP loss, this supports
ordinary boss contact. The source falling-anvil attack is25HP; the anvil is
already reset at this observation.

The successful browser sequence has the opposite crucial ordering: boss chase
at302, anvil arming at425, stun at590 and accepted hit at819. These are first
observed sample ticks, not claims of the exact native instruction boundary.
Neither its initial actor state nor its actual input sequence matches this new
native attempt, so the route failure alone does **not** establish a port defect.

## Capture quality and scope

The raw journal contains987 observations:982 tick-stable rows across139 distinct
ticks, plus5 retained crossed-tick rows. Maximum stable gap is5 ticks. There are
138 steering decisions,21 key-request batches and23 individual key edges, all
arrows. Crossed-tick rows did not steer. Separate reads remain non-atomic even
when the world tick is stable.

The guard released the owned right key. Clone INI/SET/current-save hashes and
all21 protected originals remained unchanged. The reference owner paused through
ordinary UI after the abort. The controller itself neither paused nor retried.

Root separately retained the30-second recording
`evidence/reference/boss01-first-cycle32-av.mkv` and contact-sheet frames
360/405/450/495. Recording metadata/audio interpretation are separate. This
diagnosis does not infer an exact video-frame/native-tick mapping or audio parity.

## Proposed future external adaptation, not implemented

The successful browser repeat controller approaches around a180-unit radial arc,
using at most0.5radians of angular waypoint change, then a140-unit final alignment
point. It enters the center only when the boss is chasing, and uses the opposite
120-unit dodge immediately after the anvil arms. Those are external route
choices, not changes to original gameplay. The native failure here resembles the
already documented rejected repeat strategy: crossing the anvil footprint before
the boss is aligned.

A fresh-entry adaptation cannot simply invoke that repeat controller unchanged:
its retreat gate waits for anvil state8, while the fresh native anvil is state1.
A bounded future adapter should admit the fresh, unarmed home state separately
(unchanged origin, unstarted wait/fade, walking boss/cooldown0, distance above260),
then use the radial lure from the observed player position. Reset state8 can keep
the existing repeat admission. For this recorded baseline the first radial
waypoint would be nativeXZ `[123.660651,56.454674]`; this calculation is not a
collision/path validation or an executed input.

If the anvil nevertheless arms before the aligned trap/chase phase, abort that
attempt and release input instead of waiting for the drop and recycling the
failed route. Otherwise retain immediate dodge, vulnerability-gated punch, first
accepted-hit stop, all existing ownership/damage/fall/clock guards and bounded
duration. An operator still needs the separate runtime handoff. No adaptation,
retry, runtime input or product change was made during this diagnosis.

The later optional adapter is now implemented and covered by20 focused offline
checks in `native-boss01-radial-preparation.md`. It has not been run in Wine.
The exact pre-adapter source used for this failed trial is preserved separately
and hash-verified; see `native-boss01-capture-session32.md`.
