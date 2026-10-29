# Level11 native reference

The comparison starts from the exact browser-earned Level10 Current export,
`evidence/browser/earned-level10-crp-slot0.sav`:1296bytes, SHA256
`27f6b518c097b6b88664cf3ca51ade0965449239c81108f860755a804159c357`.
Slot1 contains identical bytes. This is a transferred earned save for a bounded
native compatibility/reference check; prior stages were not earned in native.

`tools/native/capture_level11_earned32.py` is plan-only by default. With the
shared native/UI lease and `--run`, it backs up all cloned saves, INI, SET and
optical-drive links before replacing only cloned Current with those exact bytes.
It observes the AVIs, skips only the in-engine intro, selects ordinary Continue,
checks world-map index10, and starts Level11 through ordinary Enter. Original
installation, original saves, browser profiles and port4179 remain untouched.

The helper reads native player, camera, animation, support/material, health,
coins, lives, scene, map and transition state through `O_RDONLY` process memory.
Each640×480 screenshot is paired with sampled state. No process stop is used,
so screenshots/state are nearby observations rather than exact same-tick frames.
XYZ remains in native coordinates; comparison to browser coordinates reflectsZ.
The launcher-selected32bit mode and fresh D7VK output-format log are checked.
Private48kHz stereo audio uses a temporary null sink without changing the host's
default sink or recording a microphone/shared desktop audio.

Cleanup closes only the exact owned process identity, restores every backed-up
clone file/link, removes newly created saves and the private audio sink, and
verifies all21 protected original-source files. If the owned game cannot be
proven closed, the helper retains the backups and refuses to restore underneath
it. The whole observation is capped at300seconds. Focus loss never causes focus
stealing or unguarded keys.

## Optional route and remaining comparison

An optional `--route` JSON supplies at most80 ordinary-key segments and3000total
ticks. Each segment requires native XYZ start position, radius at most40units,
exact health, minimumY and1..250ticks. The helper stops on damage, falls, position
mismatch, scene change, focus loss or an observation gap. This supports a short
reviewed approach from actual native state; it does not make a browser route
an established native route. No route is bundled until its start state and
collision context have been observed.

The first comparison targets save acceptance, initial inventory, authored
player/camera pose, snowy terrain, nearby actor presentation and ambient audio.
It does not establish Level11 full traversal, pixel parity, or checkpoint/item
animation parity when those objects are not visible in the captured view.

Bonus11 is reached by the actual Level11 island trigger after the ice and
moving-platform route. Its authored trigger isX1939.885742..2063.114257,
Y-330.709106..74.520401 and browserZ-2277.114746..-2152.885254. There is no durable
in-level checkpoint in the Level10 save. Reaching it in native therefore needs
ordinary traversal; teleporting or rewriting the save would not provide an
honest earned-route comparison. Its main and near-entry return script arguments
say `bonus.05`; actual bonus-parent return semantics still require the handler
and runtime evidence rather than treating that string as a campaign unlock.
Later native capture should compare snowboard attachment/material5, steering,
jump input, authored pickups and actual return behavior. A later campaign save
may shorten the main-stage entry path, but cannot stand in for optional-bonus
entry or collection evidence.

## Executed bounded capture, 2026-10-25

`evidence/reference/level11-earned32-20261025-a/report.json` completed. Original
Continue accepted the exact earned save, selected map index10 and entered
Level11 normally. Entry301 and settled1001 screenshots show the snowy ice
corridor, textured hero and HUD. The checkpoint inventory icon is visible;
a placed world checkpoint and nearby enemies are not clearly exposed by this
camera, so their texture/animation parity is not established here.

`comparison.json` compares native301 with the archived latest D7 browser307
entry. Player XYZ afterZ reflection matches exactly, as do yaw42615, all three
camera angles,100health,544coins and0reserve lives. Camera XYZ differences are
[0.000019073486328125,0,-0.00000858306884765625] in browser coordinates. These are
nearby idle observations, not synchronized animation/pixel comparisons.

The fresh D7VK log confirms requestedX8R8G8B8 and actualB8G8R8A8 output. The
private48kHz stereo audio is8.55seconds; recorded peak32768 and RMS6739.62 are
signal measurements only, not timbral/fidelity parity. No route detour was
performed; the shared UI lease was released promptly for earned Bonus11 play.
The exact owned process is absent, all cloned files and four optical links were
restored, private audio removed, default sink unchanged and all21 original
preservation hashes pass. No errors occurred during cleanup.

Preparation checks were limited to Python compilation, a plan-only preflight
and focused route-schema acceptance/rejection checks. The actual default
entry sequence was exercised once; optional movement-route execution remains
unverified. No product build or broad test suite was run.
